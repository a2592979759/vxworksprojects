#ifndef _MAC_H_
#define _MAC_H_
#include "debugSysLog.h"
extern unsigned int QD_OpenClose_State_Swi;
extern unsigned int g_u32_singleCarrier;
extern unsigned int slotSkewUs; 		//MATLAB控制时隙偏移
#define DEMO_ADD
/*信道收发控制 1-收 0-发 */
#define CHANNEL_RECV			 	1
#define CHANNEL_SEND			 	0

#define ZF1P5_HOP_64K    1
#define ZF1P5_HOP_128K   2
#define ZF1P5_HOP_256K   3
#define ZF1P5_HOP_512K   4
#define ZF1P5_HOP_1024K  5
#define ZF1P5_HOP_2048K  6
#define ZF1P5_HOP_4096K  7

#define ZHUOJIAN_RATE_HOP_8 8
#define ZHUOJIAN_RATE_HOP_9 9

#define KJ1P5_HOP_5P3K   10
#define KJ1P5_HOP_12K    11
#define KJ1P5_HOP_18K    12
#define KJ1P5_HOP_36K    13
#define KJ1P5_HOP_128K   15

#define VOICE_RATE_HOP_16   16					//话音，2024.8.26添加
#define VOICE_RATE_HOP_14   14					//14档，2024-9-11
#define KJ1P5_FIX_128K   17
#define KJ1P5_FIX_256K   18

#define  	PAYLOAD_LEN_64K       	189 
#define  	PAYLOAD_LEN_128K      	378
#define  	PAYLOAD_LEN_256K      	756
#define  	PAYLOAD_LEN_512K      	1512
#define  	PAYLOAD_LEN_1024K     	3024
#define  	PAYLOAD_LEN_NET_M     	126
#define  	PAYLOAD_LEN_12K       	126
#define  	PAYLOAD_LEN_18K       	189
#define  	PAYLOAD_LEN_36K       	378

#define     MAC_FRAME_HEAD_LEN      3
#define MAX_FRAME_LEN				4700							/* 最大消息长度 */
#define MAX_MALLOC_LEN      		20000							/* 最大内存分配值 */
#define BLK_HOP_FREQ_NUM         	122   						    /* 一次计算得到的频率点数 */

#define PARA_SET_SUCCEED	0x01								    /* 成功 */
#define PARA_SET_FAIL		0x02								    /* 失败 */
							
#define RATE_RANGE_NUM		3									    /* 速率等级数，记录传输速率等级数  */
							
#define MASK_BITS_1         1
#define MASK_BITS_2         3
#define MASK_BITS_3         7
#define MASK_BITS_4         15
#define MASK_BITS_5         31
#define MASK_BITS_6         63
#define MASK_BITS_7         127
#define MASK_BITS_8         255
#define MASK_BITS_9         511
#define MASK_BITS_10        1023
#define MASK_BITS_11        2047
#define MASK_BITS_12        4095
#define MASK_BITS_15        0x7FFF
#define MASK_BITS_16        0xFFFF
#define MASK_BITS_19        0x7FFFF
#define MASK_BITS_20        0xFFFFF
#define MASK_BITS_21        0x1FFFFF
#define MASK_BITS_22        0x3FFFFF
#define MASK_BITS_23        0x7FFFFF
#define MASK_BITS_24        0xFFFFFF
#define MASK_BITS_25        0x1FFFFFF
#define MASK_BITS_28        0xFFFFFFF
extern unsigned int g_u32_PowerSwitch;
enum
{
    DATA_RATE_ANY,  
    DATA_RATE_64K   = 1,
    DATA_RATE_128K  = 2,
    DATA_RATE_256K  = 3,
    DATA_RATE_512K  = 4,
    DATA_RATE_1024K = 5,    			 
    DATA_RATE_2048K = 6,
    DATA_RATE_4096K = 7,
    ZHUOJIAN_RATE_8 = 8,
    ZHUOJIAN_RATE_9 = 9,
    DATA_RATE_5P3K  = 10,  		 	     
    DATA_RATE_12K   = 11, 
    DATA_RATE_18K   = 12, 	    	     
    DATA_RATE_36K   = 13,
    DATA_RATE_14   = 14,
    KJ1P5_DATA_RATE_128K   = 15,
    VOICE_RATE_16	= 16,
    KJ1P5_DATA_RATE_FIX_128K   = 17,
    KJ1P5_DATA_RATE_FIX_256K   = 18
};/* 数据传输速率定义 */


