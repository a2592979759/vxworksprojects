#include "autoTest.h"
#include <in.h>
#include <stdio.h>
#include <string.h>
#include <semLib.h>
#include <taskLib.h>
#include <sockLib.h>
#include <msgQLib.h>
#include "mac.h"
#include "common.h"
#include "common_allfile.h"



MSG_Q_ID matlabSockRecv, matlabSockSend;				//网口数据接收/发送队列
MSG_Q_ID matlabProcRecv, matlabProcSend;				//解析数据接收/发送队列

unsigned char MtlabActIp[20] = "192.168.0.100";
unsigned int MtlabPort =10010;
unsigned short matlab_sendDlyCtrl = 0;			/*matlab下发的发射时延*/
unsigned int random_sendDlyCtrl = 0;



void matlabAuto(void)
{
	int ret;
	ret = taskSpawn("matlabSockTask",120,0,0x100000,(FUNCPTR)matlabSockTask,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("matlabSockTask error\n", 1, 2, 3, 4, 5, 6);
		return;
	}	
}

unsigned short crc16_info(char *buf,int msgLen)
{
	unsigned char i;
	unsigned short crc = 0;            // Initial value
	while (msgLen--)
	{
		crc ^= (unsigned short)(*buf++) << 8; // crc ^= (unsigned short)(*data)<<8; data++;
		for (i = 0; i < 8; ++i)
		{
			if (crc & 0x8000)
				crc = (crc << 1) ^ 0x8005;
			else
				crc <<= 1;
		}
	}
	return crc;
}

void matlabSockTask(void)
{
	int ret;
	struct sockaddr_in matlabSockAddr;
	int matlabSockFd;
	
	matlabSockRecv = msgQCreate(MATLABMSGNUM, MATLABMSGLEN, MSG_Q_FIFO);
	matlabSockSend = msgQCreate(MATLABMSGNUM, MATLABMSGLEN, MSG_Q_FIFO);
	
	matlabSockFd = socket(AF_INET,SOCK_DGRAM,0);
	memset(&matlabSockAddr,0,sizeof(matlabSockAddr));
	matlabSockAddr.sin_family = AF_INET;
	matlabSockAddr.sin_port   = htons(10000);
	matlabSockAddr.sin_addr.s_addr = INADDR_ANY;
	ret = bind(matlabSockFd, (struct sockaddr*)&matlabSockAddr,sizeof(matlabSockAddr));
	if(ret < 0)
	{
		printf("%s %d error\r\n",__FILE__,__LINE__);
		return;
	}
	taskSpawn("matlabRecv",150,0,0x100000,(FUNCPTR)matlabRecvTask,matlabSockFd,0,0,0,0,0,0,0,0,0);
	taskSpawn("matlabSend",150,0,0x100000,(FUNCPTR)matlabSendTask,matlabSockFd,0,0,0,0,0,0,0,0,0);
	taskSpawn("dataAnalysis",150,0,0x100000,(FUNCPTR)dataAnalysis,matlabSockFd,0,0,0,0,0,0,0,0,0);
	
	while(1)
	{
		taskDelay(sysClkRateGet()*1000);
	}
}

void matlabRecvTask(int sockfd)
{
	char *buf;
	struct sockaddr_in formAddr;
	int len = sizeof(formAddr);
	int msgLen;
	buf = malloc(MATLABMSGLEN);
	
	while(1)
	{
		msgLen = recvfrom(sockfd, buf, MATLABMSGLEN, 0, (struct sockaddr*)&formAddr, &len);
		if((formAddr.sin_addr.s_addr == inet_addr(MtlabActIp)))
		{
			if(formAddr.sin_port == htons(10010))
			{
				MtlabPort = 10010;
				msgQSend(matlabSockRecv,buf,msgLen,NO_WAIT ,MSG_PRI_NORMAL);
			}
			if(formAddr.sin_port == htons(10011))
			{
				MtlabPort = 10011;
				msgQSend(matlabSockRecv,buf,msgLen,NO_WAIT ,MSG_PRI_NORMAL);
			}
		}
		else
			;
	}
}
void matlabSendTask(int sockfd)
{
	char *buf;
	struct sockaddr_in toAddr;
	int len = sizeof(toAddr);
	int msgLen;
	buf = malloc(MATLABMSGLEN);
	toAddr.sin_family = AF_INET;

	while(1)
	{
		msgLen = msgQReceive(matlabSockSend,buf,MATLABMSGLEN,WAIT_FOREVER);
		toAddr.sin_port = htons(MtlabPort);
		toAddr.sin_addr.s_addr = inet_addr(MtlabActIp);
		sendto(sockfd, buf, msgLen, 0, (struct sockaddr*)&toAddr, len);
	}
}

void dataAnalysis(void)
{
	int msgLen;
	unsigned char data[1024];
	unsigned char ident = 0;
	unsigned char dataLen = 0;
	unsigned short crc1 = 0;
	unsigned short crc2 = 0;
	
	while(1)
	{
		msgLen = msgQReceive(matlabSockRecv,data,MATLABMSGLEN,WAIT_FOREVER);
		ident = data[0];
		dataLen = data[1];
		crc1 = (data[dataLen + 2] << 8) | data[dataLen + 3];
		crc2 = crc16_info(data,dataLen + 2);
		if(crc1 != crc2)
		{
			printf("crc error !!!\n");
			continue ;
		}
		
		switch(ident)
		{
		case 0x1F:
				threadSet(data + 2);
				msgQSend(matlabSockSend,data,msgLen,NO_WAIT ,MSG_PRI_NORMAL);//ack原包返回
				break;
		case 0x33:
				msgQSend(matlabSockSend,data,msgLen,NO_WAIT ,MSG_PRI_NORMAL);
//				printf("data2:%02x\n",data[2]);
				if(data[2] == 0x00)
				{
					matlab_sendDlyCtrl = (((unsigned short)data[3] << 8) | data[4]);
					random_sendDlyCtrl = 0;
				}else if(data[2] == 0x01)
				{
					matlab_sendDlyCtrl = (((unsigned short)data[3] << 8) | data[4]);
					random_sendDlyCtrl = 1;
				}
		}
	
	}
}

void threadSet(char *data)
{
	int i = 0;
	unsigned int para[32] = {0};
	
	memcpy(para,data,128);
	
	for(i = 0; i < 32; i++)
	{
		SetThreadPara[i] = SWAP32(para[i]);
	}
	
	printf("thread set ok !\n");
}


