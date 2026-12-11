/*
 * Copyright(C) 2023 中兵通信科技股份有限公司软件部. All rights reserved.
 */ 
/* 
 * 	dataQueue.c
 * 	
 *    Author: geweiwei 2023-09-01
 *
 *    describe: PL交互相关处理
 *          1. 时隙中断函数
 *          2. 与PL的数据、参数收发交互
 *    		
 */

#include <stdio.h>
#include <semLib.h>
#include <msgQLib.h>
#include <taskLib.h>
#include <logLib.h>
#include <time.h>
#include <iv.h>
#include <intLib.h>

#include "bram.h"
#include "pldriver.h"
#include "mac.h"
#include "debugSysLog.h"
#include "FiberRecv.h"
#include "pn_calc.h"
#include "crc.h"
#include "common_allfile.h"
#include "autoTest.h"
#include "remoteUpdate.h"

Ps2plNetTime_t  sendNetTime;
 
MSG_Q_ID dataLinkRecvMsgQ;		/* 接收PL上报的数据包 */


unsigned char readPLBuf[MAX_READ_PL_BUF_LEN] = {0};
unsigned int slot_mutex_switch = 0;

#ifdef DEBUG_SMALL_PS2PL


unsigned int pl2psRegS = 0;
unsigned int speedM = 0;
unsigned int arrayCCount = 0;
volatile int slotLenth = 2;  			  //间隔时隙长度
volatile int cntPack  = 0 ;               //发送的包数
volatile int cntPack_flag  = 1 ;          //发送标识
volatile int slotPack_flag = 1;			  //时隙表发送标识
int 	discardPack = 0;
unsigned  int  g_uw_RecvProcFlag = 0;
unsigned  int  g_uw_IntTrigCnt =  0;
unsigned  int  recvMsgAllShow  = 0 ;
unsigned  int  DataCheckNum = 0;

unsigned  int  sendPackCnt = 0 ;
unsigned  int  errorPackNum = 0;
unsigned  int  g_u32_errorPackNum_arr[20] = {0};

unsigned  int  errorPlace = 0;			//错包位置打印
unsigned  int  TodTimeShow = 0;
SEM_ID semRecv;
SEM_ID semWritePL;
SEM_ID semSNRmutex;   	/*SNR处理互斥锁*/
SEM_ID testsemRecv;
unsigned  int semRecvCnt = 0;
volatile unsigned  int RecvSNRCnt_sz = 0;
unsigned  int  g_u32_semRecvCnt_arr[20] = {0};
volatile uint32_t g_slotSeq; //当前时隙号
uint32_t g_syncState;
uint32_t g_setTimeStat; /* 调用timeSetCalib函数设置时间时的同步状态 */
uint32_t g_syncTimeout; /* sync报文的退同步计数器 */
uint32_t g_rttTimeout;  /* rtt报文的退同步计数器 */

unsigned char  MACRecvbuf[MAX_MALLOC_LEN];
unsigned char  MACRecvbuf_temp[MAX_MALLOC_LEN];

unsigned int SetDateFlag        = 1;    /* 设置时间标志 */
unsigned int timeAdjustDisabled = 0;  /* 设置TOD后，半秒内不能调整时间 */

/* PL 读出TOD */
unsigned int year = 0;
unsigned int mon  = 0;
unsigned int day  = 0;
unsigned int hour = 0;
unsigned int mins = 0;
unsigned int sec  = 0;

unsigned int NetTimeSwitch  = 0;
#endif

volatile unsigned int test_waveSpeed = DATA_RATE_5P3K;
volatile unsigned int test_freqMod = FREQ_MODE_FH;

unsigned int debugSetRecParaCnt = 0;
unsigned int debugSetSendParaCnt = 0;
unsigned int debugsendSrc_200AFlag = 0;

int test_dynamicTOD = 1;
int test_dynamicTOD_slot = 1;
int test_shixiFlag = 1;
/*
 * 时隙中断函数
 */

void isr_slotRelease()
{
	semGive(semRecv);

#ifdef ZJ_APP

	semGive(testsemRecv);

#endif
}

void slotShow(TimeGap_t SlotInfo)
{
	logMsg("SlotInfo.shiyuan:%d\r\n SlotInfo.shizhen:%d\r\n SlotInfo.shixi:%d\r\n SlotInfo.fenzu:%d\r\n SlotInfo.zhuojian:%d\r\n",SlotInfo.shiyuan,SlotInfo.shizhen,SlotInfo.shixi,SlotInfo.fenzu,SlotInfo.zhuojian,6);
	return;
}
unsigned int slotGroup_2_SlotSeq(TimeGap_t SlotInfo)
{
	unsigned int ret;
    unsigned int shiyuan = 0,shizhen = 0,shixi = 0;
    if(g_uw_zhuojian_switch == 1)
    {
    	ret = (SlotInfo.shiyuan * ONE_TIME_UNIT_SLOT_NUM) + (SlotInfo.shizhen * ONE_TIME_FRAME_SLOT_NUM) 
    			+ (((SlotInfo.shixi) << 1) + (SlotInfo.shixi)) + SlotInfo.fenzu;
    }
    else if(g_uw_zhuojian_switch == 0)
    {
    	ret = (SlotInfo.shiyuan * ONE_TIME_UNIT_SLOT_NUM) + (SlotInfo.shizhen * ONE_TIME_FRAME_SLOT_NUM) 
    			+ SlotInfo.shixi*3 + SlotInfo.fenzu; 
    }
    else
    {
    	;
    }
    shixi =  SlotInfo.shixi*3 + SlotInfo.fenzu;
    shiyuan = SlotInfo.shiyuan;
    shizhen = SlotInfo.shizhen;
    if(test_dynamicTOD_slot == 1){
    	TOD_95_0[1] = TOD_95_0[1] | shiyuan;
        if((shixi % test_shixiFlag) == 0)
    	TOD_95_0[2] = (shizhen << 16) | shixi;
    }
	return ret;
}

/*
 * 读取数据任务
 * 当接收到中断后，该任务读取状态寄存器，解析后获取具体接收哪路数据
 */

void writeMsg(int chn, int *buf, int len)
{   
	int i, j;
    int busyFreeStat;

    if (len > 210000)										//XXX:这里的最大长度未定，确定后需要修改
    {
        logMsg("writeMsg len error.\n", 1, 2, 3, 4, 5, 6);
        return;
    }
    j = 0;
	switch (chn)
	{
	case (0x00000001 << 0):
		for (i = 0; i < len; i += 4)
		{
			*((unsigned int *) (PS2PL_DEVCTRL_CHN_A + i)) = *(int*) ((int) buf + i);
		}
		break;
	case (0x00000001 << 1):
		for (i = 0; i < len; i += 4)
		{
			*((unsigned int *) (PS2PL_DEVCTRL_CHN_B + i)) = *(int*) ((int) buf + i);
		}
		break;
	case (0x00000001 << 2):
		for (i = 0; i < len; i += 4)
		{
			*((unsigned int *) (PS2PL_WORKPARA_CHN_A + i)) = *(int*) ((int) buf + i);
		}
		break;
	case (0x00000001 << 3):
		for (i = 0; i < len; i += 4)
		{
			*((unsigned int *) (PS2PL_WORKPARA_CHN_B + i)) = *(int*) ((int) buf + i);
		}
		break;
	case (0x00000001 << 4):
		for (i = 0; i < len; i += 4)
		{
			*((unsigned int *) (PS2PL_CLRCMD_CHN_A + i)) = *(int*) ((int) buf + i);
		}
		break;
	case (0x00000001 << 5):
		for (i = 0; i < len; i += 4)
		{
			*((unsigned int *) (PS2PL_CLRCMD_CHN_B + i)) = *(int*) ((int) buf + i);
		}
		break;
	case (0x00000001 << 6):
		for (i = 0; i < len; i += 4)
		{
			*((unsigned int *) (PS2PL_TIMESET_CHN_A + i)) = *(int*) ((int) buf + i);
		}
		break;
	case (0x00000001 << 7):
		for (i = 0; i < len; i += 4)
		{
			*((unsigned int *) (PS2PL_TIMESET_CHN_B + i)) = *(int*) ((int) buf + i);
		}
		break;
	case (0x00000001 << 8):
//      semTake(semWritePL, WAIT_FOREVER);
		for (i = 0; i < len; i += 4)
		{
			*((unsigned int *) (PS2PL_SENDPARA_CHN_A + i)) = *(int*) ((int) buf + i);
		}
//      semGive(semWritePL);
		break;
	case (0x00000001 << 10):
		for (i = 0; i < len; i += 4)
		{
			*((unsigned int *) (PS2PL_RECVPARA_CHN_A + i)) = *(int*) ((int) buf + i);
		}
		break;
	case (0x00000001 << 12):
		for (i = 0; i < len; i += 4)
		{
			*((unsigned int *) (PS2PL_DATETIME_SET + i)) = *(int*) ((int) buf + i);
		}
		break;
	default:
		break;
	}

	*((unsigned int *) PS2PL_STATUS_REG) = chn;
	gpio_set_output_val(54, 0);
	gpio_set_output_val(54, 1);

//	logMsg("--------------chn:%08x, buf:%08x, len:%d\n", chn, buf, len, 4, 5, 6);
    return;
}
unsigned int recv_rate_cnt = 0;
unsigned int freqPowerTable[4820] = {0};
unsigned int toa_recv_slot_switch = 0;
unsigned int TOArecv_slotSeq = 0;
unsigned int uw_tmpslotnum   = 0;

/* author:lqq
 * 功能：检查接收的TOA、收发时隙是否对应
 * */
