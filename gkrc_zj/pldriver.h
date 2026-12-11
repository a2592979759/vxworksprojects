#ifndef _PL_DRIVER_H_
#define _PL_DRIVER_H_

#include "debugSysLog.h"
#include "mac.h"
#define AVERAGESNRSHOW			        1
#define  MAX_GRP_LEN_RATE 				12
#define  MAX_CIRC_RATE  				15
#define  MAX_OFFSET		  				32767
#define  ONE_TIME_UNIT_FRAME_NUM        64   					/* 一个时元的时帧数 */
#define  ONE_TIME_FRAME_SLOT_NUM  	    1536					/* 一个时帧的时隙数 */
#define  ONE_TIME_UNIT_SLOT_NUM   		98304					/* 一个时元的时隙数 */
#define  ONE_DAY_SLOT_NUM   	    	11059200				/* 一天的时隙数 */
#define MAX_READ_PL_BUF_LEN      		20000  					/* 5000*32 / 8 */

#define MAX_CALL_ADDR_NUM   200
#define COMPETE_SEND_FREQS  32
#define MAXMSGNUM			512									/* 最大消息数目 */

#define PS2PL_DEVCTRL_CHN_A_CH		(0x00000001<<0)
#define PS2PL_DEVCTRL_CHN_B_CH		(0x00000001<<1)
#define PS2PL_WORKPARA_CHN_A_CH		(0x00000001<<2)
#define PS2PL_WORKPARA_CHN_B_CH		(0x00000001<<3)
#define PS2PL_CLRCMD_CHN_A_CH		(0x00000001<<4)
#define PS2PL_CLRCMD_CHN_B_CH		(0x00000001<<5)
#define PS2PL_TIMESET_CHN_A_CH		(0x00000001<<6)
#define PS2PL_TIMESET_CHN_B_CH		(0x00000001<<7)
#define PS2PL_SENDPARA_CHN_A_CH		(0x00000001<<8)
//#define PS2PL_SENDPARA_CHN_B_CH	(0x00000001<<9)
#define PS2PL_RECVPARA_CHN_A_CH		(0x00000001<<10)
//#define PS2PL_RECVPARA_CHN_B_CH	(0x00000001<<11)
#define PS2PL_DATETIME_SET_CH		(0x00000001<<12)

/*PS下发控制参数及数据的地址通道*/
#define PS2PL_STATUS_REG			(0x40000000)       				/*PS写数据状态寄存器*/
#define PS2PL_DEVCTRL_CHN_A			(0x40004000)       				/*设备控制指令A路   */
#define PS2PL_DEVCTRL_CHN_B			(0x40008000)       				/*设备控制指令B路   */
#define PS2PL_WORKPARA_CHN_A		(0x4000c000)       				/*工作参数A路       */
#define PS2PL_WORKPARA_CHN_B		(0x40010000)       				/*工作参数B路       */
#define PS2PL_CLRCMD_CHN_A			(0x40014000)       				/*统计清零指令A路   */
#define PS2PL_CLRCMD_CHN_B			(0x40018000)       				/*统计清零指令B路   */
#define PS2PL_TIMESET_CHN_A			(0x4001c000)       				/*时间设置与调整A路 */
#define PS2PL_TIMESET_CHN_B			(0x40020000)       				/*时间设置与调整B路 */
#define PS2PL_SENDPARA_CHN_A		(0x44000000)       				/*发射参数与数据A路 */
#define PS2PL_RECVPARA_CHN_A		(0x44010000)       				/*接收参数配置A路   */
#define PS2PL_DATETIME_SET			(0x40034000)       				/*网络时间下发      */
																	
