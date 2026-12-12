#include <assert.h>
#include <stdio.h>
#include "timing.h"

int main(void)
{
    ControlTiming t;
    int16_t out[4];
    timingReset(&t, 0);
    assert(!timingDue(&t, 9));
    assert(timingDue(&t, 10));
    assert(!timingDue(&t, 19));
    assert(timingDue(&t, 23));
    assert(t.release == 20 && t.max_late_ms == 3);
    assert(timingDue(&t, 55));
    assert(t.release == 50 && t.skipped == 2 && t.max_late_ms == 25);
    assert(!timingDue(&t, 55));
    assert(timingDue(&t, 60));
    timingRecord(&t, 101);
    timingRecord(&t, 80);
    timingReport(&t, 40, out);
    assert(out[0] == 4 && out[1] == 2 && out[2] == 25 && out[3] == 3);
    timingReport(&t, 0, out);
    assert(out[3] == -1);
    timingReset(&t, UINT32_MAX - 4u);
    assert(!timingDue(&t, 4));
    assert(timingDue(&t, 5) && t.release == 5);
    assert(t.ticks == 1 && t.skipped == 0 && t.max_late_ms == 0);
    timingReset(&t, 0);
    assert(timingDue(&t, 400000));
    timingReport(&t, 40, out);
    assert(out[0] == 1 && out[1] == 32767 && out[2] == 32767 && out[3] == -1);
    puts("PASS: fixed-period scheduling, missed periods, rollover and timing report");
    return 0;
}
