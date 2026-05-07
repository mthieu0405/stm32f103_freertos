#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>

void Board_Init(void);
void Board_LedToggle(void);
void Board_UartWrite(const char *s);
void Board_DelayCycles(volatile uint32_t cycles);

#endif
