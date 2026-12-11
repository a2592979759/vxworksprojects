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
#include "gpreg.h"
Ps2plNetTime_t  sendNetTime;
 
MSG_Q_ID dataLinkRecvMsgQ;		/* 接收PL上报的数据包 */
MSG_Q_ID freqPowerRecvMsgQ;		/* 接收PL上报的频谱监测数据 */


unsigned char readPLBuf[MAX_READ_PL_BUF_LEN] = {0};


#ifdef DEBUG_SMALL_PS2PL
#define  MAX_GRP_LEN_RATE 				12
#define  MAX_CIRC_RATE  				15
#define  MAX_OFFSET		  				32767
#define  ONE_TIME_UNIT_FRAME_NUM        64   	/* 一个时元的时帧数 */
#define  ONE_TIME_FRAME_SLOT_NUM  	    1536	/* 一个时帧的时隙数 */
#define  ONE_TIME_UNIT_SLOT_NUM   		98304	/* 一个时元的时隙数 */
#define  ONE_DAY_SLOT_NUM   	    	11059200	/* 一天的时隙数 */

#define MAX_CALL_ADDR_NUM   200
#define COMPETE_SEND_FREQS  32


unsigned int datalinkRecvs = 0;
unsigned int MACRecvs = 0;
unsigned int pl2psRegS = 0;
unsigned int speedM = 0;
unsigned int arrayCCount = 0;
int continueSendSwitch = 1;        //连发模式
int slotLenth = 2;  			  //间隔时隙长度
int cntPack  = 0 ;               //发送的包数
unsigned int 	discardPack = 0;

unsigned  int  g_uw_RecvProcFlag = 0;
unsigned  int  g_uw_IntTrigCnt =  0;
unsigned  int  recvMsgAllShow  = 0 ;
unsigned  int  DataCheckNum = 0;
unsigned  int  sendPackCnt = 0 ;
unsigned  int  errorPackNum = 0;
unsigned  int  TodTimeShow = 0;
unsigned  int  uw_pack_length = 0;
unsigned  int  real_recv_flag = 0;
SEM_ID semRecv;
SEM_ID semWritePL;
SEM_ID testsemRecv;
unsigned int semRecvCnt = 0;
volatile uint32_t g_slotSeq; //当前时隙号
uint32_t g_syncState;
uint32_t g_setTimeStat; /* 调用timeSetCalib函数设置时间时的同步状态 */
uint32_t g_syncTimeout; /* sync报文的退同步计数器 */
uint32_t g_rttTimeout;  /* rtt报文的退同步计数器 */

unsigned char  MACRecvbuf[MAX_MALLOC_LEN];
unsigned int   MACRecvbufInt[MAX_MALLOC_LEN/4];


/* PL 读出TOD */
unsigned int year = 0;
unsigned int mon  = 0;
unsigned int day  = 0;
unsigned int hour = 0;
unsigned int mins = 0;
unsigned int sec  = 0;


unsigned int SendNetTimeCnt = 0;
unsigned int NetTimeSwitch  = 0;

#endif

unsigned int test_recBag = 0;
int buf_arry[8192] = {0};
unsigned int test_sendBag = 0;
unsigned int test_slotNum = 0;  //测试时隙记数
unsigned int test_slotReRate = 2; //每包数据 需要时隙数量
unsigned int send_flag = 0;

unsigned int test_waveMode = DATA_RATE_256K;			//速率档
unsigned int test_freqMod = FREQ_MODE_FH;
unsigned char debug_testSlot = 0;


void test_changePara(int x,int y)
{
    test_waveMode = x;
    test_freqMod = y;
}

void SlotSeqSendData(int slotseq,int slotlenth)
{
	unsigned int  nextSlotSeq;
	nextSlotSeq = (slotseq + 1) % ONE_DAY_SLOT_NUM; 
	if((nextSlotSeq % slotlenth == 0)){   //发射发射参数和接收参数的
		if(cntPack > 0){
			test_setSendPara(test_waveMode );
	     	logMsg("slot:%d\t cntPack:%d\r\n",slotseq,cntPack,2,3,4,5);
	     	cntPack--;
			sendPackCnt++;
		}
		else{
			setRecvPara();
		}
	}
	return ;
}

unsigned int slotGroup_2_SlotSeq(TimeGap_t SlotInfo)
{
	unsigned int ret;
    unsigned int shiyuan = 0,shizhen = 0,shixi = 0;
	ret = (SlotInfo.shiyuan * ONE_TIME_UNIT_SLOT_NUM) + (SlotInfo.shizhen * ONE_TIME_FRAME_SLOT_NUM) 
			+ SlotInfo.shixi*3 + SlotInfo.fenzu; 

    shiyuan = SlotInfo.shiyuan;
    shizhen = SlotInfo.shizhen;
    shixi = SlotInfo.shixi;
    
    //TOD_95_0[1] = TOD_95_0[1] | shiyuan;
    //TOD_95_0[2] = (shizhen << 16) | shixi;
   
	return ret;
}
/*
 * 时隙中断函数
 */
unsigned int slot_int_isr_cnt = 0;
void int_isr_slot()
{
	semGive(semRecv);
	slot_int_isr_cnt++;
#ifdef ZJ_APP

	semGive(testsemRecv);

#endif
}

