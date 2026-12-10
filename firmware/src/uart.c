#include "tm4c123.h"
#include "uart.h"

void initUART0(void)
{
    // Enable clocks for UART0 and Port A
    SYSCTL_RCGCUART_R |= 0x01;
    SYSCTL_RCGCGPIO_R |= 0x01;

    // Wait for both peripherals to become ready
    while (!(SYSCTL_PRUART_R & 0x01));
    while (!(SYSCTL_PRGPIO_R & 0x01));

    // Disable UART before configuration
    UART0_CTL_R = 0;

    // Configure PA0 and PA1 for UART operation
    GPIO_PORTA_AMSEL_R &= ~0x03;
    GPIO_PORTA_AFSEL_R |= 0x03;

    GPIO_PORTA_PCTL_R &= ~0x000000FF;
    GPIO_PORTA_PCTL_R |= 0x00000011;

    GPIO_PORTA_DIR_R &= ~0x01;
    GPIO_PORTA_DIR_R |= 0x02;

    GPIO_PORTA_DEN_R |= 0x03;

    // Select the 16 MHz internal oscillator
    UART0_CC_R = 0x05;

    // Set baud rate to 115200
    UART0_IBRD_R = 8;
    UART0_FBRD_R = 44;

    // 8 data bits, 1 stop bit, no parity, FIFO enabled
    UART0_LCRH_R = 0x70;

    // Clear any previous receive errors
    UART0_ECR_R = 0xFF;

    // Enable UART, transmitter and receiver
    UART0_CTL_R = 0x301;
}

void putcUART0(char c)
{
    // Wait until space is available in the TX FIFO
    while (UART0_FR_R & UART_FR_TXFF);

    UART0_DR_R = (uint8_t)c;
}

char getcUART0(void)
{
    uint32_t data;

    while (1)
    {
        // Wait until the RX FIFO contains data
        while (UART0_FR_R & UART_FR_RXFE);

        data = UART0_DR_R;

        // Discard bytes containing receive errors
        if (data & 0xF00)
        {
            UART0_ECR_R = 0xFF;
            continue;
        }

        return (char)(data & 0xFF);
    }
}

void putsUART0(const char *str)
{
    while (*str != '\0')
    {
        putcUART0(*str);
        str++;
    }
}