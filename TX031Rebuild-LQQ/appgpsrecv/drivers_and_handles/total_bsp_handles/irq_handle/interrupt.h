/**
 * @Filename : interrupt.h
 * @Revision : $Revision：1.00 $
 * @Author : Feng(更多编程相关知识和源码见微信公众号：不只会拍照的程序猿，欢迎订阅)
 * @Description : 中断处理
**/

#ifndef __INTERRUPT_H__
#define __INTERRUPT_H__

#include "feng_common.h"

#define KEY_INT_NUM		52	/* key中断号 */
#define KEY1_INT_NUM	61	/* key1中断号 */

/* 
 * 中断初始化
 */
void interrupt_init(void);
void set_priority_trigger_self(u32_t int_num,u8_t priority,u8_t trig);
#endif

