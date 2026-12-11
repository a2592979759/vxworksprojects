#include "autoTest.h"
#include <in.h>
#include <stdio.h>
#include <stdLib.h>
#include <string.h>
#include <semLib.h>
#include <taskLib.h>
#include <sockLib.h>
#include <msgQLib.h>
#include "FiberRecv.h"
#include "pldriver.h"
#include "common.h"
#include "mac.h"
#include "crc.h"
#include "common_allfile.h"
#include "pn_calc.h"



MSG_Q_ID matlabSockRecv, matlabSockSend;				//网口数据接收/发送队列
MSG_Q_ID matlabProcRecv, matlabProcSend;				//解析数据接收/发送队列

SEM_ID semMatAck,recvMatlab;
SEM_ID dataLinkRecv;		//MATLAB对发数据接收信号
SEM_ID semPower;
unsigned char MtlabActIp[20] = "192.168.0.100";
unsigned int MtlabPort =10010;

unsigned int recving_flag = 0;	//正在接收标志位
unsigned int recv_num_max = 0;	//最大接收包数
unsigned int recv_num_now = 0;	//目前接收包数
unsigned int recv_wait_flag = 0;//接收等待标识位
unsigned int matlab_duifa = 0;  //MATLAB数据收发方式
unsigned int recv_crc_debug = 0;
unsigned int auto_recv = 0;
unsigned int send_start_flag = 0;
unsigned int cntPack_max = 0;
unsigned int mat_send_buf[4096] = {0};
unsigned char QD_V7_OK = 0;
unsigned char QD_K7_OK = 0;
unsigned char ZJ_V7_OK = 0;
unsigned char XD_OK = 0;
unsigned short matlab_sendDlyCtrl = 0;			/*matlab下发的发射时延*/
unsigned int random_sendDlyCtrl = 0;

unsigned short matlab_pause_num = 0;  			/*matlab下发脉冲数量*/
unsigned short matlab_pause_num_flag_send = 0;  /*matlab下发有效标志send*/
unsigned short matlab_pause_num_flag_recv = 0;  /*matlab清有效标志recv*/
unsigned short matlab_pause_ack_cnt = 0;  		/*给matlab回包10次*/
unsigned short matlab_pause_cnt = 3;  			/*停发后先过算发完*/
/*MATLAB调试脉冲函数*/
void matlabPauseSwitch(unsigned int Switch)
{
	if(1 == Switch)
	{
	    gpio_set_output_val(68, 1);
	}
	else if(0 == Switch)
	{
	    gpio_set_output_val(68, 0);
	}
	else
		;
	return;
}

