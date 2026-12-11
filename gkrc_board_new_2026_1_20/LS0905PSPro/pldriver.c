#include "pldriver.h"
#include "mac.h"
#include "intNumDefine.h"
#include "main.h"
#include "gpio_emio.h"




unsigned char readPLBuf[MAX_READ_PL_BUF_LEN] = {0};

unsigned int cntPack = 1000000;	//发包数
unsigned int g_SlotNum = 0;	//时隙编号0~999
unsigned int g_SlotLen = 200;//时隙间隔
unsigned  int semRecvCnt = 0;//收包计数

unsigned int errorPackNum = 0;//错包计数



volatile unsigned int isr_slotCnt = 0;
SEM_ID semRecv;//接收PL上报消息中断
SEM_ID testsemRecv;//接收时隙中断



/*时隙中断函数*/
void isr_slotRelease()
{
	g_SendMsgFlag = 1;//时隙中断时，下消息
	semGive(testsemRecv);//接收时隙中断

}
//PL 消息上报
void isr_msgRecvive()
{

	g_SendTimeFlag = 1;//消息中断时下时间
	semGive(semRecv);//接收消息
}


/*时间设置与校准指令*/
void slotCalib(int shixiShift,int chaozhenShift,int timeCalibCnt)
{
	TimeSet_Cmd timeSet;
	timeSet.shixiShift = shixiShift;
	timeSet.chaozhenShift = chaozhenShift;
	timeSet.timeShift = timeCalibCnt;
	memcpy((unsigned int*)(PS2PL_DATETIME_SET + 4), &timeSet, sizeof(TimeSet_Cmd));
	XGpioPs_WritePin(&Gpio, EMIO1_SENDTIME, 0x0);
	XGpioPs_WritePin(&Gpio, EMIO1_SENDTIME, 0x1);
}

unsigned int DataCheckNum = 0;
unsigned int error_data_show = 0;
unsigned char buff_tep[8192] = {0};
unsigned int error_dat_cnt = 0;
unsigned int error_len_flag = 0;
unsigned int error_len_switch = 0;
unsigned int recvSCDataCheckData(unsigned int mode,unsigned int length)
{
	unsigned int i;
	unsigned int j;
	unsigned char uc_CheckRestPerWord = 0;
	unsigned int  uw_CheckWrongBit    = 0;
	unsigned int  uw_CheckNumber      = 0;
	switch(mode)
	{
		case DATA_RATE_NETIN  	 	:if(length != DATA_LEN_NETIN)error_len_flag  = 1      	 ;data_handle(buff_tep,g_srcData1,DATA_LEN_NETIN,8192);break;
		case DATA_RATE_250K 		:if(length != DATA_LEN_250K)error_len_flag  = 1      	 ;data_handle(buff_tep,g_srcData1,DATA_LEN_250K,8192);break;
		case DATA_RATE_500K 		:if(length != DATA_LEN_500K)error_len_flag  = 1      	 ;data_handle(buff_tep,g_srcData1,DATA_LEN_500K,8192);break;
		case DATA_RATE_2M  	 	 	:if(length != DATA_LEN_2M)error_len_flag  = 1      	 	 ;data_handle(buff_tep,g_srcData1,DATA_LEN_2M,8192);break;
		case DATA_RATE_5M		 	:if(length != DATA_LEN_5M)error_len_flag  = 1      		 ;data_handle(buff_tep,g_srcData1,DATA_LEN_5M,8192);break;
		default: memset(buff_tep,0,8192);break;
	}
	if(error_len_flag && error_len_switch)
	{
		printf("the length is error\n");
	}
	if(error_data_show)
	{
		for(i = 0;i< length;i++)
		{
			if(readPLBuf[i+36] != buff_tep[i]){
				printf("error data:%x src data:%x error position:%d   i:%d \n",readPLBuf[i+36],buff_tep[i],((i/4)+(i%4)), i);
				error_dat_cnt++;
			}
		}
		printf("error data cnt:%d \n",error_dat_cnt/4);
		error_data_show--;
	}
	for(i = 0;i< length;i++)//按字节比对
	{
		uc_CheckRestPerWord = 0;
		uc_CheckRestPerWord = readPLBuf[i+36] ^ buff_tep[i];
		for(j=0;j<8;j++)//有错字节时，进行比特比对
		{
			if((uc_CheckRestPerWord >> j) & 0x1)
			{
				uw_CheckWrongBit += 1;//该字节中错的比特数
			}
		}
		if(uw_CheckWrongBit != 0) {
			uw_CheckNumber += 1;
		}
	}
	return uw_CheckNumber;//错的字节数
}

