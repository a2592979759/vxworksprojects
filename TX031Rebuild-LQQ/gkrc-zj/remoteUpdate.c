/*
 * remoteUpdate.c
 * 
 * @Author: zhouyu 
 * @Date:2024-01-30
 * @Description: 该文件为【主机】部分，通过光纤链路远程升级前端的.bit,.out
 *         
 * @Other
 * 	更新方法：
 * 	  主机串口
 * 	  FileSelect = file;    //file：1->前端PS、 2->前端PL、 3->前端V7、 4->前端K7
 * 	  UpdateStart = 1;      //开始更新 
 *
 */

/* vxWorks include files. */
#include <vxWorks.h>
#include <semLib.h>
#include <msgQLib.h>
#include <taskLib.h>

#include <stdio.h>
#include <string.h>
#include <stat.h>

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
unsigned int ctrlRemoteUpdate = 0;
unsigned char SendBuf[RUMAXMSGLEN];  //光纤链路全部数据缓存，封包完成的数据
unsigned int SendLength; //光纤链路全部数据缓存长度
static unsigned char RuSendFiberTaskBuf[RUMAXMSGLEN];//发送光纤任务缓存

int UpdateStart = 0;  //升级开始:1->创建发送参数处理任务
int UpdateReset = 0;  //升级复位:1->从第一包开始发
int FileSelect = 0;

int InitCnt = 0;//初始化次数，计数
int ControlAddrReadCnt =0;
int ControlAddrWriteCnt =0;
int ErrorCnt = 0;

unsigned int Ack = 0;//应答  无错误：0x1234， 错误：0x4321

unsigned char DataBuf[CHUNKSIZE];

SEM_ID SemWriteUpdate;           /* 远程升级 写光纤bram 互斥信号量 */ 
SEM_ID SemIntUpdate;             /* 中断信号量*/
MSG_Q_ID RufiberRecvQueue;        /* 远程升级 收光纤队列 */
MSG_Q_ID RufiberSendQueue;        /* 远程升级 发光纤队列 */

TASK_ID RuRecvFiberTask_TaskID;   /*接收光纤任务ID*/
TASK_ID RuSendFiberProc_TaskID;   /*发送光纤 参数处理任务ID*/
TASK_ID RuSendFiberTask_TaskID;   /*发送光纤任务ID*/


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
 * @Date:2024-02-26
 * @Description: 取消远程更新，即删除主机中的3个任务
 * @param
 * 		无
 * @return
 * 		无
 * */
void CancelUpdate()
{
	int ret;
	FileSelect = 0;
	
	taskRestart(RuRecvFiberTask_TaskID);
	ret = taskDelete(RuRecvFiberTask_TaskID);
	if(ret == ERROR)
	{
		printf("删除Recv失败\n");
		ctrlRemoteUpdate = 1;
	}
	else
	{
		printf("删除接收任务成功！\n");
		ctrlRemoteUpdate = 0;
	}	
	
	taskRestart(RuSendFiberProc_TaskID);
	ret = taskDelete(RuSendFiberProc_TaskID);
	if(ret == ERROR)
	{
		printf("删除SendProc失败\n");
		ctrlRemoteUpdate = 1;
	}
	else
	{
		printf("删除发送处理任务成功！\n");
		ctrlRemoteUpdate = 0;
	}	
	
	taskRestart(RuSendFiberTask_TaskID);
	ret = taskDelete(RuSendFiberTask_TaskID);
	if(ret == ERROR)
	{
		printf("删除Send失败\n");
		ctrlRemoteUpdate = 1;
	}
	else
	{
		printf("删除发送任务成功！\n");
		ctrlRemoteUpdate = 0;
	}	
	if(ctrlRemoteUpdate == 0)
	{
		printf("当前光纤不被占用！\n");
	}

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
//	printf("ControlAddrWriteCnt:%d\n", ControlAddrWriteCnt++);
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
//	printf("ControlAddrReadCnt:%d\n", ControlAddrReadCnt++);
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
	
	unsigned int dataLen=0;
	unsigned int temp;
	
	
	msgLenINT32 = BramUpdateRead(0);//除去第一个32位的记录包长的数据位的全包长度
	temp = BramUpdateRead(12);
//	printf("主机接收msgLenINT32：%d\n",msgLenINT32);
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
	
	while(1)
	{
		
		ret = semTake(SemIntUpdate, sysClkRateGet()*10);
		if(ret == ERROR)
		{
//			UpdateReset = 1;//等待超时，复位，重新开始发
			printf("远程升级等待前端应答超时！\n");
			continue;//跳出本次循环
		}
		memset(buf, 0x00, RUMAXMSGLEN);
		RuFibreToPSProc(buf, &readLen);
		
		ret = msgQSend(RufiberRecvQueue,buf,readLen,NO_WAIT ,MSG_PRI_NORMAL);
		if(ret == ERROR)
		{
			continue;
		}
	
	 } 

	return;
}
/*
 * @Author: zhouyu 
 * @Date:2024-02-21
 * @Description: 发送数据至光纤处理任务函数，处理要更新的文件数据，如文件校验、数据读取、参数设置、封包等等
 * @param
 * 		无
 * @return
 * 		无
 * */
