#ifndef CLOCK_H_
#define CLOCK_H_
#include <stdint.h>
void initSystemClockTo40Mhz(void);
uint32_t systemClockHz(void);
#endif