int handleTestData(RecvMsg_t *ptr)
{
    int  ret;
    unsigned int frameLen;
    unsigned int speed = 0;
    unsigned int slotCurr = 0;
    unsigned int slotOld = 0;
    unsigned int compareVal = 0;
    unsigned int packOld = 0;
    unsigned int packCurr = 0;
    unsigned int crcVal = 0;


    slotCurr = ptr->recvMsgFeat.shixi;//本机接收到数据的时隙 0~199
    slotOld = ptr->recvData[0];//对方端机发包时的时隙
    packCurr = ptr->recvData[1];
    crcVal = ptr->zynqRunFlag.crc;

    speed = ptr->recvMsgFeat.speed;
    frameLen = ptr->recvMsgFeat.receiveDataLen;
	DataCheckNum = 0;

//时隙判断
	if(slotCurr < slotOld)
	{
		compareVal = slotCurr + 199 - slotOld;
	}
	else
	{
		compareVal = slotCurr - slotOld;
	}
	if(speed == DATA_RATE_NETIN)//入网帧
	{
		if(compareVal == 5)
		{

		}
		else
		{
//			printf("入网帧时隙偏移错误，！= 5\r\n");
		}
	}
	else
	{
		if(compareVal == 2)
		{

		}
		else
		{
			printf("数据帧时隙偏移错误，！= 2\r\n");
		}
	}
//包连续性判断
	if((packCurr - packOld) == 1)
	{

	}
	else
	{
//		printf("packOld:%d ,packCurr:%d 不连续\r\n", packOld, packCurr);
	}
	packOld = packCurr;
//CRC判断
	if(crcVal == 0)
	{

	}
	else
	{
//		printf("crc error:%#2x\r\n", crcVal);
	}
//数据源校验
	switch(g_testDataSrc)
	{
		case 0:				;break;
		case 1:				;break;
		case 2:				;break;
		case 3:				;break;
		case 4:				;break;
		case 5:
		switch(speed){
			case DATA_RATE_NETIN		  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_250K			  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_500K			  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_2M			  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			case DATA_RATE_5M		  	  :DataCheckNum = recvSCDataCheckData(speed,frameLen); break;
			default						  :DataCheckNum = 0									 ; break;
		}
		break;
	}
    return 0;
}
/*
 * 读取数据任务
 * 当接收到中断后，该任务读取状态寄存器，解析后获取具体接收哪路数据
 */
unsigned int g_PrintRecvData_Flag = 0;
unsigned int g_PrintRecvMsg_Flag = 0;
int readMsgTask()
{


	RecvMsg_t *framePtr;
	while (1)
	{
		semTake(semRecv, WAIT_FOREVER);
		

	memcpy(readPLBuf, (unsigned int*)PL2PS_RECVMSG_CHN_A, sizeof(RecvMsg_t));
	//slotCalib(99,0,99);//时间设置

	semRecvCnt++;
		
	Debug_PrintArrUint32(g_PrintRecvMsg_Flag, "RecvMsg:", (unsigned int *)readPLBuf, sizeof(RecvMsg_t) / 4, 16);

	framePtr = (RecvMsg_t *) readPLBuf;
	Debug_PrintArrUint32(g_PrintRecvData_Flag, "RecvData", (unsigned int *)framePtr->recvData, 20, 10);
	handleTestData(framePtr);
	if(DataCheckNum != 0)
	{
//		if(errorPlace == 1)
//		{
//			logMsg("errorPlace: %d\n",semRecvCnt,1,2,3,4,5);
//		}
		errorPackNum++;
	}
//		if (msgQNumMsgs(dataLinkRecvMsgQ)  > dataTaskRestartThread)
//		{
//			logMsg("Error, Restart datalinkRecvTask.\n",1,2,3,4,5,6);
//			taskRestart(DataRecv_TaskID);
//			/* 阈值加20，防止任务重启后又进入这里的重启任务状态 */
//			dataTaskRestartThread = dataTaskRestartThread + 20;
//		}
//		msgQSend(dataLinkRecvMsgQ, readPLBuf, sizeof(RecvMsg_Res_t), NO_WAIT, MSG_PRI_NORMAL);
	}
		return 0;
}


