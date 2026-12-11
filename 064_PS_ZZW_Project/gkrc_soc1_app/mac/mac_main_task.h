/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: mac_task.h
*
* 功能说明: 平台定义结构体
*
* 修改历史: 
* 编号    日期          修改人               内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/
#ifndef MAC_TASK_H
#define MAC_TASK_H


extern void MAC_Main();
extern void MAC_Recv_Main(void *pvoidMsg);
extern void Mac_AssembleData();
extern void Mac_MicroSlotProc();
extern void Mac_SaveMicroSlotInfo();


extern void Wnu_print_linklist();
#endif /*MAC_TASK_H*/