enum syncCodeLen{
		sCL_DATA_RATE_64K   	= 18,
		sCL_DATA_RATE_128K  = 18,
		sCL_DATA_RATE_256K  = 18,
		sCL_DATA_RATE_512K  = 18,
		sCL_DATA_RATE_1024K = 18,
		sCL_DATA_RATE_2048K = 18,
		sCL_DATA_RATE_4096K = 18,
		sCL_DATA_RATE_5P3K  = 35,
		sCL_DATA_RATE_12K   = 17,
		sCL_DATA_RATE_18K   			= 17,
		sCL_DATA_RATE_36K   			= 17,
		sCL_KJ1P5_DATA_RATE_128K 	= 12,
		sCL_KJ1P5_DATA_RATE_FIX_128K = 6,
		sCL_KJ1P5_DATA_RATE_FIX_256K = 6
};


enum syncCodeStart{
	sCS_DATA_RATE_64K   			= 0,
	sCS_DATA_RATE_128K  			= 18,
	sCS_DATA_RATE_256K  			= 36,
	sCS_DATA_RATE_512K  			= 54,
	sCS_DATA_RATE_1024K 			= 72,
	sCS_DATA_RATE_2048K 			= 90,
	sCS_DATA_RATE_4096K 			= 36,
	sCS_DATA_RATE_5P3K  			= 90,
	sCS_DATA_RATE_12K   			= 125,
	
	sCS_DATA_RATE_18K   			= 142,
	sCS_DATA_RATE_36K   			= 159,
	sCS_KJ1P5_DATA_RATE_128K 		= 176,
	sCS_KJ1P5_DATA_RATE_FIX_128K 	= 188,
	sCS_KJ1P5_DATA_RATE_FIX_256K 	= 194
};


enum pilotCodeLen{
	pCL_DATA_RATE_64K   			= 4,
	pCL_DATA_RATE_128K  			= 4,
	pCL_DATA_RATE_256K  			= 4,
	pCL_DATA_RATE_512K  			= 2,
	pCL_DATA_RATE_1024K 			= 2,
	pCL_DATA_RATE_2048K 			= 2,
	pCL_DATA_RATE_4096K 			= 2,
	pCL_DATA_RATE_5P3K  			= 1,
	pCL_DATA_RATE_12K   			= 1,
	pCL_DATA_RATE_18K   			= 1,
	pCL_DATA_RATE_36K   			= 1,
	pCL_KJ1P5_DATA_RATE_128K 		= 2,
	pCL_KJ1P5_DATA_RATE_FIX_128K 	= 1,
	pCL_KJ1P5_DATA_RATE_FIX_256K 	= 1
};


enum pilotCodeStart{
	pCS_DATA_RATE_64K   			= 0,
	pCS_DATA_RATE_128K  			= 4,
	pCS_DATA_RATE_256K  			= 8,
	pCS_DATA_RATE_512K  			= 12,
	pCS_DATA_RATE_1024K 			= 16,
	pCS_DATA_RATE_2048K 			= 8,
	pCS_DATA_RATE_4096K 			= 8,
	pCS_DATA_RATE_5P3K  			= 20,
	pCS_DATA_RATE_12K   			= 21,
	pCS_DATA_RATE_18K   			= 22,
	pCS_DATA_RATE_36K   			= 23,
	pCS_KJ1P5_DATA_RATE_128K 		= 24,
	pCS_KJ1P5_DATA_RATE_FIX_128K 	= 26,
	pCS_KJ1P5_DATA_RATE_FIX_256K 	= 27
};

/*前置定义*/
typedef struct
{
	unsigned int blockLen:4;									 /*用户数据块长度*/
	unsigned int res:4;						
	unsigned int res2:8;						
	unsigned int res3:8;						
	unsigned int res4:8;						
}userBlockLen_t;						
						
