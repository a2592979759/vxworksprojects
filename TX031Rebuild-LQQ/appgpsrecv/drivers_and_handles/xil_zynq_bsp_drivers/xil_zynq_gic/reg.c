/**
 * @Filename : reg.c
 * @Revision : $Revision：1.00 $
 * @Author : Feng(更多编程相关知识和源码见微信公众号：不只会拍照的程序猿，欢迎订阅)
 * @Description : 寄存器相关操作
**/

#include "reg.h"

/* 
 * 获取寄存器指定偏移处的值
 * @addr：寄存器地址		off：偏移量		bits：占多少位
 * @返回获取到的值
 */
u32_t get_reg_val(u32_t addr, u8_t off, u8_t bits)
{
	u32_t tmp = REG_READ(addr);
	
	return ((tmp >> off) & MASK(bits));
}

/* 
 * 设置寄存器指定偏移处的值，修改了整个寄存器的数据
 * @addr：寄存器地址		off：偏移量		val：值	bits：占多少位
 */
void set_reg_val(u32_t addr, u8_t off, u32_t val, u8_t bits)
{
	u32_t tmp = (val & MASK(bits)) << off;
	
	REG_WRITE(addr, tmp);
}

/* 
 * 修改寄存器指定偏移处的值，不影响寄存器其它位的值
 * @addr：寄存器地址		off：偏移量		val：值	bits：占多少位
 */
void modify_reg_val(u32_t addr, u8_t off, u32_t val, u8_t bits)
{
	u32_t tmp = REG_READ(addr);
	
	tmp &= ~(MASK(bits) << off);
	tmp |= ((val & MASK(bits)) << off);
	
	REG_WRITE(addr, tmp);
}
