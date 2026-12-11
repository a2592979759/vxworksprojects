#include "system.h"



#if CURRENT_SYSTEM
SEM_ID semRecvTestData;//用来通知接收PL测试结果的信号量
SEM_ID semPrintMutualExclusion;//写文件互斥锁
MSG_Q_ID hostDataRecvMsgQ;//接收上位机下发数据

/*
 * 系统库专有功能初始化
 */
void initializeSysyem(void)
{
	sysClkRateSet(1000);
	semRecvTestData = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
	semPrintMutualExclusion = semBCreate(SEM_Q_FIFO, SEM_FULL);
	hostDataRecvMsgQ = msgQCreate(64, 1024, MSG_Q_FIFO);
}
/*
 * 通用延时函数
 */
void myDelay(float val)
{
	taskDelay((unsigned int)(sysClkRateGet()*val));
}
/*
 * 通用多任务并发函数
 */
int taskConcurrency(char *name, pthread_t *pthread, void (*fun)(void))
{
	int ret;
	ret = taskSpawn((char *)name, 120, 0, 0x400000, (FUNCPTR)fun,0,0,0,0,0,0,0,0,0,0);
	return ret;
}
/*
 * 给出PL测试结果信号
 */
void semGiveTestData(void)
{
//	semGive(semRecvTestData);
}
/*
 * 等待接收PL测试结果信号
 */
void semTakeTestData(void)
{
	myDelay(2);
//	semTake(semRecvTestData, WAIT_FOREVER);
}
#else
unsigned int *BRAM_WRITE_BASE;					//写Bram地址
unsigned int *BRAM_READ_BASE;					//读Bram地址
SEM_ID semRecvTestData;							//用来通知接收PL测试结果的信号量

/*
 * 系统库专有功能初始化
 */
void initializeSysyem(void)
{
	int fd;

	fd = open("/dev/mem",O_RDWR | O_SYNC);
	if(fd == -1)
	{
		printf("open '/dev/mem' fail\n");
	}

	BRAM_WRITE_BASE = mmap(NULL,0x1000,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0x40000000);
	BRAM_READ_BASE = mmap(NULL,0x1000,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0x40000000);
}
/*
 * 通用延时函数
 */
void myDelay(int val)
{
	sleep(val);
}
/*
 * 通用多任务并发函数
 */
int taskConcurrency(char *name, pthread_t *pthread, void (*fun)(void))
{
	int ret;
	ret = pthread_create(pthread,NULL,(void *)fun,NULL);
	return ret;
}
/*
 * 给出PL测试结果信号
 */
void semGiveTestData(void)
{
	semGive(semRecvTestData);
}
/*
 * 等待接收PL测试结果信号
 */
void semTakeTestData(void)
{
	semTake(semRecvTestData, WAIT_FOREVER);
}
#endif