/*
	pl 通道A 接收数据解析
*/
void datalinkRecvTask()
{

    

//	while(1)
//	{		
//		memset(MACRecvbuf, 0, MAX_MALLOC_LEN);

//		ret = msgQReceive(dataLinkRecvMsgQ, MACRecvbuf, MAX_MALLOC_LEN, WAIT_FOREVER);
//		if (ret == ERROR)
//		{
//			continue;
//		}
//		framePtr = (RecvMsg_Res_t *) MACRecvbuf;

////		handleTestData(framePtr);
//		if(DataCheckNum != 0)
//		{
//			if(errorPlace == 1)
//			{
//				logMsg("errorPlace: %d\n",semRecvCnt,1,2,3,4,5);
//			}
//			errorPackNum++;
//		}
//	}
}



unsigned int g_testLIMSendLen = 10000;//发送的32bit数的个数， 即10000*4字节
unsigned int  g_testLIMBuf[LIM_LEN];
void testLIM(int select)//生成的数据集
{
	unsigned long long i;
	
	switch(select)
	{
	case 0://全0
		for (i = 0; i < LIM_LEN; i ++)
		{
			g_testLIMBuf[i] = 0;
		}
		printf("全0\r\n");
		break;
	case 1://全1
		for (i = 0; i < LIM_LEN; i ++)
		{
			g_testLIMBuf[i] = 1;
		}
		printf("全1\r\n");
		break;
	case 2://递增数
		for (i = 0; i < LIM_LEN; i ++)
		{
			g_testLIMBuf[i] = i + 1;
		}
		printf("递增序列\r\n");
		break;
	default:
		break;
	
	}
	printf("Fill Data OK.\r\n");
}

unsigned int slotGroup_2_SlotSeq(TimeGap_t SlotInfo)
{
	unsigned int slotNum = 0;
	if(g_SlotMode == 1)
	{
		slotNum = SlotInfo.shixi;
	}
	else if(g_SlotMode == 2)
	{
//		slotNum = (SlotInfo.shixi + 1) + (SlotInfo.chaozhen * 200);
		slotNum = SlotInfo.shixi;//2025-12-19 17:18:43，暂时改为这种
	}

	return slotNum;
}

