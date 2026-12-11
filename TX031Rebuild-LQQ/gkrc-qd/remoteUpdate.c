/*
 * remoteUpdate.c
 * 
 * @Author: zhouyu 
 * @Date:2024-01-30
 * @Description: 该文件为【前端】部分，通过光纤链路远程升级前端的.bit,.out
 *         
 * @Other
 * 	更新方法：
 * 	  主机串口
 * 	  FileSelect = file;    //file：1->前端PS、 2->前端PL、 3->前端V7、 4->前端K7
 * 	  UpdateStart = 1;      //开始更新 
 *
 */


/* vxworks include files. */
#include <vxWorks.h>
#include <semLib.h>
#include <msgQLib.h>
#include <taskLib.h>

#include <stdio.h>
#include <string.h>

#include "remoteUpdate.h"

#include "FiberRecv.h"
#include "pldriver.h"
#include "crc.h"

/* buf[0]1 2 3 4 5 6 7 8 ……
 *  ___________3__2__1__0_________________________________________________________________
 * |     4     |     4     |  2  |  2  |     4     |  2  |  2  |----------16364----------| 
 *   全包长度+1       包长度            创建文件     应答                  CRC     包数量    数据长度                                  数据
 *                          文件选择
 * 帧头：20Byte，第一个4字节到PL后会被丢掉；数据：16364Byte----->一共：16384Byte
 * */

unsigned char SendBuf[RUMAXMSGLEN];  //光纤链路全部数据缓存，封包完成的数据
unsigned int SendLength;
static unsigned char RuSendFiberTaskBuf[RUMAXMSGLEN];//发送光纤任务缓存

int UpdateStart = 0;  //升级开始:1->创建发送参数处理任务
int UpdateReset = 0;  //升级复位:1->从第一包开始发
int packCount = 0;    //收包计数
int ErrorCnt = 0;     //错包数
int TestCnt = 0;

unsigned int Ack = 0;//应答  无错误：0x1234， 错误：0x4321

unsigned char DataBuf[CHUNKSIZE];

SEM_ID SemWriteUpdate;           /* 远程升级 写光纤bram 互斥信号量 */ 
SEM_ID SemIntUpdate;             /* 中断信号量*/
MSG_Q_ID RufiberRecvQueue;        /* 远程升级 收光纤队列 */
MSG_Q_ID RufiberSendQueue;        /* 远程升级 发光纤队列 */

TASK_ID RuRecvFiberProc_TaskID;   /*接收光纤 参数处理任务*/

/*
 * @Author: zhouyu 
 * @Date:2024-03-01
 * @Description: 远程更新接收中断回调函数
 * @param
 * 		无
 * @return
 * 		无
 * */
void isr_RemoteUpdate()
{
	
    semGive(SemIntUpdate);  //远程更新前端所用
}
/*
 * @Author: zhouyu 
 * @Date:2024-01-30
 * @Description: 写数据至BRAM地址
 * @param
 * 		offset:地址偏移量
 * 		value:写入值
 * @return
 * 		无
 * */
void BramUpdateWrite(unsigned int offset, unsigned int value)
{
	*((unsigned int *)(BRAM_W_BASE+offset)) = value;
}

/*
 * @Author: zhouyu 
 * @Date:2024-01-30
 * @Description: 从BRAM地址读出数据
 * @param
 * 		offset:地址偏移量
 * @return
 * 		读出的数据值
 * */
unsigned int BramUpdateRead(unsigned int offset)
{
	unsigned int value;
	value = *((unsigned int *)(BRAM_R_BASE+offset));
	return value;
}
/*
 * @Author: zhouyu 
 * @Date:2024-01-30
 * @Description: 从BRAM中读出全部数据值缓存区
 * @param
 * 		buf:存数据缓存区
 * 		readlen:数据包长度
 * @return
 * 		成功返回0
 * */
