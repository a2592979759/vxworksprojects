/**
 * @Filename : reg.h
 * @Revision : $Revision：1.00 $
 * @Author : Feng(更多编程相关知识和源码见微信公众号：不只会拍照的程序猿，欢迎订阅)
 * @Description : 寄存器相关操作
**/

#ifndef __REG_H__
#define __REG_H__

#include <vxWorks.h>     
#include "feng_type.h"

#define POS(n)		(1 << n)
#define MASK(n)		((1 << n) - 1)	/* 数据屏蔽 */	
#define XLNX_ZYNQ7K_REGISTER_READ(reg) \
    *(volatile UINT32 *)(reg)

#define XLNX_ZYNQ7K_REGISTER_WRITE(reg, data)\
    *(volatile UINT32 *)(reg) = (data)
/* 寄存器读写 */
#define REG_READ(addr)			XLNX_ZYNQ7K_REGISTER_READ(addr)
#define REG_WRITE(addr, val)	XLNX_ZYNQ7K_REGISTER_WRITE(addr, val)

/* 
 * 获取寄存器指定偏移处的值
 * @addr：寄存器地址		off：偏移量		bits：占多少位
 * @返回获取到的值
 */
u32_t get_reg_val(u32_t addr, u8_t off, u8_t bits);

/* 
 * 设置寄存器指定偏移处的值，修改了整个寄存器的数据
 * @addr：寄存器地址		off：偏移量		val：值	bits：占多少位
 */
void set_reg_val(u32_t addr, u8_t off, u32_t val, u8_t bits);

/* 
 * 修改寄存器指定偏移处的值，不影响寄存器其它位的值
 * @addr：寄存器地址		off：偏移量		val：值	bits：占多少位
 */
void modify_reg_val(u32_t addr, u8_t off, u32_t val, u8_t bits);

#endif