unsigned int checkRecvTOA(RecvMsg_Res_t *tmpstruct)
{
	unsigned int toa_recv_fenzu   = 0;
	unsigned int toa_recv_shiyuan = 0;
	unsigned int toa_recv_shizhen = 0;
	unsigned int toa_recv_shixi   = 0;
	unsigned int ant_toa          = 0;
	unsigned int ret 		      = 0;
    toa_recv_fenzu   = tmpstruct->antTOARecvTimeGap.fenzu;
    toa_recv_shiyuan = tmpstruct->antTOARecvTimeGap.shiyuan;
    toa_recv_shizhen = tmpstruct->antTOARecvTimeGap.shizhen;
    toa_recv_shixi   = tmpstruct->antTOARecvTimeGap.shixi;
    ant_toa          = tmpstruct->antTOA;
    ret              = (toa_recv_shiyuan * ONE_TIME_UNIT_SLOT_NUM) + (toa_recv_shizhen * ONE_TIME_FRAME_SLOT_NUM) 
					   + toa_recv_shixi*3 + toa_recv_fenzu;
    if((toa_recv_slot_switch == 1) && (slot_mutex_switch == 1))
    {
    	printf("sendSlotNum:%d\n",uw_tmpslotnum);
    	printf("TOARecvSlotNum:%d\n",TOArecv_slotSeq);
    	printf("toa_fenzu:%d toa_shiyuan:%d toa_shizhen:%d toa_shishi:%d\n",toa_recv_fenzu,toa_recv_shiyuan,toa_recv_shizhen,toa_recv_shixi);
    	printf("the AntTOA is:%d\n",ant_toa);
    }
    else
    {
    	;
    }
	return ret;
} 
int g_w_ChnnalSNR = 0;
int g_w_ChnnalSNR1 = 0;
int g_w_ChnnalSNR2 = 0;

char g_c_ChnnalSNR1 = 0;
char g_c_ChnnalSNR2 = 0;
double g_d_ChnnalSnrReal = 0;
double g_d_SNR_arr[800] ={0};
double g_d_avgSNR = 0;
unsigned int g_u32_SNRindex_i = 0;
unsigned int g_u32_SNRcnt = 0;
void testFunc1()
{
	g_c_ChnnalSNR1  = (char)((g_w_ChnnalSNR & 0xff00) >> 8);
	printf("g_c_ChnnalSNR1:%d\n",g_c_ChnnalSNR1);
	g_c_ChnnalSNR2  = (char)((g_w_ChnnalSNR & 0xff  ) >> 0);
	printf("g_c_ChnnalSNR2:%d\n",g_c_ChnnalSNR2);
	g_d_ChnnalSnrReal = g_c_ChnnalSNR1 + g_c_ChnnalSNR2 * 0.1;
	printf("g_d_ChnnalSnrReal:%.2f\n",g_d_ChnnalSnrReal);
	return;
}
/*
 * 读取数据任务
 * 当接收到中断后，该任务读取状态寄存器，解析后获取具体接收哪路数据
 */
unsigned int FiberTimeDelaySwi = 1;
int readMsgTask()
{
    int dataTaskRestartThread = 128;
	unsigned int pl2ps_reg;
	int i, ret;
	unsigned int speed_park = 0;
	unsigned int tmprecvslotarr[4] = {0};

    RecvMsg_Res_t *framePtr; 
	while (1)
	{
		semTake(semRecv, WAIT_FOREVER);
		pl2ps_reg = *((unsigned int *) PL2PS_STATUS_REG);
        for (i = 0; i < 32; i++)
		{
			if ((1 << i) & pl2ps_reg && (g_uw_RecvProcFlag == 0))
			{
				switch (i)
				{
					case (10):
						memcpy(readPLBuf, (unsigned int*)PL2PS_RECVMSG_CHN_A, sizeof(RecvMsg_Res_t));
						memcpy(MACRecvbuf_temp,(unsigned int*)PL2PS_RECVMSG_CHN_A,sizeof(RecvMsg_Res_t));
						if(1 == FiberTimeDelaySwi)
						{
							printf("FiberTimeDelay:%d ns\n",((RecvMsg_Res_t *)readPLBuf)->FiberTimeDelay);
							FiberTimeDelaySwi = 0;
						}
						for(int i = 0;i < 4;i++)
						{
							tmprecvslotarr[i] = readPLBuf[580 + 4096 + i];
						}
						uw_tmpslotnum  = (tmprecvslotarr[0]<< 0)|(tmprecvslotarr[1] << 8)|(tmprecvslotarr[2] << 16)|(tmprecvslotarr[3] << 24);
						framePtr =(RecvMsg_Res_t *)readPLBuf;
						g_w_ChnnalSNR  = framePtr->ChnnalSNR;						
						g_w_ChnnalSNR1 = ((g_w_ChnnalSNR & 0xff000000) >>24);
						g_w_ChnnalSNR2 = ((g_w_ChnnalSNR & 0x00ff0000)>>16);
						if(g_w_ChnnalSNR1 > 127)
						{
							g_w_ChnnalSNR1 = g_w_ChnnalSNR1 - 256;
						}
						else
							;
						if(g_w_ChnnalSNR2 > 127)
						{
							g_w_ChnnalSNR2 = g_w_ChnnalSNR2 - 256;
						}
						else
							;
						g_d_ChnnalSnrReal = g_w_ChnnalSNR1+ g_w_ChnnalSNR2 * 0.1;    //从接收消息计算得到real的SNR值
#if AVERAGESNRSHOW						
						semTake(semSNRmutex,WAIT_FOREVER);
						g_d_SNR_arr[g_u32_SNRcnt++] = g_d_ChnnalSnrReal;
						RecvSNRCnt_sz++;
						semGive(semSNRmutex);
#endif
						TOArecv_slotSeq = checkRecvTOA((RecvMsg_Res_t *)readPLBuf);
						semRecvCnt++;

//						ptr->recvMsgFeat.speed
//						g_u32_semRecvCnt_arr[]++;
						Debug_PrintDataArr("recData",framePtr->recvData, 1000, Debug_RTFlag);
						if (msgQNumMsgs(dataLinkRecvMsgQ)  > dataTaskRestartThread)
						{
							logMsg("Error, Restart datalinkRecvTask.\n",1,2,3,4,5,6);
							taskRestart(DataRecv_TaskID);
							/* 阈值加20，防止任务重启后又进入这里的重启任务状态 */
							dataTaskRestartThread = dataTaskRestartThread + 20;
						}
						if(matlab_duifa == 1)
						{
							semGive(dataLinkRecv);
						}
						else
						{
							msgQSend(dataLinkRecvMsgQ, readPLBuf, sizeof(RecvMsg_Res_t), NO_WAIT, MSG_PRI_NORMAL);
						}
						break; 
					case (14):
						memcpy(freqPowerTable, (unsigned int*)PL2PS_FREQPOWER_CHN_A, sizeof(freqPowerTable));
						break;
					default:
						break;
				}
			}
		}
	}
}

/* author：lqq
 * 功能：一般模式和着舰模式时隙表下发附属函数
 * */
unsigned int g_uw_modnum     	   = 0;
unsigned int g_uw_modnum_tmp     	   = 0;
unsigned int g_uw_serial_num  	   = 0;
unsigned int g_uw_repe_rate   	   = 12;
unsigned int g_uw_slot_interval    = 0;
unsigned int g_uw_slotnum_add	   = 0;

unsigned int g_uw_slot_interval_tmp    = 0;
unsigned int g_uw_slotnum_add_tmp	   = 0;

unsigned int g_uw_slotTurn_flag    = 0;
unsigned int g_uw_half_num    = 0;
unsigned short slot_index    = 0;
unsigned short slot_index_print    = 0;
unsigned short slot_index_0    = 0;
unsigned short slot_index_1    = 0;
void slotParaTurn(char fenzu,unsigned int num,unsigned int reperate,unsigned int slotlen)
{
	switch(fenzu){
		case 'A':
			g_uw_modnum = 0;
			break;
		case 'B':
			g_uw_modnum = 1;
			break;
		case 'C':
			g_uw_modnum = 2;
			break;
		default:
			break;
	}
	g_uw_serial_num = num;
	g_uw_repe_rate  = reperate;
	slotLenth   = slotlen;
	g_uw_slotTurn_flag = 1;
	return;
}

void slotParaTurn_zhuojian(char fenzu,unsigned int num,unsigned int reperate,unsigned int slotlen,unsigned int half_num)
{
	switch(fenzu){
		case 'A':
			g_uw_modnum = 0;
			break;
		case 'B':
			g_uw_modnum = 1;
			break;
		case 'C':
			g_uw_modnum = 2;
			break;
		default:
			break;
	}
	g_uw_serial_num = num;
	g_uw_repe_rate  = reperate;
	slotLenth   = slotlen;   									 //着舰模式只支持长度为1
	g_uw_half_num = half_num;
	g_uw_slotTurn_flag = 1;
	return;
}

unsigned int repeRateCal(unsigned int reperate)
{
	unsigned int interval = 0;
	interval = 1 << (15 - reperate);
	return interval;
}

unsigned int g_send_slotnum_arr[1536] = {0};
unsigned int g_send_slotnum_arr_print[1536] = {0};
unsigned short g_send_slotnum_arr_zj0[1536] = {0};
unsigned short g_send_slotnum_arr_zj1[1536] = {0};
unsigned int send_slot_switch = 0;
void clearSlotTable()
{
	for(int i = 0;i < (sizeof(g_send_slotnum_arr) / sizeof(g_send_slotnum_arr[0]));i++)
	{
		g_send_slotnum_arr[i] = 5000;
	}
	for(int i = 0;i < (sizeof(g_send_slotnum_arr_print) / sizeof(g_send_slotnum_arr_print[0]));i++)
	{
		g_send_slotnum_arr_print[i] = 5000;
	}
	for(int i = 0;i < (sizeof(g_send_slotnum_arr_zj0) / sizeof(g_send_slotnum_arr_zj0[0]));i++)
	{
		g_send_slotnum_arr_zj0[i] = 5000;
	}
	for(int i = 0;i < (sizeof(g_send_slotnum_arr_zj1) / sizeof(g_send_slotnum_arr_zj1[0]));i++)
	{
		g_send_slotnum_arr_zj1[i] = 5000;
	}
	g_uw_modnum     	     = 0;
	g_uw_serial_num  	     = 0;
	g_uw_repe_rate   	     = 12;
	g_uw_half_num            = 0;
	slot_index               = 0;
	slot_index_print 		 = 0;
	slot_index_0             = 0;
	slot_index_1             = 0;
	return;
}