void RuSendFibreProcTask()
{
	FILE *fp;
	struct stat statbuf;
	char *fileBuf;
	int fileLen = 0;
	char* fileName;
	char* lastVersion;
	long i=1;
	char *printName;
	
	unsigned char fiberBuf[RUMAXMSGLEN];//光纤接收
	int msgLen;
	//   包数量           数据长度         创建文件标志        
	int packNum, dataLen, creatFlag;
	int crcNew, crcOld;
	int packCount = 0;
	int lastPackNum;  //最后一包字节数
	int temp;

	unsigned int tempBuf[RUMAXMSGLEN];
	
	char scheduleBuf[101] = {0};
	memset(scheduleBuf, '\0', sizeof(scheduleBuf));
	const char* lable = "|/-\\";
	int scheduleIndex = 0;
	
	
#if 1
	//文件选择	
	while(FileSelect == 0)//FileSelect没有设置好时停在此处
	{
		int cnt = 0;
		printf("还没有选择更新的文件，请选择：\n");
		taskDelay(sysClkRateGet()*10);
		cnt++;
		if(cnt == 10)
		{
			printf("响应超时，已关闭更新通道\n");
			taskDelete(RuSendFiberProc_TaskID);//等待100秒后删除任务
			taskDelete(RuRecvFiberTask_TaskID);
			taskDelete(RuSendFiberTask_TaskID);
		}	
	}
	
	
	switch(FileSelect)
	{
		case 0x01:
			fileName = "/mmc0:1/QDUpdateFile/qdsz-app.out";
			lastVersion = QDPsVersion;
			printf("即将更新qdsz-app.out\n");
		break;
		case 0x02:
			fileName = "/mmc0:1/QDUpdateFile/TX017_QDSZ_Z7_TOP.bit";	
			lastVersion = QDPlVersion;//"2023.11.22"
			printf("即将更新TX017_QDSZ_Z7_TOP.bit\n");
		break;
		case 0x03:
			fileName = "/mmc0:1/QDUpdateFile/TX017_QDSZ_V7_TOP.bit";
			lastVersion = QDFpgaF1Version;
			printf("即将更新TX017_QDSZ_V7_TOP.bit\n");
		break;
		case 0x04:
			fileName = "/mmc0:1/QDUpdateFile/TX017_QDSZ_K7_TOP.bit";	
			lastVersion = QDFpgaF3Version;
			printf("即将更新TX017_QDSZ_K7_TOP.bit\n");
		break;
		case 0x05://测试所用
			fileName = "/mmc0:1/QDUpdateFile/UpdateTestFile.bit";	
			lastVersion = "2023.11.22";
			printf("即将更新测试文件UpdateTestFile.bit\n");
		break;
		default:
			printf("FileSelect = %d 没有对应的文件，请重新选择！\n", FileSelect);
			FileSelect = 0;
			taskRestart(RuSendFiberProc_TaskID);
	}

	if(-1 == stat(fileName, &statbuf))
	{
		printf("获取文件信息有误，文件可能不存在，请检查后重新选择！\r\n");
		FileSelect = 0;
		taskRestart(RuSendFiberProc_TaskID);
	}
	fileLen = statbuf.st_size;
	
	printf("Size:%.2f MB\n\r", fileLen / 1024.0 / 1024.0);
	lastPackNum = fileLen % CHUNKSIZE;//最后一包字节数
	if(lastPackNum == 0)
	{
		packNum = fileLen / CHUNKSIZE + 0;  //总数据长度÷每包数据长度=包数量
	}
	else
	{
		packNum = fileLen / CHUNKSIZE + 1;
	}
	
//校验版本:前端的版本信息已经存在,只需要读取要更新的文件的日期进行比对即可
	
//	RuVersionCheck(fileName, lastVersion);//已验
	
//读取数据
	
	if((fp = fopen(fileName, "r")) == NULL) 
	{
		printf("Open File Failed\n\r");
		return;
	}
	
	dataLen = CHUNKSIZE;
	fseek(fp, packCount*CHUNKSIZE, SEEK_SET);
//	printf("文件指针位置：%d\n",packCount*CHUNKSIZE);
//	printf("文件指针位置：%d\n",ftell(fp));
	
	memset(DataBuf, 0x00, CHUNKSIZE);
	fread(DataBuf, dataLen, 1, fp);//读1次，每次读16368Byte
	packCount ++;
	creatFlag = 0xFF;//前端要创建新文件
//CRC计算
	crcOld = crc16_check(DataBuf, dataLen);
//封包
	memset(SendBuf, 0x00, RUMAXMSGLEN);
	SendLength = dataLen + 16;//整个包的长度：帧头+数据
	
	
	SendBuf[4]= creatFlag;
	SendBuf[5]= FileSelect;
	//Ack 主机不用发
	SendBuf[8] = (crcOld >> 0) & 0xFF;
	SendBuf[9] = (crcOld >> 8) & 0xFF;
	SendBuf[10] = (crcOld >> 16) & 0xFF;
	SendBuf[11] = (crcOld >> 24) & 0xFF;
	SendBuf[12] = packNum & 0xFF;
	SendBuf[13] = (packNum >> 8) & 0xFF;
	SendBuf[14] = dataLen & 0xFF;
	SendBuf[15] = (dataLen >> 8) & 0xFF;
	memcpy(&SendBuf[16], DataBuf, dataLen);
#if 0
	//打印参数、测试所用
	printf("SendLength:%d\n",SendLength);
	printf("creatFlag:%#x\n",creatFlag);
	printf("FileSelect:%d\n",FileSelect);
	printf("crcOld:%d\n",crcOld);
	printf("packNum:%d\n",packNum);
	
#endif
//发送
	RusendFiber(SendBuf, SendLength);//SendBuf 表示此次链路的全部数据SendLength 表示此次光纤链路上实际是字节数
	
#endif
#if 0 // //测试通信链路

	memset(tempBuf, 0x00, RUMAXMSGLEN);
	memset(SendBuf, 0x00, RUMAXMSGLEN);
	
	packNum = 100;
	creatFlag = 0x00;//不创建新文件
	dataLen = 4091 * 4;//对于PL来说1000个数->PS为4000个字节
	SendLength = dataLen + 16;//整个包的长度：帧头+数据
	for(int i = 1; i <= 4091; i++)
	{	
		tempBuf[i-1] = i;
	}
	memcpy(DataBuf,tempBuf,dataLen);
	crcOld = crc16_check(DataBuf, dataLen);//CRC计算
//封包------------------------------------，跟第一包相同，不用改代码

	SendBuf[4]= creatFlag;
	SendBuf[5]= FileSelect;
	//Ack 主机不用发
	SendBuf[8] = (crcOld >> 0) & 0xFF;
	SendBuf[9] = (crcOld >> 8) & 0xFF;
	SendBuf[10] = (crcOld >> 16) & 0xFF;
	SendBuf[11] = (crcOld >> 24) & 0xFF;
	SendBuf[12] = packNum & 0xFF;
	SendBuf[13] = (packNum >> 8) & 0xFF;
	SendBuf[14] = dataLen & 0xFF;
	SendBuf[15] = (dataLen >> 8) & 0xFF;
	
	memcpy(&SendBuf[16],DataBuf,dataLen);//(目标,源,字节数)
	
	RusendFiber(SendBuf, SendLength);
	packCount ++;
	printf("packCount:%d\n", packCount);

#endif
	//-----------------------------------------------------------------------------------
	while(1)
	{
/* 等待标志：开始发包、版本校验、包校验Ack
 * 读取1包数据,while(1)里面读取的是第二包及之后
 * CRC
 * 封包
 * 发送
 * */
		
		msgLen = msgQReceive(RufiberRecvQueue, fiberBuf, RUMAXMSGLEN, WAIT_FOREVER);
		if(msgLen == ERROR)
		{
			continue;
		}
		Ack = (fiberBuf[7] << 8) | fiberBuf[6];
//		printf("Ack:%#x\n", Ack);

#if 1
	//应答校验通过	
		if(Ack == 0x1234)
		{
			//校验通过，发下一包
			Ack =0;
			//判断剩余包数  发送完成 ，关闭文件		
			if(packCount == packNum)                           /**********最后一包，更新完成**********/
			{
				fclose(fp);
				packCount = 0;
				FileSelect = 0;
				printf("\n--------%s更新完成！--------\n",fileName + 21);
				taskRestart(RuSendFiberProc_TaskID);
//				CancelUpdate();
			}
			else if(packCount == (packNum - 1))                /**********倒数第二包**********/
			{
				if(lastPackNum == 0)//最后一包是满的
				{
					dataLen = CHUNKSIZE;
					fseek(fp, packCount*CHUNKSIZE, SEEK_SET);
					memset(DataBuf, 0x00, CHUNKSIZE);
					fread(DataBuf, dataLen, 1, fp);//读1次，每次读16364Byte					
				}
				else                //最后一包不满16364Byte
				{
					dataLen = lastPackNum;
					fseek(fp, packCount*CHUNKSIZE, SEEK_SET);
					memset(DataBuf, 0x00, CHUNKSIZE);
					fread(DataBuf, dataLen, 1, fp);//读1次，字节数为最后的实际数量
				}
			}
			else                                               /**********正常读取下一包**********/
			{
				dataLen = CHUNKSIZE;
				fseek(fp, packCount*CHUNKSIZE, SEEK_SET);
				memset(DataBuf, 0x00, CHUNKSIZE);
				fread(DataBuf, dataLen, 1, fp);//读1次，每次读16364Byte
				
			}
			packCount ++;
			
			creatFlag = 0x00;//不创建新文件
			//CRC计算
			crcOld = crc16_check(DataBuf, dataLen);
			//封包------------------------------------，跟第一包相同，不用改代码
			memset(SendBuf, 0x00, RUMAXMSGLEN);
			SendLength = dataLen + 16;//整个包的长度：帧头+数据
			
			SendBuf[4]= creatFlag;
			SendBuf[5]= FileSelect;
			//Ack 主机不用发
			SendBuf[8] = (crcOld >> 0) & 0xFF;
			SendBuf[9] = (crcOld >> 8) & 0xFF;
			SendBuf[10] = (crcOld >> 16) & 0xFF;
			SendBuf[11] = (crcOld >> 24) & 0xFF;
			SendBuf[12] = packNum & 0xFF;
			SendBuf[13] = (packNum >> 8) & 0xFF;
			SendBuf[14] = dataLen & 0xFF;
			SendBuf[15] = (dataLen >> 8) & 0xFF;
			memcpy(&SendBuf[16], DataBuf, dataLen);
			//发送
			RusendFiber(SendBuf, SendLength);
			
		}
		else if(Ack == 0x4321)
		{
			ErrorCnt ++;
			printf("ErrorCnt:%d\n",ErrorCnt);
			//发上一包
			RusendFiber(SendBuf, SendLength);
		}
		else
		{
			//不执行
		}
		if(scheduleIndex < 50)//打印进度条
		{
			scheduleIndex = packCount*100/packNum/2;
			printf("当前进度：[%-50s][%d%%][%c]\r",scheduleBuf, 2*scheduleIndex, lable[scheduleIndex % 4]);
			scheduleBuf[scheduleIndex] = '=';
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
	buf[3]= (msgLenINT32 >> 24) & 0xFF;//到达前端时的长度
	buf[2]= (msgLenINT32 >> 16) & 0xFF;
	buf[1]= (msgLenINT32 >> 8) & 0xFF;
	buf[0]= (msgLenINT32 >> 0) & 0xFF;
	
	
	semTake(SemWriteUpdate, WAIT_FOREVER);
//	printf("主机发送msgLenINT32:%d\n", msgLenINT32);
	
	BramUpdateWrite(0, msgLenINT32 + 2);
	
	for(i = 1; i <= msgLenINT32; i++)     
	{
		tempVal = (*buf) + (*(buf+1) << 8) + (*(buf+2) << 16) + (*(buf+3) << 24);
//		printf("%d：%d\t\t", i, tempVal);
//		if(i % 10 == 0);
//		{
//			printf("\n");
//		}
		buf += 4;
		BramUpdateWrite(i*4, tempVal);	
	}

	gpio_set_output_val(65, 0);
	gpio_set_output_val(65, 1);
	
	semGive(SemWriteUpdate);
	return 0;
}

/*
 * @Author: zhouyu 
 * @Date:2024-02-23
 * @Description: 版本校验函数，将要更新的新文件与原文件比对
 * @param
 * 		filename:新文件路径
 * 		lastversion:原文件版本信息(编译日期)
 * @return
 * 		无
 * */
void RuVersionCheck(char* filename,char* lastversion)
{
    FILE *fp;
    char fileBuf[256];
    int i;
    char *printName = filename + 8;
    char bitInfo[256];
    int dateBase = 0;
    if ((fp = fopen(filename, "r")) == NULL)
    {
        printf("Open File Failed\n\r");
        return;
    }
    fread(fileBuf, 256, 1, fp);
    fclose(fp);
   
	if(FileSelect == 0x01)
	{
		printf("前端PS，请手动确认版本比对成功，开始更新！\n");

	}
	else
	{
		for(i = 0; i < 256; i++)
		{
			if(fileBuf[i] == 0xFF)
			{
				break;
			}
			if(fileBuf[i] == 'c')
			{
				dateBase = i;
			}
			if (fileBuf[i] == '/') //  2023/11/12
			{
				fileBuf[i] = '.';  //  2023.11.12
			}
			bitInfo[i] = fileBuf[i];
		}
		printf("\n");
		printf("Old Date:%s\r\n", lastversion);
		printf("New Date:%s\r\n", &bitInfo[dateBase+3]);
		
		
		if(strcmp(&bitInfo[dateBase+3], lastversion) != 0)
		{
			printf("新旧版本校验成功，开始更新！\n");
		}
		else
		{
			printf("新旧版本校验失败，请检查后重新选择！\n");
			FileSelect = 0;
			taskRestart(RuSendFiberProc_TaskID);
//			CancelUpdate();
		}
	}
		
}

void RemoteUpdateIntInit()
{
	int ret;
    
	/*远程升级光纤接收中断*/
	vx_FGicPs_Set_PrioTrigType(RUFIBER_ISR_NUM, 32, 3);
	ret = intConnect((VOIDFUNCPTR *) (RUFIBER_ISR_NUM), isr_RemoteUpdate, 0);
	if(ret == ERROR)
	{
		logMsg("interrupt 86 handler cannot be built\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	ret = intEnable(RUFIBER_ISR_NUM);
	if(ret == ERROR)
	{
		logMsg("interrupt 86 intEnable error\n", 1, 2, 3, 4, 5, 6);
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


	if(InitCnt == 0)
	{
		RemoteUpdateIntInit();//光纤接收中断
	//中断所用，信号量初始为空	
		SemIntUpdate = semBCreate (SEM_Q_FIFO, SEM_EMPTY);
	//发送光纤 信号量
		SemWriteUpdate = semBCreate(SEM_Q_PRIORITY, SEM_FULL);
		if(SemWriteUpdate == SEM_ID_NULL)
		{
			logMsg("SemWriteUpdate creat error\n", 1, 2, 3, 4, 5, 6);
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
		RuRecvFiberTask_TaskID = taskSpawn("RuRecvFiberTask", 105, 0, 0x400000, (FUNCPTR)RuRecvFiberTask,0,0,0,0,0,0,0,0,0,0);
		if (RuRecvFiberTask_TaskID == TASK_ID_ERROR) 
		{
			logMsg("RuRecvFiberTask creat error\n", 1, 2, 3, 4, 5, 6);
			return;
		}	
	//发送光纤参数处理任务	-------该任务放在开始升级标志置位后开始创建
		RuSendFiberProc_TaskID = taskSpawn("RuSendFibreProcTask", 130, 0, 0x400000, (FUNCPTR)RuSendFibreProcTask,0,0,0,0,0,0,0,0,0,0);
		if (RuSendFiberProc_TaskID == TASK_ID_ERROR) 
		{
			logMsg("RuSendFibreProcTask creat error\n", 1, 2, 3, 4, 5, 6);
			return;
		}
	//发送光纤任务
		RuSendFiberTask_TaskID = taskSpawn("RuSendFiberTask", 140, 0, 0x400000, (FUNCPTR)RuSendFiberTask,0,0,0,0,0,0,0,0,0,0);
		if (RuSendFiberTask_TaskID == TASK_ID_ERROR) 
		{
			logMsg("RuSendFiberTask creat error\n", 1, 2, 3, 4, 5, 6);
			return;
		}
	}
	else
	{
	//接收光纤任务	
		RuRecvFiberTask_TaskID = taskSpawn("RuRecvFiberTask", 105, 0, 0x400000, (FUNCPTR)RuRecvFiberTask,0,0,0,0,0,0,0,0,0,0);
		if (RuRecvFiberTask_TaskID == TASK_ID_ERROR) 
		{
			logMsg("RuRecvFiberTask creat error\n", 1, 2, 3, 4, 5, 6);
			return;
		}	
	//发送光纤参数处理任务	-------该任务放在开始升级标志置位后开始创建
		RuSendFiberProc_TaskID = taskSpawn("RuSendFibreProcTask", 130, 0, 0x400000, (FUNCPTR)RuSendFibreProcTask,0,0,0,0,0,0,0,0,0,0);
		if (RuSendFiberProc_TaskID == TASK_ID_ERROR) 
		{
			logMsg("RuSendFibreProcTask creat error\n", 1, 2, 3, 4, 5, 6);
			return;
		}
	//发送光纤任务
		RuSendFiberTask_TaskID = taskSpawn("RuSendFiberTask", 140, 0, 0x400000, (FUNCPTR)RuSendFiberTask,0,0,0,0,0,0,0,0,0,0);
		if (RuSendFiberTask_TaskID == TASK_ID_ERROR) 
		{
			logMsg("RuSendFiberTask creat error\n", 1, 2, 3, 4, 5, 6);
			return;
		}
			
	}
	InitCnt++;
	printf("\nInitCnt:%d\n\n",InitCnt);

	return;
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
void TestFiberSend(int packnumber)
{
	int temp;
	int packNum, dataLen, creatFlag;
	int crcNew, crcOld;
	int packCount = 0;
	unsigned int tempBuf[RUMAXMSGLEN];
	while(packnumber--)
	{
		memset(tempBuf, 0x00, RUMAXMSGLEN);
		memset(SendBuf, 0x00, RUMAXMSGLEN);
		packNum = 100;
		creatFlag = 0x00;//不创建新文件
		dataLen = 4091 * 4;//对于PL来说1000个数->PS为4000个字节
		SendLength = dataLen + 16;//整个包的长度：帧头+数据
		for(int i = 1; i <= 4091; i++)
		{	
			tempBuf[i-1] = i;
		}
		memcpy(DataBuf,tempBuf,dataLen);
		crcOld = crc16_check(DataBuf, dataLen);//CRC计算
	//封包------------------------------------，跟第一包相同，不用改代码
	
		SendBuf[4]= creatFlag;
		SendBuf[5]= FileSelect;
		//Ack 主机不用发
		SendBuf[8] = (crcOld >> 0) & 0xFF;
		SendBuf[9] = (crcOld >> 8) & 0xFF;
		SendBuf[10] = (crcOld >> 16) & 0xFF;
		SendBuf[11] = (crcOld >> 24) & 0xFF;
		SendBuf[12] = packNum & 0xFF;
		SendBuf[13] = (packNum >> 8) & 0xFF;
		SendBuf[14] = dataLen & 0xFF;
		SendBuf[15] = (dataLen >> 8) & 0xFF;
		
		memcpy(&SendBuf[16],DataBuf,dataLen);//(目标,源,字节数)
			
		RusendFiber(SendBuf, SendLength);
		printf("packCount:%d\n", ++packCount);
		taskDelay(sysClkRateGet()/10);
	}
	
}