unsigned int regStatus = 0;
unsigned int openCloseCnt = 0;
void openCloseInterrupt()
{
	logMsg("openCloseInterrupt\n",1,2,3,4,5,6);
	regStatus = BramInfoRead(GP_BASE,0);
	if((((regStatus >> 1)&0x01) == 1) || (((regStatus >> 0)&0x01) == 1))
	{
		g_u32_PowerSwitchProtect = 0;
		logMsg("CloseInterrupt\n",1,2,3,4,5,6);
		semGive(semPowerSwi_0);
	}
	if((((regStatus >> 1)&0x01) == 0) || (((regStatus >> 0)&0x01) == 0))
	{
		g_u32_PowerSwitchProtect = 1;
		logMsg("openInterrupt\n",1,2,3,4,5,6);
		semGive(semPowerSwi_1);
	}
	openCloseCnt++;
}
/*2024-9-5 11:15:06远程开关机相关功能*/
unsigned int FiberOCCnt    = 0;				//收到的总中断次数
unsigned int FiberOpenCnt  = 0;				//光纤建链中断(建链不稳定故需要判断两次)
unsigned int FiberCloseCnt = 0;				//光纤断链中断
void FiberOCAutoInt()
{
	logMsg("FiberOCAutoInt\n",1,2,3,4,5,6);
	regStatus = BramInfoRead(GP_BASE,0);
	if((((regStatus >> 1)&0x01) == 1) || (((regStatus >> 0)&0x01) == 1))		//开机状态
	{
		if(0 == BramCtrlRead(20))												//光纤断开
		{
			FiberCloseCnt++;
			g_u32_PowerSwitchProtect = 0;
			logMsg("FiberClose\n",1,2,3,4,5,6);
			semGive(semPowerSwi_0);

		}
	}
	if((((regStatus >> 1)&0x01) == 0) || (((regStatus >> 0)&0x01) == 0))		//待机状态,k7与v7加载情况延时
	{
		if(0xffffffff == BramCtrlRead(20))										//光纤建链
		{
			FiberOpenCnt++;
			g_u32_PowerSwitchProtect = 1;
			logMsg("FiberOpen\n",1,2,3,4,5,6);
			semGive(semPowerSwi_1);
		}
	}
	FiberOCCnt++;
}

/*
 * 读取数据任务
 * 当接收到中断后，该任务读取状态寄存器，解析后获取具体接收哪路数据
 */