int RuFibreToPSProc(unsigned char* buf, unsigned int* readlen)
{
	unsigned int i;
	unsigned int msgLenINT32;
	unsigned int tempVal;
	
	unsigned int dataLen;
	unsigned int temp;
	
	
	msgLenINT32 = BramUpdateRead(0);//除去第一个32位的记录包长的数据位的全包长度
	temp = BramUpdateRead(12);
//	printf("前端收msgLenINT32:%d\n", msgLenINT32);
	
	dataLen= ((temp >> 16) & 0xFF | ((temp >> 24) & 0xFF) << 8);
	*readlen = dataLen + 16;

	if (*readlen > RUMAXMSGLEN)
	{
		return -1;
	}
	
	for(i = 0;i < msgLenINT32;i++)     //读出数据
	{
		tempVal  = BramUpdateRead(i*4);
		*(buf+0) = (tempVal    ) & 0xFF;
		*(buf+1) = (tempVal>> 8) & 0xFF;
		*(buf+2) = (tempVal>>16) & 0xFF;
		*(buf+3) = (tempVal>>24) & 0xFF;
		buf += 4;
	}

	return 0;
}
/*
 * @Author: zhouyu 
 * @Date:2024-01-30
 * @Description: 接收光纤任务，等待中断从光纤中接收数据
 * @param
 * 		无
 * @return
 * 		无
 * */
void RuRecvFiberTask()
{
	
	int ret;
	unsigned int readLen;
	unsigned char buf[RUMAXMSGLEN];
	
	unsigned int temp;
	while(1)
	{
		ret = semTake(SemIntUpdate, WAIT_FOREVER);//一直等待中断
		if(ret == ERROR)
		{
			continue;//跳出本次循环
		}

		memset(buf, 0x00, RUMAXMSGLEN);
		RuFibreToPSProc(buf, &readLen);
	
		ret = msgQSend(RufiberRecvQueue,buf,readLen,NO_WAIT ,MSG_PRI_NORMAL);
		if(ret == ERROR)
		{
			printf("发送消息队列失败！\n");
			continue;
		}
	 } 

	return;
}
/*
 * @Author: zhouyu 
 * @Date:2024-02-21
 * @Description: 接收数据处理任务函数，将数据接收后进行校验，更新文件、返回Ack等等
 * @param
 * 		无
 * @return
 * 		无
 * */