typedef struct {						
    unsigned int resv               :1;						
    unsigned int powerSwitch        :1; 						 /* 功放直通开关 */
    unsigned int filterSwitch       :1; 						 /* 滤波器直通开关 */
    unsigned int R_T_Status         :1; 						 /* 下一帧收发状态 1 shou, 0 fa */
    unsigned int chanRate           :5; 						 /* 速率等级 */
    unsigned int chanPower          :3; 						 /* 功率等级 */
    unsigned int chanWrkMd          :4; 						 /* 工作模式 */
    unsigned int waveMd             :1; 						 /* 工作波形 0：1.5波形（默认）； 1：1.0波形 */
    unsigned int typeRate           :1; 						 /* 速率档类型 置0 */
    unsigned int N           		:4; 						 /* N = 1~4 时隙块长度 */
    unsigned int resv1              :1;
    unsigned int resv2              :2;
    unsigned int resv3              :2;
    unsigned int resv4              :5;
} chanCtrlPara_t;


typedef struct{
	unsigned long long syncCodeL	:32;
	unsigned long long syncCodeH	:32;
}SyncCode_t;


typedef struct{
	unsigned int res				:1;	
	unsigned int dbgStatisticalReset:1;							/* 调试统计复位 */
	unsigned int msgSequence		:3;							/* 本地用户信息序列 */
	unsigned int modulatFlag		:1;							/* 调制序列测试开关 */
	unsigned int FreqMode			:1;							/* 频率模式*/
	unsigned int modulatMode		:1; 						/* 调制模式标识 */
	unsigned int res1				:8;						
	unsigned int res2				:8;						
	unsigned int res3				:8;						
}modPattern_t;						
						
typedef struct{						
	unsigned int rate				:8;							/* 速率档 */
	unsigned int blockLen			:4;							/* 块长度 */
	unsigned int res				:4;
	unsigned int res2				:8;
	unsigned int res3				:8;
}rateAndBlockLen_t; 


typedef struct{
	unsigned int second 		:6,
				res6 			:2,
				minitus			:6,
				res5 			:2,
				hour 			:5,
				res4 			:11;
	unsigned int day 			:5,
				 res3 			:3,
				 month 			:4,
				 res2 			:4,
				 year 			:16;
//				 res1 			:10;
}Ps2plNetTime_t;

typedef struct{
	unsigned int fenzu				:2;							/*分组*/
	unsigned int shixi				:9;							/*时隙*/
	unsigned int shizhen			:6;							/*时帧*/
	unsigned int shiyuan			:7;							/*时元*/
	unsigned int zhuojian			:2;							/*着舰*/
	unsigned int res1				:6;						      
}TimeGap_t;						                                  
																  
typedef struct{						                              
	int  		    slotShift;									/*时隙设置*/
	int	            timeShift;									/*时钟偏移*/
}TimeSet_Cmd;													/*时间设置与校准指令*/



typedef struct{
	unsigned int    sendDlyCtrl;								/*发射时延控制 单位10ns*/
	unsigned int    sendSpeedCfg;								/*发射速率配置            NULL*/
	chanCtrlPara_t  chanpara;          	    					/*信道控制参数 */
	unsigned int    sendSyncCode[120];							/*发射同步码           NULL*/
	unsigned int    launchPilot[8];		    					/*发射导频              NULL*/
	unsigned int    hopTable[122];		    					/*发射跳频图样         NULL	*/
	unsigned int    scramble[512];								/*扰码*/
	unsigned int    freqDelay[105];							    //跳频图案的延时          valid
	unsigned int 	sendHopPeriodNum[90];						//发射各跳周期数，14档各跳周期（以102.4MHz时钟计数的长度数值），共90跳，每跳参数bit宽度32。
	unsigned int 	sendHopBitNum[90];							//发射各跳bit数，14档各跳的比特数同步跳20跳+70跳数据跳。每跳参数bit宽度32bit。
	unsigned int    res1[486];              					  
	modPattern_t    modulatPattern;	        					/*调制模式*/
	rateAndBlockLen_t rateAndBlockLen;	    					/*速率档、块长度*/
	unsigned int    startModulatPulse;							/*开启调制脉冲*/
	unsigned int    data[4096];			    					/*用户信息比特*/
	unsigned int    freqCode[160];								/*发射同步跳频点+数据跳频点*/
	unsigned int    res2[93];
}SendParaData_ChanA_t;


