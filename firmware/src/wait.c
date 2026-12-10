/* GCC-compatible replacement for the supplied Jason Losh / Bud Davis delay.
 * Uses the Cortex-M4 cycle counter instead of compiler-dependent R0/R1 code.
 * Not used by the control loop, which is scheduled using SysTick. */
#include "wait.h"
#include "clock.h"
#include "tm4c123gh6pm.h"
#define DWT_CTRL (*(volatile uint32_t *)0xE0001000u)
#define DWT_CYCCNT (*(volatile uint32_t *)0xE0001004u)
void waitMicrosecond(uint32_t us)
{
    NVIC_DBG_INT_R |= 1u << 24;
    DWT_CTRL |= 1u;
    while (us--) {
        uint32_t start = DWT_CYCCNT;
        while ((uint32_t)(DWT_CYCCNT - start) < systemClockHz()/1000000u) {}
    }
}
