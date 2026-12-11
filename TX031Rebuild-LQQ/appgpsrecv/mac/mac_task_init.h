/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: task_init.h
*
* 功能说明: 平台定义结构体
*
* 修改历史: 
* 编号    日期          修改人               内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/
#ifndef TASK_INIT_H
#define TASK_INIT_H
#include "xil_types.h"



/************函数声明*************/
extern int Mac_Init();
extern int Wnc_Init();
extern int Wnu_Init();

extern int zzw_init();
extern int zzw_init_neighber(int node_id);

extern int task_Init();
extern void SpInitSfnTsn();

extern volatile u8 node_state;


#endif /*TASK_INIT_H*/

