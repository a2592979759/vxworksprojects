#ifndef _MAC_H_
#define _MAC_H_

#include "stdint.h"				






				

//######################接收消息############################
typedef struct{	//接收消息特征					                              
	unsigned int shixi				:16;							/*时隙 */
	unsigned int chaozhen			:16;							/*超帧*/
	unsigned int receiveDataLen		:16;							/*接收数据长度（字节）*/
	unsigned int speed				:16;							/*同步速率档信息（1~15档）*/
	unsigned int SNR;											/*接收SNR*/
    int16_t ret;
    int16_t tiaohao;
//			 int res;//预留
}RecvMsgFeat;													
																  
typedef struct{//译码结果						                              
	unsigned int shixi				:16;							/*时隙 */
	unsigned int chaozhen			:16;							/*超帧*/
	unsigned int clockcycle;									/*时钟周期偏移量*/
}TOARecvTime;


typedef struct{	//接收消息				                              
	RecvMsgFeat 	recvMsgFeat;								/*接收消息特征*/
	TOARecvTime		antTOARecvTimeGap;							/*TOA接收时隙*/
//	unsigned int 	FpgaV7WordFlag;     						/*程序运行正常标志*/
	        char    FpgaV7WordFlag;
	        char    crcflag;
	        char    res1;
	        char    res2;
	unsigned int 	recvData[1600];								/*接收数据*/
	unsigned int 	res[93];									/*预留*/									/*预留*/

}RecvMsg_t;					/*接收消息*/
																  

typedef enum { 
    FREQ_MODE_HLC =1,   										/* 定频模式 */
	FREQ_MODE_FH = 2,   										/* 跳频模式 */
	FREQ_MODE_CW        										/* 单载波模式 */
} FreqMode_t;										
										
typedef enum { 										
	NET_WORK_MODE = 1,  										/* 组网模式 */
	SINGLE_WORK_MODE    										/* 禁发模式 */
} WorkMode_t;
enum{
	CHANNEL_EMPTY = 0,	//空时隙
	CHANNEL_SEND,		//发时隙
	CHANNEL_RECV		//收时隙
};

/*用户数据长度*/
enum
{//字节取整
    DATA_LEN_NETIN   = 40,    							/*315bit = 39.375Byte    */
    DATA_LEN_250K  = 40,    							/*315bit = 39.375Byte    */
    DATA_LEN_500K  = 79,    							/*625bit = 78.125Byte    */
    DATA_LEN_2M = 313,  									/*2500bit = 312.5Byte    */
    DATA_LEN_5M = 782,									/*6250bit = 781.25Byte   */

};/* 数据传输长度定义，单位：Byte，加16bit CRC 与尾部填充bit*/

enum{//速率档
	DATA_RATE_NETIN = 0,
	DATA_RATE_250K = 1,
	DATA_RATE_500K = 2,
	DATA_RATE_2M = 3,
	DATA_RATE_5M = 4
};
enum{//符号速率档
	DATA_SYMBOL_2M = 0,
	DATA_SYMBOL_4M = 1,
	DATA_SYMBOL_8M = 2,
	DATA_SYMBOL_16M = 3
};
extern unsigned int g_SlotMode;
extern unsigned int g_FarmType;    /*该时隙发送帧或接收帧消息类型：控制帧：0x01   数据帧：0x02*/
extern unsigned int g_SymbolSpeed  ; //符号速率等级     00->2M，01->4M，10->8M，11->16Msps
extern unsigned int test_waveSpeed;
extern unsigned int g_testDataSrc;
extern unsigned int g_PackCnt;
void setRecvPara();
//void setSendPara(int waveMode, unsigned char *data, int len);
void setEmptyPara();
void data_handle(unsigned char *buf,unsigned int *tmparr,unsigned int arrlen,unsigned int buflen);
void test_setSendPara(unsigned int waveMode);

/* 设置全局变量方便调试 */
#endif


