/**
 * @Filename : gic.h
 * @Revision : $Revision：1.00 $
 * @Author : Feng(更多编程相关知识和源码见微信公众号：不只会拍照的程序猿，欢迎订阅)
 * @Description : 中断相关处理
**/

#ifndef __GIC_H__
#define __GIC_H__

#include "feng_common.h"

/* 中断向量号互转 */
#define IVEC_TO_INUM(intVec)    ((int)(intVec))
#define INUM_TO_IVEC(intNum)    ((VOIDFUNCPTR *) (intNum))

#define GIC_BASE		0xF8F00100U		/* gic控制寄存器基地址 */
#define GIC_DIST_BASE	0xF8F01000U		/* gic分发控制寄存器基地址 */

#define OFF_ICCICR		0x0000	/* 用于中断控制 */
#define OFF_ICCPMR		0x0004	/* 优先级 */
#define OFF_ICDDCR		0x0000	/* 用于开启/关闭中断配置 */

#define IPTR_BITS		8		/* 中断占位 */
#define OFF_ICDIPTR		0x0800	/* 中断处理器目标寄存器 */
#define ICER_BITS		1
#define OFF_ICDICER		0x0180	/* 清除中断使能寄存器 */
#define ICFR_BITS		2
#define OFF_ICDICFR		0x0C00	/* 设置中断触发方式 */
#define IPR_BITS		8
#define OFF_ICDIPR		0x0400	/* 中断优先级寄存器 */
#define ICPR_BITS		1
#define OFF_ICDICPR		0x0280	/* 清中断标志位寄存器 */
#define ISER_BITS		1
#define OFF_ICDISER		0x0100	/* 中断使能寄存器 */

#define REG_NUM_INT(bits)	(32 / (bits))				/* 每个寄存器处理的中断数量 */ 
#define OFF_BITS(x, bits)	(((x) % REG_NUM_INT(bits)) * (bits))	/* 计算寄存器偏移位置 */ 

/* 获取中断处理器目标寄存器地址, n表明中断号，x表示每个中断占寄存器位数，左移2位相当于*4表示每个寄存器占4个字节 */
#define GET_ICD_ADDR(off, n, x)	(GIC_DIST_BASE + ((off) + (((n)/REG_NUM_INT(x)) << 2)))

/* 获取中断处理器目标寄存器地址 */
#define GET_ICDIPTR_ADDR(n)	(GET_ICD_ADDR(OFF_ICDIPTR, n, IPTR_BITS))

/* 获取清除中断使能寄存器地址 */
#define GET_ICDICER_ADDR(n)	(GET_ICD_ADDR(OFF_ICDICER, n, ICER_BITS))

/* 获取中断优先级寄存器地址 */
#define GET_ICDIPR_ADDR(n)	(GET_ICD_ADDR(OFF_ICDIPR, n, IPR_BITS))

/* 获取中断触发方式寄存器地址 */
#define GET_ICDICFR_ADDR(n)	(GET_ICD_ADDR(OFF_ICDICFR, n, ICFR_BITS))

/* 获取清中断标志位寄存器 地址 */
#define GET_ICDICPR_ADDR(n)	(GET_ICD_ADDR(OFF_ICDICPR, n, ICPR_BITS))

/* 获取清中断使能寄存器 地址 */
#define GET_ICDISER_ADDR(n)	(GET_ICD_ADDR(OFF_ICDISER, n, ISER_BITS))

/* 目标cpu */
typedef enum {
	IPTR_NO_CPU = 0x00,
	IPTR_CPU0 	= 0x01,
	IPTR_CPU1 	= 0x02,
	IPTR_CPU0_1	= 0x03,
}E_IPTR_CPU;

/* 触发方式 */
typedef enum {
	TRIG_HIGH_LVL = 0x01,
	TRIG_RIS_EDGE = 0x03,
}E_TRIG_WAY;

/* 
 * 系统中断初始化
 */
void sys_int_init(void);

/* 
 * 清除中断使能寄存器
 * @int_num：中断号
 */
void clr_int_en(u32_t int_num);

/* 
 * 设置中断触发方式
 * @int_num：中断号		trig:触发方式。TRIG_HIGH_LVL/TRIG_RIS_EDGE
 */
void set_int_trig(u32_t int_num, E_TRIG_WAY trig);

/* 
 * 设置优先级
 * @int_num：中断号		priority:优先级
 */
void set_int_priority(u32_t int_num, u8_t priority);

/* 
 * 设置处理器
 * @int_num：中断号		cpu:目标cpu
 */
void set_int_cpu(u32_t int_num, E_IPTR_CPU cpu);

/* 
 * 清除中断标志寄存器 
 * @int_num：中断号
 */
void clr_int_flg(u32_t int_num);

/* 
 * 使能中断寄存器
 * @int_num：中断号
 */
void en_int_reg(u32_t int_num);

#endif