void matlabDataRecvTask(void)
{
	int ret;
    unsigned int crc1 = 0;
    unsigned int crc2 = 0;
    unsigned int data[4096] = {0};
    unsigned int frameLen = 0;
    unsigned int speed = 0;
    RecvMsg_Res_t *framePtr; 
    
	while(1)
	{
#if 0
		if(g_slot_mode_sel == 0)
		{
			if(recv_wait_flag == 1)
			{
				ret = semTake(dataLinkRecv,sysClkRateGet());
			}
			else
			{
				ret = semTake(dataLinkRecv,WAIT_FOREVER);
			}
			if (ret == ERROR)
			{
				if(recv_wait_flag == 1)
				{
					discardPack = recv_num_max - semRecvCnt;
		//			semGive(recvMatlab);
					recving_flag = 0;
					recv_wait_flag = 0;
				}
				continue;
			}
			if(recv_wait_flag == 0)
			{
				recv_num_max = 0;
				recv_num_now = 0;
				semRecvCnt = 1;
				errorPackNum = 0;
				discardPack = 0;
			}
			recv_wait_flag = 1;
			framePtr = (RecvMsg_Res_t *) readPLBuf;
			
			speed = framePtr->recvMsgFeat.speed;
			frameLen = rate2LenCrc(framePtr->recvMsgFeat.speed);
			memcpy(&data,&readPLBuf[580],(frameLen/4)*4);
			crc1 = data[(frameLen/4 - 1)];
			crc2 = crc32_check(data,(frameLen/4)*4 - 4);
			if(crc1 != crc2)
			{
				if(recv_crc_debug == 1)
				{
					printf("recv data crc error !!!\n");
					printf("crc1: %x   crc2: %x\n",crc1,crc2);
				}
				errorPackNum++;
				continue;
			}
			else
			{
				if(recving_flag == 0)
				{
					recv_num_max = data[1];
					recving_flag = 1;
				}
				if(recv_crc_debug == 1)
				{
					printf("recv data crc ok !!!\n");
				}
			}
			recv_num_now = data[0];
			if(recv_num_now == 1)
			{
				discardPack = recv_num_max - semRecvCnt;
	//			semGive(recvMatlab);
				recving_flag = 0;
				recv_wait_flag = 0;
			}
		}
		else
		{
		
		}
#endif
		semTake(dataLinkRecv,WAIT_FOREVER);
		discardPack = recv_num_max - semRecvCnt;
		framePtr = (RecvMsg_Res_t *) readPLBuf;
		speed = framePtr->recvMsgFeat.speed;
		frameLen = rate2LenCrc(framePtr->recvMsgFeat.speed);
		memcpy(&data,&readPLBuf[580],(frameLen/4)*4);
		crc1 = data[(frameLen/4 - 2)];
		crc2 = crc32_check(data,(frameLen/4)*4 - 8);
		if(crc1 != crc2)
		{
			if(recv_crc_debug == 1)
			{
				printf("recv data crc error !!!\n");
				printf("crc1: %x   crc2: %x\n",crc1,crc2);
			}
			errorPackNum++;
			continue;
		}
		else
		{
			recv_num_max = data[1];
			if(recv_crc_debug == 1)
			{
				printf("recv data crc ok !!!\n");
			}
		}
		recv_num_now = data[0];
		if(recv_num_now == 1)
		{
			discardPack = recv_num_max - semRecvCnt;
		}
	}
}