void slotTableInit()
{
	for(int i = 0;i < (sizeof(g_send_slotnum_arr) / sizeof(g_send_slotnum_arr[0]));i++)
	{
		g_send_slotnum_arr[i] = 5000;
	}
	for(int i = 0;i < (sizeof(g_send_slotnum_arr_print) / sizeof(g_send_slotnum_arr_print[0]));i++)
	{
		g_send_slotnum_arr_print[i] = 5000;
	}
	for(int i = 0;i < (sizeof(g_send_slotnum_arr_zj0) / sizeof(g_send_slotnum_arr_zj0[0]));i++)
	{
		g_send_slotnum_arr_zj0[i] = 5000;
	}
	for(int i = 0;i < (sizeof(g_send_slotnum_arr_zj1) / sizeof(g_send_slotnum_arr_zj1[0]));i++)
	{
		g_send_slotnum_arr_zj1[i] = 5000;
	}
	return;
}
unsigned int g_u32_printf_PN = 0;
unsigned int g_u32_printf_PN_R = 0;
unsigned int check_PN_Print  = 0;
unsigned int print_set = 0;
void slotParaTurn_print(char fenzu,unsigned int num,unsigned int reperate)
{
	switch(fenzu){
		case 'A':
			g_uw_modnum_tmp = 0;
			break;
		case 'B':
			g_uw_modnum_tmp = 1;
			break;
		case 'C':
			g_uw_modnum_tmp = 2;
			break;
		default:
			break;
	}
//	slotLenth   = slotlen;
	print_set  =  1;
	g_uw_slotnum_add_tmp = (num * 3) + g_uw_modnum_tmp;
	g_uw_slot_interval_tmp = 3 * repeRateCal(reperate);
	return;
}
unsigned int setSlotPara_flag = 1;
unsigned int sendPackFlag = 0;
unsigned int sendPackFlagSwitch = 0;
/* author:lqq
 * 功能：一般模式时隙表下发
 * */
void slotTableSet_Common(char *pointer)
{
    unsigned int  nextSlotBlock = 0; 
    unsigned int  setSlotPara   = 0;
	
    unsigned int  slot_fenzu    = 0;
    unsigned int  slot_shiyuan  = 0;
    unsigned int  slot_shizhen  = 0;
    unsigned int  slot_shixi    = 0;
	unsigned int  slotseqreal   = 0;
	unsigned int  sendslotpos   = 0;
	unsigned int  recvslotpos   = 0;
	unsigned int  sendflag	    = 0;
	unsigned int  recvflag 	    = 0;
	unsigned int  endpackflag   = 0;
	recvflag 				    = 0;
	slotseqreal 			    = (g_slotSeq % 1536);
	g_uw_slotnum_add		    = (g_uw_serial_num * 3) + g_uw_modnum;
	g_uw_slot_interval 		    = 3 * repeRateCal(g_uw_repe_rate);
    nextSlotBlock 				= (g_slotSeq + slotLenth) % ONE_DAY_SLOT_NUM;
  
	switch(slotLenth)
	{
		case 2:
			setSlotPara = 1;
			break;
		case 6:
			setSlotPara = 5;
			break;
		case 12:
			setSlotPara = 11;
			break;
		default:
			setSlotPara = 1;
			break;
	}
	if(g_uw_slotTurn_flag == 1)
	{
		for(int i = 0;i < (sizeof(g_send_slotnum_arr) / sizeof(g_send_slotnum_arr[0]));i++)
		{
			if(g_uw_slotnum_add + g_uw_slot_interval * i == 0)
			{
				g_send_slotnum_arr[slot_index++] = 1535;
			}
			else if(g_uw_slotnum_add + g_uw_slot_interval * i <= 1535)
			{
				g_send_slotnum_arr[slot_index++] =  g_uw_slotnum_add + (g_uw_slot_interval * i) - 1;
			}
			else
			{
				break;
			}
		}
		g_uw_slotTurn_flag = 0;
	}
	if(check_PN_Print == 1)
	{
		if(print_set == 1)
		{
			for(int i = 0;i < (sizeof(g_send_slotnum_arr_print) / sizeof(g_send_slotnum_arr_print[0]));i++)
			{
				if(g_uw_slotnum_add_tmp + g_uw_slot_interval_tmp * i == 0)
				{
					g_send_slotnum_arr_print[slot_index_print++] = 1535;
				}
				else if(g_uw_slotnum_add_tmp + g_uw_slot_interval_tmp * i <= 1535)
				{
					g_send_slotnum_arr_print[slot_index_print++] =  g_uw_slotnum_add_tmp + (g_uw_slot_interval_tmp * i) - 1;
				}
				else
				{
					break;
				}
			}
			print_set = 0;
		}
		for(int i = 0;i < (sizeof(g_send_slotnum_arr_print) / sizeof(g_send_slotnum_arr_print[0]));i++)
		{
			if(g_send_slotnum_arr_print[i] < 1536)
			{
				if(slotseqreal  ==  g_send_slotnum_arr_print[i])
				{
//					g_u32_printf_PN = 1;
					g_u32_printf_PN_R = 1;
				}
			}
		}
	}
	else
		;
	if(((test_waveSpeed == 10) ||(test_waveSpeed == 11)||(test_waveSpeed == 12)||(test_waveSpeed == 13)))
	{
		if((g_slotSeq % 6) == 5)
		{
			for(int i = 0;i < (sizeof(g_send_slotnum_arr) / sizeof(g_send_slotnum_arr[0]));i++)
			{
				if(g_send_slotnum_arr[i] < 1536)
				{
					if((slotseqreal  ==  g_send_slotnum_arr[i]))
					{
						sendPackFlag = 1;
						break;
					}
				}
			}
			if(sendPackFlag == 1)
			{
				if(cntPack > 0)
				{
					if((g_slotSeq % 12) == 11)
					{
						if(ctrlRemoteUpdate == 0)
						{
							fiberSendWorksPara(test_waveSpeed,CHANNEL_SEND );
						}
//						g_u32_printf_PN = 1;
						test_setSendPara(test_waveSpeed);
						cntPack--; 
						slotPack_flag = 0;
						sendPackCnt++;
						debugSetSendParaCnt++;
						if(sendPackFlagSwitch == 1)
						{
							printf("send slotNum:%d\n",slotseqreal);
						}
					}
				}
				else
				{
					if(ctrlRemoteUpdate == 0)
					{
						fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);      
					}
					setRecvPara();
					if(sendPackFlagSwitch == 1)
					{
						printf("recv slotNum:%d\n",slotseqreal);
					}
					debugSetRecParaCnt++;
				} 
				sendPackFlag = 0;
			}
			else
			{
				if(slotPack_flag == 1)
				{
					if(ctrlRemoteUpdate == 0)
					{
						fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);      
					}
					setRecvPara();
					if(sendPackFlagSwitch == 1)
					{
						printf("recv slotNum:%d\n",slotseqreal);
					}
					debugSetRecParaCnt++;
				}
				else
				{
					slotPack_flag = 1;
				}
			}
		}
	}
	else
	{
		if(test_waveSpeed == 15)
		{
			if((g_slotSeq % 6) == 5)
			{
				for(int i = 0;i < (sizeof(g_send_slotnum_arr) / sizeof(g_send_slotnum_arr[0]));i++)
				{
					if(g_send_slotnum_arr[i] < 1536)
					{
						if((slotseqreal  ==  g_send_slotnum_arr[i]))
						{
							sendPackFlag = 1;
							break;
						}
					}
				}
				if(sendPackFlag == 1)
				{
					if(cntPack > 0)
					{
						if(ctrlRemoteUpdate == 0)
						{
							fiberSendWorksPara(test_waveSpeed,CHANNEL_SEND );
						}
//						g_u32_printf_PN = 1;
						test_setSendPara(test_waveSpeed);
						sendPackCnt++;
						debugSetSendParaCnt++;
						if(sendPackFlagSwitch == 1)
						{
							printf("send slotNum:%d\n",slotseqreal);
						}
						cntPack--;			
					}
					else
					{
						if(ctrlRemoteUpdate == 0)
						{
							fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);      
						}
						setRecvPara();
						if(sendPackFlagSwitch == 1)
						{
							printf("recv slotNum:%d\n",slotseqreal);
						}
						debugSetRecParaCnt++;
					}
					sendPackFlag = 0;
				}
				else
				{
					if(ctrlRemoteUpdate == 0)
					{
						fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);      
					}
					setRecvPara();
					if(sendPackFlagSwitch == 1)
					{
						printf("recv slotNum:%d\n",slotseqreal);
					}
					debugSetRecParaCnt++;
				} 
			}
		}
		else
		{
			if(((nextSlotBlock % slotLenth) == setSlotPara))
			{
				for(int i = 0;i < (sizeof(g_send_slotnum_arr) / sizeof(g_send_slotnum_arr[0]));i++)
				{
					if(g_send_slotnum_arr[i] < 1536)
					{
						if((slotseqreal  ==  g_send_slotnum_arr[i]))
						{
							sendPackFlag = 1;
							break;
						}
					}
				}
				if(sendPackFlag == 1)
				{
					if(cntPack > 0)
					{
						if(ctrlRemoteUpdate == 0)
						{
							fiberSendWorksPara(test_waveSpeed,CHANNEL_SEND );
						}
//						g_u32_printf_PN = 1;
						test_setSendPara(test_waveSpeed);
						sendPackCnt++;
						debugSetSendParaCnt++;
						if(sendPackFlagSwitch == 1)
						{
							printf("send slotNum:%d\n",slotseqreal);
						}
						cntPack--;
					}
					else
					{
						if(ctrlRemoteUpdate == 0)
						{
							fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);      
						}
						setRecvPara();
						if(sendPackFlagSwitch == 1)
						{
							printf("recv slotNum:%d\n",slotseqreal);
						}
						debugSetRecParaCnt++;
					}
					sendPackFlag = 0;
				}
				else
				{
					if(ctrlRemoteUpdate == 0)
					{
						fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);      
					}
					setRecvPara();
					if(sendPackFlagSwitch == 1)
					{
						printf("recv slotNum:%d\n",slotseqreal);
					}
					debugSetRecParaCnt++;
				}
			}  
		}
	}
	return;
}	
/* author:lqq
 * 功能：着舰模式配置下发时隙表
 * */
