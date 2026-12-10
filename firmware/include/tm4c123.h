#ifndef TM4C123_H
#define TM4C123_H

#include <stdint.h>

#define REG32(address) (*(volatile uint32_t *)(address))

// System control registers
#define SYSCTL_RCGCGPIO_R   REG32(0x400FE608)
#define SYSCTL_RCGCUART_R   REG32(0x400FE618)
#define SYSCTL_PRGPIO_R     REG32(0x400FEA08)
#define SYSCTL_PRUART_R     REG32(0x400FEA18)

// GPIO Port A registers (APB)
#define GPIO_PORTA_DIR_R    REG32(0x40004400)
#define GPIO_PORTA_AFSEL_R  REG32(0x40004420)
#define GPIO_PORTA_DEN_R    REG32(0x4000451C)
#define GPIO_PORTA_AMSEL_R  REG32(0x40004528)
#define GPIO_PORTA_PCTL_R   REG32(0x4000452C)

// UART0 registers
#define UART0_DR_R          REG32(0x4000C000)
#define UART0_ECR_R         REG32(0x4000C004)
#define UART0_FR_R          REG32(0x4000C018)
#define UART0_IBRD_R        REG32(0x4000C024)
#define UART0_FBRD_R        REG32(0x4000C028)
#define UART0_LCRH_R        REG32(0x4000C02C)
#define UART0_CTL_R         REG32(0x4000C030)
#define UART0_CC_R          REG32(0x4000CFC8)

// UART flag register masks
#define UART_FR_RXFE        0x10
#define UART_FR_TXFF        0x20


// UART interrupt registers
#define UART0_IFLS_R    REG32(0x4000C034)
#define UART0_IM_R      REG32(0x4000C038)
#define UART0_MIS_R     REG32(0x4000C040)
#define UART0_ICR_R     REG32(0x4000C044)

// NVIC registers
#define NVIC_EN0_R      REG32(0xE000E100)

// UART interrupt masks
#define UART_IM_RXIM    0x10
#define UART_IM_RTIM    0x40

#define UART_ICR_RXIC   0x10
#define UART_ICR_RTIC   0x40


#endif