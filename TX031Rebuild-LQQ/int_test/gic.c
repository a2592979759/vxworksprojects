/**
 * @Filename : gic.c
 * @Revision : $Revision：1.00 $
 * @Author : Feng(更多编程相关知识和源码见微信公众号：不只会拍照的程序猿，欢迎订阅)
 * @Description : 中断相关处理
**/

#include "gic.h"

/* 
 * 系统中断初始化
 */
void sys_int_init(void)
{
	set_reg_val(GIC_BASE + OFF_ICCPMR, 0, 0xF0, 32);	/* 设置优先级*/
	set_reg_val(GIC_BASE + OFF_ICCICR, 0, 0x07, 32);	/* 使能中断*/
}

/* 
 * 清除中断使能寄存器
 * @int_num：中断号
 */
void clr_int_en(u32_t int_num)
{
	set_reg_val(GET_ICDICER_ADDR(int_num), OFF_BITS(int_num, ICER_BITS), 1, ICER_BITS);
}

/* 
 * 设置中断触发方式
 * @int_num：中断号		trig:触发方式。TRIG_HIGH_LVL/TRIG_RIS_EDGE
 */
void set_int_trig(u32_t int_num, E_TRIG_WAY trig)
{
	modify_reg_val(GET_ICDICFR_ADDR(int_num), OFF_BITS(int_num, ICFR_BITS), trig, ICFR_BITS);
}

/* 
 * 设置优先级
 * @int_num：中断号		priority:优先级
 */
void set_int_priority(u32_t int_num, u8_t priority)
{
	modify_reg_val(GET_ICDIPR_ADDR(int_num), OFF_BITS(int_num, IPR_BITS), priority, IPR_BITS);
}

/* 
 * 设置处理器
 * @int_num：中断号		cpu:目标cpu
 */
void set_int_cpu(u32_t int_num, E_IPTR_CPU cpu)
{
	modify_reg_val(GET_ICDIPTR_ADDR(int_num), OFF_BITS(int_num, IPTR_BITS), cpu, IPTR_BITS);
}

/* 
 * 清除中断标志寄存器 
 * @int_num：中断号
 */
void clr_int_flg(u32_t int_num)
{
	set_reg_val(GET_ICDICPR_ADDR(int_num), OFF_BITS(int_num, ICPR_BITS), 1, ICPR_BITS);
}

/* 
 * 使能中断寄存器
 * @int_num：中断号
 */
void en_int_reg(u32_t int_num)
{
	set_reg_val(GET_ICDISER_ADDR(int_num), OFF_BITS(int_num, ISER_BITS), 1, ISER_BITS);
}
