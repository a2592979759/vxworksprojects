/**
 * @Filename : common.h
 * @Revision : $Revision：1.00 $
 * @Author : Feng(更多编程相关知识和源码见微信公众号：不只会拍照的程序猿，欢迎订阅)
 * @Description : 系统公用接口声明和定义
**/

#ifndef __FENG_COMMON_H__
#define __FENG_COMMON_H__

#include <vxWorks.h>     
#include <sockLib.h>     
#include <inetLib.h>  
#include <hostlib.h>
#include <math.h>    
#include <stdioLib.h>     
#include <strLib.h>     
#include <ioLib.h>     
#include "fioLib.h" 
#include "reg.h"
#include <lstLib.h>
#include <rngLib.h>
#include <taskLib.h>

#include "xlnx_zynq7k.h"
#include "feng_type.h"

extern int sysClkRateGet (void);

#define	MAX_UDP_LEN			8192	/* 单缓冲UDP信息数据最大长度 */

#define MAX_VX_RES			6		/* 下位机资源数量 */

typedef enum e_enable {
	MY_ENABLE	= 1,
	MY_DISABLE	= 0,
}E_ENABLE;

extern struct sem sem;				/* 保存系统信号量信息 */

/* 线程周期时间 */	
#define PERIOD_MAIN      	1000	/* 主任务周期时间1s */

#define PERIOD_AIO_AD		15		/* AD采集任务周期时间15ms */
#define PERIOD_AD			15		/* AD采集任务周期时间15ms */
#define PERIOD_422_RX		2		/* 422接收任务周期时间2ms */
#define PERIOD_422_TX		20		/* 422接收任务周期时间10ms */

#define PERIOD_SIM			20		/* 仿真任务周期时间4ms */

#define PERIOD_UDP_RX     	0		/* UDP数据接收任务周期0ms */
#define PERIOD_UDP_TX    	5		/* UDP数据任务周期3ms */
#define PERIOD_PARSE		10		/* 解析任务周期时间10ms */

/* CPU内核分配 */
#define CORE_MAIN			0

#define CORE_AIO_AD			1
#define CORE_AD				1
#define CORE_422_RX			1
#define CORE_422_TX			1

#define CORE_SIM			2

#define CORE_UDP_RX      	1	
#define CORE_UDP_TX      	1
#define CORE_PARSE			0

/* 优先级 */
#define PRIORITY_MAIN      	110

#define PRIORITY_AIO_AD		102
#define PRIORITY_AD			102
#define PRIORITY_422_RX		102
#define PRIORITY_422_TX		103

#define PRIORITY_SIM		102

#define PRIORITY_UDP_RX     102
#define PRIORITY_PARSE		103
#define PRIORITY_UDP_TX    	104

/* 栈空间 */
#define STACK_MAIN      	(50 * 1024 * 1024)

#define STACK_AIO_AD      	(50 * 1024 * 1024)
#define STACK_AD      		(50 * 1024 * 1024)
#define STACK_422_RX      	(50 * 1024 * 1024)
#define STACK_422_TX      	(50 * 1024 * 1024)

#define STACK_SIM			(50 * 1024 * 1024)
#define STACK_HW_OUT    	(50 * 1024 * 1024)

#define STACK_UDP_RX     	(50 * 1024 * 1024)
#define STACK_PARSE			(50 * 1024 * 1024)
#define STACK_UDP_TX    	(50 * 1024 * 1024)

#endif
