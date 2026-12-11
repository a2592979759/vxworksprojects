/*
 * Copyright(C) 2023 中兵通信科技股份有限公司软件部. All rights reserved.
 */ 
/* 
 * 	mac.c
 * 	
 *    Author: geweiwei 2023-09-01
 *
 *    describe: 处理PL上报的物理帧数据
 *          1. 物理层发参数和数据处理
 *          2. 物理层收参数
 *    		
 */
#include <taskLib.h>
#include <semLib.h>
#include <msgQLib.h>
#include "mac.h"
#include "pldriver.h"
#include "pn_calc.h"
#include "FiberRecv.h"
#include "crc.h"
#include "common_allfile.h"
#include "autoTest.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#ifdef DEBUG_SMALL_PS2PL
unsigned int test_0806_show = 1;
static unsigned char dataRecvBuf[MAX_FRAME_LEN];    /* 接收数据缓存 */
static unsigned char audioRecvBuf[MAX_FRAME_LEN];   /* 接收话音缓存表 */

static unsigned char dataRecvTaskBuf[MAX_MALLOC_LEN];

static unsigned int powerSwitch = 1;
static unsigned int filterSwitch = 1;


volatile FreqMode_t g_freqMode = FREQ_MODE_HLC;
volatile WorkMode_t g_workMode;
unsigned int g_recWorkMode = 0; 					/* 收 工作模式*/

extern volatile uint32_t g_slotSeq;
unsigned int HLCfreqCode = 401; 					/* 设置全局变量方便调试 */

TASK_ID DataRecv_TaskID;

SendParaData_ChanA_t g_sendParaData; 				 /* 结构体有20000Byte，用全局变量表示 */
unsigned char setWaveMode = 0;
unsigned int debug_freqCodeStart =7681;
unsigned int debug_freqCodeStep = 0;
unsigned int o_freq_monitor_set = 0;					//控制频谱监测上报
unsigned int QD_reboot = 0;								//控制前端重启
unsigned int send_dly_data = 0;



/*2024-9-20 14档接收各跳bit数与接收各跳周期数的计算*/
#define RECVBITNUMPRINT	1
#define TOTALHOPNUM    90U
#define SYNCHEADNUM    20U
#define DATAHOPNUM     70U
#define SYNCHEADELEM   184U
#define DATAHOPELEM    184U
int g_32_randomNum_arr[TOTALHOPNUM] 	   = {0};   			//前20用于同步头,后70用于数据跳
int g_32_randomNumAdjust_arr[TOTALHOPNUM]  = {0};	
unsigned int headTailFlag[TOTALHOPNUM] 	   = {0};				//前跳为0(+2L)，后跳为1(-2L);
unsigned int recvBitNum[TOTALHOPNUM]  	   = {0};
unsigned int recvPeriodNum[TOTALHOPNUM]    = {0};
unsigned int randomSyncHeadU0			   =   0;
unsigned int randomDataHopU0			   =   0;
unsigned int bitNumberSwitch = 0;
unsigned int bitNumberRandSwitch = 0;
unsigned int headTailFlagTest[TOTALHOPNUM] = {0,0,1,1,1,0,1,1,0,0,0,1,0,1,0,1,0,0,1,1,1,1,0,0,0,1,0,1,0,1,0,0,0,1,1,0,1,1,1,1,0,1,1,0,1,0,0,1,1,1,0,1,1,0,0,0,1,0,1,0,1,0,1,1,1,0,0,0,1,0,1,1,1,0,0,0,1,0,1,1,1,0,0,0,1,0,1,0,0,0};
unsigned int recvBitNumTest[TOTALHOPNUM]   = {152,200,104,128,216,152,120,192,264,112,152,232,240,256,176,168,248,136,216,216,152,224,152,192,200,104,168,168,104,160,168,256,256,176,240,200,128,216,120,168,264,112,136,208,128,112,152,256,264,208,160,208,256,128,120,200,112,192,216,224,264,176,160,168,144,224,144,136,200,208,192,224,144,144,152,240,216,112,232,160,176,248,160,208,200,216,248,232,240,104};
void recvBitAndPeriodNum()
{
	/*1、预设每跳的前后跳标识,2024-9-21,怎么区分前后跳为同一组？暂时默认为前后跳的值相等*/
	for(int i = 0;i < SYNCHEADNUM;i++)
	{
		if(i % 2 == 0)				//同步头偶数跳为前跳，奇数跳为后跳,具体一组前后跳怎么对应在第3步确定。
		{
			headTailFlag[i] = 0;
		}
		else
		{
			headTailFlag[i] = 1;
		}	
	}
	for(int i = SYNCHEADNUM;i < TOTALHOPNUM;i++)
	{
		if(i % 2 == 0)				//数据跳偶数跳为后跳，奇数跳为前跳
		{
			headTailFlag[i] = 1;
		}
		else
		{
			headTailFlag[i] = 0;
		}	
	}
	/*2、设好随机数种子，计算出随机L取值区间为[-40,+40],并同步计算出2L*/
//	srand(time(NULL));
	srand(TOD_95_0[0]);
#if 1
	/*90值均随机*/
	for(int i = 0;i < TOTALHOPNUM;i++)
	{
		g_32_randomNum_arr[i]       = rand() % 81;
		g_32_randomNumAdjust_arr[i] = g_32_randomNum_arr[i] - 40;				//得到随机的+-40
		g_32_randomNumAdjust_arr[i]*= 2;	
	}
#else
	/*前45与后45值一致*/
	for(int i = 0;i < (TOTALHOPNUM/2);i++)
	{
		g_32_randomNum_arr[i] = rand() % 71;
		g_32_randomNumAdjust_arr[i] = g_32_randomNum_arr[i] - 35;				
		g_32_randomNumAdjust_arr[i]*= 2;	
//		printf("g_32_randomNumAdjust_arr:%d\n",g_32_randomNumAdjust_arr[i]);   
	}
	for(int i = (TOTALHOPNUM/45);i < TOTALHOPNUM;i++)
	{
		g_32_randomNumAdjust_arr[i] = g_32_randomNumAdjust_arr[i-(TOTALHOPNUM/2)];
	}
#endif
	/*3、依据[31]的前后跳标识计算[30:0]的接收bit数(实际),数据结构中的接收bit数应该为两者拼接*/
	if(bitNumberRandSwitch == 1)
	{
		for(int i = 0;i < SYNCHEADNUM;i++)
		{
			if(headTailFlag[i] == 0)													//确保下标0为0
			{
				recvBitNum[i] = SYNCHEADELEM + g_32_randomNumAdjust_arr[i];				//前一跳和后一跳为同一组
			}
			else
			{
				recvBitNum[i] = SYNCHEADELEM - g_32_randomNumAdjust_arr[i-1];
			}
		}
		for(int i = SYNCHEADNUM;i < TOTALHOPNUM;i++)
		{
			if(headTailFlag[i] == 1)												    //确保下标0为1
			{
				recvBitNum[i] = DATAHOPELEM + g_32_randomNumAdjust_arr[i];
			}
			else
			{
				recvBitNum[i] = DATAHOPELEM - g_32_randomNumAdjust_arr[i-1];
			}
		}
	}
	else
	{
		for(int i = 0;i < TOTALHOPNUM;i++)
		{
			headTailFlag[i] = headTailFlagTest[i];
			recvBitNum[i]   = recvBitNumTest[i];
		}
	}
	/*4、依据接收各跳bit数计算接收各跳周期数*/
	for(int i = 0;i < SYNCHEADNUM;i++)
	{
		recvPeriodNum[i] = (40 + (recvBitNum[i]) * 2.5)*102.4 + randomSyncHeadU0;
	}
	for(int i = SYNCHEADNUM;i < TOTALHOPNUM;i++)
	{
		recvPeriodNum[i] = (40 + (recvBitNum[i] ) * 2.5)*102.4 + randomDataHopU0;
	}
	/*5、将预设每跳的前后跳标识与接收bit数(实际)按[31]与[30:0]进行拼接*/
#if 0
	RecvPara_ChanA_t *recvPara_ChanA;
	for(int i = 0;i < TOTALHOPNUM;i++)
	{
		recvPara_ChanA->recvHopBitNum[i] 	= (((headTailFlag[i] & 0x01) << 31) | (recvBitNum[i] & 0x7fffffff));
		recvPara_ChanA->recvHopPeriodNum[i] = recvPeriodNum[i];
	}

#endif
	/*6、打印查看,数据验证*/
	/*TODO:0、验证的前置条件:单套端机即可。验证完成状态,完成todo,第三步验证仔细查看并想一种方法直观验证。后续封装*/
	/*TODO:1、验证由tod[0]得到的随机,前端与主机是否一致*/
#if RECVBITNUMPRINT
	if(bitNumberSwitch > 0)
	{
		for(int i = 0;i < TOTALHOPNUM;)
		{
			printf("randomNum:%d %d %d %d %d\n",g_32_randomNumAdjust_arr[i+0],g_32_randomNumAdjust_arr[i+1],g_32_randomNumAdjust_arr[i+2],g_32_randomNumAdjust_arr[i+3],g_32_randomNumAdjust_arr[i+4]);
			printf("recvBitNum:%d %d %d %d %d\n",recvBitNum[i+0],recvBitNum[i+1],recvBitNum[i+2],recvBitNum[i+3],recvBitNum[i+4]);
			printf("recvPeriodNum:%d %d %d %d %d\n",recvPeriodNum[i+0],recvPeriodNum[i+1],recvPeriodNum[i+2],recvPeriodNum[i+3],recvPeriodNum[i+4]);
			if(i % 5 == 0)
			{
				printf("*****\n");
			}
			i += 5;
		}
		bitNumberSwitch--;
	}
#endif
	return;
}