unsigned short slotseqreal_zj = 0;
unsigned int  slot_zhuojian   = 0;
unsigned short  g_debug_slot_zhuojian = 0;    //调试开关
void slotTableSet_zhuojian(char *pointer)
{
    unsigned int  slot_fenzu   = 0;
    unsigned int  slot_shiyuan = 0;
    unsigned int  slot_shizhen = 0;
    unsigned int  slot_shixi   = 0;
	unsigned int sendslotpos = 0;
	unsigned int recvslotpos = 0;
	unsigned int sendflag	 = 0;
	unsigned int recvflag 	 = 0;
	unsigned int endpackflag = 0;
	recvflag = 0;
	slotseqreal_zj = (g_slotSeq % 1536);
	slot_zhuojian  = ((TimeSet_Res*)pointer)->timeGap.zhuojian;
	g_uw_slotnum_add = ((g_uw_serial_num << 1) + (g_uw_serial_num )) + (g_uw_modnum);
	g_uw_slot_interval = ((repeRateCal(g_uw_repe_rate) << 1) + repeRateCal(g_uw_repe_rate));
	if(g_debug_slot_zhuojian == 1)
	{
		logMsg("slot_zhuojian:%d\r\n",slot_zhuojian,1,2,3,4,5);
	}
	if(g_uw_half_num == 0)
	{
		if(g_uw_slotTurn_flag == 1)
		{  
			for(int i = 0;i < (sizeof(g_send_slotnum_arr_zj0) / sizeof(g_send_slotnum_arr_zj0[0]));i++)
			{
				if(g_uw_slotnum_add + g_uw_slot_interval * i == 0)
				{
					g_send_slotnum_arr_zj0[slot_index_0++] = 1535;
				}
				else if(g_uw_slotnum_add + g_uw_slot_interval * i <= 1535)
				{
					g_send_slotnum_arr_zj0[slot_index_0++] =  g_uw_slotnum_add + (g_uw_slot_interval * i) - 1;
				}
				else
				{
					break;
				}
			}
			g_uw_slotTurn_flag = 0;
		}
	}
	else if(g_uw_half_num == 1)
	{
		if(g_uw_slotTurn_flag == 1)
		{ 
			for(int i = 0;i < (sizeof(g_send_slotnum_arr_zj1) / sizeof(g_send_slotnum_arr_zj1[0]));i++)
			{
				if(g_uw_slotnum_add + g_uw_slot_interval * i == 0)
				{
					g_send_slotnum_arr_zj1[slot_index_1++] = 1535;
				}
				else if(g_uw_slotnum_add + g_uw_slot_interval * i <= 1535)
				{
					g_send_slotnum_arr_zj1[slot_index_1++] =  g_uw_slotnum_add + (g_uw_slot_interval * i) - 1;
				}
				else
				{
					break;
				}
			}
			g_uw_slotTurn_flag = 0;
		}
	}
	else
	{
		;
	}
	if(g_debug_slot_zhuojian == 1)
	{
		logMsg("slotseqreal:%d \n",slotseqreal_zj,1,2,3,4,5);					//g_uw_half_num 与zhuojian   前后半时隙
	}

	if(cntPack > 0)  		//具体执行到哪个位置
	{
		if(slot_zhuojian == 2)
		{
			for(int i = 0;i < (sizeof(g_send_slotnum_arr_zj0) / sizeof(g_send_slotnum_arr_zj0[0]));i++)
			{
				if(g_send_slotnum_arr_zj0[i] >= 1536)
				{
					break;
				}
				else
				{
					if(slotseqreal_zj  ==  g_send_slotnum_arr_zj0[i])
					{
#ifdef ZJ_APP					
						if(ctrlRemoteUpdate == 0)
							fiberSendWorksPara(test_waveSpeed,CHANNEL_SEND );
#endif
						test_setSendPara(test_waveSpeed);
						sendPackCnt++;
						debugSetSendParaCnt++;
						//logMsg("slot:%d\t cntPack:%d\r\n",slotseq,cntPack,2,3,4,5);
						slot_fenzu = ((TimeSet_Res*)pointer)->timeGap.fenzu;   		 						//对比发时隙与toa时隙
						slot_shiyuan = ((TimeSet_Res*)pointer)->timeGap.shiyuan;
						slot_shizhen = ((TimeSet_Res*)pointer)->timeGap.shizhen;
						slot_shixi = ((TimeSet_Res*)pointer)->timeGap.shixi;
						if(send_slot_switch == 1)
						{
							printf("slotNum:%d\n",g_slotSeq);
							printf("toa_fenzu:%d toa_shiyuan:%d toa_shizhen:%d toa_shishi:%d\n",slot_fenzu,slot_shiyuan,slot_shizhen,slot_shixi);
						}
						else
						{
							;
						}
						slot_mutex_switch = 0;
						if(cntPack == 1)
						{
							endpackflag = 1;
						}
						cntPack--;
						sendflag     = 1;
						sendslotpos  = slotseqreal_zj; 
						recvslotpos  = sendslotpos + slotLenth;
						break;
					}
				}
			}
		}
		else if(slot_zhuojian == 0)  	//半时隙
		{
			for(int i = 0;i < (sizeof(g_send_slotnum_arr_zj1) / sizeof(g_send_slotnum_arr_zj1[0]));i++)
			{
				if(g_send_slotnum_arr_zj1[i] >= 1536)
				{
					break;
				}
				else
				{
					if(slotseqreal_zj  ==  g_send_slotnum_arr_zj1[i])
					{
#ifdef ZJ_APP
						if(ctrlRemoteUpdate == 0)
							fiberSendWorksPara(test_waveSpeed,CHANNEL_SEND );
#endif
						test_setSendPara(test_waveSpeed);
						sendPackCnt++;
						debugSetSendParaCnt++;
						//logMsg("slot:%d\t cntPack:%d\r\n",slotseq,cntPack,2,3,4,5);
						slot_fenzu = ((TimeSet_Res*)pointer)->timeGap.fenzu;   		 //对比发时隙与toa时隙
						slot_shiyuan = ((TimeSet_Res*)pointer)->timeGap.shiyuan;
						slot_shizhen = ((TimeSet_Res*)pointer)->timeGap.shizhen;
						slot_shixi = ((TimeSet_Res*)pointer)->timeGap.shixi;
						if(send_slot_switch == 1){
							printf("slotNum:%d\n",g_slotSeq);
							printf("toa_fenzu:%d toa_shiyuan:%d toa_shizhen:%d toa_shishi:%d\n",slot_fenzu,slot_shiyuan,slot_shizhen,slot_shixi);
						}else{
							;
						}
						slot_mutex_switch = 0;
						if(cntPack == 1)
						{
							endpackflag = 1;
						}
						cntPack--;
						sendflag     = 1;
						sendslotpos  = slotseqreal_zj; 
						recvslotpos  = sendslotpos + slotLenth;
						break;
					}
				}
			}
		}
		if((sendflag == 1) && (slotseqreal_zj >= recvslotpos))
		{
#ifdef ZJ_APP
			if(ctrlRemoteUpdate == 0)
				fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);            
#endif
		   setRecvPara();
           debugSetRecParaCnt++;
           slot_mutex_switch = 1;
           sendflag = 0;
		}
		else if(sendflag == 0)
		{
#ifdef ZJ_APP
			if(ctrlRemoteUpdate == 0)
				fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);            
#endif
		   setRecvPara();
           debugSetRecParaCnt++;
           slot_mutex_switch = 1;
		}
		else
		{
			;
		}
	}					
	else
	{
		if(endpackflag == 1)
		{
			if(slotseqreal_zj >= recvslotpos)
			{
#ifdef ZJ_APP
				if(ctrlRemoteUpdate == 0)
					fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);            
#endif
				setRecvPara();
				debugSetRecParaCnt++;
           	    slot_mutex_switch = 1;
				endpackflag = 0;
			}
		}
		else
		{
#ifdef ZJ_APP
			if(ctrlRemoteUpdate == 0)
				fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);            
#endif
		   setRecvPara();
           debugSetRecParaCnt++;
           slot_mutex_switch = 1;
		}
	}
    return;
}	
unsigned int  index_i = 0;
unsigned int  slot_cnt_flag = 0;
volatile unsigned int slot_flag_show = 0;