void RuRecvFibreProcTask()
{
	FILE *fp;
	unsigned char fiberBuf[RUMAXMSGLEN];//光纤接收
	int msgLen;
	//   接收包数量      数据长度         创建文件标志         文件选择            
	int packNum, dataLen, creatFlag, fileSelect;
	int crcNew, crcOld;
	char *fileName;
	char *fileNameTemp;
	char *fileNameLast;
	
	while(1)
	{
/* 
 * 接收主机发过来的数据，解析出来
 *
 * 
 * */
		memset(fiberBuf, 0x00, RUMAXMSGLEN);
		msgLen = msgQReceive(RufiberRecvQueue, fiberBuf, RUMAXMSGLEN, WAIT_FOREVER);//一直等待消息发送过来
		if(msgLen == ERROR)
		{
			continue;
		}
		
#if 0   //1 测试通信链路
		creatFlag = fiberBuf[4];
		fileSelect = fiberBuf[5];
		crcOld = (fiberBuf[8] << 0) | (fiberBuf[9] << 8) | (fiberBuf[10] << 16) | (fiberBuf[11] << 24);
		packNum = fiberBuf[12] | (fiberBuf[13] << 8);
		dataLen = fiberBuf[14] | (fiberBuf[15] << 8);
		memset(DataBuf, 0x00, CHUNKSIZE);
		memcpy(DataBuf,&fiberBuf[16],dataLen);//(目标,源,字节数)
		crcNew = crc16_check(DataBuf,dataLen);
		
		printf("前端收成功！\n");
		printf("dataLen:%d\n", dataLen);
		printf("DataLength:%d\n", msgLen - 16);
		printf("packCount:%d\n", ++packCount);
		
		if(crcNew == crcOld)//校验通过
		{
			printf("数据校验无误！\n");
			Ack = 0x1234;
		}
		else
		{
			printf("校验错误！ ErrorCnt:%d",++ErrorCnt);
			Ack = 0x4321;
		}

#endif
#if 1
		creatFlag = fiberBuf[4];
		fileSelect = fiberBuf[5];
		crcOld = (fiberBuf[8] << 0) | (fiberBuf[9] << 8) | (fiberBuf[10] << 16) | (fiberBuf[11] << 24);
		packNum = fiberBuf[12] | (fiberBuf[13] << 8);
		dataLen = fiberBuf[14] | (fiberBuf[15] << 8);
		memset(DataBuf, 0x00, CHUNKSIZE);
		memcpy(DataBuf,&fiberBuf[16],dataLen);//(目标,源,字节数)
		crcNew = crc16_check(DataBuf,dataLen);

		
		if(creatFlag == 0xFF)//第一包，需要创建文件
		{
			packCount = 0;
			ErrorCnt = 0;
			if(crcNew == crcOld)//校验通过
			{
				switch(fileSelect)
				{
#if 1  //测试时暂时注释，防止误操作其他正式版本文件
					case 0x01://Z7out: 0x01 qdsz-app.out
						fileNameTemp = PS_FILE_PATH_TEMP;        //临时存储
						fileName = PS_FILE_PATH;                 //标准文件
						fileNameLast = PS_FILE_PATH_LAST;        //备份文件
						
//						rename(fileName,"/mmc0:1/qdsz-app(last).out");
						if ((fp = fopen(fileNameTemp, "w+")) == NULL) //清空，新建
						{
							printf("Open File Failed\n\r");
							return;
						}
						fwrite(DataBuf, dataLen, 1, fp);
						fclose(fp);
						if ((fp = fopen(fileNameTemp, "a+")) == NULL) //追加方式打开
						{
							printf("Open File Failed\n\r");
							return;
						}
					break;
					case 0x02://Z7bit: 0x02 TX017_QDSZ_Z7_TOP.bit
						fileNameTemp = PL_FPGA_FILE_PATH_TEMP;        //临时存储
						fileName = PL_FPGA_FILE_PATH;                 //标准文件
						fileNameLast = PL_FPGA_FILE_PATH_LAST;        //备份文件
						if ((fp = fopen(fileNameTemp, "w+")) == NULL) 
						{
							printf("Open File Failed\n\r");
							return;
						}
						fwrite(DataBuf, dataLen, 1, fp);
						fclose(fp);
						if ((fp = fopen(fileNameTemp, "a+")) == NULL) //追加方式打开
						{
							printf("Open File Failed\n\r");
							return;
						}
					break;
					case 0x03://V7bit: 0x03 TX017_QDSZ_V7_TOP.bit
						fileNameTemp = F1_FPGA_FILE_PATH_TEMP;        //临时存储
						fileName = F1_FPGA_FILE_PATH;                 //标准文件
						fileNameLast = F1_FPGA_FILE_PATH_LAST;        //备份文件
						if ((fp = fopen(fileNameTemp, "w+")) == NULL) 
						{
							printf("Open File Failed\n\r");
							return;
						}
						fwrite(DataBuf, dataLen, 1, fp);
						fclose(fp);
						if ((fp = fopen(fileNameTemp, "a+")) == NULL) //追加方式打开
						{
							printf("Open File Failed\n\r");
							return;
						}
					break;
					case 0x04://K7bit: 0x04 TX017_QDSZ_K7_TOP.bit
						fileNameTemp = F3_FPGA_FILE_PATH_TEMP;        //临时存储
						fileName = F3_FPGA_FILE_PATH;                 //标准文件
						fileNameLast = F3_FPGA_FILE_PATH_LAST;        //备份文件
						if ((fp = fopen(fileNameTemp, "w+")) == NULL) 
						{
							printf("Open File Failed\n\r");
							return;
						}
						fwrite(DataBuf, dataLen, 1, fp);
						fclose(fp);
						if ((fp = fopen(fileNameTemp, "a+")) == NULL) //追加方式打开
						{
							printf("Open File Failed\n\r");
							return;
						}
					break;
#endif
					case 0x05://测试bit: 0x05 UpdateTestFile.bit
						fileNameTemp = "/mmc0:1/UpdateTestFile_temp.bit";        //临时存储
						fileName = "/mmc0:1/UpdateTestFile.bit";                 //标准文件
						fileNameLast = "/mmc0:1/UpdateTestFile_last.bit";        //备份文件
						if ((fp = fopen(fileNameTemp, "w+")) == NULL) 
						{
							printf("Open File Failed\n\r");
							return;
						}
						fwrite(DataBuf, dataLen, 1, fp);
						fclose(fp);
						if ((fp = fopen(fileNameTemp, "a+")) == NULL) //追加方式打开
						{
							printf("Open File Failed\n\r");
							return;
						}
						
					break;
				}
				packCount ++;
				Ack = 0x1234;
				
			}
			else//校验不通过
			{
				Ack = 0x4321;
				ErrorCnt++;
			}
		}
		else//第二包及之后
		{
			if(crcNew == crcOld)//校验通过
			{
				if(TestCnt == 1)
				{
					TestCnt =0;
					Ack = 0x4321;
				}
				else
				{
					fwrite(DataBuf, dataLen, 1, fp);
					packCount ++;
					Ack = 0x1234;
				}
				
			}
			else//校验不通过
			{
				Ack = 0x4321;
				ErrorCnt++;
			}
			
		}
		
	//封包发送
		memset(SendBuf, 0x00, RUMAXMSGLEN);
		SendLength =16;
		dataLen = 0;
		
		SendBuf[6] = Ack & 0xFF;
		SendBuf[7] = (Ack >> 8) & 0xFF;
		SendBuf[14] = dataLen & 0xFF;
		SendBuf[15] = (dataLen >> 8) & 0xFF;
		
		RusendFiber(SendBuf, SendLength);//应答信息发回主机
		if(packCount == packNum)
		{
			//收包完成
			packCount = 0;
			ErrorCnt = 0;
			printf("------%s更新完成！------\n",fileName + 8);
			fclose(fp);
			remove(fileNameLast);           //删除上上备份版本
			rename(fileName, fileNameLast);	//备份
			rename(fileNameTemp, fileName);	//新版本写入
		}
#endif
	}
}
/*
 * @Author: zhouyu 
 * @Date:2024-01-30
 * @Description: 发送光纤函数，通过消息队列缓冲
 * @param
 * 		buf:要发送的数据缓存区
 * 		len:要发送的数据的长度(单位：字节数)
 * @return
 *  	成功返回0
 * */