/*xxx:2024-9-24 依据14档的bit数目计算总的14档pn*/
#define MAXBITNUMBER   264U
#define PNBITHEADMAX   (SYNCHEADNUM * MAXBITNUMBER)
unsigned char PN_bit_head[PNBITHEADMAX] = {0};			

void totalPNSpeed14()
{
	unsigned int check_PN_bit_cnt[SYNCHEADNUM] = {0};
	for(int i = 0;i < SYNCHEADNUM;i++)
	{
		if(headTailFlag[i] == 0)							//前跳
		{
			for(int j = 0;j < recvBitNum[i];j++)
			{
				PN_bit_head[i*MAXBITNUMBER+j] = zj_sync_bit_14[j];
			}
			for(int j = recvBitNum[i];j < MAXBITNUMBER;j++)
			{
				PN_bit_head[i*MAXBITNUMBER+j] = 0;
			}
		}
		else
		{
			for(int j = 0;j < recvBitNum[i];j++)
			{
				PN_bit_head[i*MAXBITNUMBER+j] = zj_sync_bit_14[(368-recvBitNum[i])+j];
			}
			for(int j = recvBitNum[i];j < MAXBITNUMBER;j++)
			{
				PN_bit_head[i*MAXBITNUMBER+j] = 0;
			}
		}

	}
	/*TODO:2、验证由经过拼接得到的值是否一致*/
#if RECVBITNUMPRINT
	if(bitNumberSwitch > 0)
	{
		for(int i = 0;i < SYNCHEADNUM;i++)
		{
			for(int j = 0;j < recvBitNum[i];j++)
			{
				if(PN_bit_head[i*MAXBITNUMBER+j] != zj_sync_bit_14[j])
				{
					check_PN_bit_cnt[i]++;
				}
			}
			if(check_PN_bit_cnt[i] != 0)
			{
				printf("errorPNbitNumber:%d\n",i);
			}
			else
			{
				printf("PNbitNumberRight\n");
			}
		}
		bitNumberSwitch--;
	}
#endif
	return;
}
int syncAndPilotSrc = 1;
/**
 * author ：lqq
 * 功能：转换PN格式
 **/
void testDataChange(unsigned int *pointer1,unsigned int len,unsigned int *pointer2)
{
	int j = 0;
	unsigned int retlen = 0;
	unsigned int temp11 = 0;
	unsigned int temp10 = 0;
	unsigned int temp9  = 0;
	unsigned int temp8  = 0;
	unsigned int temp7  = 0;
	unsigned int temp6  = 0;
	unsigned int temp5  = 0;
	unsigned int temp4  = 0;
	unsigned int temp3  = 0;
	unsigned int temp2  = 0;
	unsigned int temp1  = 0;
	unsigned int temparray[400] = {0};
	memset(temparray,0,sizeof(temparray));
	
	if(len == 50){
		retlen = 35;
	}else if(len == 24){
		retlen = 17;
	}

	for(int i = 0;i < len - 1;i++){
		temp11 = (((*(pointer1 + i)) >> 28)   & 0x0f);
		temp10 = (((*(pointer1 + i)) >> 24)   & 0x0f);
		temp9  = (((*(pointer1 + i)) >> 20)   & 0x0f);
		temp8  = (((*(pointer1 + i)) >> 16)   & 0x0f);
		temp7  = (((*(pointer1 + i)) >> 12)   & 0x0f);
		temp6  = (((*(pointer1 + i)) >>  8)   & 0x0f);
		temp5  = (((*(pointer1 + i)) >>  4)   & 0x0f);
		temp4  = (((*(pointer1 + i)) >>  0)   & 0x0f);
		temp3  = (((*(pointer1 + i + 1)) >> 28)  & 0x0f);
		temp2  = (((*(pointer1 + i + 1)) >> 24)  & 0x0f);
		temp1  = (((*(pointer1 + i + 1)) >> 20)  & 0x0f);
		i++;
		temparray[j++] = temp11;
		temparray[j++] = temp10;
		temparray[j++] = temp9;
		temparray[j++] = temp8;
		temparray[j++] = temp7;
		temparray[j++] = temp6;
		temparray[j++] = temp5;
		temparray[j++] = temp4;
		temparray[j++] = temp3;
		temparray[j++] = temp2;
		temparray[j++] = temp1;
	}
	j = 0;
	for(int i = 0;i < retlen ;i++){
			*(pointer2 + i) = (temparray[j + 0] << 28)|(temparray[j + 1] << 24)|(temparray[j + 2] << 20)|
							  (temparray[j + 3] << 16)|(temparray[j + 4] << 12)|(temparray[j + 5] << 8 )|
							  (temparray[j + 6] << 4) |(temparray[j + 7] << 0 );
			j += 8;
	}
}
/***************************************************************
 * 函数名：rate2Len
 * 输入：nRate--传输速率
 * 输出：无
 * 返回值：传输长度
 * 描述：根据传输速率获取该速率下的传输长度
 ***************************************************************/
