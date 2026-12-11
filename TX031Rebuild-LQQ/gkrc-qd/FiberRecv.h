#ifndef _FIBERRECV_H_
#define _FIBERRECV_H_

#include "common.h"

#define  FIBER_STATUS_UNLINK    0   /* 光纤未连接 */
#define  FIBER_STATUS_LINKED    1   /* 光纤已连接 */

#define  FIBER_ISR_NUM    64   /* 光纤已连接 */

#define MAXMSGLEN			4352		/* xxx 一条 光纤 消息最大长度 */
extern unsigned char g_u8_CheckPower;
extern unsigned int FiberLinkStat;
extern unsigned int LastFiberLinkStat;
extern unsigned int SetDateFlag;
extern unsigned int timeAdjustDisabled; 
extern SEM_ID semPowerSwi_1;           /*远程开机信号量 */ 
extern SEM_ID semPowerSwi_0;
extern unsigned int g_u32_PowerSwitchProtect;
extern char SoftWareVersion[192];
extern unsigned char radioState[32] ;
extern unsigned char radioFreqMonitor[1024] ;
extern unsigned int syncStatFlagAll;
extern unsigned int g_u32_chanPower;
enum fiberMsgType {
    FIBER_UP_PARA           = 0x06AB,       /*  主机 ————> 前端 工作参数*/ 
	FIBER_DOWN_FREQ 	    = 0x07AB,   	/*  前端 ————> 主机     频谱*/  
	FIBER_DOWN_STATE 	    = 0x07AC,		/*  前端 ————> 主机     状态*/ 
	FIBER_DOWN_APPVERSION 	= 0x07AD		/*  前端 ————> 主机 软件版本        */ 
 };

void INT_GetTOD();

int FibreToPSProc(unsigned char *buf,unsigned int* pmsgLen,unsigned int* pcmdType);

void PSToFibreProc(unsigned char *buf,int msgLen,unsigned int cmdType);

int sendFiber(unsigned char *buf,unsigned int len);

void FibreRecvAckbackInit(void);

int fiberSendRadioState(unsigned short cmdType);
void hopRecvTimeDelay();
void PowerCtrlTaskInit();
#endif