void pulseNumberSet(unsigned int pulseNum)
{
	/*2024-9-12 14:45:01,执行完*2操作后必须保证，切档与脉冲数目同时变化*/
	if((test_waveSpeed >= 10) && (test_waveSpeed <= 13))
	{
		matlab_pause_num = pulseNum * 2; 
	}
	else
	{
		matlab_pause_num  = pulseNum;
	}
	return ;
}
void pulseDebug()
{
    if(matlab_pause_num_flag_send == 1)
    {
        if(matlab_pause_num > 0)
        {
        	matlabPauseSwitch(1);
//            	printf("matlab_pause_num:%d\n",matlab_pause_num);
        	matlab_pause_num--;
        }
        else
        {
        	matlabPauseSwitch(0);
        	if(index_i++ > matlab_pause_cnt)
        	{
            	matlab_pause_num_flag_recv = 1;
            	index_i = 0;
        	}
        }
    }
    else
    {
        if(matlab_pause_num > 0)
        {
        	matlabPauseSwitch(1);
//            	printf("matlab_pause_num:%d\n",matlab_pause_num);
        	matlab_pause_num--;
        }
        else
        {
        	matlabPauseSwitch(0);
        }	
    }
    if((matlab_pause_num_flag_send == 1) && (matlab_pause_num_flag_recv == 1))
    {
        if(matlab_pause_ack_cnt > 0)
        {            
			matlabPauseAck();
			printf("matlabACK\r\n");
        	matlab_pause_ack_cnt--;
        }
        else
        {
            matlab_pause_num_flag_send = 0;
            matlab_pause_num_flag_recv = 0;	
        }
    }
    else
    	;
}
void slotBlockSendData(int slotseq,int slotlenth,char *pointer)
{
	unsigned int  nextSlotBlock; 
	unsigned int  setSlotPara = 0;
	unsigned int  slot_fenzu = 0;
	unsigned int  slot_shiyuan = 0;
	unsigned int  slot_shizhen = 0;
	unsigned int  slot_shixi = 0;
	nextSlotBlock = (slotseq + slotlenth) % ONE_DAY_SLOT_NUM; 
	switch(slotlenth)
	{
	case 2:
		setSlotPara = 1;
		break;
		/*暂时修改为2与6均为提前一个时隙下发2024-8-30 14:32:18*/
	case 6: 
		setSlotPara = 2;
		break;
	case 12:
		setSlotPara = 5;
		break;
	default:
		setSlotPara = 1;
		break;
	} 
    /*2024-8-30 17:43:23，只对10-13档有效,底层时隙长度仍然为12,但在时隙划分的时候区分为时隙长度为6*/
	/*2024-8-31 18:21:26 在10-13档接收在每6个时隙的第5个时隙下发，发射在每12个时隙的第11个时隙下，第15档接收和发射都在每6个时隙的第5个时隙下发*/
	/*当前的状态是定参10-13、15档互切互发没问题,变参只能是10和15档发，且有错包，其余档位均不能同步，11-13和15不能同步*/
    if(((test_waveSpeed == 10) ||(test_waveSpeed == 11)||(test_waveSpeed == 12)||(test_waveSpeed == 13)))
    {
		if(((slotseq % 6) == 5))       						//(slotseq % 6) == 5会固定错最后一包、(slotseq % 12) == 11)没错
		{
			if(slotseq % 1211 == 0)
			{
				slot_flag_show = 0;							//用于查看不同档位接收的pn与导频
			}
			if(cntPack > 0)
			{
		        if(((slotseq % 12) == 11))
		        {
					if(ctrlRemoteUpdate == 0)
						fiberSendWorksPara(test_waveSpeed,CHANNEL_SEND );
					test_setSendPara(test_waveSpeed);				//目前默认下发
					if(slot_cnt_flag == 1)
					{
						printf("sendSlotnum:%d\n",slotseq);
					}
					cntPack--;
					sendPackCnt++;
					debugSetSendParaCnt++;
					//logMsg("slot:%d\t cntPack:%d\r\n",slotseq,cntPack,2,3,4,5);
					slot_fenzu = ((TimeSet_Res*)pointer)->timeGap.fenzu;   		 //对比发时隙与toa时隙
					slot_shiyuan = ((TimeSet_Res*)pointer)->timeGap.shiyuan;
					slot_shizhen = ((TimeSet_Res*)pointer)->timeGap.shizhen;
					slot_shixi = ((TimeSet_Res*)pointer)->timeGap.shixi;
					if(send_slot_switch == 1)
					{
						printf("slotNum:%d\n",slotseq);
						printf("toa_fenzu:%d toa_shiyuan:%d toa_shizhen:%d toa_shishi:%d\n",slot_fenzu,slot_shiyuan,slot_shizhen,slot_shixi);
					}
					else
					{
						;
					}
					slot_mutex_switch = 0;
					cntPack_flag = 0;													//在下发后的第5个时隙不下发收参数
					pulseDebug();
		        }
			}
			else
			{  
				if(cntPack_flag == 1)
				{
					if(slot_cnt_flag == 1)
					{
						printf("recvSlotnum:%d\n",slotseq);
					}
					if(ctrlRemoteUpdate == 0)
						fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);            
					setRecvPara();
					debugSetRecParaCnt++;
					slot_mutex_switch = 1;
				}
				else
				{
					cntPack_flag = 1;
				}
				pulseDebug();
			}
		}
    }
    else if(test_waveSpeed == 15)
    {
        if(((slotseq % 6) == 5))
        {
			if(slotseq % 1211 == 0)
			{
				slot_flag_show = 0;								//用于查看不同档位接收的pn与导频
			}
    		if(cntPack > 0)
    		{
    			if(ctrlRemoteUpdate == 0)
    				fiberSendWorksPara(test_waveSpeed,CHANNEL_SEND );
    			test_setSendPara(test_waveSpeed);				//目前默认下发
				if(slot_cnt_flag == 1)
				{
					printf("sendSlotnum:%d\n",slotseq);
				}
    			cntPack--;
    			sendPackCnt++;
    			debugSetSendParaCnt++;
    			//logMsg("slot:%d\t cntPack:%d\r\n",slotseq,cntPack,2,3,4,5);
    			slot_fenzu = ((TimeSet_Res*)pointer)->timeGap.fenzu;   		 //对比发时隙与toa时隙
    			slot_shiyuan = ((TimeSet_Res*)pointer)->timeGap.shiyuan;
    			slot_shizhen = ((TimeSet_Res*)pointer)->timeGap.shizhen;
    			slot_shixi = ((TimeSet_Res*)pointer)->timeGap.shixi;
    			if(send_slot_switch == 1){
    				printf("slotNum:%d\n",slotseq);
    				printf("toa_fenzu:%d toa_shiyuan:%d toa_shizhen:%d toa_shishi:%d\n",slot_fenzu,slot_shiyuan,slot_shizhen,slot_shixi);
    			}else{
    				;
    			}
    			slot_mutex_switch = 0;
    		}
    		else
    		{    
				if(slot_cnt_flag == 1)
				{
					printf("slotnum:%d\n",slotseq);
				}
				if(ctrlRemoteUpdate == 0)
					fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);      
				if(slot_cnt_flag == 1)
				{
					printf("recvSlotnum:%d\n",slotseq);
				}
				setRecvPara();
				debugSetRecParaCnt++;
				slot_mutex_switch = 1;
    		}
    		pulseDebug();
        }
    }
    else
    {
        if(((nextSlotBlock % slotlenth) == setSlotPara))// 提前 半个块 发射发射参数和接收参数的
        {
            if(cntPack > 0)
            {
            	if(ctrlRemoteUpdate == 0)
            		fiberSendWorksPara(test_waveSpeed,CHANNEL_SEND );
    			test_setSendPara(test_waveSpeed);				//目前默认下发
    	     	cntPack--;
                sendPackCnt++;
                debugSetSendParaCnt++;
    	     	//logMsg("slot:%d\t cntPack:%d\r\n",slotseq,cntPack,2,3,4,5);
                slot_fenzu = ((TimeSet_Res*)pointer)->timeGap.fenzu;   		 //对比发时隙与toa时隙
                slot_shiyuan = ((TimeSet_Res*)pointer)->timeGap.shiyuan;
                slot_shizhen = ((TimeSet_Res*)pointer)->timeGap.shizhen;
                slot_shixi = ((TimeSet_Res*)pointer)->timeGap.shixi;
                if(send_slot_switch == 1){
                	printf("slotNum:%d\n",slotseq);
                	printf("toa_fenzu:%d toa_shiyuan:%d toa_shizhen:%d toa_shishi:%d\n",slot_fenzu,slot_shiyuan,slot_shizhen,slot_shixi);
                }else{
                	;
                }
                slot_mutex_switch = 0;
    		}
            else
            {                
            	if(ctrlRemoteUpdate == 0)
            		fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);            
    		   setRecvPara();
               debugSetRecParaCnt++;
               slot_mutex_switch = 1;
    		}
            pulseDebug();
        } 
    }
	return ;
}