unsigned short rate2LenCrc(unsigned char nRate)
{
    unsigned short len;
    switch(nRate)
    {
    case DATA_RATE_64K:
        len = DATA_LEN_64K_CRC;
        break;
    case DATA_RATE_128K:
        len = DATA_LEN_128K_CRC;
        break;
    case DATA_RATE_256K:
        len = DATA_LEN_256K_CRC;
        break;
    case DATA_RATE_512K:
        len = DATA_LEN_512K_CRC;
        break;
    case DATA_RATE_1024K:
        len = DATA_LEN_1024K_CRC;
        break;
    case DATA_RATE_2048K:
        len = DATA_LEN_2048K_CRC;
        break;
    case DATA_RATE_4096K:
        len = DATA_LEN_4096K_CRC;
        break;
        
    case ZHUOJIAN_RATE_8:
        len = ZHUOJIAN_LEN_RATE_8_CRC;
        break;
    case ZHUOJIAN_RATE_9:
        len = ZHUOJIAN_LEN_RATE_9_CRC;
        break;
        
    case DATA_RATE_5P3K:
        len = DATA_LEN_5P3K_CRC;
        break;
    case DATA_RATE_12K:
        len = DATA_LEN_12K_CRC;
        break;
    case DATA_RATE_18K:
        len = DATA_LEN_18K_CRC;
        break;
    case DATA_RATE_36K:
        len = DATA_LEN_36K_CRC;
        break;
    case DATA_RATE_14:
    	len = DATA_LEN_SPEED_14;
    	break;
    case KJ1P5_DATA_RATE_128K:
        len = KJ1P5_DATA_LEN_128K_CRC;
        break;
    case VOICE_RATE_16:
        len = VOICE_RATE_DATA_LEN_16;
        break; 
    case KJ1P5_DATA_RATE_FIX_128K:
        len = KJ1P5_DATA_LEN_FIX_128K_CRC;
        break;
    case KJ1P5_DATA_RATE_FIX_256K:
        len = KJ1P5_DATA_LEN_FIX_256K_CRC;
        break;
        
    default:
        len = 0;
        break;
    }
    return len;

}
#endif

unsigned int g_u32_PowerSwitch = 2;
unsigned int QD_OpenClose_State_Swi = 1; //开机缺省
unsigned int g_u32_chanPower = 3;    //功率等级
unsigned int g_u32_singleCarrier = 0; /*默认单载波输出关：0,单载波输出开:1*/
int setChannalPara(chanCtrlPara_t *ctrlPara, int R_T_Flag, int speed)
{
    ctrlPara->resv        = o_freq_monitor_set;					   //控制频谱监测上报
    ctrlPara->powerSwitch = powerSwitch & 0x01;
    ctrlPara->filterSwitch = filterSwitch & 0x01;
    ctrlPara->R_T_Status = R_T_Flag & 0x01;  					  /* 1 shou, 0 fa */
    ctrlPara->chanRate  = speed;
    ctrlPara->chanPower = g_u32_chanPower;									  //g_RadioPara.workPara.RF_Power;
    ctrlPara->chanWrkMd = g_freqMode;
    ctrlPara->waveMd    = setWaveMode;							 /* 1.5波形 */
    ctrlPara->typeRate  = 0;
    ctrlPara->N         = slotLenth;
    ctrlPara->resv1     = QD_reboot;						 					//控制前端重启
    if(g_u32_PowerSwitch == 1)
    {
        ctrlPara->resv2     = g_u32_PowerSwitch;								//远程开机指示
        g_u32_PowerSwitch   = 2;
        QD_OpenClose_State_Swi = 1;
    }
    else if(g_u32_PowerSwitch == 0)
    {
        ctrlPara->resv2     = g_u32_PowerSwitch;								//远程关机指示
        g_u32_PowerSwitch   = 2;
        QD_OpenClose_State_Swi = 1;
    }
    else
    {
    	ctrlPara->resv2     = g_u32_PowerSwitch;
    }
    ctrlPara->resv3     = g_u32_singleCarrier;     							/*单载波控制*/
    
    ctrlPara->resv4     = 0;
    return 0;
}

void Debug_PrintDataArr(char *Promt, uint8_t *buf, int len, int switchs)
{
    if (switchs)
    {
		printf("%s:, len:%d\n", Promt, len);
		for (int i = 0; i <  len; i++)
		{
			printf("%02x ", *(buf + i));
            if(i%20 == 19)printf("\r\n");
		}
		printf("\n");
	}
}
unsigned int Debug_FreqRatioSelect = 262144;
unsigned int cnt_pn_show  = 0;
unsigned int o_calib_delay = 0x40;
unsigned int insideSyncHopFlag = 0;     // 内同步跳频图案更新标识，1表示已更新
unsigned int insideSyncStat = 0;		//内同步状态指示，1表示已同步
unsigned int inOutSyncStat = 1;			//内外同步指示，1表示外同步
unsigned int syncStatFlagAll = 0;
unsigned int hopFactorSwitch = 0;
unsigned int SwitchOpen  =  0;
unsigned int slotSkewUs = 0;

void setRecvPara()
{
	int i, j, index;
	RecvPara_ChanA_t recvParaDataCmd;
	unsigned int Pilot_seq[48] = {0};
	unsigned int Syn_seq[384] = {0};
    unsigned int syncFreqTable[16];
    unsigned int FreqCode,HLC_delay;
    
	memset(&recvParaDataCmd,0,sizeof(recvParaDataCmd));
	
	recvParaDataCmd.calibDelay = o_calib_delay;
	/*同步状态指示*/
	syncStatFlagAll   =	   ((insideSyncHopFlag & 0x01) << 2) | ((insideSyncStat & 0x01) << 1) | (inOutSyncStat & 0x01);
	recvParaDataCmd.syncStatFlag =  syncStatFlagAll;
	recvParaDataCmd.syncThread[0] = (unsigned int)((double)(slotSkewUs * 1000) / (double)(9.765625));
    setChannalPara(&recvParaDataCmd.chanpara, CHANNEL_RECV, test_waveSpeed);					/* 1-收 0-发 */

    recvParaDataCmd.sendSlotLocation    = 0;													//发射时隙参考位置
    
	recvParaDataCmd.recvWorkMode        = g_recWorkMode;				    			//工作模式 0-（1~8档）1-（11~15档） 2-（16~18档）

    recvParaDataCmd.modulatPattern.modulatMode      = 0;									//调制模式

    for ( i = 0; i < 106; i++)
    {
        recvParaDataCmd.freqDelay[i]  = i;
    }
#if 0
    setRecvThreadPara(recvParaDataCmd.threadPara);
	SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_256K,recvParaDataCmd.syncBitSeq, recvParaDataCmd.pilotBitSeq);