int RusendFiber(unsigned char *buf,unsigned int len)
{
    int ret;
    ret = msgQSend(RufiberSendQueue, buf, len, NO_WAIT, MSG_PRI_NORMAL);
	if(ret == ERROR)
	{
		logMsg("RecvDataFromPL msgQSend error\n", 1, 2, 3, 4, 5, 6);
		return -1;
	}
    return 0;
}
/*
 * @Author: zhouyu 
 * @Date:2024-01-30
 * @Description: 发送光纤任务函数，将通过消息队列接收数据至缓存区
 * @param
 * 		无
 * @return
 * 		无
 * */
void RuSendFiberTask()
{
	int msgLen;
	while(1)
	{
		memset(RuSendFiberTaskBuf, 0x00, RUMAXMSGLEN);//最大只能接收 16384 Byte
		msgLen = msgQReceive(RufiberSendQueue, RuSendFiberTaskBuf, RUMAXMSGLEN, WAIT_FOREVER);
		if(msgLen == ERROR)//如果接收到了数据，则返回值是接收到的字节数
		{
			logMsg("RufiberSendQueue recv error, err no:%d\n", msgLen, 2, 3, 4, 5, 6);
			continue;
		}

		RuPSToFibreProc(RuSendFiberTaskBuf, msgLen);       
	}
}
/*
 * @Author: zhouyu 
 * @Date:2024-01-31
 * @Description: 发送光纤函数，将缓存区的数据拆分写入光纤地址
 * @param
 * 		buf: 要发的数据包
 * 		msglen: 数据包大小
 * @return
 * 		成功返回0
 * */
