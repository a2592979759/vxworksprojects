#ifndef _PL_DRIVER_H_
#define _PL_DRIVER_H_


#include "mac.h"


#define  LIM_LEN    20000


#define MAX_READ_PL_BUF_LEN      		20000  						/*5000*32 / 8 */

#define COMPETE_SEND_FREQS  32
#define MAX_CALL_ADDR_NUM   200
#define MAXMSGNUM			512										/*最大消息数目 */


/*PS下发控制参数及数据的地址通道*/
#define PS2PL_DATETIME_SET			(0x42000000)       				/*时间下发  */
#define PS2PL_SENDMSG_CHN_A			(0x42010000)       				/*消息下发A路      */


/*PL上传的地址通道*/                                   		
#define PL2PS_TIMEUP_CHN_A			(0x44000000)       				/*时间上报A路     ---- 时隙号---- */
#define PL2PS_RECVMSG_CHN_A			(0x44010000)       				/*接收消息A路      */
//#define PL2PS_RECVMSG_STATE_SYM			(0x44000080)       				/*接收消息或频谱信息标志位     */


//extern SendMsg_t g_SendMsg;
extern unsigned  int  semRecvCnt;
extern unsigned int g_SlotNum;
//extern unsigned char readPLBuf[MAX_READ_PL_BUF_LEN];

void testLIM(int select);
unsigned int recvSCDataCheckData(unsigned int mode,unsigned int length);
void datalinkRecvTask();
int data_intr_Task();
int slot_intr_Task();


void isr_slotRelease();

int init_task_work();





#endif
