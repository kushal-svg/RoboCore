#ifndef UART_H
#define UART_H

#include <stdint.h>

void initUART0(void);
void putcUART0(char c);
char getcUART0(void);
void putsUART0(const char *str);

#endif