SendMsg_t g_SendMsg;
unsigned int  g_uw_Temp_data[1600 * 80];
unsigned int  g_uw_ddr_tempData[1600 * 80];
unsigned int g_printSlot = 0;
unsigned int g_uw_get_finally_freq_swtich = 0;
int test_slotParaTask()
{   

	TimeSet_Res TimeGap_buf;
	int i;
	unsigned int speed = 0;
	unsigned int sendflag = 0;
    while(1)
    {
        semTake(testsemRecv, WAIT_FOREVER);
	
#if 0		
		
		if(isr_slotCnt > 420000000)
		{
			isr_slotCnt = 0;
		}
		isr_slotCnt ++;
		if(isr_slotCnt >5000)
		{
			if(g_SlotMode == 1)
			{
				isr_slotCnt = 0;
				XGpioPs_WritePin(&Gpio, EMIO5_SLOTMODE1, 0);
				XGpioPs_WritePin(&Gpio, EMIO6_SLOTMODE2, 1);//时隙模式2
				g_SlotMode = 2;//时隙模式2
				printf("\r\n切时隙模式2！\r\n\r\n");
			}
		}
		memcpy(&TimeGap_buf, (unsigned int*)PL2PS_TIMEUP_CHN_A, sizeof(TimeSet_Res));  
		g_SlotNum = slotGroup_2_SlotSeq(TimeGap_buf.timeGap);
		if(g_printSlot == 1)
		{
			printf("shixi:%d\r\n", TimeGap_buf.timeGap.shixi);
			printf("chaozhen:%d\r\n", TimeGap_buf.timeGap.chaozhen);
			printf("时钟偏移调整:%d\r\n", TimeGap_buf.timeSetAck_time);
			printf("时隙编号调整:%d\r\n", TimeGap_buf.timeSetAck_shixi);
			printf("超帧编号调整:%d\r\n", TimeGap_buf.timeSetAck_chaozhen);
		}
		if(g_printSlot == 2)
		{
			printf("g_SlotNum:%d\r\n", g_SlotNum);
		}

#if 1  //按1000时隙，连发
#ifdef ZHU_ZHAN//主站

			if(g_SlotNum % 200 == 0)
			{
				test_waveSpeed = 0;
				g_SymbolSpeed = DATA_SYMBOL_16M;
				test_setSendPara(test_waveSpeed);
//				printf("入网帧g_SlotNum:%d\r\n", g_SlotNum % 200);
//				setEmptyPara();

			}
			else if((g_SlotNum % 200 == 1) || (g_SlotNum % 200 == 2))
			{
				test_waveSpeed = 0;
				setEmptyPara();
//				printf("空时隙g_SlotNum:%d\r\n", g_SlotNum % 200);
			}
			else//3....199
			{
#if 1
				test_waveSpeed = 1;
					for(i = 0; i < 200; i +=20)
					{
						//主站发

						if((g_SlotNum % 200 == (3 +i)))
						{
//							printf("主站发g_SlotNum:%d\r\n", g_SlotNum % 200);
//							test_waveSpeed = 1;
							g_SymbolSpeed = DATA_SYMBOL_16M;
							test_setSendPara(test_waveSpeed);
							cntPack--;
							
						}
						else if((g_SlotNum % 200 == (4 +i)))
						{
//							printf("主站发g_SlotNum:%d\r\n", g_SlotNum % 200);
//							test_waveSpeed = 1;
							g_SymbolSpeed = DATA_SYMBOL_8M;
							test_setSendPara(test_waveSpeed);
							cntPack--;
							
						}
						else if((g_SlotNum % 200 == (5 +i)))
						{
//							test_waveSpeed = 1;
							g_SymbolSpeed = DATA_SYMBOL_4M;
							test_setSendPara(test_waveSpeed);
							cntPack--;
							
						}

						//主站收
						else if((g_SlotNum % 200 == (12 +i)))
						{
//							printf("主站收g_SlotNum:%d\r\n", g_SlotNum % 200);
//							test_waveSpeed = 1;
							g_SymbolSpeed = DATA_SYMBOL_16M;
							setRecvPara();
							
						}
						else if((g_SlotNum % 200  == (13 +i)))
						{
//							test_waveSpeed = 1;
							g_SymbolSpeed = DATA_SYMBOL_8M;
							setRecvPara();
							
						}
						else if((g_SlotNum % 200  == (14 +i)))
						{
//							test_waveSpeed = 1;
							g_SymbolSpeed = DATA_SYMBOL_4M;
							setRecvPara();
							
						}
						else if((g_SlotNum % 200 == (15 +i)))
						{
//							test_waveSpeed = 1;
							g_SymbolSpeed = DATA_SYMBOL_2M;
							setRecvPara();
							
						}
						else
						{
							;
						}

					}
#endif

					if((g_SlotNum % 200 == 9))//从站发入网时，主机对应速率档接收
					{
						test_waveSpeed = 0;
						g_SymbolSpeed = DATA_SYMBOL_16M;
						setRecvPara();
//						printf("9时隙g_SlotNum:%d\r\n", g_SlotNum % 200);
						
					}
					else
					{
//						printf("其他空时隙g_SlotNum:%d\r\n", g_SlotNum % 200);
						test_waveSpeed = 0;
						setEmptyPara();
						
					}



			}

#endif
#ifdef CONG_ZHAN//从站

			if(g_SlotNum % 200 == 9)
			{
				g_SymbolSpeed = DATA_SYMBOL_16M;
				test_setSendPara(0);

			}
			else if((g_SlotNum % 200 == 10) || (g_SlotNum % 200 == 11))
			{
				//空时隙速率不用管
				setEmptyPara();
			}
			else//0~8， 12~199
			{
				 speed = test_waveSpeed;
#if 1			
				 sendflag = 0;
					for(i = 0; i < 200; i+=20)
					{
						//主站发,从站收
						if((g_SlotNum % 200 == (3 +i)))
						{

							g_SymbolSpeed = DATA_SYMBOL_16M;
							setRecvPara(speed);
							sendflag = 1;
						}
						else if((g_SlotNum % 200 == (4 +i)))
						{

							g_SymbolSpeed = DATA_SYMBOL_8M;
							setRecvPara(speed);
							sendflag = 1;
						}
						else if((g_SlotNum % 200 == (5 +i)))
						{

							g_SymbolSpeed = DATA_SYMBOL_4M;
							setRecvPara(speed);
							sendflag = 1;
						}
						//主站收

						else if((g_SlotNum % 200 == (12 +i)))
						{

							g_SymbolSpeed = DATA_SYMBOL_16M;
							test_setSendPara(speed);
							sendflag = 1;
							
						}
						else if((g_SlotNum % 200  == (13 +i)))
						{

							g_SymbolSpeed = DATA_SYMBOL_8M;
							test_setSendPara(speed);
							sendflag = 1;
							
						}
						else if((g_SlotNum % 200 == (14 +i)))
						{

							g_SymbolSpeed = DATA_SYMBOL_4M;
							test_setSendPara(speed);
							sendflag = 1;
							
						}
						else if((g_SlotNum % 200  == (15 +i)))
						{

							g_SymbolSpeed = DATA_SYMBOL_2M;
							test_setSendPara(speed);
							sendflag = 1;
							
						}


					}
#endif
					if(sendflag == 0)
					{
						if(g_SlotNum % 200  == 0)//主站发入网时，从站对应速率档接收
						{
							g_SymbolSpeed = DATA_SYMBOL_16M;
							setRecvPara(0);
							
						}
						else//其它空闲时隙
						{
							setEmptyPara();
						}
					}
				
			}

#endif

#endif
#else
#if 0
		/*话音数据验证是否依赖于现有下发参数？BRAM地址？与DDR地址确定,处理时机确定*/	
		unsigned int  uw_Temp_data[1600];
		static unsigned int uw_tirty_cnt = 0;
		static unsigned int uw_cnt_flag = 0;
		if(1 == XGpioPs_ReadPin(&Gpio, VOIDCE_AD_DATA_RECV))
		{
			uw_cnt_flag = 1;
			XGpioPs_WritePin(&Gpio, CALCULATE_HANDLE_TIME, 0x1);
			memcpy(uw_Temp_data,(void*)0x40000000,1600 * sizeof(unsigned int));
			/*在此处是否需要添加跳频序列的计算*/
			if(g_uw_get_finally_freq_swtich == 1)
			{
				get_finally_freq_hop();
			}
			XGpioPs_WritePin(&Gpio, CALCULATE_HANDLE_TIME, 0x0);
		}
		if(1 == uw_cnt_flag)
		{
			uw_tirty_cnt++;
		}
		if(30 == uw_tirty_cnt)
		{
			uw_cnt_flag = 0;
			uw_tirty_cnt = 0;
			memcpy((void*)0x40010000,uw_Temp_data,1600 * sizeof(unsigned int));
			XGpioPs_WritePin(&Gpio, VOICE_DA_DATA_SEND, 0x1);
			XGpioPs_WritePin(&Gpio, VOICE_DA_DATA_SEND, 0x0);
		}
#elif 0
		static unsigned int uw_gpio_high_flag = 0;
		static unsigned int uw_fifty_cnt = 0;
		static unsigned int uw_fifty_cnt_2 = 0;
		static unsigned int uw_cnt_flag = 0;
		static unsigned int i = 0,j = 0,k = 0;
		
		if(0 == uw_cnt_flag)
		{
			if(1 == XGpioPs_ReadPin(&Gpio, VOIDCE_AD_DATA_RECV))
			{
				printf("uw_cnt_flag = 0\r\n");
				uw_cnt_flag = 1;
				uw_gpio_high_flag = 1;
			}
		}
		else if(1 == uw_cnt_flag)
		{
			if(1 == uw_gpio_high_flag)
			{
				if(0 == XGpioPs_ReadPin(&Gpio, VOIDCE_AD_DATA_RECV))
				{
					printf("uw_cnt_flag = 1\r\n");
					printf("AD data recv\r\n");
					uw_gpio_high_flag = 0;
					XGpioPs_WritePin(&Gpio, CALCULATE_HANDLE_TIME, 0x1);
					memcpy((g_uw_Temp_data + (1600*i)),(void*)0x40000000,1600 * sizeof(unsigned int));
					/*在此处是否需要添加跳频序列的计算*/
					if(g_uw_get_finally_freq_swtich == 1)
					{
						get_finally_freq_hop();
					}
					XGpioPs_WritePin(&Gpio, CALCULATE_HANDLE_TIME, 0x0);
					i++;
					if(i < 80)
					{
						i = 0;
					}
				}
			}
			uw_fifty_cnt++;
			if(50 == uw_fifty_cnt)
			{
				printf("uw_fifty_cnt:%d\r\n",uw_fifty_cnt);
				uw_fifty_cnt = 0;
				uw_cnt_flag = 2;
			}
		}
		else if(2 == uw_cnt_flag)
		{
			printf("uw_cnt_flag = 2\r\n");
			if(1 == XGpioPs_ReadPin(&Gpio, VOIDCE_AD_DATA_RECV))
			{
				uw_cnt_flag = 1;
				uw_gpio_high_flag = 1;
			}
			else if(0 == XGpioPs_ReadPin(&Gpio, VOIDCE_AD_DATA_RECV))
			{
				uw_cnt_flag = 3;
			}
		}	
		else if(3 == uw_cnt_flag)
		{
			uw_fifty_cnt_2++;
			printf("uw_fifty_cnt_2:%d\r\n",uw_fifty_cnt_2);
			if(50 == uw_fifty_cnt_2)
			{
				uw_cnt_flag = 4;
				uw_fifty_cnt_2 = 0;
			}
		}
		else if(4 == uw_cnt_flag)
		{
			printf("uw_cnt_flag = 4\r\n");
			printf("DA data send\r\n");
			memcpy((void*)0x40010000,(g_uw_Temp_data + (1600*k)),1600 * sizeof(unsigned int));
			XGpioPs_WritePin(&Gpio, VOICE_DA_DATA_SEND, 0x1);
			XGpioPs_WritePin(&Gpio, VOICE_DA_DATA_SEND, 0x0);
			k++;
			if(k == 80)
			{
				k = 0;
			}
			if(k == i)
			{
				uw_cnt_flag = 0;
			}
		}
		else
		{
			;
		}
#elif 0
		static unsigned int uw_gpio_high_flag = 0;
		static unsigned int uw_fifty_cnt = 0;
		static unsigned int uw_fifty_cnt_2 = 0;
		static unsigned int uw_cnt_flag = 0;
		static unsigned int i = 0,j = 0,k = 0;
		
		if(0 == uw_cnt_flag)
		{
			printf("uw_cnt_flag = 0\r\n");
			if(1 == XGpioPs_ReadPin(&Gpio, VOIDCE_AD_DATA_RECV))
			{
				uw_fifty_cnt++;
				printf("AD data recv\r\n");
				XGpioPs_WritePin(&Gpio, CALCULATE_HANDLE_TIME, 0x1);
				memcpy((g_uw_Temp_data + (1600*i)),(void*)0x40000000,1600 * sizeof(unsigned int));
				/*在此处是否需要添加跳频序列的计算*/
				if(g_uw_get_finally_freq_swtich == 1)
				{
					get_finally_freq_hop();
				}
				XGpioPs_WritePin(&Gpio, CALCULATE_HANDLE_TIME, 0x0);
				i++;
				if(i < 80)
				{
					i = 0;
				}
				uw_cnt_flag = 1;
			}
		}
		else if(1 == uw_cnt_flag)
		{
			uw_fifty_cnt++;
			printf("uw_fifty_cnt:%d\r\n",uw_fifty_cnt);
			if(50 == uw_fifty_cnt)
			{
				uw_fifty_cnt = 0;
				uw_cnt_flag = 2;
			}
		}
		else if(2 == uw_cnt_flag)
		{
			printf("uw_cnt_flag = 2\r\n");
			if(1 == XGpioPs_ReadPin(&Gpio, VOIDCE_AD_DATA_RECV))
			{
				uw_cnt_flag = 1;
			}
			else if(0 == XGpioPs_ReadPin(&Gpio, VOIDCE_AD_DATA_RECV))
			{
				uw_cnt_flag = 3;
			}
		}	
		else if(3 == uw_cnt_flag)
		{
			uw_fifty_cnt_2++;
			printf("uw_fifty_cnt_2:%d\r\n",uw_fifty_cnt_2);
			if(50 == uw_fifty_cnt_2)
			{
				uw_cnt_flag = 4;
				uw_fifty_cnt_2 = 0;
			}
		}
		else if(4 == uw_cnt_flag)
		{
			printf("uw_cnt_flag = 4\r\n");
			printf("DA data send\r\n");
			memcpy((void*)0x40010000,(g_uw_Temp_data + (1600*k)),1600 * sizeof(unsigned int));
			XGpioPs_WritePin(&Gpio, VOICE_DA_DATA_SEND, 0x1);
			XGpioPs_WritePin(&Gpio, VOICE_DA_DATA_SEND, 0x0);
			k++;
			if(k == 80)
			{
				k = 0;
			}
			if(k == i)
			{
				uw_cnt_flag = 0;
			}
		}
		else
		{
			;
		}
#elif 1
		static unsigned int uw_read_ad_data_flag    = 0;
		static unsigned int uw_recv_send_cnt_flag   = 0;
		static unsigned int uw_recv_circle_cnt_50ms = 0;
		static unsigned int uw_send_circle_cnt_50ms = 0;
		static unsigned int uw_send_state_check_1ms = 0;
		static unsigned int uw_stage_status = 1;
		static unsigned int i = 0,j = 0,k = 0,l;
		/*准备添加验证打印,并再次梳理思路*/
		switch(uw_stage_status)
		{
			case 1:
				if(1 == XGpioPs_ReadPin(&Gpio, VOIDCE_AD_DATA_RECV))
				{
					uw_read_ad_data_flag = 1;
				}
				if(1 == uw_read_ad_data_flag)
				{
					uw_read_ad_data_flag = 0;
					/*将状态设置为收50ms计时*/
					uw_recv_send_cnt_flag = 0;
					uw_stage_status = 2;
					XGpioPs_WritePin(&Gpio, CALCULATE_HANDLE_TIME, 0x1);
					if(i == 80)
					{
						i = 0;
					}
					memcpy(g_uw_ddr_tempData + (1600 * i),(void*)0x40000000,1600 * sizeof(unsigned int));
					i++;
					printf("uw_stage_status=%d,recv AD data Pack cnt:%d\r\n",uw_stage_status,i);
					/*是否执行跳频序列的计算*/
					if(g_uw_get_finally_freq_swtich == 1)
					{
						get_finally_freq_hop();
					}
					XGpioPs_WritePin(&Gpio, CALCULATE_HANDLE_TIME, 0x0);
					/*收50ms计时,uw_recv_circle_cnt_50ms时间开始流逝*/
					if(0 == uw_recv_send_cnt_flag)
					{
						uw_recv_circle_cnt_50ms++;
					}
				}
			break;
			case 2:
				if(0 == uw_send_state_check_1ms)
				{
					if(50 == uw_recv_circle_cnt_50ms)
					{
						printf("uw_send_state_check_1ms=%d,uw_stage_status=%d\r\n",uw_send_state_check_1ms,uw_stage_status);
						uw_recv_circle_cnt_50ms = 0;
						if(1 == XGpioPs_ReadPin(&Gpio, VOIDCE_AD_DATA_RECV))
						{
							uw_stage_status = 1;
							uw_read_ad_data_flag = 1;
							uw_recv_send_cnt_flag = 0;	
						}
						else
						{
							uw_send_state_check_1ms = 1;
						}
					}
				}
				else
				{
					printf("uw_send_state_check_1ms=%d,uw_stage_status=%d\r\n",uw_send_state_check_1ms,uw_stage_status);
					uw_send_state_check_1ms = 0;
					if(1 == XGpioPs_ReadPin(&Gpio, VOIDCE_AD_DATA_RECV))
					{
						uw_stage_status = 1;
						uw_recv_send_cnt_flag = 0;
						uw_send_circle_cnt_50ms = 0;
					}
					else
					{
						uw_stage_status = 3;
						uw_recv_send_cnt_flag = 1;
						/*send继承recv的时间*/
						uw_send_circle_cnt_50ms = uw_recv_circle_cnt_50ms;
						uw_recv_circle_cnt_50ms = 0;
					}
				}
				if(0 == uw_recv_send_cnt_flag)
				{
					uw_recv_circle_cnt_50ms++;
				}
				else
				{
					uw_send_circle_cnt_50ms++;
				}
			break;
			case 3:
				/*XXX:所划分的0~49时隙执行,50的位置开始执行下一个周期*/
				/*XXX:此处发,少一个时隙?存在争议*/
				if(50 == uw_send_circle_cnt_50ms)
				{
					uw_send_circle_cnt_50ms = 0;
					if(j == 80)
					{
						j = 0;
					}
					if(j < i)
					{
						memcpy((void*)0x40010000,g_uw_ddr_tempData + (1600 * j),1600 * sizeof(unsigned int));
						XGpioPs_WritePin(&Gpio, VOICE_DA_DATA_SEND, 0x1);
						XGpioPs_WritePin(&Gpio, VOICE_DA_DATA_SEND, 0x0);
						j++;
					}
					printf("uw_stage_status=%d,send DA data Pack cnt:%d\r\n",uw_stage_status,j);
				}
				if(1 == uw_recv_send_cnt_flag)
				{
					uw_send_circle_cnt_50ms++;
				}
				if(i == j)
				{
					uw_stage_status = 1;
					uw_recv_send_cnt_flag = 0;
					uw_send_circle_cnt_50ms = 0;
					i = 0;
					j = 0;
				}
			break;
			default:
				printf("stage_status_error\r\n");
			break;
		}
#endif
#endif

    }
	return 0;
}