int RuPSToFibreProc(unsigned char* buf, int msglen)
{
	unsigned int i;
	unsigned int msgLenINT32;
	unsigned int tempVal;
	int j;

	if (msglen > RUMAXMSGLEN)
	{
		return -1;
	}

	if((msglen%4) == 0)
	{
		msgLenINT32 = ((unsigned int)msglen >> 2) + 0;//除以 4 
	}
	else
	{
		msgLenINT32 = ((unsigned int)msglen >> 2) + 1;//补齐 4
	}
	buf[3]= (msgLenINT32 >> 24) & 0xFF;//到达主机时的长度
	buf[2]= (msgLenINT32 >> 16) & 0xFF;
	buf[1]= (msgLenINT32 >> 8) & 0xFF;
	buf[0]= (msgLenINT32 >> 0) & 0xFF;
	
	
	semTake(SemWriteUpdate, WAIT_FOREVER);
//	printf("前端发送msgLenINT32:%d\n", msgLenINT32);
	
	BramUpdateWrite(0, msgLenINT32 + 2);
	
	for(i = 1; i <= msgLenINT32; i++)     
	{
		tempVal = (*buf) + (*(buf+1) << 8) + (*(buf+2) << 16) + (*(buf+3) << 24);
		buf += 4;
		BramUpdateWrite(i*4, tempVal);
	}

	gpio_set_output_val(65, 0);
	gpio_set_output_val(65, 1);
	
	semGive(SemWriteUpdate);
	return 0;
}