void matlabAuto(void)
{
	int ret;
	semPower = semBCreate (SEM_Q_FIFO, SEM_EMPTY);
	if(semPower == SEM_ID_NULL)
	{
		logMsg("semPower creat error\n", 1, 2, 3, 4, 5, 6);
		return ;
	}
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
	matlabProcRecv = msgQCreate(MATLABMSGNUM, MATLABMSGLEN, MSG_Q_FIFO);
	matlabProcSend = msgQCreate(MATLABMSGNUM, MATLABMSGLEN, MSG_Q_FIFO);
	
	semMatAck = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
	recvMatlab = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
	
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
	taskSpawn("matlabDataRecv",150,0,0x100000,(FUNCPTR)matlabDataRecvTask,0,0,0,0,0,0,0,0,0,0);
	taskSpawn("dataAnalysis",150,0,0x100000,(FUNCPTR)dataAnalysis,matlabSockFd,0,0,0,0,0,0,0,0,0);
	taskSpawn("matlabAck",150,0,0x100000,(FUNCPTR)matlabAckTask,matlabSockFd,0,0,0,0,0,0,0,0,0);
	
	NetTimeSwitch = 1;
	taskDelay(sysClkRateGet()*2);
	NetTimeSwitch = 0;
	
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
	
	unsigned int aaa[128] = {0};
	
	while(1)
	{
		msgLen = recvfrom(sockfd, buf, MATLABMSGLEN, 0, (struct sockaddr*)&formAddr, &len);
//		logMsg("%x %x \n\r",formAddr.sin_addr.s_addr,formAddr.sin_port,0,0,0,0);
		if(formAddr.sin_addr.s_addr == inet_addr(MtlabActIp))  //MATLAB的net号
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
		//printf("111 %x %d %d \r\n",formAddr.sin_addr.s_addr,len,msgLen);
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
//		msgLen = msgQReceive(matlabSockRecv,buf,MATLABMSGLEN,WAIT_FOREVER);
		toAddr.sin_port = htons(MtlabPort);
		toAddr.sin_addr.s_addr = inet_addr(MtlabActIp);
//		logMsg("\ndataProc---->\nAck Type:%02X\nAck Len:%d\n\n",*buf,msgLen,0,0,0,0);
		sendto(sockfd, buf, msgLen, 0, (struct sockaddr*)&toAddr, len);
//		printf("data ack ok !!!\n");
	}
}
void matlabPauseAck()
{
	unsigned char data[8] = {0};
	unsigned char crc = 0;
	data[0] = 0x66;
	data[1] = 1;
	data[2] = 0xFF;
	crc = crc16_info(data,3);
	data[3] = (crc >> 8);
	data[4] = (unsigned char)(crc & 0x00FF);
	msgQSend(matlabSockSend,data,5,NO_WAIT ,MSG_PRI_NORMAL);		//发送数据ack原包返回
	return;
}
void matlabAckTask()
{
	STATUS ret;
	unsigned char data[16] = {0};
	unsigned int len = 1;
	unsigned short crc = 0;
	
	while(1)
	{
		semTake(recvMatlab, WAIT_FOREVER);
		taskDelay(sysClkRateGet()*2);
		
		data[0] = 0x66;
		data[1] = len;
		data[2] = 0xFF;
		
		crc = crc16_info(data,3);
		
		data[3] = (crc >> 8);
		data[4] = (unsigned char)(crc & 0x00FF);
		
		while(1)
		{
			if(auto_recv == 0)
			{
				break;
			}
			msgQSend(matlabSockSend,data,5,NO_WAIT ,MSG_PRI_NORMAL);//发送数据ack原包返回
			ret = semTake(semMatAck,taskDelay(sysClkRateGet()*3));
			if(ret != ERROR)
			{
				break;
			}
			cntPack = 0;
		}
	}
}
unsigned int g_u32_PowerOpenClose = 0;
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
//		else
//		{
//			printf("crc ok !!!\n");
//		}
		
		switch(ident)
		{
		case 0xAA:
				paraSet(data + 2);
				auto_recv = 1;
				msgQSend(matlabSockSend,data,msgLen,NO_WAIT ,MSG_PRI_NORMAL);//ack原包返回
				NetTimeSwitch = 1;
				taskDelay(sysClkRateGet()*2);
				NetTimeSwitch = 0;
				break;
		case 0xBB:
				slotParaSet(data + 2);
				msgQSend(matlabSockSend,data,msgLen,NO_WAIT ,MSG_PRI_NORMAL);//ack原包返回
				break;
		case 0xCC:
				stateDataAck();
				break;
		case 0xEE:
				msgQSend(matlabSockSend,data,msgLen,NO_WAIT ,MSG_PRI_NORMAL);//发送数据ack原包返回
				sendDataSet(data + 2);
				break;
		case 0xFF:
				printf("recv data acking !!!\n");
				recvDataAck();
				break;
		case 0x99:
				msgQSend(matlabSockSend,data,msgLen,NO_WAIT ,MSG_PRI_NORMAL);//ack原包返回
				taskDelay(sysClkRateGet());
				g_u32_PowerOpenClose = data[2];
				semGive(semPower);
				rebootSet(data[2]);
				break;
		case 0x55:
				msgQSend(matlabSockSend,data,msgLen,NO_WAIT ,MSG_PRI_NORMAL);//ack原包返回
				printf("otherparasend is ok\n");
				otherparasend(data,1024);
				break;
		case 0x77:
				versionData();
				break;
		case 0x66:
				semGive(semMatAck);
				break;
		case 0x33:
				msgQSend(matlabSockSend,data,msgLen,NO_WAIT ,MSG_PRI_NORMAL);
//				printf("data2:%02x\n",data[2]);
				if(data[2] == 0xFF)
				{
					slotSkewUs = (((unsigned short)data[3] << 8) | data[4]);
					printf("slotSkewUsBig:%d us\n",slotSkewUs);
					NetTimeSwitch = 1;
					taskDelay(sysClkRateGet()*2);
					NetTimeSwitch = 0;
				}else if(data[2] == 0x00)
				{
					matlab_sendDlyCtrl = (((unsigned short)data[3] << 8) | data[4]);
					random_sendDlyCtrl = 0;
				}else if(data[2] == 0x01)
				{
					matlab_sendDlyCtrl = (((unsigned short)data[3] << 8) | data[4]);
					random_sendDlyCtrl = 1;
				}
				break;
		case 0x44:
				msgQSend(matlabSockSend,data,msgLen,NO_WAIT ,MSG_PRI_NORMAL);//ack原包返回
				if(*(data+2) == 0x0F)
				{
					matlab_duifa = 0; 				/*默认是 matlab对发关闭*/
				}
				else if(*(data+2) == 0xFF)
				{
					matlab_duifa = 1;
				}
				else
					;
				matlab_pause_num = (unsigned short)(((unsigned short)(*(data+3)) << 8) | (*(data+4)));
				pulseNumberSet(matlab_pause_num);
				matlab_pause_ack_cnt = 10;
				if((test_waveSpeed >= 10) && (test_waveSpeed <= 13))
				{
					printf("pauseNum:%d\n",matlab_pause_num/2);					//观感
				}
				else
				{
					printf("pauseNum:%d\n",matlab_pause_num);
				}
				if(matlab_pause_num > 0)
				{
		        	matlab_pause_num_flag_send = 1;
				}
				break;
		}
	
	}
}

