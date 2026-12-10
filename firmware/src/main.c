#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "clock.h"
#include "uart.h"
#include "protocol.h"
#include "control.h"
static volatile uint32_t milliseconds;
static Controller controller;
void SysTick_Handler(void) { milliseconds++; }
static void initLED(void)
{
    SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R5;
    while (!(SYSCTL_PRGPIO_R & SYSCTL_PRGPIO_R5)) {}
    GPIO_PORTF_DIR_R |= 0x0e;
    GPIO_PORTF_DEN_R |= 0x0e;
}
static void respond(uint8_t seq)
{
    uint8_t frame[FRAME_SIZE];
    int16_t values[4] = {controller.output[0], controller.output[1],
        controller.flags, (int16_t)(milliseconds & 0x7fff)};
    makeFrame(frame, RESP_STATUS, seq, values);
    for (unsigned i = 0; i < FRAME_SIZE; i++) putcUART0((char)frame[i]);
}
int main(void)
{
    initSystemClockTo40Mhz();
    initLED();
    controlStop(&controller, FLAG_STOPPED);
    initUART0();
    NVIC_ST_RELOAD_R = systemClockHz()/1000u - 1u;
    NVIC_ST_CURRENT_R = 0;
    NVIC_ST_CTRL_R = NVIC_ST_CTRL_ENABLE | NVIC_ST_CTRL_INTEN | NVIC_ST_CTRL_CLK_SRC;
    uint32_t lastTick = 0, lastErrors = 0;
    uint8_t f[FRAME_SIZE]; char byte;
    while (1) {
        uint32_t now = milliseconds;
        if ((uint32_t)(now - lastTick) >= 10u) {
            lastTick = now;
            controlTick(&controller, now);
        }
        uint32_t errors = getUART0OverflowCount();
        if (errors != lastErrors) { controlStop(&controller, FLAG_RX_ERROR); lastErrors = errors; }
        GPIO_PORTF_DATA_R = (GPIO_PORTF_DATA_R & ~0x0eu) | ((controller.flags & FLAG_ARMED) ? 8u : 2u);
        if (tryGetcUART0(&byte) && parseByte((uint8_t)byte, f)) {
            int16_t v[4];
            for (unsigned i = 0; i < 4; i++) v[i] = read16(f + 4 + 2*i);
            switch (f[2]) {
                case CMD_ARM: controlArm(&controller, now); break;
                case CMD_STOP: controlStop(&controller, FLAG_STOPPED); break;
                case CMD_STEP: controlInput(&controller, v, now); break;
                case CMD_STATUS: break;
                default: continue;
            }
            respond(f[3]);
        }
    }
}
