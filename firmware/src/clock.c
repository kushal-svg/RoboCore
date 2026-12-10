/* 40 MHz clock interface based on the supplied Jason Losh clock library.
 * GCC implementation adds explicit PLL bypass, lock check and fallback. */
#include "clock.h"
#include "tm4c123gh6pm.h"
static uint32_t hz = 16000000;
void initSystemClockTo40Mhz(void)
{
    SYSCTL_RCC_R |= SYSCTL_RCC_BYPASS;
    SYSCTL_RCC_R &= ~SYSCTL_RCC_USESYSDIV;
    SYSCTL_RCC2_R &= ~SYSCTL_RCC2_USERCC2;
    SYSCTL_RCC_R = SYSCTL_RCC_BYPASS | SYSCTL_RCC_XTAL_16MHZ |
                   SYSCTL_RCC_OSCSRC_MAIN | SYSCTL_RCC_USESYSDIV |
                   (4u << SYSCTL_RCC_SYSDIV_S);
    for (uint32_t n = 0; n < 1000000u; n++) {
        if (SYSCTL_RIS_R & SYSCTL_RIS_PLLLRIS) {
            SYSCTL_RCC_R &= ~SYSCTL_RCC_BYPASS;
            hz = 40000000;
            return;
        }
    }
    // Keep the controller usable if the PLL does not lock.
    SYSCTL_RCC_R = SYSCTL_RCC_BYPASS | SYSCTL_RCC_PWRDN |
                   SYSCTL_RCC_OSCSRC_INT | SYSCTL_RCC_XTAL_16MHZ;
    hz = 16000000;
}
uint32_t systemClockHz(void) { return hz; }