/*PL上传的地址通道*/                                   		
#define PL2PS_STATUS_REG			(0x42000000)       				/*PL写数据状态寄存器*/
#define PL2PS_DEVCTRL_ACK_CHN_A_1	(0x42000040)       				/*设备控制应答A路1  */
#define PL2PS_DEVCTRL_ACK_CHN_B_1	(0x42000048)       				/*设备控制应答B路1  */
#define PL2PS_DEVCTRL_ACK_CHN_A_2	(0x42000050)       				/*设备控制应答A路2  */
#define PL2PS_DEVCTRL_ACK_CHN_B_2	(0x42000058)       				/*设备控制应答B路2  */
#define PL2PS_DEVCTRL_ACK_CHN_A_3	(0x42000060)       				/*设备控制应答A路3  */
#define PL2PS_DEVCTRL_ACK_CHN_B_3	(0x42000068)       				/*设备控制应答B路3  */
#define PL2PS_WORKPARA_ACK_CHN_A	(0x42000080)       				/*工作参数应答A路   */
#define PL2PS_WORKPARA_ACK_CHN_B	(0x42000880)       				/*工作参数应答B路   */
#define PL2PS_TIMEUP_CHN_A			(0x42001080)       				/*时间上报A路       */
#define PL2PS_TIMEUP_CHN_B			(0x42001088)       				/*时间上报B路       */
#define PL2PS_RECVMSG_CHN_A			(0x42001100)       				/*接收消息A路       */
#define PL2PS_RECVMSG_CHN_B			(0x42002900)       				/*接收消息B路       */
#define PL2PS_MSGINFO_CHN_A			(0x42004100)       				/*消息统计上报A路   */
#define PL2PS_MSGINFO_CHN_B			(0x42004120)       				/*消息统计上报B路   */
#define PL2PS_FREQPOWER_CHN_A		(0x42004180)       				/*频点功率指示A路   */
#define PL2PS_FREQPOWER_CHN_B		(0x42006180)       				/*频点功率指示B路   */
#define PL2PS_RRT_ACK_CHN_A_1		(0x42008180)       				/*RRT上报A路        */
#define PL2PS_RRT_ACK_CHN_B_1		(0x42008188)       				/*RRT上报B路        */
#define PL2PS_RRT_ACK_CHN_A_2		(0x42008190)       				/*RRT上报A路        */
#define PL2PS_RRT_ACK_CHN_B_2		(0x42008198)       				/*RRT上报B路        */

extern unsigned int NetTimeSwitch;
#ifdef DEBUG_SMALL_PS2PL

enum {
    TIME_ADJUST_IDLE,
    TIME_ADJUST_UNSYNC,
    TIME_ADJUST_ROUGH,
    TIME_ADJUST_SYNCED
};

typedef enum{
	SYNC_STATE_UNSYNC,				/* 未同步状态 */
	SYNC_STATE_ROUGH,				/* 粗同步状态 */	
	SYNC_STATE_SYNCED				/* 精同步状态 */
}SyncStatu_t;

extern SEM_ID semRecv;
extern SEM_ID semWritePL;
extern SEM_ID semSNRmutex;
extern SEM_ID testsemRecv;
extern MSG_Q_ID dataLinkRecvMsgQ;				 /* 接收PL上报的数据包 */
extern volatile FreqMode_t g_freqMode;
extern volatile WorkMode_t g_workMode;
extern volatile int slotLenth;							/*间隔时隙长度*/
extern volatile int cntPack;              			   /*发送的包数*/
extern unsigned  int  sendPackCnt;
extern unsigned  int  errorPackNum;
extern unsigned  int  semRecvCnt;
extern unsigned  int  g_u32_errorPackNum_arr[20];
extern unsigned  int  g_u32_semRecvCnt_arr[20];
extern int  discardPack;
extern int test_dynamicTOD;
extern int test_dynamicTOD_slot;
extern volatile unsigned int test_freqMod;
extern volatile unsigned int test_waveSpeed;
extern unsigned int Debug_freqCodeFlag;
extern unsigned int debugsendSrc_200AFlag;
extern unsigned int NetTimeSwitch;
extern unsigned char readPLBuf[MAX_READ_PL_BUF_LEN];
extern unsigned int g_u32_printf_PN;
extern unsigned int g_u32_printf_PN_R;
extern unsigned int g_slot_mode_sel;
extern volatile unsigned int slot_flag_show;
void datalinkRecvTask();
int readMsgTask();
int test_slotParaTask();
#endif

void isr_slotRelease();
unsigned int slotGroup_2_SlotSeq(TimeGap_t SlotInfo);
void recvPackShow(void);
void writeMsg(int chn, int *buf, int len);
int plDriverInit();
int int_pldriver_work();
unsigned int recvSCDataCheckData(unsigned int mode,unsigned int length) ;
void isr_setTOD2PL();
void TODIntInit();
void isr_TODFromPL();
void halfSecIntInit();
void slotTableInit();
void test_changeTOD();
void clearSlotTable();
void clearPackShow();
void pulseNumberSet(unsigned int pulseNum);
#endif