void writeMsg(int chn, int *buf, int len)
{   
	int i, j;
    int busyFreeStat;

    if (len > 210000)//xxx:这里的最大长度未定，确定后需要修改
    {
        logMsg("writeMsg len error.\n", 1, 2, 3, 4, 5, 6);
        return;
    }

    j = 0;

#if 0
    while (1)
    {
        busyFreeStat = gpio_get_input_val(62);
        if (busyFreeStat == 0)
        {
            break;
        } 

        j++;
        if (j > 360000) /* 最长24000Byte */
        {
            logMsg("write Pl Msg timeout\n", 1, 2, 3, 4, 5, 6);
            return;
        }

    }
#endif    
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
//        semTake(semWritePL, WAIT_FOREVER);
		for (i = 0; i < len; i += 4)
		{
			*((unsigned int *) (PS2PL_SENDPARA_CHN_A + i)) = *(int*) ((int) buf + i);
		}
//        semGive(semWritePL);
		break;
//	case (0x00000001 << 9):
//		for (i = 0; i < len; i += 4)
//		{
//			*((unsigned int *) (PS2PL_SENDPARA_CHN_B + i)) = *(int*) ((int) buf + i);
//		}
//		break;
	case (0x00000001 << 10):
		for (i = 0; i < len; i += 4)
		{
			*((unsigned int *) (PS2PL_RECVPARA_CHN_A + i)) = *(int*) ((int) buf + i);
		}
		break;
//	case (0x00000001 << 11):
//		for (i = 0; i < len; i += 4)
//		{
//			*((unsigned int *) (PS2PL_RECVPARA_CHN_B + i)) = *(int*) ((int) buf + i);
//		}
//		break;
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
unsigned int freqPowerTable[FREQMONITORLEN] = {0};
unsigned int new_handle_switch = 1;   //用于2024-8-27 11:38:37版本回退的频谱监测功能验证,默认为新要求，开关量设置为非1时,仅用来查看上报的频谱监测值
unsigned int freqPowerTable_old[1771] = {0};
/*
 * 读取数据任务
 * 当接收到中断后，该任务读取状态寄存器，解析后获取具体接收哪路数据
 */
int readMsgTask()
{
    int dataTaskRestartThread = 128;
	unsigned int pl2ps_reg;
	int i, ret;
    
	while (1)
	{
		semTake(semRecv, WAIT_FOREVER);
//        memset(readPLBuf, 0, MAX_MALLOC_LEN);
#if 1         
		pl2ps_reg = *((unsigned int *) PL2PS_STATUS_REG);
		if (pl2ps_reg == 0)
		{
			continue;
		}

        for (i = 0; i < 32; i++)
		{
			//if ((1 << i) & pl2ps_reg)
			if ((1 << i) & pl2ps_reg && (g_uw_RecvProcFlag == 0))
			{
				switch (i)
				{
				case (0):
					logMsg("设备控制应答A路1 0x%x\n", *((unsigned int *) PL2PS_DEVCTRL_ACK_CHN_A_1),2,3,4,5,6);
					break;
				case (1):
					logMsg("设备控制应答B路1 0x%x\n", *((unsigned int *) PL2PS_DEVCTRL_ACK_CHN_B_1),2,3,4,5,6);
					break;
				case (2):
					logMsg("设备控制应答A路2 0x%x\n", *((unsigned int *) PL2PS_DEVCTRL_ACK_CHN_A_2),2,3,4,5,6);
					break;
				case (3):
					logMsg("设备控制应答B路2 0x%x\n", *((unsigned int *) PL2PS_DEVCTRL_ACK_CHN_B_2),2,3,4,5,6);
					break;
				case (4):
					logMsg("设备控制应答A路3 0x%x\n", *((unsigned int *) PL2PS_DEVCTRL_ACK_CHN_A_3),2,3,4,5,6);
					break;
				case (5):
					logMsg("设备控制应答B路3 0x%x\n", *((unsigned int *) PL2PS_DEVCTRL_ACK_CHN_B_3),2,3,4,5,6);
					break;
				case (6):
					logMsg("工作参数应答A路 0x%x\n", *((unsigned int *) PL2PS_WORKPARA_ACK_CHN_A),2,3,4,5,6);
					break;
				case (7):
					logMsg("工作参数应答B路 0x%x\n", *((unsigned int *) PL2PS_WORKPARA_ACK_CHN_B),2,3,4,5,6);
					break;
#if 0
	            case (8):
	            	logMsg("时间上报A路 0x%x\n",*((unsigned int *) PL2PS_TIMEUP_CHN_A),2,3,4,5,6);
	            	break;		              
	            case (9):
	                logMsg("时间上报B路 0x%x\n",*((unsigned int *) PL2PS_TIMEUP_CHN_B),2,3,4,5,6);
	            	break;   
#endif
                case (10):
                	//logMsg("接收消息A路 0x%x\n", *((unsigned int *) PL2PS_RECVMSG_CHN_A),2,3,4,5,6); 
                    memcpy(readPLBuf, (unsigned int*)PL2PS_RECVMSG_CHN_A, sizeof(RecvMsg_Res_t));
					if(recvMsgAllShow == 1){
						recvMsgResShow((RecvMsg_Res_t*)readPLBuf);
					}
					for(int i = 580;i < 1100;i++){  			 
						if(readPLBuf[i] != 0){
							uw_pack_length++;
						}
					}
					if(uw_pack_length <= 130  && uw_pack_length >= 120){
						uw_pack_length = 0;
						real_recv_flag = 1;
					}else if(uw_pack_length <= 280  && uw_pack_length >= 250){
						uw_pack_length = 0;
						real_recv_flag = 3;
					}else if(uw_pack_length <= 520  && uw_pack_length >= 500){
						uw_pack_length = 0;
						real_recv_flag = 17;
					}else{
						uw_pack_length = 0;
						real_recv_flag = 0;
					}
					semRecvCnt++;
                    //DebugData_RecvFromPlNum++;
                    /* 防止datalinkRecvTask任务异常挂起导致无法处理接收数据 */
                    if (msgQNumMsgs(dataLinkRecvMsgQ)  > dataTaskRestartThread)
                    {
                        logMsg("Error, Restart datalinkRecvTask.\n",1,2,3,4,5,6);
                        taskRestart(DataRecv_TaskID);
                        /* 阈值加20，防止任务重启后又进入这里的重启任务状态 */
                        dataTaskRestartThread = dataTaskRestartThread + 20;
                    }
                    if(pl2psRegS == 1){
                        logMsg("the pl2ps_reg is %x\r\n",pl2ps_reg,1,2,3,4,5);	
                    }
                	ret = msgQSend(dataLinkRecvMsgQ, readPLBuf, sizeof(RecvMsg_Res_t), NO_WAIT, MSG_PRI_NORMAL);
                    if(ret == ERROR)
                    {
                        //DebugQueue_dataLinkRecvMsgQ_Send_ERR++;
                    } 
                	break; 
				case (14):
//					logMsg("频点功率指示A路 0x%x\n", *((unsigned int *) PL2PS_FREQPOWER_CHN_A),2,3,4,5,6);
					if(new_handle_switch == 1)
					{
						memcpy(freqPowerTable, (unsigned int*)PL2PS_FREQPOWER_CHN_A, sizeof(freqPowerTable));
						msgQSend(freqPowerRecvMsgQ, freqPowerTable, sizeof(freqPowerTable), NO_WAIT, MSG_PRI_NORMAL);
					}
					else
					{
						/*仅用来查看老版本上报的频谱监测的值2024-8-27 11:48:07*/
						memcpy(freqPowerTable_old, (unsigned int*)PL2PS_FREQPOWER_CHN_A, sizeof(freqPowerTable_old));
						printf("\n");
						for(int i = 0;i < 1771;i++)
						{
							printf("index:%d data:%d ",i,freqPowerTable_old[i]);
							if((i != 0) && (i%6 == 0))
							{
								printf("\n");
							}
						}
					}
					break;
#if 0
                case (11):
                	logMsg("接收消息B路 0x%x\n", *((unsigned int *) PL2PS_RECVMSG_CHN_B),2,3,4,5,6);
    				break;
				case (12):
					logMsg("消息统计上报A路 0x%x\n", *((unsigned int *) PL2PS_MSGINFO_CHN_A),2,3,4,5,6);
					break;
				case (13):
					logMsg("消息统计上报B路 0x%x\n", *((unsigned int *) PL2PS_MSGINFO_CHN_B),2,3,4,5,6);
					break;
				case (14):
					logMsg("频点功率指示A路 0x%x\n", *((unsigned int *) PL2PS_FREQPOWER_CHN_A),2,3,4,5,6);
                    semTake(semFreqPower, WAIT_FOREVER);
					memcpy(freqPowerTable, PL2PS_FREQPOWER_CHN_A, sizeof(freqPowerTable));
                    semGive(semFreqPower);
					break;
				case (15):
					logMsg("频点功率指示B路 0x%x\n", *((unsigned int *) PL2PS_FREQPOWER_CHN_B),2,3,4,5,6);
					break;
				case (16):
					logMsg("RRT上报A路1 0x%x\n", *((unsigned int *) PL2PS_RRT_ACK_CHN_A_1),2,3,4,5,6);
					break;
				case (17):
					logMsg("RRT上报B路1 0x%x\n", *((unsigned int *) PL2PS_RRT_ACK_CHN_B_1),2,3,4,5,6);
					break;
				case (18):
					logMsg("RRT上报A路2 0x%x\n", *((unsigned int *) PL2PS_RRT_ACK_CHN_A_2),2,3,4,5,6);
					break;
				case (19):
					logMsg("RRT上报B路2 0x%x\n", *((unsigned int *) PL2PS_RRT_ACK_CHN_B_2),2,3,4,5,6);
					break;
#endif 
				default:
					break;
				}
			}
		}
#endif
	}
}

void SlotBlockSendData(int slotseq,int slotlenth)
{

    unsigned int  nextSlotBlock; 
    unsigned int  setSlotPara = 0;
    nextSlotBlock = (slotseq + slotlenth) % ONE_DAY_SLOT_NUM; 
	if((nextSlotBlock % slotlenth == 0)){   //提前半个块 与BMJ 交互信息
        
	}
    switch(slotlenth){
        case 2:
            setSlotPara = 1;
            break;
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
    if((nextSlotBlock % slotlenth) == setSlotPara)// 提前 半个块 发射发射参数和接收参数的
    {
        if(cntPack > 0)
        {
       
#ifdef ZJ_APP
  //xxx 发送 发 参数至 前端ps  
            fiberSendWorksPara(test_waveMode,CHANNEL_SEND );
#endif
			test_setSendPara(test_waveMode);
	     	cntPack--;
            sendPackCnt++;
	     	logMsg("slot:%d\t cntPack:%d\r\n",slotseq,cntPack,2,3,4,5);
		}
        else
        {
                    
#ifdef ZJ_APP
//xxx 发送 发 参数至 前端ps
            fiberSendWorksPara(test_waveMode, CHANNEL_RECV);            
#endif
			setRecvPara();
		}

    } 
	return ;
}
/*
测试时隙 发数据l
*/
int test_slotParaTask()
{   
	char buf[8192] = {0};
	unsigned int pl2ps_reg;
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
//                      logMsg("时间上报A路:\n\r",1,2,3,4,5,6);
						memcpy(buf, (unsigned int*)PL2PS_TIMEUP_CHN_A, sizeof(TimeSet_Res));  	
						g_slotSeq = slotGroup_2_SlotSeq(((TimeSet_Res *)buf)->timeGap);
						if(g_slotSeq > ONE_DAY_SLOT_NUM)
						{
							logMsg("Read Pl time error, SlotSeq:%d\n", g_slotSeq, 2, 3, 4, 5, 6);
							g_syncState = SYNC_STATE_UNSYNC;
						}
						if(continueSendSwitch == 1)
						{
                            waveModeToSlotLen();//xxx  根据波形速率 更改 发时隙块长度
                            SlotBlockSendData(g_slotSeq,slotLenth);//xxx根据 时隙块长度 决定收发时隙控制逻辑
							//SlotSeqSendData(g_slotSeq,slotLenth);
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
/*
速率档 对应 时隙块长度
*/
int waveModeToSlotLen()
{
    switch(test_waveMode)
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
             /*2024-8-30 14:16:00调试修改时隙长度为6*/
        case DATA_RATE_5P3K:
        case DATA_RATE_12K:
        case DATA_RATE_18K:
        case DATA_RATE_36K:
        case 14:
        	slotLenth = 6;
        	break;
        case 16:
            slotLenth = 12;
             break;
        case DATA_RATE_ZHUOJIAN_8:
        case DATA_RATE_ZHUOJIAN_9:
            slotLenth = 1;
             break;
        default:
            slotLenth = 2;
            break;
    }
    
    switch(test_waveMode)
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
        case DATA_RATE_ZHUOJIAN_8:
        case DATA_RATE_ZHUOJIAN_9:
        	g_recWorkMode = 5;
            break;
		case 16:
			g_recWorkMode = 6;
			break;
		case 14:
			g_recWorkMode = 7;
			break;
        default:
        	g_recWorkMode = 0;
            break;
    }
    
    return 0;
}

/*
	pl 通道A 接收数据解析
*/
void datalinkRecvTask()
{
	int ret, i;
	unsigned short frameLen, CRCtemp;
    TimeGap_t tmpSlotInfo;
    RecvMsg_Res_t *framePtr;  
	while(1)
	{		
		memset(MACRecvbuf, 0, MAX_MALLOC_LEN);
		ret = msgQReceive(dataLinkRecvMsgQ, MACRecvbuf, MAX_MALLOC_LEN, WAIT_FOREVER);
		
		if (ret == ERROR)
		{
			//DebugQueue_MACRecvMsgQ_Recv_err++;
			continue;
		}	
		
		if(datalinkRecvs == 1) {
	        logMsg("datalinkRecvTask\n",1,2,3,4,5,6);
	        for(int i = MACRecvs;i < 100*MACRecvs;i++)
	        logMsg("MACRecvbuf:%d\n",MACRecvbuf[i],2,3,4,5,6);
	        
		}
		if(real_recv_flag == 1){
			DataCheckNum = recvSCDataCheck_High_Hop_64K();
		}else if(real_recv_flag == 3){
			DataCheckNum = recvSCDataCheck_High_Hop_128K();
		}else if(real_recv_flag == 17){
			DataCheckNum = recvSCDataCheck_High_Hop_256K();
		}else
			continue;
//		logMsg("Data error number is %d\r\n",DataCheckNum,2,3,4,5,6);
		if(DataCheckNum != 0){
			errorPackNum++;
		}
	}
}

void recvPackShow(void) 
{
	discardPack = sendPackCnt - semRecvCnt ;
	taskDelay(2);
	printf("Total send      Pack:%d\r\n",sendPackCnt);
	printf("Total recv      Pack:%d\r\n",semRecvCnt);
	printf("Total discard   Pack:%d\r\n",discardPack);
	printf("Total error     Pack:%d\r\n",errorPackNum);

}

void clearPackShow(void) 
{
	sendPackCnt     = 0;
	semRecvCnt      = 0;
	errorPackNum    = 0;
	discardPack     = 0;
	DataCheckNum    = 0;
}

void recvMsgResShow(RecvMsg_Res_t *ptr)
{
	int i;
    int len;
    int speed = ptr->recvMsgFeat.speed;
    
    printf("speed 			0x%x\n",ptr->recvMsgFeat.speed); 
    printf("shiyuan 		0x%x\n",ptr->recvMsgFeat.shiyuan);
    printf("shizhen 		0x%x\n",ptr->recvMsgFeat.shizhen);
    printf("shixi 			0x%x\n",ptr->recvMsgFeat.shixi);
    printf("fenzu 			0x%x\n",ptr->recvMsgFeat.fenzu);
    printf("antRoughSyncPeak 	0x%x\n",ptr->antRoughSyncPeak);
    printf("antFreqShiftTime 	0x%x\n",ptr->antFreqShiftTime);
    printf("antFineSync 		0x%x\n",ptr->antFineSync);

    printf("antTOA 				0x%x\n",ptr->antTOA);
    printf("antTOAFrontPeak 	0x%x\n",ptr->antTOAFrontPeak);
    printf("antTOAPeak 					0x%x\n",ptr->antTOAPeak);
    printf("antTOARearPeak 				0x%x\n",ptr->antTOARearPeak);
    printf("antPowerSqrt 				0x%x\n",ptr->encodeFinished);
    printf("antAllDataPilotFreq 		0x%x\n",ptr->FpgaV7WordFlag);

	if(speed == 1)
	{
		len = (189+3)/4;
	}
	else if(speed == 2)
	{
		len = (378+3)/4;
	}
	else if(speed == 3)
	{
		len = (756+3)/4;
	}
	else if(speed == 4)
	{
		len = (1512+3)/4;
	}
	else if(speed == 5)
	{
		len = (3024+3)/4;
	}
	else if(speed == 7)
	{
		len = (126+3)/4;
	}
	else if(speed == 8)
	{
		len = (189+3)/4;
	}
	else if(speed == 9)
	{
		len = (378+3)/4;
	}
	else
		len = (378+3)/4;
	for(i = 0; i < 4; i++)
	{
		printf("0x%08x ",ptr->recvData[i]);
		if(((i+1)%8)==0)
			printf("\n");
	}
	printf("\n");  
}

int int_pldriver_work()
{
    semWritePL = semBCreate(SEM_Q_PRIORITY, SEM_FULL);
    semRecv = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
    testsemRecv = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
    
    vx_FGicPs_Set_PrioTrigType(61, 120, 3);
    intConnect((VOIDFUNCPTR *) IVEC_TO_INUM(61), int_isr_slot, 0);
    intEnable(IVEC_TO_INUM(61));
    
    /*远程开关机中断*/
    vx_FGicPs_Set_PrioTrigType(85, 126, 3);
    intConnect((VOIDFUNCPTR *) IVEC_TO_INUM(85), openCloseInterrupt, 0);
    intEnable(IVEC_TO_INUM(85));
    
    /*2024-9-5 检测光纤链路通断中断*/
    vx_FGicPs_Set_PrioTrigType(86, 126, 3);
    intConnect((VOIDFUNCPTR *) IVEC_TO_INUM(86), FiberOCAutoInt, 0);
    intEnable(IVEC_TO_INUM(86));
    
//    TODIntInit();
    dataLinkRecvMsgQ = msgQCreate(MAXMSGNUM, MAX_READ_PL_BUF_LEN, MSG_Q_FIFO);
    freqPowerRecvMsgQ = msgQCreate(MAXMSGNUM, MAX_READ_PL_BUF_LEN, MSG_Q_FIFO);

    taskSpawn("datalinkRecvCtrl", 120, 0, 0x40000, (FUNCPTR)datalinkRecvTask, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    taskSpawn("readMsgTask", 105, 0, 0x40000, (FUNCPTR) readMsgTask, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    taskSpawn("testReadMsgTask", 100, 0, 0x40000, (FUNCPTR)test_slotParaTask , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    taskSpawn("FreqMonitorCheck", 100, 0, 0x40000, (FUNCPTR)FreqMonitorCheck , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

    return 0;
}

/*
收发数据校验
*/
unsigned int recvSCDataCheck_High_Hop_64K(void) 
{
	unsigned int i;
	unsigned int j;
	
	unsigned char uc_CheckRestPerWord = 0;
	unsigned int  uw_CheckWrongBit    = 0;
	unsigned int  uw_CheckNumber      = 0;
	uw_CheckNumber      = 0;
	for(i=0;i<sizeof(g_uca_High_Hop_64K_SCData);i++)
	{
		uc_CheckRestPerWord = 0;
		uc_CheckRestPerWord = MACRecvbuf[i+580] ^ g_uca_High_Hop_64K_SCData[i];
		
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

unsigned int recvSCDataCheck_High_Hop_128K(void) 
{
	unsigned int i;
	unsigned int j;
	
	unsigned char uc_CheckRestPerWord = 0;
	unsigned int  uw_CheckWrongBit    = 0;
	unsigned int  uw_CheckNumber      = 0;
	uw_CheckNumber      = 0;
    
	for(i=0;i<sizeof(g_uca_High_Fix_128K_SCData);i++)
	{
		uc_CheckRestPerWord = 0;
		uc_CheckRestPerWord = MACRecvbuf[i+580] ^ g_uca_High_Fix_128K_SCData[i];
		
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
unsigned int recvSCDataCheck_High_Hop_256K(void) 
{
	unsigned int i;
	unsigned int j;
	
	unsigned char uc_CheckRestPerWord = 0;
	unsigned int  uw_CheckWrongBit    = 0;
	unsigned int  uw_CheckNumber      = 0;
	uw_CheckNumber      = 0;
    
	for(i=0;i<sizeof(g_uca_High_Hop_256K_SCData);i++)
	{
		uc_CheckRestPerWord = 0;
		uc_CheckRestPerWord = MACRecvbuf[i+580] ^ g_uca_High_Hop_256K_SCData[i];
		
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

/*

TOD 中断读取测试
*/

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
    if(TodTimeShow == 1){
        logMsg("%d-%d-%d-%d-%d-%d\r\n",year,mon,day,hour,mins,sec);
    }
//    TOD_95_0[0] = (year << 16) | ( mon);
//    TOD_95_0[1] = day << 16;
    
}

void isr_TODFromPL()
{
	readTODFromFiber();		
}

void isr_setTOD2PL()
{
//	testSendNetTime();
	SendNetTimeCnt++;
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

void testSendNetTime()
{
	memset(&sendNetTime,0,sizeof(sendNetTime));
	sendNetTime.second  =  sec  ;
	sendNetTime.minitus =  mins ;
	sendNetTime.hour    =  hour  ;
	sendNetTime.day     =  day  ;
	sendNetTime.month   =  mon ;
	sendNetTime.year    =  year ;
	if(NetTimeSwitch == 1){
		printf("%d-%d-%d-%d-%d-%d",sendNetTime.year,sendNetTime.month,sendNetTime.day,sendNetTime.hour,sendNetTime.minitus,sendNetTime.second);
	}

	writeMsg(PS2PL_DATETIME_SET_CH, (int*)&sendNetTime, sizeof(sendNetTime));
}
void setNetTime(unsigned int sec1,unsigned int mins1,unsigned int hour1,unsigned int day1,unsigned int mon1,unsigned int year1)
{
	memset(&sendNetTime,0,sizeof(sendNetTime));
	sec  	 =  sec1  ;
	mins	 =  mins1 ;
	hour     =  hour1  ;
	day      =  day1  ;
	mon      =  mon1 ;
	year     =  year1 ;
	if(NetTimeSwitch == 0){
		printf("%d-%d-%d-%d-%d-%d",year,mon,day,hour,mins,sec);
	}
}

void printFreqPower(unsigned int flag)
{
	unsigned int i = 0;
	if(flag == 10){
		for(i = 0;i < FREQMONITORLEN;){
			printf("FreqPower%d:%d %d %d %d %d %d %d %d %d %d\n",i,freqPowerTable[i],freqPowerTable[i+1],freqPowerTable[i+2],freqPowerTable[i+3],freqPowerTable[i+4],freqPowerTable[i+5],freqPowerTable[i+6],freqPowerTable[i+7],freqPowerTable[i+8],freqPowerTable[i+9]);
			i += 10;
		}
	}else if(flag == 16){
		for(i = 0;i < FREQMONITORLEN;){
			printf("FreqPower%d:%x %x %x %x %x %x %x %x %x %x\n",i,freqPowerTable[i],freqPowerTable[i+1],freqPowerTable[i+2],freqPowerTable[i+3],freqPowerTable[i+4],freqPowerTable[i+5],freqPowerTable[i+6],freqPowerTable[i+7],freqPowerTable[i+8],freqPowerTable[i+9]);
			i += 10;
		}
	}
}

int readFreqMonitorTable(char *filename,unsigned int *fbuf,int len)
{
	FILE *fp;
	int i = 0;
	int j = 0;
	unsigned int data = 0;
	char sLine[1024];
	if (NULL == (fp = fopen(filename, "r"))) {
		perror("fopen");
		return -1;
	}
	while ((NULL != fgets(sLine, 1024, fp))&&(i < len)) {
		data = 0;
		for(j = 0; j < 10; j++)
		{
			data = data + ((sLine[j] - 48) << (9 - j));
		}
		*(fbuf + i) = data;
		i++;
		
	}
	fclose(fp);
	return 0;
}
unsigned int FreqMonitorBuf[1772];
unsigned int FreqMonitoRefBuf[1771];
unsigned int FreqMonitoTmpBuf[1771];
unsigned int FreqMonitorCnt  = 0;
unsigned int FreqMonitorBitSel = 0;
unsigned int debug_freq_monitor = 1;	//控是否比较
unsigned char  freqSpectrumData[16384] = {0};
unsigned int   disturbFreqNum = 0;
unsigned char  compareFreqMonitor[1772] = {0}; 
unsigned char  FreqMonitorFileData[1772] = {0};
unsigned char  realDisturbNum  = 0;
void readFreqMonitor()
{
	int tempdata = 0;
	unsigned int i = 0;
	
	memset(FreqMonitorBuf,0,sizeof(FreqMonitorBuf));
	memset(FreqMonitoRefBuf,0,sizeof(FreqMonitoRefBuf));
	memset(FreqMonitoTmpBuf,0,sizeof(FreqMonitoTmpBuf));
	
	tempdata = readFreqMonitorTable("/mmc0:1/FreqMonitorData.txt",FreqMonitorBuf,1772);
	if(tempdata < 0){
		printf("readFreqMonitorBuf open Error\n");
	}
	FreqMonitorCnt = FreqMonitorBuf[0];
	if(FreqMonitorCnt > 32){
		printf("FreqMonitorTable First Line is error\n");
	}
	memcpy(FreqMonitoTmpBuf,(FreqMonitorBuf+1),sizeof(FreqMonitoTmpBuf));
	
	return;
}
int readFreqMonitorInit()
{
	int ret;
	ret = taskSpawn("readFreqMonitor",120,0,0x400000,(FUNCPTR)readFreqMonitor,0,0,0,0,0,0,0,0,0,0);
	printf("readFreqMonitor is ok\r\n");
	return 0;
}
void FreqMonitorTableCal(unsigned int FreqMonitorBit)
{
	int i,j;
	unsigned short len;
	unsigned short crc;
	
	memset(radioFreqMonitor,0,sizeof(radioFreqMonitor));
	memset(FreqMonitoRefBuf,0,sizeof(FreqMonitoTmpBuf));
	for(i = 0;i < sizeof(FreqMonitoRefBuf)/sizeof(int);i++){
		FreqMonitoRefBuf[i] = ((FreqMonitoTmpBuf[i] >> FreqMonitorBit) & 0x01);
//		radioFreqMonitor[i] = (unsigned char )FreqMonitoRefBuf[i];
	}
	for(j = 0; j < 1771; j++)
	{
		i = j/8;
		radioFreqMonitor[i] = radioFreqMonitor[i] + (unsigned char )((freqPowerTable[j] & 0x01) << (j%8));
	}
	len = 1024;
	crc = crc16_check(radioFreqMonitor,(unsigned short )(len - 2));
	radioFreqMonitor[len - 1] = (crc >> 8) & 0xFF;
	radioFreqMonitor[len - 2] = crc & 0xFF;
}

void FreqMonitorProc(unsigned int FreqMonitorBit)
{
	int i,j;
	unsigned short len;
	unsigned short crc;
	
	memset(radioFreqMonitor,0,sizeof(radioFreqMonitor));
	memset(FreqMonitorFileData,0,sizeof(FreqMonitorFileData));
	for(i = 0;i < 1771;i++)
	{
		FreqMonitorFileData[i+1] = ((FreqMonitoTmpBuf[i] >> FreqMonitorBit) & 0x01);
	}
	for(j = 0; j < 1771; j++)
	{
		i = j/8;
		radioFreqMonitor[i] = radioFreqMonitor[i] + (unsigned char )((compareFreqMonitor[j+1] & 0x01) << (j%8));
	}
	len = 1024;
	crc = crc16_check(radioFreqMonitor,(unsigned short )(len - 2));
	radioFreqMonitor[len - 1] = (crc >> 8) & 0xFF;
	radioFreqMonitor[len - 2] = crc & 0xFF;
}


void FreqMonitorCheck()
{
	unsigned int freq_power_recv[FREQMONITORLEN] = {0};
	
	while(1)
	{
		memset(freq_power_recv,0,sizeof(freq_power_recv));
		msgQReceive(freqPowerRecvMsgQ, freq_power_recv, MAX_MALLOC_LEN, WAIT_FOREVER);
		for(int i = 0;i < 512;i++)
		{
			for(int j= 0;j < 32;j++)
			{
				freqSpectrumData[i * 32 + j] = ((freqPowerTable[i] >> j) & 0x01);  		//取出512 32bit的数据
			}
		}
		memset(compareFreqMonitor,0,sizeof(compareFreqMonitor));
		for(int i = 0;i < 16384;i++)
		{	
			if((i % 8) == 1)											//起始108M,间隔200K			
			{
				if(i <= 3)
				{
					for(int j = i - 4 ;j < i + 5;j++)
					{
						if(j < 0)
						{
							if(freqSpectrumData[16384 + j] == 1)
							{
								disturbFreqNum++;
							}
						}
						else
						{
							if(freqSpectrumData[j] == 1)
							{
								disturbFreqNum++;
							}
						}	
					}
					if(disturbFreqNum >= 5)
					{
						printf("freqMonitor:%0.3fM disturb\n",((float)(i - 1)/(float)40)+108);
						compareFreqMonitor[i/8+1]++;
						disturbFreqNum = 0;
					}
					else
					{
						disturbFreqNum = 0;
					}
				}
				if(((i >= 4)&&(i <= 2636)) || ((i >= 4685)&&(i <= 16120)))
				{
					for(int j = i - 4;j < i + 5;j++)
					{
						if(freqSpectrumData[j] == 1)
						{
							disturbFreqNum++;
						}
					}
					if(disturbFreqNum >= 5)
					{
						printf("freqMonitor:%0.3fM disturb\n",((float)(i - 1)/(float)40) + 108);
						if(i <= 2636)
						{
							compareFreqMonitor[i/8+1]++;
						}
						else
						{
							compareFreqMonitor[i/8+1-255]++;    //[i/8+1-256]
						}
						disturbFreqNum = 0;
					}
					else
					{
						disturbFreqNum = 0;
					}
				}
				if((i >= 2637) && (i<= 2640))
				{
					for(int j = i-4;j < i+5;j++)
					{
						if(j <= 2640)
						{
							if(freqSpectrumData[j] == 1)
							{
								disturbFreqNum++;
							}
						}
						else
						{
							if(freqSpectrumData[j+2040] == 1)
							{
								disturbFreqNum++;
							}
						}
					}
					if(disturbFreqNum >= 5)
					{
						printf("freqMonitor:%0.3fM disturb\n",((float)(i - 1)/(float)40) + 108);
						compareFreqMonitor[i/8+1]++;
						disturbFreqNum = 0;
					}
					else
					{
						disturbFreqNum = 0;
					}
				}
				if((i >= 4681) && (i <= 4684))
				{
					for(int j = i-4;j < i+5;j++)
					{
						if((j) >= 4681)
						{
							if(freqSpectrumData[j] == 1)
							{
								disturbFreqNum++;
							}
						}
						else
						{
							if(freqSpectrumData[j-2040] == 1)
							{
								disturbFreqNum++;
							}
						}
					}
					if(disturbFreqNum >= 5)
					{
						printf("freqMonitor:%0.3fM disturb\n",((float)(i - 1)/(float)40) + 108);
						compareFreqMonitor[i/8+1-255]++;								//用于与频谱检测文件做对比,关系与其对应
						disturbFreqNum = 0;
					}
					else
					{
						disturbFreqNum = 0;
					}
				}
			}
			else
			{
				;
			}
		}
		if((FreqMonitorCnt > 0) && (FreqMonitorCnt < 32))
		{
			FreqMonitorProc(FreqMonitorBitSel);
			if(debug_freq_monitor == 1)
			{
				for(int i = 1; i< sizeof(compareFreqMonitor);i++)
				{
					if(compareFreqMonitor[i] != FreqMonitorFileData[i])
					{
						realDisturbNum++;
						printf("disturb positon:%d\n",i);
					}
					else
					{
						;
					}
				}
				if(realDisturbNum == 0)
				{
					fiberSendRadioState(FIBER_DOWN_FREQ);
				}
				else
				{
					realDisturbNum = 0;
				}
			}
		}
		else
		{
			printf("FreqMonitorTable First Line is error\n");
		}	
	}
}
void compareFreqMonitorShow()
{
	for(int i = 1;i < 1772;i++)
	{
		if(compareFreqMonitor[i] != 0)
		{
			printf("%d:%d\n,",i,compareFreqMonitor[i]);
		}
	}
	for(int i = 1;i < 1772;i++)
	{
		if(FreqMonitorFileData[i] != 0)
		{
			printf("%d:%d,\n",i,FreqMonitorFileData[i]);
		}
	}
}
void testinitarr()
{
	for(int i =0;i < 2052;i++)
	{
		radioFreqMonitor[i] = i;
	}
}
