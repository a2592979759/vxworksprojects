#include "mac.h"
#include "main.h"

unsigned int test_waveSpeed = 1;//速率档
unsigned int g_SlotMode = 1;    //时隙模式  1:当前处于时隙模式1下，2:当前处于时隙模式2
unsigned int g_FarmType = 1;    /*该时隙发送帧或接收帧消息类型：控制帧：0x01   数据帧：0x02*/
unsigned int g_SymbolSpeed = DATA_SYMBOL_16M; //符号速率等级     00->2M，01->4M，10->8M，11->16Msps
unsigned int g_PackCnt = 0;//发包计数
/*信道控制参数函数*/
int setChannalPara(chanCtrlPara_t *ctrlPara, unsigned int R_T_Flag,unsigned int speed)
{
    ctrlPara->symbolspeed = g_SymbolSpeed;
    ctrlPara->speed = speed;
    ctrlPara->cascadeSlot    = 0;
    ctrlPara->workMode  = 0;
    ctrlPara->R_T_Status = R_T_Flag;
    ctrlPara->framType   = g_FarmType;
    ctrlPara->GPIOPin   = 0;
    return 0;
}

void setRecvPara(unsigned int speed)
{
	g_SymbolSpeed = DATA_SYMBOL_16M;
	/* 2-收 1-发 0 空*/
    setChannalPara(&g_SendMsg.chanpara, CHANNEL_RECV, speed);
    memcpy(g_SendMsg.data, g_srcData,782);
    memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A), &g_SendMsg, sizeof(g_SendMsg));//下发测试数据

	XGpioPs_WritePin(&Gpio, EMIO0_SENDMSG, 0x0);
	XGpioPs_WritePin(&Gpio, EMIO0_SENDMSG, 0x1);
	return ;
}

unsigned int g_printSendData = 10;
void setSendPara(int waveMode, unsigned char *data, int len)
{

    /* 2-收 1-发 0 空*/
	g_SymbolSpeed = DATA_SYMBOL_16M;
    setChannalPara(&g_SendMsg.chanpara, CHANNEL_SEND, waveMode);

    //315;      315;   625;     2500;    6250        bit
    //39.375;   ~;     78.125;  312.5;   781.25		 Byte
    //40        40     79       313      782
    //10        10     19.75    78.25	 195.5

    g_SendMsg.receiveValid = 0;/*接收有效数据*/

#if 0
    memcpy(g_SendMsg.data, g_srcData,782);
#else//带时隙编号的递增数
    g_SendMsg.data[0] = g_SlotNum;
    g_SendMsg.data[1] = ++g_PackCnt;
    memcpy(&g_SendMsg.data[2], g_srcData1, 194 * 4);
#endif
	if(g_printSendData)
	{
//		Debug_PrintArrUint32(1, "SendData", (unsigned int *)g_SendMsg.data, 782 / 4, 16);
		Debug_PrintArrUint32(1, "SendData", (unsigned int *)g_SendMsg.data, 20, 10);
		g_printSendData--;
	}
	g_SendMsg.netstat = g_SlotMode;


    memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A), &g_SendMsg, sizeof(g_SendMsg));//下发测试数据

	XGpioPs_WritePin(&Gpio, EMIO0_SENDMSG, 0x0);
	XGpioPs_WritePin(&Gpio, EMIO0_SENDMSG, 0x1);

    return;
}
void setEmptyPara()
{

    /* 2-收 1-发 0 空*/
    setChannalPara(&g_SendMsg.chanpara, CHANNEL_EMPTY, test_waveSpeed);
    memcpy(g_SendMsg.data, g_srcData,782);
    memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A), &g_SendMsg, sizeof(g_SendMsg));//下发测试数据

	XGpioPs_WritePin(&Gpio, EMIO0_SENDMSG, 0x0);
	XGpioPs_WritePin(&Gpio, EMIO0_SENDMSG, 0x1);

    return;
}
/* author:lqq
 * 功能：数据拼接，32bit拆分为8bit,即unsigned int --> unsigned char
 * */
void data_handle(unsigned char *buf,unsigned int *tmparr,unsigned int arrlen,unsigned int buflen)
{
	unsigned int i,j;
	unsigned int arr_len = arrlen;
	/*防止溢出*/
	memset(buf,0,buflen);
	for (i = 0; i < arr_len; i++)
	{
		for(j = 0;j < 4;j++)
		{
			buf[i*4+j] = (*(tmparr + i) >> (j*8)) & 0xFF;
		}
	}
	return ;
}

unsigned char buffer[8192] = {0};
/*
 * author ：lqq
 * 功能：数据填充
 * */
void DataSrcFill(int waveMode)
{
//	switch(waveMode)
//	{
//		case ZF1P5_HOP_64K      :data_handle(buffer,turbo_scrmbdat_64k,(sizeof(turbo_scrmbdat_64k)/sizeof(turbo_scrmbdat_64k[0])),8192)											  ;break;
//		case ZF1P5_HOP_128K     :data_handle(buffer,turbo_scrmbdat_128k,(sizeof(turbo_scrmbdat_128k)/sizeof(turbo_scrmbdat_128k[0])),8192)										  ;break;
//		case ZF1P5_HOP_256K	    :data_handle(buffer,turbo_scrmbdat_256k,(sizeof(turbo_scrmbdat_256k)/sizeof(turbo_scrmbdat_256k[0])),8192)										  ;break;
//		case ZF1P5_HOP_512K     :data_handle(buffer,turbo_scrmbdat_512k,(sizeof(turbo_scrmbdat_512k)/sizeof(turbo_scrmbdat_512k[0])),8192)										  ;break;
//		case ZF1P5_HOP_1024K    :data_handle(buffer,turbo_scrmbdat_1024k,(sizeof(turbo_scrmbdat_1024k)/sizeof(turbo_scrmbdat_1024k[0])),8192)									  ;break;
//		case ZF1P5_HOP_2048K    :data_handle(buffer,turbo_scrmbdat_2048k,(sizeof(turbo_scrmbdat_2048k)/sizeof(turbo_scrmbdat_2048k[0])),8192)									  ;break;
//		case ZF1P5_HOP_4096K    :data_handle(buffer,turbo_scrmbdat_4096k,(sizeof(turbo_scrmbdat_4096k)/sizeof(turbo_scrmbdat_4096k[0])),8192)									  ;break;
//		default:break;
//	}
	return ;
}
unsigned int g_testDataSrc = 5;
void test_setSendPara(unsigned int waveMode)
{
//	unsigned int temp_buf[4096] = {0};
	int i = 0;
//    int len = rate2LenCrc(waveMode);
	int len = 782;//字节数
    switch(g_testDataSrc)
	{
		case 0:memset(buffer,0,8192),memset(buffer,0,len);break;
		case 1:memset(buffer,0,8192),memset(buffer,1,len);break;
		case 2:memset(buffer,0,8192),memset(buffer,0xff,len);break;
//		case 3:memset(buffer,0,8192),memcpy(buffer,randomDataSrc,len);break;
		case 4:memset(buffer,0,8192);for(i = 0 ;i < len;i++)buffer[i] = i;break;
		case 5:DataSrcFill(waveMode);break;
	default:break;
	}


    setSendPara(waveMode,buffer, len);


    return ;
}