void paraSet(char *data)
{
	test_waveSpeed = *data;
//	printf("%x %x %x %x %x %x\n",*data,*(data + 1),*(data + 2),*(data + 3),*(data + 4),*(data + 5));
	test_dynamicTOD = 0;
	test_dynamicTOD_slot = 0;
	test_changeTOD();
//	printf("0x:%x%x"(((*(data + 1))&0xf0) >> 4),((*(data + 1))&0x0f));
	if(test_waveSpeed == 8 | test_waveSpeed == 9)
	{
		setLandingMode(1);
	}
	else
	{
		setLandingMode(0);
	}
	if(*(data + 1) == 0)
	{
		g_freqMode = 1;
		HLCfreqCode = (unsigned int)((*(data + 2) << 8) | *(data + 3));
	}
	else if(((*(data + 1))&0x0f) == 1)
	{
		if((((*(data + 1))&0xf0) >> 4) == 0)
		{
			matlab_mode_400M_512M = 0;
			printf("[108M,400M)\n");
		}
		else
		{
			matlab_mode_400M_512M = 1;
			printf("[108M,512M)\n");
		}
		g_freqMode = 2;
		Debug_freqCodeFlag = 1;
		testDataSrc = 5;
		debugsendSrc_200AFlag = 1;
		debug_freqCodeStart = (unsigned int)((*(data + 2) << 8) | *(data + 3));
		debug_freqCodeStep = (unsigned int)((*(data + 4) << 8) | *(data + 5));
		printf("start:%d,interval:%d\n",start_freqhop,interval_freqhop);
	}
	else if(((*(data + 1))&0x0f) == 2)
	{
		if((((*(data + 1))&0xf0) >> 4) == 0)
		{
			matlab_mode_400M_512M = 0;
			printf("[108M,400M)\n");
		}
		else
		{
			matlab_mode_400M_512M = 1;
			printf("[108M,512M)\n");
		}
		g_freqMode = 2;
		test_dynamicTOD = 1;
		test_dynamicTOD_slot = 1;
		Debug_freqCodeFlag = 0;
		start_freqhop  = (unsigned int)((*(data + 2) << 8) | *(data + 3));
		interval_freqhop = (unsigned int)((*(data + 4) << 8) | *(data + 5));
		testDataSrc = 5;
		printf("start:%d,interval:%d\n",start_freqhop,interval_freqhop);
	}
	else if(((*(data + 1))&0x0f) == 3)
	{
		if((((*(data + 1))&0xf0) >> 4) == 0)
		{
			matlab_mode_400M_512M = 0;
			printf("[108M,400M)\n");
		}
		else
		{
			matlab_mode_400M_512M = 1;
			printf("[108M,512M)\n");
		}
		g_freqMode = 2;
		test_dynamicTOD = 1;
		test_dynamicTOD_slot = 1;
		Debug_freqCodeFlag = 0;
		testDataSrc = 5;
		matlabHopTableMode = 0;     	//用于区分跳频表的选择方式 
		start_freqhop  = (unsigned int)((*(data + 2) << 8) | *(data + 3));
		interval_freqhop = (unsigned int)((*(data + 4) << 8) | *(data + 5));
		printf("start:%d,interval:%d\n",start_freqhop,interval_freqhop);
	}
	else if(((*(data + 1))&0x0f) == 4)
	{
		if((((*(data + 1))&0xf0) >> 4) == 0)
		{
			matlab_mode_400M_512M = 0;
			printf("[108M,400M)\n");
		}
		else
		{
			matlab_mode_400M_512M = 1;
			printf("[108M,512M)\n");
		}
		g_freqMode = 2;
		test_dynamicTOD = 1;
		test_dynamicTOD_slot = 1;
		Debug_freqCodeFlag = 0;
		testDataSrc = 5;
		matlabHopTableMode = 1;
		start_freqhop  = (unsigned int)((*(data + 2) << 8) | *(data + 3));
		interval_freqhop = (unsigned int)((*(data + 4) << 8) | *(data + 5));
		printf("start:%d,interval:%d\n",start_freqhop,interval_freqhop);
	}
	else if(((*(data + 1))&0x0f) == 5)
	{
		printf("Mode:single carrier\n");
		if((((*(data + 1))&0xf0) >> 4) == 0)
		{
			g_u32_singleCarrier = 0;
			printf("close\n");
		}
		else
		{
			g_u32_singleCarrier = 1;
			printf("open\n");
		}
		g_freqMode = 3;
		HLCfreqCode = (unsigned int)((*(data + 2) << 8) | *(data + 3));
		printf("freqValue:%d\n",HLCfreqCode);
	}
	else
		;
	
	semRecvCnt = 0;
	errorPackNum = 0;
	discardPack = 0;
	
	printf("para set ok !\n");
}