#endif					
    for ( i = 0; i < 22; i++)
    {
        recvParaDataCmd.threadPara[i]  = i;
    }
    if(1 == hopFactorSwitch)
    {
    	for ( i = 0; i < 105; i++)
		{ 	
    		if(test_freqCode[i] >= 1)
    		{
    			recvParaDataCmd.hopCorrectFactor[i]  =  (unsigned int)( (512 / ((double)((double)(test_freqCode[i] - 1) / 40) + 108)) * (1  << 18)) ;	//(unsigned int)((512 /((double)((test_freqCode[i] - 1) / 40)) + 108 )* (1  << 18));
    		}   		
		}
    	for(i = 105; i < 128; i++)
    	{
    		recvParaDataCmd.hopCorrectFactor[i]  = (unsigned int)( (512 / ((double)((double)(test_freqCode[0] - 1) / 40) + 108)) * (1  << 18));					
    	}
		for ( i = 128; i < 233; i++)
		{
    		if(test_freqCode[i - 128] >= 1)
    		{
    			recvParaDataCmd.hopCorrectFactor[i]  = (unsigned int)((((double)((double)(test_freqCode[i - 128] - 1)/40) + 108 ) / 512) * (1  << 18));
    		}
		}
		for ( i = 233; i < 256; i++)
		{
			recvParaDataCmd.hopCorrectFactor[i]  = (unsigned int)( (512 / ((double)((double)(test_freqCode[0] - 1) / 40) + 108)) * (1  << 18));				
		}
		if(1 == SwitchOpen)
		{	
			SwitchOpen = 0;
			for(i = 0;i < 256; i++)
			{
				printf(" %d",recvParaDataCmd.hopCorrectFactor[i]);
				if((i % 8 == 0) && (i > 0))
				{
					printf("\n");
				}
			}
		}
    }
    else if(2 == hopFactorSwitch)
    {
    	for ( i = 0; i < 105; i++)
		{ 	
    		if(test_freqCode[i] > 1)
    		{
    			recvParaDataCmd.hopCorrectFactor[i]  = (unsigned int)((((double)(test_freqCode[i] - 1))/40 + 108 ) * 512 * 2) ;
    		}
		}
		for ( i = 105; i < 256; i++)
		{
			recvParaDataCmd.hopCorrectFactor[i]  = Debug_FreqRatioSelect;					//262144; //20231130 改为0 
		}
    }
    else
    {
    	for ( i = 0; i < 256; i++)
		{
			recvParaDataCmd.hopCorrectFactor[i]  = Debug_FreqRatioSelect;					//262144; //20231130 改为0 
		}
    }
    memcpy(recvParaDataCmd.freqCode,test_freqCode, 640);
    /* XXX:根据网号、TOD等参数，通过保密机计算跳频序列 */
    if(syncAndPilotSrc == 1)
    {
#if 0
		memset(recvParaDataCmd.syncBitSeq,0,sizeof(recvParaDataCmd.syncBitSeq));
		memset(recvParaDataCmd.pilotBitSeq,0,sizeof(recvParaDataCmd.pilotBitSeq));
#endif
        make_recPara_syncBitSeq(recvParaDataCmd.syncBitSeq);
        make_recvPara_pilotBitSeq(recvParaDataCmd.pilotBitSeq);
        overTurn32Bit(recvParaDataCmd.syncBitSeq, 384);
        overTurn32Bit(recvParaDataCmd.pilotBitSeq, 48);
        if(slot_flag_show == 1)
        {
        	slot_flag_show = 0;
        	for(int k = 0; k < 384;)
        	{
        		printf("syncBitSeq:%x %x %x %x %x %x %x %x\n",recvParaDataCmd.syncBitSeq[k],recvParaDataCmd.syncBitSeq[k+1],recvParaDataCmd.syncBitSeq[k+2],recvParaDataCmd.syncBitSeq[k+3],recvParaDataCmd.syncBitSeq[k+4],recvParaDataCmd.syncBitSeq[k+5],recvParaDataCmd.syncBitSeq[k+6],recvParaDataCmd.syncBitSeq[k+7]);
        		k += 8;
        	}
        	for(int k = 0;k < 48;)
        	{
        		printf("pilotBitSeq:%x %x %x %x %x %x %x %x\n",recvParaDataCmd.pilotBitSeq[k],recvParaDataCmd.pilotBitSeq[k+1],recvParaDataCmd.pilotBitSeq[k+2],recvParaDataCmd.pilotBitSeq[k+3],recvParaDataCmd.pilotBitSeq[k+4],recvParaDataCmd.pilotBitSeq[k+5],recvParaDataCmd.pilotBitSeq[k+6],recvParaDataCmd.pilotBitSeq[k+7]);
        		k += 8;
        	}
        }
        if(g_uw_zhuojian_switch == 1)
		{
            testFun_zj_sync_bit();
            recvParaDataCmd.syncBitSeq[232] = recvParaDataCmd.syncBitSeq[232] | zj_sync_bit_8_9_int[0];
            for(i = 0; i < 21; i++)
            {
            	recvParaDataCmd.syncBitSeq[233 + i] = zj_sync_bit_8_9_int[1 + i];
            }
            testFun_zj_pilot_bit();
            recvParaDataCmd.pilotBitSeq[25] = (recvParaDataCmd.pilotBitSeq[25] & 0x7) | zj_pilot_bit_8_9_int[0];
            for(i = 0; i < 3; i++)
            {
            	recvParaDataCmd.pilotBitSeq[26 + i] = zj_pilot_bit_8_9_int[i + 1];
            }
		}
        else
        {
            testFun_zj_sync_bit();
            recvParaDataCmd.syncBitSeq[232] = recvParaDataCmd.syncBitSeq[232] | zj_sync_bit_8_9_int[0];
            for(i = 0; i < 21; i++)
            {
            	recvParaDataCmd.syncBitSeq[233 + i] = zj_sync_bit_8_9_int[1 + i];			//最后一个序号为233+20
            }
            testFun_zj_pilot_bit();
            recvParaDataCmd.pilotBitSeq[25] = (recvParaDataCmd.pilotBitSeq[25] & 0x7) | zj_pilot_bit_8_9_int[0];
            for(i = 0; i < 3; i++)
            {
            	recvParaDataCmd.pilotBitSeq[26 + i] = zj_pilot_bit_8_9_int[i + 1];
            }
            
        }
        /*16档,2024-8-26 10:46:53*/
        for(i = 0;i < 5;i++)
        {
        	zj_sync_bit_16_send_int[i] = 0;
        }
    	for(i = 0; i < 20; i++)
    	{
    		zj_sync_bit_16_send_int[0] += ((zj_sync_bit_16[i]&0x01) << (i + 12));								
    	}
    	for(i = 20; i < 160; i++)
    	{
    		j = ((i - 20)/32 + 1);
    		zj_sync_bit_16_send_int[j] += ((zj_sync_bit_16[i]&0x01) << ((i - 20)%32));
    	}
    	recvParaDataCmd.syncBitSeq[253] = recvParaDataCmd.syncBitSeq[253] | zj_sync_bit_16_send_int[0];		//最后一个序号前面有20个0在253的前面采用此方法拼接数据
        for(i = 0; i < 4; i++)
        {
        	recvParaDataCmd.syncBitSeq[254 + i] = zj_sync_bit_16_send_int[1 + i];							//拼接完后的值
        	if(test_0806_show > 0)
        	{
        		test_0806_show--;
    			printf("\n***syncCode:%04x***\n",recvParaDataCmd.syncBitSeq[254 + i]);				//占用257.875，下一次从0.125，即占用第258个32bit的前4bit
        	}
        }
        
        /*14档PN码 2024-9-11 14:34:13占用257.875，下一次从0.125，即占用第258个32bit的前4bit*/
        for(int i = 0;i < 12;i++)
        {
        	zj_sync_bit_14_send_int[i] = 0;							
        }
        for(int i = 0;i < 4;i++)
        {
        	zj_sync_bit_14_send_int[0] += ((zj_sync_bit_14[i]&0x01) << (i + 28));		//取出低4bit依次放到高4bit
        }
        for(int i = 4;i < 368;i++)
        {
      		j = ((i - 4)/32 + 1);
      		zj_sync_bit_14_send_int[j] += ((zj_sync_bit_14[i]&0x01) << ((i - 4)%32));	//将剩下的数据全部存到后续数组中
        }
        recvParaDataCmd.syncBitSeq[257] = recvParaDataCmd.syncBitSeq[257] | zj_sync_bit_14_send_int[0];		//拼接到第258个的高4bit
        for(int i = 0;i < 11;i++)
        {
        	recvParaDataCmd.syncBitSeq[258 + i] = zj_sync_bit_14_send_int[1 + i];						//后面的依次赋值即可，无需考虑后面的值(为0即可)
        }
        /*14档导频从28.59375开始，占用第29个32bit的前13bit,下标从28开始*/
        for(int i = 0;i < 2;i++)
        {
        	zj_pilot_bit_14_send_int[i] = 0;
        }
        for(int i = 0;i < 13;i++)
        {
        	zj_pilot_bit_14_send_int[0] += ((zj_pilot_bit_14[i]&0x01) << (i + 19));
        }
        for(int i = 13;i < 36;i++)
        {
      		j = ((i - 13)/32 + 1);
      		zj_pilot_bit_14_send_int[j] += ((zj_pilot_bit_14[i]&0x01) << ((i - 13)%32));
        }
        recvParaDataCmd.pilotBitSeq[28] = recvParaDataCmd.pilotBitSeq[28] | zj_pilot_bit_14_send_int[0];
        for(int i = 0;i < 1;i++)
        {
        	recvParaDataCmd.pilotBitSeq[29+i] = zj_pilot_bit_14_send_int[1 + i];
        }
        
        if(cnt_pn_show == 1)
        {
        	for(int k = 0; k < 384;)
        	{
        		printf("syncBitSeq:%x %x %x %x %x %x %x %x\n",recvParaDataCmd.syncBitSeq[k],recvParaDataCmd.syncBitSeq[k+1],recvParaDataCmd.syncBitSeq[k+2],recvParaDataCmd.syncBitSeq[k+3],recvParaDataCmd.syncBitSeq[k+4],recvParaDataCmd.syncBitSeq[k+5],recvParaDataCmd.syncBitSeq[k+6],recvParaDataCmd.syncBitSeq[k+7]);
        		k += 8;
        	}
        	for(int k = 0;k < 48;)
        	{
        		printf("pilotBitSeq:%x %x %x %x %x %x %x %x\n",recvParaDataCmd.pilotBitSeq[k],recvParaDataCmd.pilotBitSeq[k+1],recvParaDataCmd.pilotBitSeq[k+2],recvParaDataCmd.pilotBitSeq[k+3],recvParaDataCmd.pilotBitSeq[k+4],recvParaDataCmd.pilotBitSeq[k+5],recvParaDataCmd.pilotBitSeq[k+6],recvParaDataCmd.pilotBitSeq[k+7]);
        		k += 8;
        	}
//        	cnt_pn_show = 0;
        }
        recvBitAndPeriodNum();
        if(g_u32_printf_PN_R == 1)
        {
        	for(int k = 0; k < 384;)
        	{
        		printf("syncBitSeq:%x %x %x %x %x %x %x %x\n",recvParaDataCmd.syncBitSeq[k],recvParaDataCmd.syncBitSeq[k+1],recvParaDataCmd.syncBitSeq[k+2],recvParaDataCmd.syncBitSeq[k+3],recvParaDataCmd.syncBitSeq[k+4],recvParaDataCmd.syncBitSeq[k+5],recvParaDataCmd.syncBitSeq[k+6],recvParaDataCmd.syncBitSeq[k+7]);
        		k += 8;
        	}
        	for(int k = 0;k < 48;)
        	{
        		printf("pilotBitSeq:%x %x %x %x %x %x %x %x\n",recvParaDataCmd.pilotBitSeq[k],recvParaDataCmd.pilotBitSeq[k+1],recvParaDataCmd.pilotBitSeq[k+2],recvParaDataCmd.pilotBitSeq[k+3],recvParaDataCmd.pilotBitSeq[k+4],recvParaDataCmd.pilotBitSeq[k+5],recvParaDataCmd.pilotBitSeq[k+6],recvParaDataCmd.pilotBitSeq[k+7]);
        		k += 8;
        	}
        	g_u32_printf_PN_R = 0;
        }
        /*0、在此处先进行bit数目和周期数的计算,将数据内容拼接后memcpy*/
        for(int i = 0;i < 90;i++)
        {
            recvParaDataCmd.recvHopBitNum[i] 	= (((headTailFlag[i] & 0x01) << 31) | (recvBitNum[i] & 0x7fffffff));
            recvParaDataCmd.recvHopPeriodNum[i] = recvPeriodNum[i];
        }
        /*1、依据于0得到的标识数组，将数据先灌入到长度为264*20的unsigned char的数组里面*/
        totalPNSpeed14();					//usigned char PN_bit_head[264*20],165个32bit
        /*TODO:3、验证总的拼接是否正确，拼接过程第二次检查未发现问题OK2024-9-24 20:49:41(优先验证TODO1与TODO2)*/
        /*2、将16档及以前的PN在此处进行memcpy,再在现有16档的后面进行拼接*/
        memcpy(recvParaDataCmd.syncBitSeqSpeed14,recvParaDataCmd.syncBitSeq,384);
        /*14档总的pn占用257.875，下一次从0.125，即占用第258个32bit的前4bit*/
        for(int i = 0;i < 165;i++)
        {
        	zj_sync_bit_14_total_int[i] = 0;							
        }
        for(int i = 0;i < 4;i++)
        {
        	zj_sync_bit_14_total_int[0] += ((PN_bit_head[i]&0x01) << (i + 28));		//取出低4bit依次放到高4bit
        }
        for(int i = 4;i < PNBITHEADMAX;i++)
        {
      		j = ((i - 4)/32 + 1);
      		zj_sync_bit_14_total_int[j] += ((PN_bit_head[i]&0x01) << ((i - 4)%32));	//将剩下的数据全部存到后续数组中
        }
        recvParaDataCmd.syncBitSeqSpeed14[257] = recvParaDataCmd.syncBitSeqSpeed14[257] | zj_sync_bit_14_total_int[0];		//拼接到第258个的高4bit
        for(int i = 0;i < 164;i++)
        {
        	recvParaDataCmd.syncBitSeqSpeed14[258 + i] = zj_sync_bit_14_total_int[1 + i];									//后面的依次赋值即可，无需考虑后面的值(为0即可)
        }
        /*xxx:怎么验证同步情况?优先验证PN不管导频,两处的PN均按要求下发后,先调试同步*/
    }
    else
    {
        for(i = 0;i<sizeof(PN_syncBitSeq);i++)
        {
        	memcpy(recvParaDataCmd.syncBitSeq,PN_syncBitSeq,sizeof(recvParaDataCmd.syncBitSeq));
        }
        for(i = 0;i<sizeof(PN_pilotBitSeq);i++)
        {
        	memcpy(recvParaDataCmd.pilotBitSeq,PN_pilotBitSeq,sizeof(recvParaDataCmd.pilotBitSeq));
        }
        if(cnt_pn_show == 1)
        {
        	for(int k = 0; k < 384;)
        	{
        		printf("syncBitSeq:%04x %04x %04x %04x %04x %04x %04x %04x\n",recvParaDataCmd.syncBitSeq[k],recvParaDataCmd.syncBitSeq[k+1],recvParaDataCmd.syncBitSeq[k+2],recvParaDataCmd.syncBitSeq[k+3],recvParaDataCmd.syncBitSeq[k+4],recvParaDataCmd.syncBitSeq[k+5],recvParaDataCmd.syncBitSeq[k+6],recvParaDataCmd.syncBitSeq[k+7]);
        		k += 8;
        	}
        	for(int k = 0;k < 48;)
        	{
        		printf("pilotBitSeq:%04x %04x %04x %04x %04x %04x %04x %04x\n",recvParaDataCmd.pilotBitSeq[k],recvParaDataCmd.pilotBitSeq[k+1],recvParaDataCmd.pilotBitSeq[k+2],recvParaDataCmd.pilotBitSeq[k+3],recvParaDataCmd.pilotBitSeq[k+4],recvParaDataCmd.pilotBitSeq[k+5],recvParaDataCmd.pilotBitSeq[k+6],recvParaDataCmd.pilotBitSeq[k+7]);
        		k += 8;
        	}
        	cnt_pn_show = 0;
        }
    }
    
	writeMsg(PS2PL_RECVPARA_CHN_A_CH, &recvParaDataCmd, sizeof(recvParaDataCmd));
	return ;
}