/*
速率档 对应 时隙块长度
*/
int waveModeToSlotLen()
{
	if(g_uw_zhuojian_switch == 1)
	{
		slotLenth = 1;
	    switch(test_waveSpeed)
	    {
	        case ZHUOJIAN_RATE_8:
	        case ZHUOJIAN_RATE_9:
	        	g_recWorkMode = 5;
	            break;
	        default:
	        	g_recWorkMode = 0;
	            break;
	    }
	}
	else
	{
		 switch(test_waveSpeed)
		    {
		        case DATA_RATE_64K:
		        case DATA_RATE_128K:
		        case DATA_RATE_256K:
		        case DATA_RATE_512K:
		        case DATA_RATE_1024K:
		        case DATA_RATE_2048K:
		        case DATA_RATE_4096K:
		        case KJ1P5_DATA_RATE_FIX_128K:
		        case KJ1P5_DATA_RATE_FIX_256K:
		            slotLenth = 2;
		            break;
		        case KJ1P5_DATA_RATE_128K:
		            slotLenth = 6;
		             break;
		 /*2024-8-30 14:12:56暂时调试10-12档位时隙长度为6*/
		        case DATA_RATE_5P3K:
		        case DATA_RATE_12K:
		        case DATA_RATE_18K:
		/*14档数据暂定时隙长度为6*/
		        case DATA_RATE_14:
		        case DATA_RATE_36K:
		        	slotLenth = 6;
		        	break;
		        case VOICE_RATE_16:
		            slotLenth = 12;
		             break;
		        default:
		            slotLenth = 2;
		    }
		    switch(test_waveSpeed)
		    {
		        case DATA_RATE_64K:
		        case DATA_RATE_128K:
		        case DATA_RATE_256K:
		        case DATA_RATE_512K:
		        case DATA_RATE_1024K:
		        case DATA_RATE_2048K:
		        case DATA_RATE_4096K:
		        	g_recWorkMode = 0;
		            break;
		        case DATA_RATE_5P3K:
		        	g_recWorkMode = 1;
		            break;
		        case DATA_RATE_12K:
		        case DATA_RATE_18K:
		        case DATA_RATE_36K:
		        	g_recWorkMode = 2;
		            break;
		        case KJ1P5_DATA_RATE_128K:
		        	g_recWorkMode = 3;
		            break;
		        case KJ1P5_DATA_RATE_FIX_128K:
		        case KJ1P5_DATA_RATE_FIX_256K:
		        	g_recWorkMode = 4;
		            break;
		        case VOICE_RATE_16:
		        	g_recWorkMode = 6;
		        	break;
		        case DATA_RATE_14:
		        	g_recWorkMode = 7;
		        default:
		        	g_recWorkMode = 0;
		            break;
		    }
	}
    return 0;
}

/*
	pl 通道A 接收数据解析
*/
void datalinkRecvTask()
{
	int ret;
    RecvMsg_Res_t *framePtr; 
    
	while(1)
	{		
		memset(MACRecvbuf, 0, MAX_MALLOC_LEN);

		ret = msgQReceive(dataLinkRecvMsgQ, MACRecvbuf, MAX_MALLOC_LEN, WAIT_FOREVER);
		if (ret == ERROR)
		{
			continue;
		}
		framePtr = (RecvMsg_Res_t *) MACRecvbuf;

		handleTestData(framePtr);
		if(DataCheckNum != 0)
		{
			if(errorPlace == 1)
			{
				printf("errorPlace: %d\n",semRecvCnt);
			}
			errorPackNum++;
		}
	}
}

void readTODFromFiber()
{
    unsigned int todhigh32bit, todlow32bit;

    todlow32bit  = BramCtrlRead(16);
    todhigh32bit = BramCtrlRead(12);
    year =  (todhigh32bit>>16) & 0xffff;
    mon  =  (todhigh32bit>> 8) & 0xff;
    day  =  (todhigh32bit>> 0) & 0xff;
    
    hour =  (todlow32bit >>24) & 0xff;
    mins =  (todlow32bit >> 16) & 0xff;
    sec  =  (todlow32bit >> 8) & 0xff;
    if(TodTimeShow == 1)
    {
        logMsg("%d-%d-%d-%d-%d-%d\r\n",year,mon,day,hour,mins,sec);
    }
    if(test_dynamicTOD == 1)
    {
    TOD_95_0[0] = (year << 16) | ( mon);
    TOD_95_0[1] = day << 16;
    }
    
}

void recvPackShow(void) 
{
	discardPack = sendPackCnt - semRecvCnt ;
	if(discardPack < 0)
	{
		discardPack = 0;
	}
	taskDelay(3);
	printf("Total     send Pack:%d\r\n",sendPackCnt);
	printf("Total     recv Pack:%d\r\n",semRecvCnt);
	printf("Total  discard Pack:%d\r\n",discardPack);
	printf("Total    error Pack:%d\r\n",errorPackNum);
	
	printf("\nThe SNR is:%.2f\n",g_d_ChnnalSnrReal);
}

void clearPackShow() {
	sendPackCnt     = 0;
	semRecvCnt      = 0;
	errorPackNum    = 0;
	discardPack  	= 0;
	DataCheckNum	= 0;
}

unsigned char overTurn_8(unsigned char x)
{
    unsigned char tmp_bit[8] = {0};
    unsigned char ret = 0,sp = 0;
    int i;
    for(i = 0; i < 8; i++)
    {
        tmp_bit[i] = ( x >> i ) & 1;
    }
    ret =   (tmp_bit[sp    ] << 7) | (tmp_bit[sp + 1] << 6) |
            (tmp_bit[sp + 2] << 5) | (tmp_bit[sp + 3] << 4) |
            (tmp_bit[sp + 4] << 3) | (tmp_bit[sp + 5] << 2) |
            (tmp_bit[sp + 6] << 1) | (tmp_bit[sp + 7] << 0);
    return ret;
}
/*
 * author：lqq
 * 功能：所有档位用户数据接收校验
*/
unsigned int error_data_show = 0;
unsigned char buff_tep[8192] = {0};
unsigned int error_dat_cnt = 0;
unsigned int error_len_flag = 0;
unsigned int error_len_switch = 0;
unsigned int recvSCDataCheckData(unsigned int mode,unsigned int length) 
{
	unsigned int i;
	unsigned int j;
	unsigned char uc_CheckRestPerWord = 0;
	unsigned int  uw_CheckWrongBit    = 0;
	unsigned int  uw_CheckNumber      = 0;
	switch(mode)
	{
		case DATA_RATE_64K  	 	 :if(length != sizeof(turbo_scrmbdat_64k))error_len_flag  = 1      	 ;data_handle(buff_tep,turbo_scrmbdat_64k,(sizeof(turbo_scrmbdat_64k)/sizeof(turbo_scrmbdat_64k[0])),8192);break;
		case DATA_RATE_128K 		 :if(length != sizeof(turbo_scrmbdat_128k))error_len_flag = 1     	 ;data_handle(buff_tep,turbo_scrmbdat_128k,(sizeof(turbo_scrmbdat_128k)/sizeof(turbo_scrmbdat_128k[0])),8192);break;
		case DATA_RATE_256K 		 :if(length != sizeof(turbo_scrmbdat_256k))error_len_flag = 1     	 ;data_handle(buff_tep,turbo_scrmbdat_256k,(sizeof(turbo_scrmbdat_256k)/sizeof(turbo_scrmbdat_256k[0])),8192);break;
		case DATA_RATE_512K  	 	 :if(length != sizeof(turbo_scrmbdat_512k))error_len_flag = 1     	 ;data_handle(buff_tep,turbo_scrmbdat_512k,(sizeof(turbo_scrmbdat_512k)/sizeof(turbo_scrmbdat_512k[0])),8192);break;
		case DATA_RATE_1024K		 :if(length != sizeof(turbo_scrmbdat_1024k))error_len_flag = 1    	 ;data_handle(buff_tep,turbo_scrmbdat_1024k,(sizeof(turbo_scrmbdat_1024k)/sizeof(turbo_scrmbdat_1024k[0])),8192);break;
		case DATA_RATE_2048K		 :if(length != sizeof(turbo_scrmbdat_2048k))error_len_flag = 1	  	 ;data_handle(buff_tep,turbo_scrmbdat_2048k,(sizeof(turbo_scrmbdat_2048k)/sizeof(turbo_scrmbdat_2048k[0])),8192);break;
		case DATA_RATE_4096K		 :if(length != sizeof(turbo_scrmbdat_4096k))error_len_flag = 1	  	 ;data_handle(buff_tep,turbo_scrmbdat_4096k,(sizeof(turbo_scrmbdat_4096k)/sizeof(turbo_scrmbdat_4096k[0])),8192);break;
		case ZHUOJIAN_RATE_8		 :if(length != sizeof(turbo_scrmbdat_ZJ_RATE_8))error_len_flag = 1   ;data_handle(buff_tep,turbo_scrmbdat_ZJ_RATE_8,(sizeof(turbo_scrmbdat_ZJ_RATE_8)/sizeof(turbo_scrmbdat_ZJ_RATE_8[0])),8192);break;
		case ZHUOJIAN_RATE_9 		 :if(length != sizeof(turbo_scrmbdat_ZJ_RATE_9))error_len_flag = 1	 ;data_handle(buff_tep,turbo_scrmbdat_ZJ_RATE_9,(sizeof(turbo_scrmbdat_ZJ_RATE_9)/sizeof(turbo_scrmbdat_ZJ_RATE_9[0])),8192);break;			
		case DATA_RATE_5P3K 		 :if(length != sizeof(Turbo_CTC_scrmbdat_5p3k))error_len_flag = 1    ;data_handle(buff_tep,Turbo_CTC_scrmbdat_5p3k,(sizeof(Turbo_CTC_scrmbdat_5p3k)/sizeof(Turbo_CTC_scrmbdat_5p3k[0])),8192);break;
		case DATA_RATE_12K  		 :if(length != sizeof(Turbo_CTC_scrmbdat_12k))error_len_flag = 1     ;data_handle(buff_tep,Turbo_CTC_scrmbdat_12k,(sizeof(Turbo_CTC_scrmbdat_12k)/sizeof(Turbo_CTC_scrmbdat_12k[0])),8192);break;
		case DATA_RATE_18K           :if(length != sizeof(Turbo_CTC_scrmbdat_18k))error_len_flag = 1	 ;data_handle(buff_tep,Turbo_CTC_scrmbdat_18k,(sizeof(Turbo_CTC_scrmbdat_18k)/sizeof(Turbo_CTC_scrmbdat_18k[0])),8192);break;
		case DATA_RATE_36K           :if(length != sizeof(Turbo_CTC_scrmbdat_36k))error_len_flag = 1	 ;data_handle(buff_tep,Turbo_CTC_scrmbdat_36k,(sizeof(Turbo_CTC_scrmbdat_36k)/sizeof(Turbo_CTC_scrmbdat_36k[0])),8192);break;
		case KJ1P5_DATA_RATE_128K    :if(length != sizeof(Turbo_CTC_scrmbdat_128k_hop))error_len_flag = 1;data_handle(buff_tep,Turbo_CTC_scrmbdat_128k_hop,(sizeof(Turbo_CTC_scrmbdat_128k_hop)/sizeof(Turbo_CTC_scrmbdat_128k_hop[0])),8192);break;
		/*16档*/
		case VOICE_RATE_16			 :if(length != sizeof(voice_scrmbdat_16))error_len_flag = 1			 ;data_handle(buff_tep,voice_scrmbdat_16,(sizeof(voice_scrmbdat_16)/sizeof(voice_scrmbdat_16[0])),8192);break;
		/*14档*/
		case DATA_RATE_14			 :if(length != sizeof(Turbo_CTC_scrmbdat_speed_14))error_len_flag = 1;data_handle(buff_tep,Turbo_CTC_scrmbdat_speed_14,(sizeof(Turbo_CTC_scrmbdat_speed_14)/sizeof(Turbo_CTC_scrmbdat_speed_14[0])),8192);break;
		case KJ1P5_DATA_RATE_FIX_128K:if(length != sizeof(Turbo_CTC_scrmbdat_128k_fix))error_len_flag = 1;data_handle(buff_tep,Turbo_CTC_scrmbdat_128k_fix,(sizeof(Turbo_CTC_scrmbdat_128k_fix)/sizeof(Turbo_CTC_scrmbdat_128k_fix[0])),8192);break;
		case KJ1P5_DATA_RATE_FIX_256K:if(length != sizeof(Turbo_CTC_scrmbdat_256k_fix))error_len_flag = 1;data_handle(buff_tep,Turbo_CTC_scrmbdat_256k_fix,(sizeof(Turbo_CTC_scrmbdat_256k_fix)/sizeof(Turbo_CTC_scrmbdat_256k_fix[0])),8192);break;
		default: memset(buff_tep,0,8192);break;
	}
	if(error_len_flag && error_len_switch)
	{
		printf("the length is error\n");
	}
	if(error_data_show)
	{
		for(i = 0;i< length;i++)
		{
			if(MACRecvbuf_temp[i+580] != buff_tep[i]){
				printf("error data:%x  error position:%d \n",MACRecvbuf_temp[i+580],((i/4)+(i%4)));
				error_dat_cnt++;
			}
		}
		printf("error data cnt:%d \n",error_dat_cnt/4);
		error_data_show--;
	}
	for(i = 0;i< length;i++)
	{
		uc_CheckRestPerWord = 0;
		uc_CheckRestPerWord = MACRecvbuf_temp[i+580] ^ buff_tep[i];		
		for(j=0;j<8;j++)
		{
			if((uc_CheckRestPerWord >> j) & 0x1)
			{
				uw_CheckWrongBit += 1;
			}
		}
		if(uw_CheckWrongBit != 0) {
			uw_CheckNumber += 1;
		}
	}
	return uw_CheckNumber;
}

