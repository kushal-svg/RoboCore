#include "uart.h"

int main(void)
{
    char receivedData;

    initUART0();

    putsUART0("RoboCore firmware V0.1\r\n");
    putsUART0("UART0 initialized\r\n");

    while (1)
    {
        receivedData = getcUART0();

        // Send the received character back to the host
        putcUART0(receivedData);
    }
}