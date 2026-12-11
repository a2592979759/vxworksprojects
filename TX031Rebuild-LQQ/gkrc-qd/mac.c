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
#include <time.h>
#include "mac.h"
#include "pldriver.h"
#include "pn_calc.h"
#include "FiberRecv.h"
#include "debugSysLog.h"
#include "math.h"
#include "common_allfile.h"
#include "autoTest.h"
extern unsigned int uw_freq_num[241];
extern unsigned int temp_freqcode[105];
extern unsigned int temp_send_freqcode[105];
extern unsigned int temp_timedelay[105];
extern unsigned int temp_send_timedelay[105];
volatile FreqMode_t g_freqMode = FREQ_MODE_HLC;
volatile WorkMode_t g_workMode;
TASK_ID DataRecv_TaskID;

static unsigned char dataRecvBuf[MAX_FRAME_LEN];   /* 接收数据缓存 */
static unsigned char audioRecvBuf[MAX_FRAME_LEN];  /* 接收话音缓存表 */

static unsigned char dataRecvTaskBuf[MAX_MALLOC_LEN];
unsigned char setWaveMode = 0;
static unsigned int powerSwitch = 1;
static unsigned int filterSwitch = 1;
SendParaData_ChanA_t g_sendParaData;        /* 结构体有20000Byte，用全局变量表示 */
RecvPara_ChanA_t recvParaDataCmd;           /* 收参数*/
unsigned int g_recWorkMode = 0;    /* 收 工作模式*/
unsigned int send_dly_data = 0;



