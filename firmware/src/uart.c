#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "uart.h"
#define RX_BUFFER_SIZE 256u
static volatile uint8_t rxBuffer[RX_BUFFER_SIZE];
static volatile uint32_t rxHead, rxTail, rxErrors;

void initUART0(void)
{
    SYSCTL_RCGCUART_R |= SYSCTL_RCGCUART_R0;
    SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R0;
    while (!(SYSCTL_PRUART_R & SYSCTL_PRUART_R0)) {}
    while (!(SYSCTL_PRGPIO_R & SYSCTL_PRGPIO_R0)) {}
    UART0_CTL_R = 0;
    GPIO_PORTA_AMSEL_R &= ~3u;
    GPIO_PORTA_AFSEL_R |= 3u;
    GPIO_PORTA_PCTL_R = (GPIO_PORTA_PCTL_R & ~0xffu) |
                        GPIO_PCTL_PA0_U0RX | GPIO_PCTL_PA1_U0TX;
    GPIO_PORTA_DIR_R = (GPIO_PORTA_DIR_R & ~1u) | 2u;
    GPIO_PORTA_DEN_R |= 3u;
    // Independent 16 MHz UART clock, even when the CPU runs at 40 MHz.
    UART0_CC_R = UART_CC_CS_PIOSC;
    UART0_IBRD_R = 8;
    UART0_FBRD_R = 44;
    UART0_LCRH_R = UART_LCRH_WLEN_8 | UART_LCRH_FEN;
    UART0_IFLS_R = UART_IFLS_RX1_8;
    UART0_ECR_R = 0xff;
    UART0_ICR_R = 0x7ff;
    UART0_CTL_R = UART_CTL_UARTEN | UART_CTL_RXE | UART_CTL_TXE;
    UART0_IM_R = UART_IM_RXIM | UART_IM_RTIM;
    NVIC_EN0_R = 1u << (INT_UART0 - 16);
}
void putcUART0(char c)
{
    while (UART0_FR_R & UART_FR_TXFF) {}
    UART0_DR_R = (uint8_t)c;
}
void UART0_Handler(void)
{
    UART0_ICR_R = UART_ICR_RXIC | UART_ICR_RTIC;
    while (!(UART0_FR_R & UART_FR_RXFE)) {
        uint32_t data = UART0_DR_R;
        uint32_t next = (rxHead + 1u) % RX_BUFFER_SIZE;
        if (data & 0xf00u) { UART0_ECR_R = 0xff; rxErrors++; }
        else if (next == rxTail) { rxErrors++; }
        else { rxBuffer[rxHead] = (uint8_t)data; rxHead = next; }
    }
}
uint8_t tryGetcUART0(char *c)
{
    if (rxHead == rxTail) return 0;
    *c = (char)rxBuffer[rxTail];
    rxTail = (rxTail + 1u) % RX_BUFFER_SIZE;
    return 1;
}
uint32_t getUART0OverflowCount(void) { return rxErrors; }
