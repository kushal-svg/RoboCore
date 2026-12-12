#include "timing.h"

void timingReset(ControlTiming *t, uint32_t now)
{
    t->release = now;
    t->ticks = t->skipped = t->max_late_ms = t->max_cycles = 0;
}

static uint32_t addSaturating(uint32_t a, uint32_t b)
{
    return b > UINT32_MAX - a ? UINT32_MAX : a + b;
}

int timingDue(ControlTiming *t, uint32_t now)
{
    uint32_t elapsed = now - t->release;
    if (elapsed < CONTROL_PERIOD_MS) return 0;

    // Preserve the original 10 ms phase even if execution is late.
    // Run once with the latest inputs; do not replay missed PID samples.
    uint32_t periods = elapsed / CONTROL_PERIOD_MS;
    t->release += periods * CONTROL_PERIOD_MS;
    t->skipped = addSaturating(t->skipped, periods - 1u);
    t->ticks = addSaturating(t->ticks, 1u);
    uint32_t late = elapsed - CONTROL_PERIOD_MS;
    if (late > t->max_late_ms) t->max_late_ms = late;
    return 1;
}

void timingRecord(ControlTiming *t, uint32_t cycles)
{
    if (cycles > t->max_cycles) t->max_cycles = cycles;
}

static int16_t wireValue(uint32_t n)
{
    return (int16_t)(n > INT16_MAX ? INT16_MAX : n);
}

void timingReport(const ControlTiming *t, uint32_t cycles_per_us,
                  int16_t out[4])
{
    out[0] = wireValue(t->ticks);
    out[1] = wireValue(t->skipped);
    out[2] = wireValue(t->max_late_ms);
    // Round up to whole microseconds. -1 means no cycle measurement.
    out[3] = cycles_per_us && t->max_cycles ?
        wireValue(t->max_cycles / cycles_per_us +
                  (t->max_cycles % cycles_per_us != 0u)) : -1;
}
