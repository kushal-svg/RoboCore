#include "control.h"
static int32_t clamp(int32_t x, int32_t lo, int32_t hi) { return x < lo ? lo : x > hi ? hi : x; }
static int16_t pid(PID *p, int32_t target, int32_t measured)
{
    // Units: wheel linear speed in mm/s, effort in thousandths of full scale.
    // 100 Hz discrete PID, integral clamped to limit windup.
    int32_t e = target - measured;
    p->integral = clamp(p->integral + e, -100000, 100000);
    int32_t u = target + 2*e + p->integral/100 + (e-p->previous)/4;
    p->previous = e;
    return (int16_t)clamp(u, -1000, 1000);
}
void controlStop(Controller *c, uint16_t reason)
{
    c->flags = reason;
    for (unsigned i = 0; i < 2; i++) c->target[i] = c->measured[i] = c->output[i] = 0;
    c->left.integral = c->left.previous = c->right.integral = c->right.previous = 0;
}
void controlArm(Controller *c, uint32_t now) { controlStop(c, FLAG_ARMED); c->last = now; }
void controlInput(Controller *c, const int16_t *v, uint32_t now)
{
    if (!(c->flags & FLAG_ARMED)) return;
    for (unsigned i = 0; i < 2; i++) { c->target[i] = clamp(v[i],-600,600); c->measured[i] = clamp(v[i+2],-1500,1500); }
    c->last = now;
}
void controlTick(Controller *c, uint32_t now)
{
    if (!(c->flags & FLAG_ARMED)) return;
    if ((uint32_t)(now - c->last) >= 200u) { controlStop(c, FLAG_TIMEOUT); return; }
    c->output[0] = pid(&c->left,c->target[0],c->measured[0]);
    c->output[1] = pid(&c->right,c->target[1],c->measured[1]);
}