unsigned int pn_send_show = 0;
void setSendPara(int waveMode, uint8_t *data, int len)
{
	int i;
    unsigned char seq;
    unsigned char *ptr;
    int delay;
//  delay = sendDelayCalc(0, TOD_95_0[2]);/*g_RadioPara.netPara.netCode*/
//	g_sendParaData.sendDlyCtrl = delay * 100; /* 转换为10ns写入PL */
    g_sendParaData.sendDlyCtrl = send_dly_data;
    
    setChannalPara(&g_sendParaData.chanpara, CHANNEL_SEND, waveMode);				/* 1-收 0-发 */
    SyncAndPilot_Send_Init_8_9();

    if(waveMode <= ZF1P5_HOP_4096K) 
    {
    	memset(g_sendParaData.sendSyncCode,0,sizeof(g_sendParaData.sendSyncCode));
    	if(pn_keep_switch == 0)
    	{
            SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, waveMode, 
    						g_sendParaData.sendSyncCode, g_sendParaData.launchPilot);
    	}
    	else
    	{
            SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0_TEST, waveMode, 
    						g_sendParaData.sendSyncCode, g_sendParaData.launchPilot);
    	}
    }
	if(waveMode >= KJ1P5_HOP_5P3K && waveMode <= KJ1P5_HOP_36K) 
	{
    	memset(g_sendParaData.sendSyncCode,0,sizeof(g_sendParaData.sendSyncCode));
    	if(pn_keep_switch == 0)
    	{
            SynPilotPnCalc_BaseHop(Var_seq_95_0, TOD_95_0, 0,  waveMode, g_sendParaData.sendSyncCode);
    	}
    	else
    	{
            SynPilotPnCalc_BaseHop(Var_seq_95_0, TOD_95_0_TEST, 0,  waveMode, g_sendParaData.sendSyncCode);
    	}
        if(waveMode == KJ1P5_HOP_5P3K)
        {
            testDataChange(g_sendParaData.sendSyncCode,50,g_sendParaData.sendSyncCode);
        }
        else
        {
            testDataChange(g_sendParaData.sendSyncCode,24,g_sendParaData.sendSyncCode);
        }
	}
    else if(waveMode == KJ1P5_HOP_128K) 
    {   
    	memset(g_sendParaData.sendSyncCode,0,sizeof(g_sendParaData.sendSyncCode));
    	if(pn_keep_switch == 0)
    	{
            SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, waveMode, 
    						g_sendParaData.sendSyncCode, g_sendParaData.launchPilot);  //384  14:368
    	}
    	else
    	{
            SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0_TEST, waveMode, 
    						g_sendParaData.sendSyncCode, g_sendParaData.launchPilot);
    	}
    }
    else if(waveMode == KJ1P5_FIX_128K) 
    {
    	memset(g_sendParaData.sendSyncCode,0,sizeof(g_sendParaData.sendSyncCode));
        loadFixSync(waveMode, g_sendParaData.sendSyncCode);
        loadFixPilot( g_sendParaData.launchPilot);
    }    
    else if(waveMode == KJ1P5_FIX_256K) 
    {
    	memset(g_sendParaData.sendSyncCode,0,sizeof(g_sendParaData.sendSyncCode));
        loadFixSync(waveMode, g_sendParaData.sendSyncCode);
        loadFixPilot( g_sendParaData.launchPilot);     									//位置
    }
	overTurn32Bit(g_sendParaData.sendSyncCode,120);
    overTurn32Bit(g_sendParaData.launchPilot,8);
	switch(waveMode)
	{
		case KJ1P5_HOP_5P3K:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			for(i = pCS_DATA_RATE_5P3K;i < (pCS_DATA_RATE_5P3K + pCL_DATA_RATE_5P3K);i++)
			{
				g_sendParaData.launchPilot[i - pCS_DATA_RATE_5P3K] = PN_pilotBitSeq1[i];
			}
			break;
		case KJ1P5_HOP_12K:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			for(i = pCS_DATA_RATE_12K;i < (pCS_DATA_RATE_12K + pCL_DATA_RATE_12K);i++)
			{
				g_sendParaData.launchPilot[i - pCS_DATA_RATE_12K] = PN_pilotBitSeq1[i];
			}
			break;
		case KJ1P5_HOP_18K:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			for(i = pCS_DATA_RATE_18K;i < (pCS_DATA_RATE_18K + pCL_DATA_RATE_18K);i++)
			{
				g_sendParaData.launchPilot[i - pCS_DATA_RATE_18K] = PN_pilotBitSeq1[i];
			}
			break;
		case KJ1P5_HOP_36K:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			for(i = pCS_DATA_RATE_36K;i < (pCS_DATA_RATE_36K + pCL_DATA_RATE_36K);i++)
			{
				g_sendParaData.launchPilot[i - pCS_DATA_RATE_36K] = PN_pilotBitSeq1[i];
			}
			break;
		case KJ1P5_HOP_128K:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			for(i = pCS_KJ1P5_DATA_RATE_128K;i < (pCS_KJ1P5_DATA_RATE_128K + pCL_KJ1P5_DATA_RATE_128K);i++)
			{
				g_sendParaData.launchPilot[i - pCS_KJ1P5_DATA_RATE_128K] = PN_pilotBitSeq1[i];
			}
			break;
		case KJ1P5_FIX_128K:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			for(i = pCS_KJ1P5_DATA_RATE_FIX_128K;i < (pCS_KJ1P5_DATA_RATE_FIX_128K + pCL_KJ1P5_DATA_RATE_FIX_128K);i++)
			{
				g_sendParaData.launchPilot[i - pCS_KJ1P5_DATA_RATE_FIX_128K] = PN_pilotBitSeq1[i];
			}
			break;
		case KJ1P5_FIX_256K:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			for(i = pCS_KJ1P5_DATA_RATE_FIX_256K;i < (pCS_KJ1P5_DATA_RATE_FIX_256K + pCL_KJ1P5_DATA_RATE_FIX_256K);i++)
			{
				g_sendParaData.launchPilot[i - pCS_KJ1P5_DATA_RATE_FIX_256K] = PN_pilotBitSeq1[i];
			}
			break;
		case ZHUOJIAN_RATE_HOP_8:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			memcpy(g_sendParaData.launchPilot,zj_pilot_bit_8_send,sizeof(zj_pilot_bit_8_send));
			memcpy(g_sendParaData.sendSyncCode,zj_sync_bit_8_send,sizeof(zj_sync_bit_8_send));	
			break;
		case ZHUOJIAN_RATE_HOP_9:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			memcpy(g_sendParaData.launchPilot,zj_pilot_bit_9_send,sizeof(zj_pilot_bit_9_send));
			memcpy(g_sendParaData.sendSyncCode,zj_sync_bit_9_send,sizeof(zj_sync_bit_9_send));	
			break;
		/*添加16档*/
		case VOICE_RATE_HOP_16:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			memset(g_sendParaData.sendSyncCode,0,sizeof(g_sendParaData.sendSyncCode));
			memcpy(g_sendParaData.launchPilot,zj_pilot_bit_16_send,sizeof(zj_pilot_bit_16_send));
			memcpy(g_sendParaData.sendSyncCode,zj_sync_bit_16_send,sizeof(zj_sync_bit_16_send));	
			break;
		/*添加14档*/
		case VOICE_RATE_HOP_14:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			memset(g_sendParaData.sendSyncCode,0,sizeof(g_sendParaData.sendSyncCode));
			memcpy(g_sendParaData.launchPilot,zj_pilot_bit_14_send,sizeof(zj_pilot_bit_14_send));
			memcpy(g_sendParaData.sendSyncCode,zj_sync_bit_14_send,sizeof(zj_sync_bit_14_send));	
			break;
		default:
			break;
	}
    if(pn_send_show == 2)
    {
    	for(i = 0;i < 120;)
    	{
    		printf("\nsynccode:%04x %04x %04x %04x %04x %04x %04x %04x",g_sendParaData.sendSyncCode[i],g_sendParaData.sendSyncCode[i+1],g_sendParaData.sendSyncCode[i+2],g_sendParaData.sendSyncCode[i+3],g_sendParaData.sendSyncCode[i+4],g_sendParaData.sendSyncCode[i+5],g_sendParaData.sendSyncCode[i+6],g_sendParaData.sendSyncCode[i+7]);
    		i += 8;
    	}
    	for(i = 0;i < 8;)
    	{
    		printf("\npilot:%04x %04x %04x %04x %04x %04x %04x %04x",g_sendParaData.launchPilot[i],g_sendParaData.launchPilot[i+1],g_sendParaData.launchPilot[i+2],g_sendParaData.launchPilot[i+3],g_sendParaData.launchPilot[i+4],g_sendParaData.launchPilot[i+5],g_sendParaData.launchPilot[i+6],g_sendParaData.launchPilot[i+7]);
    		i += 8;
    	}
    	pn_send_show = 1;
    }

