#ifndef MONITOR
#define MONITOR

#include "stm32f4xx.h"

void uartInit(uint32_t baudrate);

int _write(int file, char* ptr, int len);

#endif