/*2024-9-20 14档接收各跳符号数与接收各跳周期数的计算*/
#define RECVBITNUMPRINT	0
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
	/*1、预设每跳的前后跳标识*/
	for(int i = 0;i < SYNCHEADNUM;i++)
	{
		if(i % 2 == 0)				//同步头偶数跳为前跳，奇数跳为后跳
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
	for(int i = 0;i < TOTALHOPNUM;i++)
	{
		g_32_randomNum_arr[i]       = rand() % 81;
		g_32_randomNumAdjust_arr[i] = g_32_randomNum_arr[i] - 40;				
		g_32_randomNumAdjust_arr[i]*= 2;	
	}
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
	/*6、打印查看,数据验证*/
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

/*依据14档的bit数目计算总的14档pn*/
#define MAXBITNUMBER   264U
#define PNBITHEADMAX   (SYNCHEADNUM * MAXBITNUMBER)
unsigned short PN_bit_head[PNBITHEADMAX] = {0};			

void totalPNSpeed14()
{
	unsigned int check_PN_bit_cnt[SYNCHEADNUM] = {0};
	for(int i = 0;i < SYNCHEADNUM;i++)
	{
		if(headTailFlag[i] == 0)							//前跳
		{
			for(int j = 0;j < recvBitNum[i];j++)
			{
				PN_bit_head[i*MAXBITNUMBER+j] = sync_bit_speed_14[j];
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
				PN_bit_head[i*MAXBITNUMBER+j] = sync_bit_speed_14[(368-recvBitNum[i])+j];
			}
			for(int j = recvBitNum[i];j < MAXBITNUMBER;j++)
			{
				PN_bit_head[i*MAXBITNUMBER+j] = 0;
			}
		}

	}
	/*验证由经过拼接得到的值是否一致*/
#if RECVBITNUMPRINT
	if(bitNumberSwitch > 0)
	{
		for(int i = 0;i < SYNCHEADNUM;i++)
		{
			for(int j = 0;j < recvBitNum[i];j++)
			{
				if(PN_bit_head[i*MAXBITNUMBER+j] != sync_bit_speed_14[j])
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
/*---------------- 测试参数 ------------------------*/

int syncAndPilotSrc = 1; /*同步序列 导频序列 源标识：1 计算值；2 固定值。应与主机保持一致 */
/***************************************************************
 * 函数名：rate2Len
 * 输入：nRate--传输速率
 * 输出：无
 * 返回值：传输长度
 * 描述：根据传输速率获取该速率下的传输长度
 ***************************************************************/
unsigned short rate2Len(unsigned char nRate)
{
    unsigned short len;
    switch(nRate)
    {
    case DATA_RATE_64K:
        len = DATA_LEN_64K;
        break;
    case DATA_RATE_128K:
        len = DATA_LEN_128K;
        break;
    case DATA_RATE_256K:
        len = DATA_LEN_256K;
        break;
    case DATA_RATE_512K:
        len = DATA_LEN_512K;
        break;
    case DATA_RATE_1024K:
        len = DATA_LEN_1024K;
        break;
    case DATA_RATE_2048K:
        len = DATA_LEN_2048K;
        break;
    case DATA_RATE_4096K:
        len = DATA_LEN_4096K;
        break;
    case DATA_RATE_5P3K:
        len = DATA_LEN_5P3K;
        break;
    case DATA_RATE_12K:
        len = DATA_LEN_12K;
        break;
    case DATA_RATE_18K:
        len = DATA_LEN_18K;
        break;
    case DATA_RATE_36K:
        len = DATA_LEN_36K;
        break;
    case KJ1P5_DATA_RATE_128K:
        len = KJ1P5_DATA_LEN_128K;
        break;
    case KJ1P5_DATA_RATE_FIX_128K:
        len = KJ1P5_DATA_LEN_FIX_128K;
        break;
    case KJ1P5_DATA_RATE_FIX_256K:
        len = KJ1P5_DATA_LEN_FIX_256K;
        break;
    case DATA_RATE_ZHUOJIAN_8:
        len = DATA_RATE_ZHUOJIAN__LEN_8;
        break;
    case DATA_RATE_ZHUOJIAN_9:
        len = DATA_RATE_ZHUOJIAN__LEN_9;
        break;
        
    default:
        len = 0;
        break;
    }
    return len;

}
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
    case KJ1P5_DATA_RATE_128K:
        len = KJ1P5_DATA_LEN_128K_CRC;
        break;
    case KJ1P5_DATA_RATE_FIX_128K:
        len = KJ1P5_DATA_LEN_FIX_128K_CRC;
        break;
    case KJ1P5_DATA_RATE_FIX_256K:
        len = KJ1P5_DATA_LEN_FIX_256K_CRC;
        break;
    case DATA_RATE_ZHUOJIAN_8:
        len = DATA_RATE_ZHUOJIAN__LEN_8_CRC;
        break;
    case DATA_RATE_ZHUOJIAN_9:
        len = DATA_RATE_ZHUOJIAN__LEN_9_CRC;
        break;
    case 16:
    	len = KJ1P5_DATA_LEN_FIX_128K_CRC;
    case 14:
    	len = KJ1P5_DATA_LEN_128K_CRC;	
    default:
        len = 0;
        break;
    }
    return len;

}
/*function：手动配置粗同步与精同步门限
 * 
 * 
 * */
unsigned int SetThreadPara[32] = {0};
void threadDefaultPare()
{
	/*粗同步门限 SyncFlag = 0*/
    SetThreadPara[0]   =  0x0DBBA0;    				           /*1*/
    SetThreadPara[1]   =  0x0F4240; 						/*2*/
    SetThreadPara[2]   =  0x124F80; 						/*3*/
    SetThreadPara[3]   =  0x186A00; 							/*4*/
    SetThreadPara[4]   =  0x1E8480;     						/*5*/
    SetThreadPara[5]   =  0x3D0900; 							/*6*/
    SetThreadPara[6]   =  0x3D0900; 						  /*7*/
    SetThreadPara[7]   =  0x07A120; 						/*8*/
    SetThreadPara[8]   =  0x07A120;    						/*9*/
    SetThreadPara[9]   =  0x006D60;  				 	      /*10*/
    SetThreadPara[10]  =  0x004E20; 						/*11*/
    SetThreadPara[11]  =  0x0057E4; 						/*12*/
    SetThreadPara[12]  =  0x0061A8;   						/*13*/
    SetThreadPara[13]  =  0x0927C0;   				         /*15*/
    SetThreadPara[14]  =  0x004E20; 						/*17*/
    SetThreadPara[15]  =  0x004E20; 						/*18*/
	
	/*精同步门限 SyncFlag = 1*/														       
	SetThreadPara[16]  =  0x186A00;    				        /*1*/
	SetThreadPara[17]  =  0x186A00;						 /*2*/
	SetThreadPara[18]  =  0x186A00;				         /*3*/
	SetThreadPara[19]  =  0x186A00;				         	/*4*/
	SetThreadPara[20]  =  0x186A00; 				     	/*5*/
	SetThreadPara[21]  =  0x186A00;   				     	/*6*/
	SetThreadPara[22]  =  0x186A00;   				       /*7*/
	SetThreadPara[23]  =  0x009C40;			         /*8*/
	SetThreadPara[24]  =  0x009C40;  				     /*9*/
	SetThreadPara[25]  =  0x013880;  				       /*10*/
	SetThreadPara[26]  =  0x004650;			         /*11*/
	SetThreadPara[27]  =  0x004650;			         /*12*/
	SetThreadPara[28]  =  0x004650;  				     /*13*/
	SetThreadPara[29]  =  0x1B7740;  				      /*15*/
	SetThreadPara[30]  =  0x009C40;                      /*17*/
	SetThreadPara[31]  =  0x009C40;                      /*18*/
	return ;
}
/*门限配置函数*/
void threadPareSet(unsigned int SyncFlag,unsigned int speed,unsigned int threadPara)
{
	printf("请确定输入门限配置函数参数配置是否正确\n");
	taskDelay(sysClkRateGet());
	printf("......");
	taskDelay(sysClkRateGet());
	printf("......\n");
	printf("下面为参数配置说明\n");
	printf("第一个参数配零为设置粗同步门限\n");
	printf("第一个参数配一为设置精同步门限\n");
	printf("第二个参数为对应的速率档\n");
	printf("第三个参数为需要修改的门限值\n");
	taskDelay(sysClkRateGet()*2);
	printf("若配置有误请重新配置\n");

    switch(speed)
    {
		case 1:if(SyncFlag == 0)SetThreadPara[0]   =  threadPara;else SetThreadPara[16]   =  threadPara;  break;
		case 2:if(SyncFlag == 0)SetThreadPara[1]   =  threadPara;else SetThreadPara[17]   =  threadPara;  break;
		case 3:if(SyncFlag == 0)SetThreadPara[2]   =  threadPara;else SetThreadPara[18]   =  threadPara;  break;
		case 4:if(SyncFlag == 0)SetThreadPara[3]   =  threadPara;else SetThreadPara[19]   =  threadPara;  break;
		case 5:if(SyncFlag == 0)SetThreadPara[4]   =  threadPara;else SetThreadPara[20]   =  threadPara;  break;
		case 6:if(SyncFlag == 0)SetThreadPara[5]   =  threadPara;else SetThreadPara[21]   =  threadPara;  break;
		case 7:if(SyncFlag == 0)SetThreadPara[6]   =  threadPara;else SetThreadPara[22]   =  threadPara;  break;
		
		case 8:if(SyncFlag == 0)SetThreadPara[7]   =  threadPara;else SetThreadPara[23]   =  threadPara;  break;
		case 9:if(SyncFlag == 0)SetThreadPara[8]   =  threadPara;else SetThreadPara[24]   =  threadPara;  break;
			
		case 10:if(SyncFlag == 0)SetThreadPara[9]  =  threadPara;else SetThreadPara[25]   =  threadPara;  break;
		case 11:if(SyncFlag == 0)SetThreadPara[10] =  threadPara;else SetThreadPara[26]   =  threadPara;  break;
		case 12:if(SyncFlag == 0)SetThreadPara[11] =  threadPara;else SetThreadPara[27]   =  threadPara;  break;
		case 13:if(SyncFlag == 0)SetThreadPara[12] =  threadPara;else SetThreadPara[28]   =  threadPara;  break;
		case 15:if(SyncFlag == 0)SetThreadPara[13] =  threadPara;else SetThreadPara[29]   =  threadPara;  break;
		
		case 17:if(SyncFlag == 0)SetThreadPara[14] =  threadPara;else SetThreadPara[30]   =  threadPara;  break;
		case 18:if(SyncFlag == 0)SetThreadPara[15] =  threadPara;else SetThreadPara[31]   =  threadPara;  break;
		default:																						  break;
    }
	return ;
}
/*信道控制参数函数*/
int setChannalPara(chanCtrlPara_t *ctrlPara, int R_T_Flag, int speed)
{
    ctrlPara->resv        = 0;
    ctrlPara->powerSwitch = powerSwitch & 0x01;
    ctrlPara->filterSwitch = filterSwitch & 0x01;
    ctrlPara->R_T_Status = R_T_Flag & 0x01;  /* 1 shou, 0 fa */
    ctrlPara->chanRate  = speed;
    ctrlPara->chanPower = g_u32_chanPower;//g_RadioPara.workPara.RF_Power;
    ctrlPara->chanWrkMd = g_freqMode;
    ctrlPara->waveMd    = setWaveMode; /* 1.5波形 */
    ctrlPara->typeRate  = 0;
    ctrlPara->N         = slotLenth;
    ctrlPara->resv1     = 0;
    ctrlPara->resv2     = 0;   
    ctrlPara->resv3     = 0;
    return 0;
}
unsigned int Debug_FreqRatioSelect = 262144;
unsigned int o_calib_delay = 0x40;
unsigned int insideSyncHopFlag = 0;     // 内同步跳频图案更新标识，1表示已更新
unsigned int insideSyncStat = 0;		//内同步状态指示，1表示已同步
unsigned int inOutSyncStat = 0;			//内外同步指示，1表示外同步
unsigned int freqMonitorSwi = 0;		//频谱监测旁开控制，0频谱监测正常工作默认为0
unsigned int disturbRemoveSwi = 0;		//干扰去除旁开控制，0干扰去除正常工作默认为0
/*接收参数下发函数*/
void setRecvPara(void)
{
	int i,j;
	unsigned int  time_freq_delay = 0;
 
	memset(&recvParaDataCmd,0,sizeof(recvParaDataCmd));
	
    recvParaDataCmd.calibDelay = o_calib_delay;
    recvParaDataCmd.syncStatFlag = syncStatFlagAll;
    /* 1-收 0-发 */
    setChannalPara(&recvParaDataCmd.chanpara, CHANNEL_RECV, test_waveMode);
    /*发射时隙参考位置*/
    recvParaDataCmd.sendSlotLocation    = 0;	
    /*工作模式 0-（1~8档）1-（11~15档） 2-（16~18档）*/
	recvParaDataCmd.recvWorkMode        = g_recWorkMode;	
	/*调制模式*/
	recvParaDataCmd.modulatPattern.modulatMode      = 0;	
	/*跳频图案延时*/
	for(i = 0;i < 105;i++)
	{
		time_freq_delay               =   temp_timedelay[i];
		recvParaDataCmd.freqDelay[i]  =   time_freq_delay;
	}
	/*粗同步与精同步门限参数设置*/
	memcpy(recvParaDataCmd.threadPara,SetThreadPara,sizeof(SetThreadPara));
	for(i = 0;i < 256;i++)
    {
        recvParaDataCmd.hopCorrectFactor[i]  = Debug_FreqRatioSelect;
    }
    if(syncAndPilotSrc == 1)
    {
        make_recPara_syncBitSeq(recvParaDataCmd.syncBitSeq);
        make_recvPara_pilotBitSeq(recvParaDataCmd.pilotBitSeq);  
        overTurn32Bit(recvParaDataCmd.syncBitSeq, 384);
        overTurn32Bit(recvParaDataCmd.pilotBitSeq, 48);
        /*封装后的PN与导频拼接*/
		syncOrPilotConnect(recvParaDataCmd.syncBitSeq,sync_bit_speed_8,SYNCBITNUMBER_8,SYNCBITSTARTPOS_8);
		syncOrPilotConnect(recvParaDataCmd.pilotBitSeq,pilot_bit_speed_8,PILOTBITNUMBER_8,PILOTBITSTARTPOS_8);
		syncOrPilotConnect(recvParaDataCmd.syncBitSeq,sync_bit_speed_9,SYNCBITNUMBER_9,SYNCBITSTARTPOS_9);
		syncOrPilotConnect(recvParaDataCmd.pilotBitSeq,pilot_bit_speed_9,PILOTBITNUMBER_9,PILOTBITSTARTPOS_9);
		syncOrPilotConnect(recvParaDataCmd.syncBitSeq,sync_bit_speed_16,SYNCBITNUMBER_16,SYNCBITSTARTPOS_16);
		syncOrPilotConnect(recvParaDataCmd.pilotBitSeq,pilot_bit_speed_16,PILOTBITNUMBER_16,PILOTBITSTARTPOS_16);
		syncOrPilotConnect(recvParaDataCmd.syncBitSeq,sync_bit_speed_14,SYNCBITNUMBER_14,SYNCBITSTARTPOS_14);
		syncOrPilotConnect(recvParaDataCmd.pilotBitSeq,pilot_bit_speed_14,PILOTBITNUMBER_14,PILOTBITSTARTPOS_14);
		/*接收各跳符号数和接收各跳周期数计算*/
		recvBitAndPeriodNum();
		for(int i = 0;i < 90;i++)
		{
			recvParaDataCmd.recvHopBitNum[i] 	= (((headTailFlag[i] & 0x01) << 31) | (recvBitNum[i] & 0x7fffffff));
			recvParaDataCmd.recvHopPeriodNum[i] = recvPeriodNum[i];
		}
		totalPNSpeed14();					
		memcpy(recvParaDataCmd.syncBitSeqSpeed14,recvParaDataCmd.syncBitSeq,384*4);
		syncOrPilotConnect(recvParaDataCmd.syncBitSeqSpeed14,PN_bit_head,PNBITHEADMAX,SYNCBITSTARTPOS_14);

    }
    else
	{  
        for(i = 0;i < sizeof(PN_syncBitSeq);i++)
        {
        	memcpy(recvParaDataCmd.syncBitSeq,PN_syncBitSeq,sizeof(recvParaDataCmd.syncBitSeq));
        }
        for(i = 0;i < sizeof(PN_pilotBitSeq);i++)
        {
        	memcpy(recvParaDataCmd.pilotBitSeq,PN_pilotBitSeq,sizeof(recvParaDataCmd.pilotBitSeq));
        }
    }   
	recvParaDataCmd.freqMonitorSwitch = freqMonitorSwi;
	recvParaDataCmd.disturbRemoveSwitch = disturbRemoveSwi;
	writeMsg(PS2PL_RECVPARA_CHN_A_CH, &recvParaDataCmd, sizeof(recvParaDataCmd));
    
	return ;
}
/*发射参数下发函数*/
void setSendPara(int waveMode, uint8_t *data, int len)
{
	int i;
    unsigned char seq;
    unsigned char *ptr;
    unsigned int  time_freq_delay = 0;
    unsigned int  send_dly_ctrl;
    int delay;
	
    g_sendParaData.sendDlyCtrl = send_dly_data;
    
    setChannalPara(&g_sendParaData.chanpara, CHANNEL_SEND, waveMode);/* 1-收 0-发 */
	for( i = 0; i < 105; i++)
	{
		time_freq_delay              =   temp_send_timedelay[i];
		g_sendParaData.freqDelay[i]  = time_freq_delay;
	}
    if(waveMode <= ZF1P5_HOP_4096K) 
    {
        SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, waveMode, 
						g_sendParaData.sendSyncCode, g_sendParaData.launchPilot);
    }
	if(waveMode >= KJ1P5_HOP_5P3K && waveMode <= KJ1P5_HOP_36K) 
	{
        SynPilotPnCalc_BaseHop(Var_seq_95_0, TOD_95_0, 0,  waveMode, g_sendParaData.sendSyncCode);
	}
    else if(waveMode == KJ1P5_HOP_128K) 
    {
        SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, waveMode, 
						g_sendParaData.sendSyncCode, g_sendParaData.launchPilot);
    }
    else if(waveMode == KJ1P5_FIX_128K) 
    {
        loadFixSync(waveMode, g_sendParaData.sendSyncCode);
        loadFixPilot( g_sendParaData.launchPilot);
    }    
    else if(waveMode == KJ1P5_FIX_256K) 
    {
        loadFixSync(waveMode, g_sendParaData.sendSyncCode);
        loadFixPilot( g_sendParaData.launchPilot);
    }
  
	overTurn32Bit(g_sendParaData.sendSyncCode,120);
    overTurn32Bit(g_sendParaData.launchPilot,8);
	switch(waveMode)
	{
		case 8:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			memset(g_sendParaData.sendSyncCode,0,sizeof(g_sendParaData.sendSyncCode));
			syncOrPilotConnect(g_sendParaData.sendSyncCode,sync_bit_speed_8,SYNCBITNUMBER_8,SYNCBITSTARTZERO);
			syncOrPilotConnect(g_sendParaData.sendSyncCode,pilot_bit_speed_8,PILOTBITNUMBER_8,PILOTBITSTARTZERO);
			break;
		case 9:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			memset(g_sendParaData.sendSyncCode,0,sizeof(g_sendParaData.sendSyncCode));
			syncOrPilotConnect(g_sendParaData.sendSyncCode,sync_bit_speed_9,SYNCBITNUMBER_9,SYNCBITSTARTZERO);
			syncOrPilotConnect(g_sendParaData.sendSyncCode,pilot_bit_speed_9,PILOTBITNUMBER_9,PILOTBITSTARTZERO);
			break;
		case 16:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			memset(g_sendParaData.sendSyncCode,0,sizeof(g_sendParaData.sendSyncCode));
			syncOrPilotConnect(g_sendParaData.sendSyncCode,sync_bit_speed_16,SYNCBITNUMBER_16,SYNCBITSTARTZERO);
			syncOrPilotConnect(g_sendParaData.sendSyncCode,pilot_bit_speed_16,PILOTBITNUMBER_16,PILOTBITSTARTZERO);
		case 14:
			memset(g_sendParaData.launchPilot,0,sizeof(g_sendParaData.launchPilot));
			memset(g_sendParaData.sendSyncCode,0,sizeof(g_sendParaData.sendSyncCode));
			syncOrPilotConnect(g_sendParaData.sendSyncCode,sync_bit_speed_14,SYNCBITNUMBER_14,SYNCBITSTARTZERO);
			syncOrPilotConnect(g_sendParaData.sendSyncCode,pilot_bit_speed_14,PILOTBITNUMBER_14,PILOTBITSTARTZERO);
			break;
		default:
			break;
	}

    /*发射端符号数和发射周期数*/
    recvBitAndPeriodNum();
    for(int i = 0;i < 90;i++)
    {
    	g_sendParaData.sendHopBitNum[i] 	= (((headTailFlag[i] & 0x01) << 31) | (recvBitNum[i] & 0x7fffffff));
    	g_sendParaData.sendHopPeriodNum[i]  = recvPeriodNum[i];
    }
    g_sendParaData.modulatPattern.modulatMode = 0;
    g_sendParaData.rateAndBlockLen.rate = waveMode;
    g_sendParaData.rateAndBlockLen.blockLen = slotLenth;
    g_sendParaData.startModulatPulse = 0;
    
	memset(g_sendParaData.data, 0, sizeof(g_sendParaData.data));
    memcpy(g_sendParaData.data, data, len);

    /* 
     * 主机计算 跳频序列，光纤发送给 前端 
    */
	writeMsg(PS2PL_SENDPARA_CHN_A_CH, &g_sendParaData, sizeof(SendParaData_ChanA_t));
	
    DebugData_setTxPara2PlNum++;
    Debug_PrintDataArr("send Para", &g_sendParaData, 4000, Debug_RTFlag);
    Debug_PrintDataArr("\n\nfreqCode", g_sendParaData.freqCode, 600, Debug_RTFlag);
	if(Debug_RTFlag) 
	{
		printf("Send Data to PL, rate:%d, len:%d\n", waveMode, len);
		ptr = (unsigned char *)data;
		for (int i = 0; i <  len; i++)
		{
			printf("%02x ", *(ptr + i));
		}
		printf("\n");
	}
    return;
}
