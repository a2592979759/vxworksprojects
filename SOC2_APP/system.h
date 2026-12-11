#ifndef _SYSTEM_H_
#define _SYSTEM_H_



#include "globals.h"



#define CURRENT_SYSTEM 1			//当前使用系统，0为Linux系统，1为VxWorks系统



#if CURRENT_SYSTEM
#define BRAM_WRITE_BASE    	    (0x40000000)    //写Bram地址
#define BRAM_READ_BASE    	    (0x40000000)    //读Bram地址
extern SEM_ID semPrintMutualExclusion;
extern MSG_Q_ID hostDataRecvMsgQ;
#else
extern unsigned int *BRAM_WRITE_BASE;					//写Bram地址
extern unsigned int *BRAM_READ_BASE;					//读Bram地址
#endif



/*
 * 系统库专有功能初始化
 */
void initializeSysyem(void);

/*
 * 通用延时函数
 */
void myDelay(float val);

/*
 * 通用多任务并发函数
 */
int taskConcurrency(char *name, pthread_t *pthread, void (*fun)(void));

/*
 * 给出PL测试结果信号
 */
void semGiveTestData(void);

/*
 * 等待接收PL测试结果信号
 */
void semTakeTestData(void);

/*
 * 给出uart接收数据信号
 */
void semGiveUartData(void);

/*
 * 等待接收uart接收数据信号
 */
void semTakeUartData(void);



#endif //_SYSTEM_H_