#if 0
	overTurn32Bit(g_sendParaData.sendSyncCode,120);
    overTurn32Bit(g_sendParaData.launchPilot,8);
#endif
    if(pn_send_show == 1)
    {
    	for(i = 0;i < 120;)
    	{
    		printf("\nsynccode:%04x %04x %04x %04x %04x %04x %04x %04x",g_sendParaData.sendSyncCode[i],g_sendParaData.sendSyncCode[i+1],g_sendParaData.sendSyncCode[i+2],g_sendParaData.sendSyncCode[i+3],g_sendParaData.sendSyncCode[i+4],g_sendParaData.sendSyncCode[i+5],g_sendParaData.sendSyncCode[i+6],g_sendParaData.sendSyncCode[i+7]);
    		i += 8;
    	}
    	for(i = 0;i < 8;)
    	{
    		printf("\npilot:%04x %04x %04x %04x %04x %04x %04x %04x",g_sendParaData.launchPilot[i],g_sendParaData.launchPilot[i+1],g_sendParaData.launchPilot[i+2],g_sendParaData.launchPilot[i+3],g_sendParaData.launchPilot[i+4],g_sendParaData.launchPilot[i+5],g_sendParaData.launchPilot[i+6],g_sendParaData.launchPilot[i+7]);
    		i += 8;
    	}
    	pn_send_show = 0;
    }
    if(g_u32_printf_PN == 1)
    {
    	for(i = 0;i < 120;)
    	{
    		printf("\nsynccode:%04x %04x %04x %04x %04x %04x %04x %04x",g_sendParaData.sendSyncCode[i],g_sendParaData.sendSyncCode[i+1],g_sendParaData.sendSyncCode[i+2],g_sendParaData.sendSyncCode[i+3],g_sendParaData.sendSyncCode[i+4],g_sendParaData.sendSyncCode[i+5],g_sendParaData.sendSyncCode[i+6],g_sendParaData.sendSyncCode[i+7]);
    		i += 8;
    	}
    	for(i = 0;i < 8;)
    	{
    		printf("\npilot:%04x %04x %04x %04x %04x %04x %04x %04x",g_sendParaData.launchPilot[i],g_sendParaData.launchPilot[i+1],g_sendParaData.launchPilot[i+2],g_sendParaData.launchPilot[i+3],g_sendParaData.launchPilot[i+4],g_sendParaData.launchPilot[i+5],g_sendParaData.launchPilot[i+6],g_sendParaData.launchPilot[i+7]);
    		i += 8;
    	}
    	g_u32_printf_PN = 0;
    }
    /*发射端bit数和周期数*/
    recvBitAndPeriodNum();
    for(int i = 0;i < 90;i++)
    {
    	g_sendParaData.sendHopBitNum[i] 	= (((headTailFlag[i] & 0x01) << 31) | (recvBitNum[i] & 0x7fffffff));
    	g_sendParaData.sendHopPeriodNum[i]  = recvPeriodNum[i];
    }
