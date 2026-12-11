#include "bram.h"



/*
 * 函数名：BramWrite
 * 功     能：bram写函数
 * 输入参数：	offset		偏移地址
 * 			value		写入值
 * 返回参数：无
 */

void bramWrite(unsigned int offset, unsigned int value)
{
	*((unsigned int *)(BRAM_WRITE_BASE + offset * 4)) = value;
}

/*
 * 函数名：BramRead
 * 功     能：bram读函数
 * 输入参数：	offset		偏移地址
 * 返回参数：	value		读出值
 */
unsigned int bramRead(unsigned int offset)
{
	unsigned int value;
	value = *((unsigned int *)(BRAM_READ_BASE + offset * 4));
	return value;
}
