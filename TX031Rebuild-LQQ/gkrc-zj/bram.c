#include "bram.h"
#include "common_allfile.h"
/*
 * Description:
 */

/*
 * 函数名：BramStatusWrite
 * 功     能：bram1写函数
 * 输入参数：offset		偏移地址
 * 			value		写入值
 * 返回参数：无
 */

void BramUDPWrite(unsigned int offset, unsigned int value)
{
	*((unsigned int *)(BRAM_UDP2FIBRE_BASE + offset)) = value;
}

/*
 * 函数名：BramStatusRead
 * 功     能：bram1读函数
 * 输入参数：offset		偏移地址
 * 返回参数：value		读出值
 */
unsigned int BramUDPRead(unsigned int offset)
{
	unsigned int value;
	value = *((unsigned int *)(BRAM_FIBRE2UDP_BASE + offset));
	return value;
}

/*
 * 函数名：BramCtrlWrite
 * 功     能：bram0写函数
 * 输入参数：offset		偏移地址
 * 			value		写入值
 * 返回参数：无
 */
void BramCtrlWrite(unsigned int offset, unsigned int value)
{
	*((unsigned int *)(BRAM_A_BASE+offset)) = value;
}

/*
 * 函数名：BramCtrlRead
 * 功     能：bram0读函数
 * 输入参数：offset		偏移地址
 * 返回参数：value		读出值
 */
unsigned int BramCtrlRead(unsigned int offset)
{
	unsigned int value;
	value = *((unsigned int *)(BRAM_A_BASE+offset));
	return value;
}

/*
 * 函数名：BramStatusWrite
 * 功     能：bram1写函数
 * 输入参数：offset		偏移地址
 * 			value		写入值
 * 返回参数：无
 */

void BramStatusWrite(unsigned int offset, unsigned int value)
{
	*((unsigned int *)(BRAM_B_BASE+offset)) = value;
}

/*
 * 函数名：BramStatusRead
 * 功     能：bram1读函数
 * 输入参数：offset		偏移地址
 * 返回参数：value		读出值
 */
unsigned int BramStatusRead(unsigned int offset)
{
	unsigned int value;
	value = *((unsigned int *)(BRAM_B_BASE+offset));
	return value;
}

/*
 * 函数名：	BramInfoWrite
 * 功     能：	infoBram写函数
 * 输入参数： base 		基地址
 * 			offset		偏移地址
 * 			value		写入值
 * 返回参数：无
 */

void BramInfoWrite(unsigned int base, unsigned int offset, unsigned int value){
	*((unsigned int *)(base+offset)) = value;
}

/*
 * 函数名：	BramInfoRead
 * 功     能：	infoBram读函数
 * 输入参数： base 		基地址
 * 			offset		偏移地址
 * 返回参数:	value		读出值
 */
unsigned int BramInfoRead(unsigned int base,unsigned int offset){
	unsigned int value;
	value = *((unsigned int *)(base+offset));
	return value;
}