//XScuGic ScuGic;
//XScuGic_Config *ScuGicCfgPtr;
int int_pldriver_work()
{
    
//	int status = 0;
//	/*step1、初始化异常处理*/
//	Xil_ExceptionInit();
//	/*step2、初始化中断控制器*/
//	ScuGicCfgPtr = XScuGic_LookupConfig(GIC_DEV_ID);
//	status = XScuGic_CfgInitialize(&ScuGic,ScuGicCfgPtr,ScuGicCfgPtr->CpuBaseAddress);
//	if(status != XST_SUCCESS)
//	{
//		xil_printf("Initial Gic Failed!");
//		return status;
//	}
//
//	XScuGic_Connect(&ScuGic,SLOT_ISR_NUM,(Xil_InterruptHandler)isr_slotRelease, &ScuGic);
//	XScuGic_SetPriTrigTypeByDistAddr(GIC_BASEADDR,SLOT_ISR_NUM,INTR_PORI,TRIG_TYPE);
//	XScuGic_Enable(&ScuGic,SLOT_ISR_NUM);
//
//	XScuGic_Connect(&ScuGic,MSG_ISR_NUM,(Xil_InterruptHandler)isr_msgRecvive, &ScuGic);
//	XScuGic_SetPriTrigTypeByDistAddr(GIC_BASEADDR,MSG_ISR_NUM,INTR_PORI,TRIG_TYPE);
//	XScuGic_Enable(&ScuGic,MSG_ISR_NUM);
//
//
//	/*step3、注册异常处理回调函数*/
//	Xil_ExceptionRegisterHandler(XIL_EXCEPTION_ID_INT,(Xil_ExceptionHandler)XScuGic_InterruptHandler,&ScuGic);
//	/*step4.异常处理使能*/
//	Xil_ExceptionEnable();
	
	
	
    semRecv = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
    testsemRecv = semBCreate(SEM_Q_FIFO, SEM_EMPTY);

#if 1
    vx_FGicPs_Set_PrioTrigType(SLOT_ISR_NUM, 120, 3);
    intConnect((VOIDFUNCPTR *) SLOT_ISR_NUM, isr_slotRelease, 0);
//	int_enable_pic(SLOT_ISR_NUM);
    intEnable(SLOT_ISR_NUM);
    
	vx_FGicPs_Set_PrioTrigType(MSG_ISR_NUM, 120, 3);
	intConnect((VOIDFUNCPTR *) MSG_ISR_NUM, isr_msgRecvive, 0);
	intEnable(MSG_ISR_NUM);
 
//    dataLinkRecvMsgQ = msgQCreate(MAXMSGNUM, MAX_READ_PL_BUF_LEN, MSG_Q_FIFO);

    taskSpawn("datalinkRecvCtrl", 120, 0, 0x40000, (FUNCPTR)datalinkRecvTask, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    
    taskSpawn("readMsgTask", 105, 0, 0x40000, (FUNCPTR) readMsgTask, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    taskSpawn("test_slotParaTask", 100, 0, 0x40000, (FUNCPTR)test_slotParaTask , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
#else   
#endif  
    return 0;
}