typedef struct{
    /* 290状态使用的参数，部分使用 */
    unsigned int     calibDelay;								/*秒脉冲校准时延，写固定值，暂定0x40*/
	unsigned int     syncStatFlag;     //同步状态指示
	unsigned int     syncThread[3];     						/*同步门限*/
	chanCtrlPara_t   chanpara;          						/*信道控制参数                valid*/
	unsigned int     res1[15];						              
	SyncCode_t       syncCode_A[60];							/*A路同步码*/
	unsigned int     pilotFreq[8];	    						/*A路导频*/
	unsigned int     hopTable[122];								/*跳频图样*/
	unsigned int     freqDelay[106];							/*跳频图案的延时          valid*/
	unsigned int     disturbStatus;     						/*干扰状态 0-无干扰，1-有干扰*/
	unsigned int     threadPara[32];    						/*门限参数      valid*/
	unsigned int     freqShiftDrc;      						/*频率计算的偏移方向*/
	unsigned int     res2[101];	        						/*备用*/

    /* 新的接收参数 */
    unsigned int 	sendSlotLocation;							/*发射时隙参考位置*/
	unsigned int 	recvWorkMode;				    			/*工作模式 0-（1~8档）1-（11~15档） 2-（16~18档）*/
	modPattern_t    modulatPattern;								/*调制模式*/
	unsigned int 	freqCode[160];				    			/*同步跳频点+数据跳频点*/
																  
	unsigned int 	syncBitSeq[384];							/*同步跳比特序列*/
	unsigned int 	pilotBitSeq[48];							/*导频序列*/
	unsigned int 	hopCorrectFactor[256];		 				/*跳频图案纠正因子*/
	unsigned int    freqMonitorSwitch;							//频谱监测旁开控制，0频谱监测正常工作默认为0
	unsigned int    disturbRemoveSwitch;						//干扰去除旁开控制，0干扰去除正常工作默认为0
	unsigned int 	recvHopPeriodNum[90];						//接收各跳周期数，14档各跳周期（以102.4MHz时钟计数的长度数值），共90跳，每跳参数bit宽度32。
	unsigned int 	recvHopBitNum[90];							//接收个跳bit数，14档各跳的比特数同步跳20跳+70跳数据跳。每跳参数bit宽度32bit。
	unsigned int 	syncBitSeqSpeed14[432];						//2024-9-24下发14档以及各档位拼接的pn，257+165=422(最少需要423)
	
}RecvPara_ChanA_t;

typedef struct{
	TimeGap_t 		timeGap;									/*时隙设置*/
	unsigned int	timeShift;									/*时钟偏移*/
}TimeSet_Res;													/*时间上报*/
																  
typedef struct{						                              
	unsigned int fenzu				:2;							/*分组 (0~1)*/
	unsigned int shixi				:9;							/*时隙 (2 ~ 10)*/
	unsigned int shizhen			:6;							/*时帧*/
	unsigned int shiyuan			:7;							/*时元*/
	unsigned int speed				:5;							/*速率档位*/
	unsigned int res1				:3;							/*保留*/
}RecvMsgFeat;													/*接收消息特征*/
																  
typedef struct{						                              
	unsigned int decErrorSymCount	:14;						/*译码错误符号数目*/
	unsigned int res				:10;						/**/
	unsigned int iteratCount		:6;							/*迭代次数（0~63）*/
	unsigned int decFailFlag		:1;							/*译码失败标志（1=失败；0=成功）*/
	unsigned int decErrorFlag		:1;							/*译码错误标志（1=有错；0=无错）*/
}DecodeResult;													/*译码结果*/
																  
