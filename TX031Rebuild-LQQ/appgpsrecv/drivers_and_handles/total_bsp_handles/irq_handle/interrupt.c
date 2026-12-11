/**
 * @Filename : interrupt.c
 * @Revision : $Revision：1.00 $
 * @Author : Feng(更多编程相关知识和源码见微信公众号：不只会拍照的程序猿，欢迎订阅)
 * @Description : 中断处理
**/

#include "xil_zynq_gic.h"
#include "interrupt.h"

/* 
 * 中断配置
 * @int_num：终端号		isr：中断服务函数		trig:触发方式。TRIG_HIGH_LVL/TRIG_RIS_EDGE
 * @priority:优先级	cpu:目标cpu
 */
static void _int_config(u32_t int_num, VOIDFUNCPTR isr, 
				E_TRIG_WAY trig, u8_t priority, E_IPTR_CPU cpu)
{
	intConnect(INUM_TO_IVEC(int_num), (VOIDFUNCPTR)isr, 0);
	clr_int_en(int_num);				/* 清除中断使能寄存器 */
	set_int_trig(int_num, trig);		/* 设置中断触发方式 */
	set_int_priority(int_num, priority);/* 设置优先级 */
	set_int_cpu(int_num, cpu);			/* 设置处理器 */
	clr_int_flg(int_num);				/* 清除中断标志寄存器 */
	en_int_reg(int_num);				/* 使能中断 */
}
void set_priority_trigger_self(u32_t int_num,u8_t priority,u8_t trig)
{
	clr_int_en(int_num);				/* 清除中断使能寄存器 */
	set_int_trig(int_num, trig);		/* 设置中断触发方式 */
	set_int_priority(int_num, priority);/* 设置优先级 */
	set_int_cpu(int_num, IPTR_CPU0_1);			/* 设置处理器 */
	clr_int_flg(int_num);				/* 清除中断标志寄存器 */
	en_int_reg(int_num);				/* 使能中断 */
}
/* 
 * 按键中断服务函数
 */
static void _key_isr(void)
{
//	clr_int_flg(KEY_INT_NUM);	/* (此行代码并非必须) */
	logMsg("key is pressed...\n", 0, 0, 0, 0, 0, 0);
}

/* 
 * 按键1中断服务函数
 */
static void _key1_isr(void)
{
//	clr_int_flg(KEY1_INT_NUM);	/* 清除中断标志 (此行代码并非必须)*/
	logMsg("key 1 is pressed...\n", 0, 0, 0, 0, 0, 0);
}

/* 
 * 中断初始化
 */
void interrupt_init(void)
{
	sys_int_init();

	_int_config(KEY_INT_NUM, (VOIDFUNCPTR)_key_isr, TRIG_HIGH_LVL, 0xA0, IPTR_CPU0_1);
	_int_config(KEY1_INT_NUM, (VOIDFUNCPTR)_key1_isr, TRIG_RIS_EDGE, 0xA0, IPTR_CPU0_1);

	intEnable(KEY_INT_NUM);
	intEnable(KEY1_INT_NUM);
}
