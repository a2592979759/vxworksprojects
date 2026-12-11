#ifndef _BRAM_H_
#define _BRAM_H_



#include "globals.h"



#define WRITE_PL_COMMAND		0X0000000
#define READ_PL_STATE			0X0800000
#define READ_PL_TEST_RESULT		0X1000000
#define READ_ADC_TEST_DATA		0X1800000



/*
 * 函数名：BramWrite
 * 功     能：bram写函数
 * 输入参数：	offset		偏移地址
 * 			value		写入值
 * 返回参数：无
 */

void bramWrite(unsigned int offset, unsigned int value);

/*
 * 函数名：BramRead
 * 功     能：bram读函数
 * 输入参数：	offset		偏移地址
 * 返回参数：	value		读出值
 */
unsigned int bramRead(unsigned int offset);



#endif //_BRAM_H_
