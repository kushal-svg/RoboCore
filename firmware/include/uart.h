#ifndef UART_H
#define UART_H
#include <stdint.h>
void initUART0(void);
void putcUART0(char c);
uint8_t tryGetcUART0(char *c);
uint32_t getUART0OverflowCount(void);
void UART0_Handler(void);
#endif
