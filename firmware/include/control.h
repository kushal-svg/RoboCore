#ifndef CONTROL_H
#define CONTROL_H
#include <stdint.h>
#define FLAG_ARMED 1
#define FLAG_TIMEOUT 2
#define FLAG_STOPPED 4
#define FLAG_RX_ERROR 8
typedef struct { int32_t integral, previous; } PID;
typedef struct { PID left, right; int16_t output[2]; int16_t target[2], measured[2]; uint32_t last; uint16_t flags; } Controller;
void controlArm(Controller *c, uint32_t now);
void controlStop(Controller *c, uint16_t reason);
void controlInput(Controller *c, const int16_t *values, uint32_t now);
void controlTick(Controller *c, uint32_t now);
#endif