typedef struct{						                              
	RecvMsgFeat 	recvMsgFeat;								/*接收消息特征*/
	DecodeResult	decResult;									/*译码结果*/
	unsigned int	antRoughSyncPeak;							/*天线的粗同步相关峰值*/
	unsigned int	antFreqShiftTime;							/*天线的粗同步偏移时刻*/
	unsigned int	antFineSync;								/*天线的精同步偏移时刻*/
	RecvMsgFeat		antTOARecvTimeGap;							/*TOA接收时隙*/
	int	            antTOA;										/*天线的TOA--TOA测量值，单位10ns*/
	unsigned int	antTOAFrontPeak;							/*天线的TOA相关值第前次锋值*/
	unsigned int	antTOAPeak;									/*天线的TOA相关值的锋值*/
	unsigned int	antTOARearPeak;								/*天线的TOA相关值第后次锋值*/
																  
	unsigned int 	encodeFinished;								/*编码结束标志*/
	unsigned int 	FpgaV7WordFlag;     						/*程序运行正常标志*/
	unsigned int 	modSymbolNums;	    						/*单帧发送的调制符号数*/
	unsigned int 	dbgSendFrames;	    						/*发送帧数*/
	unsigned int	rateRessult;								/*检测速率档结果*/
	unsigned int	TOA;										/*TOA结果0~14*/
	
	int   			FiberTimeDelay;  							/*光纤测量值，单位ns*/
	int   			ChnnalSNR;									/*信道SNR估计单位db*/
	
	unsigned int	res1;	            						/**/
	unsigned int	res2[126];          						/**/
	unsigned int 	recvData[4096];								/*接收数据*/
	unsigned int 	res3[367];									/*预留*/
//	unsigned int 	dataReady;									/*数据准备好标志*/
}RecvMsg_Res_t;													/*接收消息*/
																  
typedef struct{						                              
	unsigned int 	sendMsgEnCount;								/*发射消息使能个数*/
	unsigned int 	sendMsgFinishCount;							/*发射消息完成个数*/
	unsigned int 	recvMsgCount;								/*接收消息个数*/
	unsigned int 	syncCapMsgCount;							/*同步捕获个数*/
	unsigned int 	demodCount;									/*解调个数*/
	unsigned int 	decodeCount;								/*译码个数*/
	unsigned int 	res1;										/*备用*/
}MsgInfo_Res;													/*消息统计上报*/

#ifdef DEBUG_SMALL_PS2PL
    typedef enum { 
    FREQ_MODE_HLC =1,   										/* 定频模式 */
	FREQ_MODE_FH = 2,   										/* 跳频模式 */
	FREQ_MODE_CW        										/* 单载波模式 */
} FreqMode_t;										
										
typedef enum { 										
	NET_WORK_MODE = 1,  										/* 组网模式 */
	SINGLE_WORK_MODE    										/* 禁发模式 */
} WorkMode_t;


enum
{
    DATA_LEN_64K   = 0x007E,    								/*126Byte = 14Word  N=12*/
    DATA_LEN_128K  = 0x00FC,    								/*252Byte = 28Word */
    DATA_LEN_256K  = 0x01F8,    								/*504Byte = 56Word */
    DATA_LEN_512K  = 0x03F0,    								/*1008Byte = 112Word */
    DATA_LEN_1024K = 0x07E0,  									/*分成两个0x03F0(1008)字节，分别加CRC*/
    DATA_LEN_2048K = 0x0FC0,									/*分成两个0x07E0(2016)字节，分别加CRC*/
    DATA_LEN_4096K = 0x1F80,									/*分成两个0x0FC0(4032)字节，分别加CRC*/	
																
    ZHUOJIAN_LEN_RATE_8 = 0x007E,   							/*目前未定*/
    ZHUOJIAN_LEN_RATE_9 = 0x007E,	    						  
																
