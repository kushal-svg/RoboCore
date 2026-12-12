#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "clock.h"
#include "uart.h"
#include "protocol.h"
#include "control.h"
#include "timing.h"

#define DWT_CTRL (*(volatile uint32_t *)0xE0001000u)
#define DWT_CYCCNT (*(volatile uint32_t *)0xE0001004u)
#define DEMCR_TRCENA (1u << 24)
#define DWT_NOCYCCNT (1u << 25)
#define DWT_CYCCNTENA 1u
static volatile uint32_t milliseconds;
static Controller controller;
static ControlTiming timing;
static uint32_t cyclesPerUs;

static void initCycleCounter(void)
{
    NVIC_DBG_INT_R |= DEMCR_TRCENA;
    if (DWT_CTRL & DWT_NOCYCCNT) return;
    DWT_CYCCNT = 0;
    DWT_CTRL |= DWT_CYCCNTENA;
    uint32_t start = DWT_CYCCNT;
    for (unsigned i = 0; i < 32; i++) {
        if (DWT_CYCCNT != start) {
            cyclesPerUs = systemClockHz() / 1000000u;
            return;
        }
    }
}
void SysTick_Handler(void) { milliseconds++; }
static void initLED(void)
{
    SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R5;
    while (!(SYSCTL_PRGPIO_R & SYSCTL_PRGPIO_R5)) {}
    GPIO_PORTF_DIR_R |= 0x0e;
    GPIO_PORTF_DEN_R |= 0x0e;
}
static void respond(uint8_t seq, uint8_t command)
{
    uint8_t frame[FRAME_SIZE];
    int16_t values[4] = {controller.output[0], controller.output[1],
        controller.flags, (int16_t)(milliseconds & 0x7fff)};
    if (command == CMD_TIMING) timingReport(&timing, cyclesPerUs, values);
    makeFrame(frame, RESP_STATUS, seq, values);
    for (unsigned i = 0; i < FRAME_SIZE; i++) putcUART0((char)frame[i]);
}
int main(void)
{
    initSystemClockTo40Mhz();
    initLED();
    controlStop(&controller, FLAG_STOPPED);
    initUART0();
    initCycleCounter();
    NVIC_ST_RELOAD_R = systemClockHz()/1000u - 1u;
    NVIC_ST_CURRENT_R = 0;
    NVIC_ST_CTRL_R = NVIC_ST_CTRL_ENABLE | NVIC_ST_CTRL_INTEN | NVIC_ST_CTRL_CLK_SRC;
    uint32_t lastErrors = 0;
    timingReset(&timing, milliseconds);
    uint8_t f[FRAME_SIZE]; char byte;
    while (1) {
        uint32_t now = milliseconds;
        if (timingDue(&timing, now)) {
            uint32_t start = cyclesPerUs ? DWT_CYCCNT : 0;
            controlTick(&controller, now);
            if (cyclesPerUs) timingRecord(&timing, DWT_CYCCNT - start);
        }
        uint32_t errors = getUART0OverflowCount();
        if (errors != lastErrors) { controlStop(&controller, FLAG_RX_ERROR); lastErrors = errors; }
        GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~0x0eu) | ((controller.flags & FLAG_ARMED) ? 8u : 2u);
        if (tryGetcUART0(&byte) && parseByte((uint8_t)byte, f)) {
            int16_t v[4];
            for (unsigned i = 0; i < 4; i++) v[i] = read16(f + 4 + 2*i);
            switch (f[2]) {
                case CMD_ARM: controlArm(&controller, now); timingReset(&timing, now); break;
                case CMD_STOP: controlStop(&controller, FLAG_STOPPED); break;
                case CMD_STEP: controlInput(&controller, v, now); break;
                case CMD_STATUS: case CMD_TIMING: break;
                default: continue;
            }
            respond(f[3], f[2]);
        }
    }
}