void slotParaSet(unsigned char *data)
{
	unsigned short fenzu_set = 0;
	char  fenzu_set_char = 0;
	unsigned short num_set = 0;
	unsigned short reperate_set = 0;
	unsigned short slotlen_set = 0;
	
	fenzu_set = (unsigned short)((*(data) << 8) | *(data + 1));
	num_set = (unsigned short)((*(data + 2) << 8) | *(data + 3));
	reperate_set = (unsigned short)((*(data + 4) << 8) | *(data + 5));
	slotlen_set = (unsigned short)((*(data + 6) << 8) | *(data + 7));
//	printf("fenzu_set:%x num_set:%x reperate_set:%x slotlen_set:%x\n",fenzu_set,num_set,reperate_set,slotlen_set);
	if(fenzu_set == 0x0A)
	{
		fenzu_set_char = 'A';
	}
	else if(fenzu_set == 0x0B)
	{
		fenzu_set_char = 'B';
	}
	else if(fenzu_set == 0x0C)
	{
		fenzu_set_char = 'C';
	}
	else
		;
	num_set 	 = hex2decfunc(num_set);
	reperate_set = hex2decfunc(reperate_set);
	slotlen_set  = hex2decfunc(slotlen_set);
	printf("fenzu_set_char:%c num_set:%d reperate_set:%d slotlen_set:%d\n",fenzu_set,num_set,reperate_set,slotlen_set);
	slotParaTurn(fenzu_set_char,num_set,reperate_set,slotlen_set);
}