    DATA_LEN_5P3K  = 0x003F,    								/*63Byte = 7Word    N=12*/
    DATA_LEN_12K   = 0x0075,   									/*117Byte = 13Word  N=12*/
    DATA_LEN_18K   = 0x00AB,    								/*171Byte = 19Word  N=12*/
    DATA_LEN_36K   = 0x015F,    								/*351Byte = 39Word  N=12*/
    KJ1P5_DATA_LEN_128K  = 0x02FD,  							/*765Byte = 85Word  N=6*/
    KJ1P5_DATA_LEN_FIX_128K = 0x00FC,   						/*N=2*/
    KJ1P5_DATA_LEN_FIX_256K = 0x01F8    						/*N=2*/
};/* 数据传输长度定义，单位：Byte，未加16bit CRC */

/*加扰之前的数据要留意 2023.11.17长度对应有误*/
enum
{
    DATA_LEN_64K_CRC   = 0x0080,    							/*126Byte = 14Word  N=12   */
    DATA_LEN_128K_CRC  = 0x00FE,    							/*252Byte = 28Word */
    DATA_LEN_256K_CRC  = 0x01FA,    							/*504Byte = 56Word   506*/
    DATA_LEN_512K_CRC  = 0x03F2,    							/*1008Byte = 112Word */
    DATA_LEN_1024K_CRC = 0x07E4,  								/*分成两个0x03F0(1008)字节，分别加CRC*/
    DATA_LEN_2048K_CRC = 0x0FC4,								/*分成两个0x07E0(2016)字节，分别加CRC*/
    DATA_LEN_4096K_CRC = 0x1F84,								/*分成两个0x0FC0(4032)字节，分别加CRC*/	
																
    ZHUOJIAN_LEN_RATE_8_CRC = 0x00F8,  	    					  
    ZHUOJIAN_LEN_RATE_9_CRC = 0x057A,	    					  
																
    DATA_LEN_5P3K_CRC  = 0x0041,    							/*63Byte = 7Word    N=12  */
    DATA_LEN_12K_CRC   = 0x0078,   								/*117Byte = 13Word  N=12*/
    DATA_LEN_18K_CRC   = 0x00AE,    							/*171Byte = 19Word  N=12*/
    DATA_LEN_36K_CRC   = 0x0168,    							/*351Byte = 39Word  N=12*/
    DATA_LEN_SPEED_14  = 0x0300, 								/*765Byte = 85Word  14档数据，N值暂时未定，暂用15档用户长度*/
    KJ1P5_DATA_LEN_128K_CRC  = 0x0300, 							/*765Byte = 85Word  N=6*/
    VOICE_RATE_DATA_LEN_16	 = 0x0078,											
    KJ1P5_DATA_LEN_FIX_128K_CRC = 0x00FE,   					/*N=2*/
    KJ1P5_DATA_LEN_FIX_256K_CRC = 0x01FA    					/*N=2*/
};/* 数据传输长度定义，单位：Byte，加16bit CRC 与尾部填充bit*/



extern SendParaData_ChanA_t g_sendParaData;
extern unsigned int HLCfreqCode ; 								/* 设置全局变量方便调试 */
#endif

extern unsigned int send_dly_data;
extern unsigned int o_freq_monitor_set;							/*控制频谱监测上报*/
extern unsigned int QD_reboot;							/*控制前端重启*/
extern unsigned int debug_freqCodeStart ;					
extern unsigned int debug_freqCodeStep ;					
extern unsigned int g_recWorkMode; 								/* 收 工作模式*/
extern uint8_t buffer[8192];
extern TASK_ID DataRecv_TaskID;
extern unsigned int syncStatFlagAll;
int setChannalPara(chanCtrlPara_t *ctrlPara, int R_T_Flag, int speed);
void setWorkPara(int timeBase, int synSrc, int RFPower);
void setSendPara(int speed, unsigned char *data, int len);
void setRecvPara();
int Test_RT_freq();
void test_setSendPara(int waveMode );
unsigned short rate2LenCrc(unsigned char nRate);
void Debug_PrintDataArr(char *Promt, uint8_t *buf, int len, int switchs);
void testDataChange(unsigned int *pointer1,unsigned int len,unsigned int *pointer2);
void data_handle(unsigned char *buf,unsigned int *tmparr,unsigned int arrlen,unsigned int buflen);
#endif