void RemoteUpdateIntInit()
{
	int ret;
    
	/*远程升级光纤接收中断*/
	vx_FGicPs_Set_PrioTrigType(RUFIBER_ISR_NUM, 32, 3);
	ret = intConnect((VOIDFUNCPTR *) (RUFIBER_ISR_NUM), isr_RemoteUpdate, 0);
	if(ret == ERROR)
	{
		logMsg("interrupt 84 handler cannot be built\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	ret = intEnable(RUFIBER_ISR_NUM);
	if(ret == ERROR)
	{
		logMsg("interrupt 84 intEnable error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	return ;
}
/*
 * @Author: zhouyu 
 * @Date:2024-01-30
 * @Description: 远程更新初始化函数
 * @param
 * 		无
 * @return
 * 		无
 * */
void RemoteUpdateInit(void)
{
	int ret;
	RemoteUpdateIntInit();
//中断所用，信号量初始为空	
	SemIntUpdate = semBCreate (SEM_Q_FIFO, SEM_EMPTY);
//发送光纤 信号量
	SemWriteUpdate = semBCreate(SEM_Q_PRIORITY, SEM_FULL);
	if(SemWriteUpdate == SEM_ID_NULL)
	{
		logMsg("semWriteUpdate creat error\n", 1, 2, 3, 4, 5, 6);
		return ;
	}
//接收光纤消息队列
	RufiberRecvQueue = msgQCreate(MAXMSGNUM, RUMAXMSGLEN, MSG_Q_FIFO);
	if(RufiberRecvQueue == MSG_Q_ID_NULL)
	{
		logMsg("cmdMSGQ RufiberRecvQueue create failed\r\n", 1, 2, 3, 4, 5, 6);
		return ;
	}
//发送光纤消息队列
	RufiberSendQueue = msgQCreate(MAXMSGNUM, RUMAXMSGLEN, MSG_Q_FIFO);
	if(RufiberSendQueue == MSG_Q_ID_NULL)
	{
		logMsg("cmdMSGQ RufiberSendQueue create failed\r\n", 1, 2, 3, 4, 5, 6);
		return ;
	}
//接收光纤任务	
	ret = taskSpawn("RuRecvFiberTask", 105, 0, 0x400000, (FUNCPTR)RuRecvFiberTask,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("RuRecvFiberTask creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}	
//接收光纤参数处理任务	-------------------------------
	RuRecvFiberProc_TaskID = taskSpawn("RuRecvFibreProcTask", 130, 0, 0x400000, (FUNCPTR)RuRecvFibreProcTask,0,0,0,0,0,0,0,0,0,0);
	if (RuRecvFiberProc_TaskID == TASK_ID_ERROR) 
	{
		logMsg("RuRecvFibreProcTask creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
//发送光纤任务
	ret = taskSpawn("RuSendFiberTask", 140, 0, 0x400000, (FUNCPTR)RuSendFiberTask,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("RuSendFiberTask creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	printf("前端远程升级初始化成功\n");
	return;
}
void TestFiberSend(void)
{
	int dataLen, temp, packNum;

	unsigned int tempBuf[RUMAXMSGLEN];
	
	memset(tempBuf, 0x00, RUMAXMSGLEN);
	memset(SendBuf, 0x00, RUMAXMSGLEN);
	dataLen = 1000 ;//对于PL来说1000个数->PS为4000个字节
	packNum = 100;
	SendLength = dataLen +16;//数据长度+帧头
	SendBuf[12] = packNum & 0xFF;
	SendBuf[13] = (packNum >> 8) & 0xFF;
	SendBuf[14] = dataLen & 0xFF;
	SendBuf[15] = (dataLen >> 8) & 0xFF;
	for(int i = 1; i <= 250; i++)
	{	
		tempBuf[i-1] = i;
	}
	memcpy(&SendBuf[16],tempBuf,dataLen);//(目标,源,字节数)
		
	RusendFiber(SendBuf, SendLength);
}

void TestFiberSend1(void)
{
	int dataLen, temp, packNum;

	unsigned int tempBuf[RUMAXMSGLEN];
	
	memset(tempBuf, 0x00, RUMAXMSGLEN);
	memset(SendBuf, 0x00, RUMAXMSGLEN);
	dataLen = 1000 * 4;//对于PL来说1000个数->PS为4000个字节
	packNum = 100;
	SendLength = dataLen +16;//数据长度+帧头
	SendBuf[12] = packNum & 0xFF;
	SendBuf[13] = (packNum >> 8) & 0xFF;
	SendBuf[14] = dataLen & 0xFF;
	SendBuf[15] = (dataLen >> 8) & 0xFF;
	for(int i = 1; i <= 1000; i++)
	{	
		tempBuf[i-1] = i;
	}
	memcpy(&SendBuf[16],tempBuf,dataLen);//(目标,源,字节数)
		
	RusendFiber(SendBuf, SendLength);
}
void TestAddrWrite(void)
{
	BramUpdateWrite(0, 6);
	
	BramUpdateWrite(4, 111);
	BramUpdateWrite(8, 222);
	BramUpdateWrite(12, 333);
	BramUpdateWrite(16, 444);
	
	gpio_set_output_val(65, 0);
	gpio_set_output_val(65, 1);
}
void SendAck(void)
{
	int dataLen;
	memset(SendBuf, 0x00, RUMAXMSGLEN);
	SendLength =16;
	dataLen = 0;
	Ack = 0x1234;
	
	SendBuf[6] = Ack & 0xFF;
	SendBuf[7] = (Ack >> 8) & 0xFF;
	SendBuf[14] = dataLen & 0xFF;
	SendBuf[15] = (dataLen >> 8) & 0xFF;
	
	RusendFiber(SendBuf, SendLength);//应答信息发回主机
}