void stateDataAck(void)
{
	unsigned char data[7] = {0};
	unsigned short crc_ack = 0;
	
	data[0] = 0xDD;
	data[1] = 0x3;
	data[2] = ZJ_V7_OK;
	data[3] = QD_V7_OK;
	data[4] = QD_K7_OK;
	
	crc_ack = crc16_info(data,5);
	
	data[5] = (crc_ack >> 8);
	data[6] = (unsigned char)(crc_ack & 0x00FF);
	
	msgQSend(matlabSockSend,data,7,NO_WAIT ,MSG_PRI_NORMAL);
	printf("state send ok !\n");
}

void sendDataSet(char *data)
{
	cntPack_max = (unsigned int)((*(data) << 8) | *(data + 1));
	cntPack = (unsigned int)((*(data) << 8) | *(data + 1));
	testDataSrc = (unsigned int)(*(data + 2));
	printf("send data set ok !!!\n");
}

void rebootSet(char data)
{
	if(data == 0x01)//主机重启
	{
		reboot();
	}
	else if(data == 0x10)//前端重启
	{
		QD_reboot = 1;
	}
	else if(data == 0x11)//全部重启
	{
		QD_reboot = 1;
		while(1)
		{
			taskDelay(sysClkRateGet());
			if(QD_reboot == 0)
			{
				taskDelay(sysClkRateGet());
				reboot();
			}
		}
	}
}

void recvDataAck(void)
{
	unsigned char data[10] = {0};
	unsigned short crc_ack = 0;
	if(discardPack < 0)
	{
		discardPack = 0;
	}
	
	data[0] = 0xFF;
	data[1] = 0x6;
	data[2] = (semRecvCnt >> 8);
	data[3] = (unsigned char)(semRecvCnt & 0x00FF);
	data[4] = (discardPack >> 8);
	data[5] = (unsigned char)(discardPack & 0x00FF);
	data[6] = (errorPackNum >> 8);
	data[7] = (unsigned char)(errorPackNum & 0x00FF);
	
	crc_ack = crc16_info(data,8);
	
	data[8] = (crc_ack >> 8);
	data[9] = (unsigned char)(crc_ack & 0x00FF);
	
	msgQSend(matlabSockSend,data,10,NO_WAIT ,MSG_PRI_NORMAL);
}

void versionData(void)
{
	unsigned char data[32];
	unsigned short version_crc = 0;
	
	data[0] = 0x88;
	data[1] = 0x1C;
	memcpy (&data[2], &PsVersionBCD, 4);//SWAP32
	memcpy (&data[6], &PlVersionBCD, 4);
	memcpy (&data[10], &FpgaF1VersionBCD, 4);
	memcpy (&data[14], &QDPsVersionBCD, 4);
	memcpy (&data[18], &QDPlVersionBCD, 4);
	memcpy (&data[22], &QDFpgaF1VersionBCD, 4);
	memcpy (&data[26], &QDFpgaF3VersionBCD, 4);
	
	version_crc = crc16_info(data,30);
	
	data[30] = (version_crc >> 8);
	data[31] = (unsigned char)(version_crc & 0x00FF);
	
	msgQSend(matlabSockSend,data,32,NO_WAIT ,MSG_PRI_NORMAL);
}

void otherparasend(unsigned char *ptr,unsigned int length)
{
	unsigned char *tmp = ptr;
	unsigned int slot_switch, clear_pack,clear_slot;
	slot_switch = *(tmp+2);
	clear_pack  = *(tmp+3);
	clear_slot  = *(tmp+4);
	if(slot_switch != 0)
	{
		g_slot_mode_sel = 1;
		printf("g_slot_mode_sel:%d\n",g_slot_mode_sel);
	}
	else
	{
		g_slot_mode_sel = 0;
		printf("g_slot_mode_sel:%d\n",g_slot_mode_sel);
	}
	if(clear_pack != 0)
	{
		clearPackShow();
		printf("clear_pack:%d\n",clear_pack);
	}
	else
		;
	if(clear_slot != 0)
	{
		clearSlotTable();
		printf("clear_slot:%d\n",clear_slot);
	}
	else
		;
	return;
}

unsigned short  hex2decfunc(unsigned short hexdata)
{
	return (hexdata - ((hexdata & 0xf0) >> 4)*6);
}