//  scramblePnCalc(Var_seq_95_0, TOD_95_0, g_RadioPara.netPara.netCode, waveMode, g_sendParaData.scramble);
    g_sendParaData.modulatPattern.modulatMode = 0;
    g_sendParaData.rateAndBlockLen.rate = waveMode;
    g_sendParaData.rateAndBlockLen.blockLen = slotLenth;
    g_sendParaData.startModulatPulse = 0;
	memset(g_sendParaData.data, 0, sizeof(g_sendParaData.data));
    memcpy(g_sendParaData.data, data, len);
    memcpy(g_sendParaData.freqCode,test_freqCode, 640);				    /* XXX:根据网号、TOD等参数，通过保密机计算跳频序列 */
    DebugData_SendToPlNum++;
	writeMsg(PS2PL_SENDPARA_CHN_A_CH, &g_sendParaData, sizeof(SendParaData_ChanA_t));
   // Debug_PrintDataArr("send Para", &g_sendParaData, 4000, Debug_RTFlag);
	Debug_PrintDataArr("\n\nsendSyncCode", g_sendParaData.sendSyncCode, 500, Debug_RTFlag);
	Debug_PrintDataArr("\n\nlaunchPilot", g_sendParaData.launchPilot, 40, Debug_RTFlag);
	Debug_PrintDataArr("\n\freqCode", g_sendParaData.freqCode, 420, Debug_RTFlag);
	Debug_PrintDataArr("send data", g_sendParaData.data, 520, Debug_RTFlag);
	if (Debug_RTFlag) {
		printf("Send Data to PL, rate:%d, len:%d\n", waveMode, len);
		ptr = (unsigned char *)data;
		for (int i = 0; i <  len; i++) {
			printf("%02x ", *(ptr + i));
		}
		printf("\n");
	}
    return;
}
/* author:lqq
 * 功能：数据拼接
 * */