int handleTestData(RecvMsg_Res_t *ptr)
{
    int  ret;
    unsigned int frameLen;
    unsigned int speed = 0;

    speed = ptr->recvMsgFeat.speed;
    frameLen = rate2LenCrc(ptr->recvMsgFeat.speed);
	DataCheckNum = 0;
	switch(testDataSrc)
	{
		case 0:				;break;
		case 1:				;break;
		case 2:				;break;
		case 3:				;break;
		case 4:				;break;
		case 5:
		switch(speed){
			case DATA_RATE_64K			  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_128K			  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_256K			  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_512K			  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_1024K		  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_2048K		  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_4096K		  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case ZHUOJIAN_RATE_8		  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case ZHUOJIAN_RATE_9		  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_5P3K			  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_12K			  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_18K			  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_36K			  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_14			  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case KJ1P5_DATA_RATE_128K	  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case VOICE_RATE_16 			  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case KJ1P5_DATA_RATE_FIX_128K :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case KJ1P5_DATA_RATE_FIX_256K :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			default						  :DataCheckNum = 0									 ; break;
		}
		break;
	}			 			
    return 0;
}

/*
 * 时间设置与校准指令设置
 */
void SetTimeCalib(int slotOffset, int timeOffset)
{
	TimeSet_Cmd timeSetCmd;

    timeSetCmd.slotShift = slotOffset;
	timeSetCmd.timeShift = timeOffset;
	logMsg("slotOffset:%08x, timeOffset:%08x\n", slotOffset, timeOffset, 3, 4, 5, 6);
	writeMsg(PS2PL_TIMESET_CHN_A_CH, &timeSetCmd, sizeof(timeSetCmd));
}

void dateSet(int year,int mon,int day,int hour, int mins, int sec)
{
    Ps2plNetTime_t ps2plNetTime;

	memset(&ps2plNetTime,0,sizeof(ps2plNetTime));
	ps2plNetTime.second  =  sec  ;
	ps2plNetTime.minitus =  mins ;
	ps2plNetTime.hour    =  hour  ;
	ps2plNetTime.day     =  day  ;
	ps2plNetTime.month   =  mon ;
	ps2plNetTime.year    =  year ;
    
	writeMsg(PS2PL_DATETIME_SET_CH, (int*)&ps2plNetTime, sizeof(ps2plNetTime));
	return;
}
unsigned int secSlotNumShow = 0;
void INT_SetTOD2PL(void)
{
    unsigned char year, mon, day;
    unsigned char hour, mins, sec;
    unsigned int todhigh32bit, todlow32bit;
    unsigned int CurrtFiberLinkStat;
    unsigned int TodSlotNum;
    int deltaSlotNum;
    unsigned int testAdjust = 0;        
    unsigned int testAdjust_switch = 0;
    static unsigned char ls_hour = 0, ls_mins = 0, ls_sec = 0;
    static unsigned int  ls_TodSec = 0, ls_lastTodSec = 0;
    static unsigned int  ls_slotNum = 0, ls_lastslotNum = 0;
    static unsigned int  sec_ls_slotNum = 0, sec_ls_lastslotNum = 0;
    /*
    1. 判断光纤链路状态，UP了才读时间 
    2. 设置时间后，需要等1s后才读取PL的时隙号，（PL在时间设置后的下一秒更新时隙号）
    3. 只需要设置一次，光纤链路状态变化后需重新设置
    */
    if (timeAdjustDisabled == 1)
    {
        timeAdjustDisabled = 0;
    }
    todhigh32bit = BramCtrlRead(12);
    year =  (todhigh32bit>>16) & 0xffff;
    mon  =  (todhigh32bit>> 8) & 0xff;
    day  =  (todhigh32bit>> 0) & 0xff;

    todlow32bit  = BramCtrlRead(16);
    hour =  (todlow32bit >>24) & 0xff;
    mins =  (todlow32bit >> 16) & 0xff;
    sec  =  (todlow32bit >> 8) & 0xff;
    
    ls_TodSec = hour * 60 * 60 + mins * 60 + sec;
    ls_slotNum = g_slotSeq;
    sec_ls_slotNum = (hour * 60 * 60 * 128 + mins * 60 * 128 + sec * 128);
#if 0
    if(((ls_slotNum - sec_ls_slotNum) != 64) && ((sec_ls_slotNum - sec_ls_lastslotNum) != 128))
    {
    	testAdjust_switch = 1;
    	testAdjust 		  = 0;
    }
    if(testAdjust_switch == 1)
    {
    	testAdjust++;
		dateSet(year, mon, day, hour, mins, sec);
		logMsg("year = %d mon = %d day = %d hour = %d, mins = %d, sec = %d\n",year,mon,day,hour,mins,sec);
    	if(testAdjust > 30)
    	{
    		testAdjust_switch = 0;
    		testAdjust		  = 0;
    	}
    }
	logMsg("year = %d mon = %d day = %d hour = %d, mins = %d, sec = %d\n",year,mon,day,hour,mins,sec);
    if(secSlotNumShow)
    {
        logMsg("Current slotNum is %d\n",ls_slotNum,1,2,3,4,5);
        logMsg("Last    slotNum is %d\n",ls_lastslotNum,1,2,3,4,5);
        logMsg("Current - Last slotNum is:%d\n",(ls_slotNum - ls_lastslotNum),1,2,3,4,5);
        logMsg("Sec Current slotNum is %d\n",sec_ls_slotNum,1,2,3,4,5);
        logMsg("Sec Last    slotNum is %d\n",sec_ls_lastslotNum,1,2,3,4,5);
        logMsg("Sec Current - Sec Last slotNum is:%d\n",(sec_ls_slotNum - sec_ls_lastslotNum),1,2,3,4,5);
    }
#endif
#if 0
    if((ls_TodSec - ls_lastTodSec) != 1) 
    {
        logMsg("Sec. Current time(%02d:%02d:%02d), Last time(%02d:%02d:%02d)\n", 
            hour, mins, sec, ls_hour, ls_mins, ls_sec);
        SetDateFlag = 1;
    }
    if((ls_TodSec == 0)&&(ls_lastTodSec == 86399 ))						//一天最大秒数
    {
        logMsg("Sec. Current time(%02d:%02d:%02d), Last time(%02d:%02d:%02d)\n", 
            hour, mins, sec, ls_hour, ls_mins, ls_sec);
        SetDateFlag = 0;
    }
#endif  
    ls_lastTodSec  = ls_TodSec;
#if 0
    if((ls_lastTodSec - ls_TodSec) != 0)
    {
		dateSet(year, mon, day, hour, mins, sec);
		logMsg("year = %d mon = %d day = %d hour = %d, mins = %d, sec = %d\n",year,mon,day,hour,mins,sec);
    }
#endif
	dateSet(year, mon, day, hour, mins, sec);
    ls_lastslotNum = ls_slotNum;
    sec_ls_lastslotNum = sec_ls_slotNum;
    
    ls_hour = hour;
    ls_mins = mins;
    ls_sec  = sec;
	if(NetTimeSwitch == 1)
	{
		dateSet(year, mon, day, hour, mins, sec);
		logMsg("year = %d mon = %d day = %d hour = %d, mins = %d, sec = %d\n",year,mon,day,hour,mins,sec);
//		NetTimeSwitch = 0;  
	}
#if 0
    if (SetDateFlag == 1)
    {
        dateSet(year, mon, day, hour, mins, sec);
        logMsg("Set Tod time to PL, hour = %d, mins = %d, sec = %d\n", hour, mins, sec, 4, 5, 6);

        /* 设置时间后，秒内不能调整时间，入网报文不处理 */
        timeAdjustDisabled = 1;
        SetDateFlag = 0;
    }    
#endif
    return ;    
}

