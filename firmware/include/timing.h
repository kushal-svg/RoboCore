#ifndef TIMING_H
#define TIMING_H
#include <stdint.h>
#define CONTROL_PERIOD_MS 10u

typedef struct {
    uint32_t release, ticks, skipped, max_late_ms, max_cycles;
} ControlTiming;

void timingReset(ControlTiming *t, uint32_t now);
int timingDue(ControlTiming *t, uint32_t now);
void timingRecord(ControlTiming *t, uint32_t cycles);
void timingReport(const ControlTiming *t, uint32_t cycles_per_us,
                  int16_t out[4]);
#endif
