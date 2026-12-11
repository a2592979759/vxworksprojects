#ifndef _UART_H_
#define _UART_H_



#include "../globals.h"



#define UART_ADDR_OFFSET_0 0x02C00000
#define UART_ADDR_OFFSET_1 0x02C10000
#define UART_ADDR_OFFSET_2 0x02C20000
#define UART_ADDR_OFFSET_3 0x02C30000
#define UART_ADDR_OFFSET_4 0x02C40000
#define UART_ADDR_OFFSET_5 0x02C50000
#define UART_ADDR_OFFSET_6 0x02C60000



void uartTest(unsigned int addr_offset);



#endif //_UART_H_