unsigned int TodFromPLCnt = 0;
void isr_TODFromPL()
{
	readTODFromFiber();		
	TodFromPLCnt++;
}

unsigned int SendNetTimeCnt = 0;
void isr_setTOD2PL()
{
    INT_SetTOD2PL();
	SendNetTimeCnt++;
}

int int_pldriver_work()
{
    semWritePL = semBCreate(SEM_Q_PRIORITY, SEM_FULL);
    semSNRmutex = semBCreate(SEM_Q_PRIORITY, SEM_FULL);
    semRecv = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
    testsemRecv = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
    dataLinkRecv = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
    
    vx_FGicPs_Set_PrioTrigType(61, 120, 3);
    intConnect((VOIDFUNCPTR *) IVEC_TO_INUM(61), isr_slotRelease, 0);
    intEnable(IVEC_TO_INUM(61));

    dataLinkRecvMsgQ = msgQCreate(MAXMSGNUM, MAX_READ_PL_BUF_LEN, MSG_Q_FIFO);

    taskSpawn("datalinkRecvCtrl", 120, 0, 0x40000, (FUNCPTR)datalinkRecvTask, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    taskSpawn("readMsgTask", 105, 0, 0x40000, (FUNCPTR) readMsgTask, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    taskSpawn("testReadMsgTask", 100, 0, 0x40000, (FUNCPTR)test_slotParaTask , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

    return 0;
}

void TODIntInit()
{
	int ret;
	/* 秒中断,光纤上更新TOD后，给出秒中断（一般在秒脉冲后的一两个时隙） */
	vx_FGicPs_Set_PrioTrigType(62, 128, 3);
	ret = intConnect((VOIDFUNCPTR *) IVEC_TO_INUM(62), isr_TODFromPL, 0);
	if(ret == ERROR)
	{
		logMsg("interrupt 62 handler cannot be built\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	ret = intEnable(IVEC_TO_INUM(62));
	if(ret == ERROR)
	{
		logMsg("interrupt 62 intEnable error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	return ;
}

void halfSecIntInit()
{
	int ret;
    
	/*半秒中断*/
	vx_FGicPs_Set_PrioTrigType(63, 127, 3);
	ret = intConnect((VOIDFUNCPTR *) IVEC_TO_INUM(63), isr_setTOD2PL, 0);
	if(ret == ERROR)
	{
		logMsg("interrupt 63 handler cannot be built\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	ret = intEnable(IVEC_TO_INUM(63));
	if(ret == ERROR)
	{
		logMsg("interrupt 63 intEnable error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	return ;
}


unsigned int g_slot_mode_sel        = 0;
unsigned int g_slotNum_check_switch = 0;
int test_slotParaTask()
{   
	char buf[8192] = {0};
	unsigned int pl2ps_reg;
    unsigned int send_dly_ctrl;
    struct timespec tp;
    
    while(1)
    {
        semTake(testsemRecv, WAIT_FOREVER);
		pl2ps_reg = *((unsigned int *) PL2PS_STATUS_REG);
		if (pl2ps_reg != 0)
		{
			for (int i = 0; i < 32; i++)
			{
				if ((1 << i) & pl2ps_reg)
				{
					switch (i)
					{
					case (8):
						memcpy(buf, (unsigned int*)PL2PS_TIMEUP_CHN_A, sizeof(TimeSet_Res));  	
						g_slotSeq = slotGroup_2_SlotSeq(((TimeSet_Res *)buf)->timeGap);	
						if(g_slotSeq > ONE_DAY_SLOT_NUM)
						{
							logMsg("Read Pl time error, SlotSeq:%d\n", g_slotSeq, 2, 3, 4, 5, 6);
							g_syncState = SYNC_STATE_UNSYNC;
						}
#if AVERAGESNRSHOW						
						semTake(semSNRmutex,WAIT_FOREVER);
						if(((g_slotSeq % 1536) == 0) && (RecvSNRCnt_sz > 0))
						{
							for(g_u32_SNRindex_i = 0;g_u32_SNRindex_i < g_u32_SNRcnt;g_u32_SNRindex_i++)
							{
								g_d_avgSNR += g_d_SNR_arr[g_u32_SNRindex_i];
							}
							g_d_avgSNR /= g_u32_SNRcnt;
							printf("**average SNR:%lfdB\n\n",g_d_avgSNR);
							g_u32_SNRcnt = 0;
							g_d_avgSNR = 0;
							memset(g_d_SNR_arr,0,sizeof(g_d_SNR_arr)/sizeof(g_d_SNR_arr));
							RecvSNRCnt_sz = 0;
						}
						semGive(semSNRmutex);	
#endif
						if(g_slotNum_check_switch == 1)
						{
							slotShow(((TimeSet_Res *)buf)->timeGap);
							logMsg("the SlotSeq:%d\r\n\r\n", g_slotSeq, 2, 3, 4, 5, 6);
						}
						else
						{
							;
						}
                        if((g_slotNum_check_switch == 1) && (g_slotSeq % 128 == 0))
                        {
                            logMsg("SlotSeq = %d\n", g_slotSeq, 2, 3, 4, 5, 6);
                        }
                        /*发送时延计算*/
                        if(random_sendDlyCtrl == 0)
                        {
                        	send_dly_data = (unsigned int)(matlab_sendDlyCtrl * 102.4);
                        }
                        else
                        {
                            clock_gettime(CLOCK_REALTIME,&tp);
                        	srand((unsigned int)(tp.tv_nsec/1000000 + tp.tv_sec*1000));
                    		send_dly_ctrl = rand()%matlab_sendDlyCtrl;
                    //		printf("send_dly_ctrl:%d\n",send_dly_ctrl);
                    		send_dly_data = (unsigned int)(send_dly_ctrl * 102.4);
                        }
						waveModeToSlotLen();								
						if(g_uw_zhuojian_switch == 0)
						{
							if(g_slot_mode_sel == 0)
							{
								if(test_waveSpeed == VOICE_RATE_16)
								{
									if(g_slotSeq % 12 == 11)
									{
										if(cntPack > 0)
										{
											if(ctrlRemoteUpdate == 0)
												fiberSendWorksPara(test_waveSpeed,CHANNEL_SEND );
											test_setSendPara(test_waveSpeed);			
											cntPack--;
											sendPackCnt++;
											debugSetSendParaCnt++;
											//logMsg("slot:%d\t cntPack:%d\r\n",slotseq,cntPack,2,3,4,5);	         
										}
										else
										{                
											if(ctrlRemoteUpdate == 0)
												fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);            
										   setRecvPara();
										   debugSetRecParaCnt++;
										   slot_mutex_switch = 1;
										}
										pulseDebug();
									}
								}
								else
								{
									slotBlockSendData(g_slotSeq,slotLenth,buf); 
								}
							}
							else
							{
								slotTableSet_Common(buf);
							}	
						}
						else
						{
							if(g_slot_mode_sel == 0)
							{
								if(cntPack > 0)
								{
									if(ctrlRemoteUpdate == 0)
										fiberSendWorksPara(test_waveSpeed,CHANNEL_SEND );
									test_setSendPara(test_waveSpeed);
									cntPack--;
									sendPackCnt++;
									debugSetSendParaCnt++;
								}
								else
								{
									if(ctrlRemoteUpdate == 0)
										fiberSendWorksPara(test_waveSpeed, CHANNEL_RECV);            
									setRecvPara();
									debugSetRecParaCnt++;
								}
							}
							else
							{
								slotTableSet_zhuojian(buf);
							}
						}
						break;
					default:
						break;
					}
				}
			}
		}
    }
}
void test_changePara(int x,int y)
{
    test_waveSpeed = x;
    test_freqMod   = y;
}
void test_changeTOD()
{
    TOD_95_0[0] = 0x07E70001;
    TOD_95_0[1] = 0x00010001;
    TOD_95_0[2] = 0x00020003;
}
void test_printfTOD()
{
    printf("TOD_95_0[0] = 0x%08x\n",TOD_95_0[0]);
    printf("TOD_95_0[1] = 0x%08x\n",TOD_95_0[1]);
    printf("TOD_95_0[2] = 0x%08x\n",TOD_95_0[2]);
}

void changeVarSeq(unsigned int arg1,unsigned int arg2,unsigned int arg3)
{
	printf("测试改变捷变序列在随机跳的情况下端机是否能通\n");
	taskDelay(sysClkRateGet());
	printf("第一组捷变序列为：");
	printf("0xe3f71b06,0x25d20669,0xd02ffd8c\n");
	taskDelay(sysClkRateGet()/2);
	printf("第二组捷变序列为：");
	printf("0xe3ef1b06,0x25d00669,0xd02ffd8c\n");
	
	Var_seq_95_0[0] = arg1;
	Var_seq_95_0[1] = arg2;
	Var_seq_95_0[2] = arg3;
    printf("Var_seq_95_0[0] = 0x%08x\n",Var_seq_95_0[0]);
    printf("Var_seq_95_0[1] = 0x%08x\n",Var_seq_95_0[1]);
    printf("Var_seq_95_0[2] = 0x%08x\n",Var_seq_95_0[2]);
    
    return;
}