void data_handle(unsigned char *buf,unsigned int *tmparr,unsigned int arrlen,unsigned int buflen)
{
	unsigned int i,j;
	unsigned int arr_len = arrlen;
	memset(buf,0,buflen);                      //防止溢出
	for (i = 0; i < arr_len; i++)
	{    
		for(j = 0;j < 4;j++)
		{
			buf[i*4+j] = (*(tmparr + i) >> (j*8)) & 0xFF;
		}
	}
	return ;
}

uint8_t buffer[8192] = {0};
/*
 * author ：lqq
 * 功能：数据填充
 * */
void DataSrcFill(int waveMode)
{
	switch(waveMode)
	{
		case ZF1P5_HOP_64K      :data_handle(buffer,turbo_scrmbdat_64k,(sizeof(turbo_scrmbdat_64k)/sizeof(turbo_scrmbdat_64k[0])),8192)											  ;break;
		case ZF1P5_HOP_128K     :data_handle(buffer,turbo_scrmbdat_128k,(sizeof(turbo_scrmbdat_128k)/sizeof(turbo_scrmbdat_128k[0])),8192)										  ;break;
		case ZF1P5_HOP_256K	    :data_handle(buffer,turbo_scrmbdat_256k,(sizeof(turbo_scrmbdat_256k)/sizeof(turbo_scrmbdat_256k[0])),8192)										  ;break;
		case ZF1P5_HOP_512K     :data_handle(buffer,turbo_scrmbdat_512k,(sizeof(turbo_scrmbdat_512k)/sizeof(turbo_scrmbdat_512k[0])),8192)										  ;break;
		case ZF1P5_HOP_1024K    :data_handle(buffer,turbo_scrmbdat_1024k,(sizeof(turbo_scrmbdat_1024k)/sizeof(turbo_scrmbdat_1024k[0])),8192)									  ;break;
		case ZF1P5_HOP_2048K    :data_handle(buffer,turbo_scrmbdat_2048k,(sizeof(turbo_scrmbdat_2048k)/sizeof(turbo_scrmbdat_2048k[0])),8192)									  ;break;
		case ZF1P5_HOP_4096K    :data_handle(buffer,turbo_scrmbdat_4096k,(sizeof(turbo_scrmbdat_4096k)/sizeof(turbo_scrmbdat_4096k[0])),8192)									  ;break;
		case ZHUOJIAN_RATE_HOP_8:if(g_uw_zhuojian_switch)data_handle(buffer,turbo_scrmbdat_ZJ_RATE_8,(sizeof(turbo_scrmbdat_ZJ_RATE_8)/sizeof(turbo_scrmbdat_ZJ_RATE_8[0])),8192) ;break;
		case ZHUOJIAN_RATE_HOP_9:if(g_uw_zhuojian_switch)data_handle(buffer,turbo_scrmbdat_ZJ_RATE_9,(sizeof(turbo_scrmbdat_ZJ_RATE_9)/sizeof(turbo_scrmbdat_ZJ_RATE_9[0])),8192) ;break;
		case KJ1P5_HOP_5P3K     :data_handle(buffer,Turbo_CTC_scrmbdat_5p3k,(sizeof(Turbo_CTC_scrmbdat_5p3k)/sizeof(Turbo_CTC_scrmbdat_5p3k[0])),8192)							  ;break;
		case KJ1P5_HOP_12K	    :data_handle(buffer,Turbo_CTC_scrmbdat_12k,(sizeof(Turbo_CTC_scrmbdat_12k)/sizeof(Turbo_CTC_scrmbdat_12k[0])),8192)								  ;break;
		case KJ1P5_HOP_18K		:data_handle(buffer,Turbo_CTC_scrmbdat_18k,(sizeof(Turbo_CTC_scrmbdat_18k)/sizeof(Turbo_CTC_scrmbdat_18k[0])),8192)								  ;break;
		case KJ1P5_HOP_36K		:data_handle(buffer,Turbo_CTC_scrmbdat_36k,(sizeof(Turbo_CTC_scrmbdat_36k)/sizeof(Turbo_CTC_scrmbdat_36k[0])),8192)								  ;break;
		case KJ1P5_HOP_128K	    :data_handle(buffer,Turbo_CTC_scrmbdat_128k_hop,(sizeof(Turbo_CTC_scrmbdat_128k_hop)/sizeof(Turbo_CTC_scrmbdat_128k_hop[0])),8192)				  ;break;
		/*16档,用户信息比特下发*/
		case VOICE_RATE_HOP_16	:data_handle(buffer,voice_scrmbdat_16,(sizeof(voice_scrmbdat_16)/sizeof(voice_scrmbdat_16[0])),8192)				  							  ;break;
		/*14档，用户信息比特下发*/
		case VOICE_RATE_HOP_14	:data_handle(buffer,Turbo_CTC_scrmbdat_speed_14,(sizeof(Turbo_CTC_scrmbdat_speed_14)/sizeof(Turbo_CTC_scrmbdat_speed_14[0])),8192)				  ;break;
		case KJ1P5_FIX_128K		:data_handle(buffer,Turbo_CTC_scrmbdat_128k_fix,(sizeof(Turbo_CTC_scrmbdat_128k_fix)/sizeof(Turbo_CTC_scrmbdat_128k_fix[0])),8192)				  ;break;
		case KJ1P5_FIX_256K		:data_handle(buffer,Turbo_CTC_scrmbdat_256k_fix,(sizeof(Turbo_CTC_scrmbdat_256k_fix)/sizeof(Turbo_CTC_scrmbdat_256k_fix[0])),8192)				  ;break;
		default:break;
	}
	return ;
}
void test_setSendPara(int waveMode)
{
	int i = 0;
    int len = rate2LenCrc(waveMode);
    switch(testDataSrc)
	{
		case 0:memset(buffer,0,8192),memset(buffer,0,len);break;
		case 1:memset(buffer,0,8192),memset(buffer,1,len);break;
		case 2:memset(buffer,0,8192),memset(buffer,0xff,len);break;
		case 3:memset(buffer,0,8192),memcpy(buffer,randomDataSrc,len);break;
		case 4:memset(buffer,0,8192);for(i = 0 ;i < len;i++)buffer[i] = i;break;
		case 5:DataSrcFill(waveMode);break;
	default:break;
	}
#if 0
/*数据加扰处理*/
    scramblePnCalc(Var_seq_95_0, TOD_95_0, g_RadioPara.netPara.netCode, waveMode, g_sendParaData.scramble);
    dataXorScramble();
#endif
    if(matlab_duifa == 1)
    {
        unsigned int crc = 0;
        
    	if(send_start_flag == 0)
    	{
    		sendPackCnt = 0;
    		send_start_flag = 1;
    	}
    	if(cntPack  == 1)
    	{
    		send_start_flag = 0;
    		semGive(recvMatlab);
    	}
    	mat_send_buf[0] = (unsigned int)(cntPack);
    	mat_send_buf[1] = (unsigned int)cntPack_max;
		memcpy(&mat_send_buf[2],&buffer,(len/4)*4 - 8);
		crc = crc32_check(mat_send_buf,(len/4)*4 - 8);
		mat_send_buf[((len/4) - 2)] = crc;
	    setSendPara(waveMode,mat_send_buf,(len/4)*4);
    }
    else
    {
    	setSendPara(waveMode,buffer, len);
    }
    
    return ;
}
