#include "pldriver.h"
#include "mac.h"
#include "intNumDefine.h"
#include "main.h"
#include "mac_main_task.h"
#include "udp_port_func.h"


//unsigned char readPLBuf[MAX_READ_PL_BUF_LEN] = {0};
volatile unsigned int isr_slotCnt = 0;
SEM_ID g_Dataintr_Flag;//接收PL上报消息中断
SEM_ID g_Timeintr_Flag;//接收时隙中断



/*时隙中断函数*/
void isr_slotRelease()
{
	semGive(g_Timeintr_Flag);//接收时隙中断
}
/*数据中断函数*/
void isr_msgRecvive()
{
	semGive(g_Dataintr_Flag);//接收消息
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

/*
 * 数据中断
 */

int data_intr_Task()
{


	RecvMsg_t *framePtr;
	while (1)
	{
		semTake(g_Dataintr_Flag, WAIT_FOREVER);
		//g_Dataintr_Flag = 0;
		MAC_Main(MAC_MSG_DATA_INT);	
	}
		return 0;
}

//	memcpy(readPLBuf, (unsigned int*)PL2PS_RECVMSG_CHN_A, sizeof(RecvMsg_t));
	//slotCalib(99,0,99);//时间设置

//	semRecvCnt++;
//		
//	Debug_PrintArrUint32(g_PrintRecvMsg_Flag, "RecvMsg:", (unsigned int *)readPLBuf, sizeof(RecvMsg_t) / 4, 16);
//
//	framePtr = (RecvMsg_t *) readPLBuf;
//	Debug_PrintArrUint32(g_PrintRecvData_Flag, "RecvData", (unsigned int *)framePtr->recvData, 20, 10);
//	handleTestData(framePtr);
//	if(DataCheckNum != 0)
//	{
////		if(errorPlace == 1)
////		{
////			logMsg("errorPlace: %d\n",semRecvCnt,1,2,3,4,5);
////		}
//		errorPackNum++;
//	}
////		if (msgQNumMsgs(dataLinkRecvMsgQ)  > dataTaskRestartThread)
////		{
////			logMsg("Error, Restart datalinkRecvTask.\n",1,2,3,4,5,6);
////			taskRestart(DataRecv_TaskID);
////			/* 阈值加20，防止任务重启后又进入这里的重启任务状态 */
////			dataTaskRestartThread = dataTaskRestartThread + 20;
////		}
////		msgQSend(dataLinkRecvMsgQ, readPLBuf, sizeof(RecvMsg_Res_t), NO_WAIT, MSG_PRI_NORMAL);











int slot_intr_Task()
{   

	TimeSet_Res TimeGap_buf;
	int i;
	unsigned int speed = 0;
	unsigned int sendflag = 0;
    while(1)
    {
        semTake(g_Timeintr_Flag, WAIT_FOREVER);
		//g_Timeintr_Flag = 0;
		MAC_Main(MAC_MSG_MICROSLOT_INT);

    }
		return 0;
}
		
//		if(isr_slotCnt > 420000000)
//		{
//			isr_slotCnt = 0;
//		}
//		isr_slotCnt ++;
//		if(isr_slotCnt >5000)
//		{
//			if(g_SlotMode == 1)
//			{
//				isr_slotCnt = 0;
//				XGpioPs_WritePin(&Gpio, EMIO5_SLOTMODE1, 0);
//				XGpioPs_WritePin(&Gpio, EMIO6_SLOTMODE2, 1);//时隙模式2
//				g_SlotMode = 2;//时隙模式2
//				printf("\r\n切时隙模式2！\r\n\r\n");
//			}
//		}
//		memcpy(&TimeGap_buf, (unsigned int*)PL2PS_TIMEUP_CHN_A, sizeof(TimeSet_Res));  
//		g_SlotNum = slotGroup_2_SlotSeq(TimeGap_buf.timeGap);
//		if(g_printSlot == 1)
//		{
//			printf("shixi:%d\r\n", TimeGap_buf.timeGap.shixi);
//			printf("chaozhen:%d\r\n", TimeGap_buf.timeGap.chaozhen);
//			printf("时钟偏移调整:%d\r\n", TimeGap_buf.timeSetAck_time);
//			printf("时隙编号调整:%d\r\n", TimeGap_buf.timeSetAck_shixi);
//			printf("超帧编号调整:%d\r\n", TimeGap_buf.timeSetAck_chaozhen);
//		}
//		if(g_printSlot == 2)
//		{
//			printf("g_SlotNum:%d\r\n", g_SlotNum);
//		}
//
//
////#ifdef ZHU_ZHAN//主站
//		if(g_nodeSW == 0)
//		{
//			//无效站点
//		}
//		else if(g_nodeSW == 1)
//		{
//			if(g_SlotNum % 200 == 0)
//			{
//				g_SymbolSpeed = DATA_SYMBOL_16M;
//				test_setSendPara(0);//入网帧速率挡为0
////				printf("入网帧g_SlotNum:%d\r\n", g_SlotNum % 200);
//
//
//			}
//			else if((g_SlotNum % 200 == 1) || (g_SlotNum % 200 == 2))
//			{
//				setEmptyPara();
//			}
//			else//3....199
//			{
//#if 1
//				speed = test_waveSpeed;
//				sendflag = 0;
//				if(g_netinFrame == 0)
//				{
//					for(i = 0; i < 200; i +=20)
//					{
//						//主站发
//	
//						if((g_SlotNum % 200 == (3 +i)))
//						{
//							g_SymbolSpeed = DATA_SYMBOL_16M;
//							test_setSendPara(speed);
//							sendflag = 1;
//	//							printf("主站发g_SlotNum:%d\r\n", g_SlotNum % 200);
//						}
//						else if((g_SlotNum % 200 == (4 +i)))
//						{
//	//							printf("主站发g_SlotNum:%d\r\n", g_SlotNum % 200);
//	//							test_waveSpeed = 1;
//							g_SymbolSpeed = DATA_SYMBOL_8M;
//							test_setSendPara(speed);
//							sendflag = 1;
//						}
//						else if((g_SlotNum % 200 == (5 +i)))
//						{
//	//							test_waveSpeed = 1;
//							g_SymbolSpeed = DATA_SYMBOL_4M;
//							test_setSendPara(speed);
//							sendflag = 1;
//						}
//	
//						//主站收
//						else if((g_SlotNum % 200 == (12 +i)))
//						{
//	//							printf("主站收g_SlotNum:%d\r\n", g_SlotNum % 200);
//	//							test_waveSpeed = 1;
//							g_SymbolSpeed = DATA_SYMBOL_16M;
//							setRecvPara(speed);
//							sendflag = 1;
//						}
//						else if((g_SlotNum % 200  == (13 +i)))
//						{
//	//							test_waveSpeed = 1;
//							g_SymbolSpeed = DATA_SYMBOL_8M;
//							setRecvPara(speed);
//							sendflag = 1;
//						}
//						else if((g_SlotNum % 200  == (14 +i)))
//						{
//	//							test_waveSpeed = 1;
//							g_SymbolSpeed = DATA_SYMBOL_4M;
//							setRecvPara(speed);
//							sendflag = 1;
//						}
//						else if((g_SlotNum % 200 == (15 +i)))
//						{
//	//							test_waveSpeed = 1;
//							g_SymbolSpeed = DATA_SYMBOL_2M;
//							setRecvPara(speed);
//							sendflag = 1;
//						}
//					}
//				}
//#endif
//				if(sendflag == 0)
//				{
//					if((g_SlotNum % 200 == 9))//从站发入网时，主机对应速率档接收
//					{
//
//						g_SymbolSpeed = DATA_SYMBOL_16M;
//						setRecvPara(0);
////						printf("9时隙g_SlotNum:%d\r\n", g_SlotNum % 200);
//					}
//					else
//					{
////						printf("其他空时隙g_SlotNum:%d\r\n", g_SlotNum % 200);
//						setEmptyPara();						
//					}
//				}
//					
//					
//
//
//
//			}
//		}
////#endif
//		else if(g_nodeSW == 2)//从站
//		{
////#ifdef CONG_ZHAN//从站
//
//			if(g_SlotNum % 200 == 9)
//			{
//				g_SymbolSpeed = DATA_SYMBOL_16M;
//				test_setSendPara(0);
////				printf("入网帧g_SlotNum:%d\r\n", g_SlotNum % 200);
//			}
//			else if((g_SlotNum % 200 == 10) || (g_SlotNum % 200 == 11))
//			{
//				//空时隙速率不用管
//				setEmptyPara();
//			}
//			else//0~8， 12~199
//			{
//				 speed = test_waveSpeed;		
//				 sendflag = 0;
//				 if(g_netinFrame == 0)
//				 {
//					for(i = 0; i < 200; i+=20)
//					{
//						//主站发,从站收
//						if((g_SlotNum % 200 == (3 +i)))
//						{
//
//							g_SymbolSpeed = DATA_SYMBOL_16M;
//							setRecvPara(speed);
//							sendflag = 1;
////							printf("收时隙3g_SlotNum:%d\r\n", g_SlotNum % 200);
//						}
//						else if((g_SlotNum % 200 == (4 +i)))
//						{
//
//							g_SymbolSpeed = DATA_SYMBOL_8M;
//							setRecvPara(speed);
//							sendflag = 1;
////							printf("收时隙4g_SlotNum:%d\r\n", g_SlotNum % 200);
//						}
//						else if((g_SlotNum % 200 == (5 +i)))
//						{
//
//							g_SymbolSpeed = DATA_SYMBOL_4M;
//							setRecvPara(speed);
//							sendflag = 1;
////							printf("收时隙5g_SlotNum:%d\r\n", g_SlotNum % 200);
//						}
//						//主站收
//
//						else if((g_SlotNum % 200 == (12 +i)))
//						{
//
//							g_SymbolSpeed = DATA_SYMBOL_16M;
//							test_setSendPara(speed);
//							sendflag = 1;
//							
//						}
//						else if((g_SlotNum % 200  == (13 +i)))
//						{
//
//							g_SymbolSpeed = DATA_SYMBOL_8M;
//							test_setSendPara(speed);
//							sendflag = 1;
//							
//						}
//						else if((g_SlotNum % 200 == (14 +i)))
//						{
//
//							g_SymbolSpeed = DATA_SYMBOL_4M;
//							test_setSendPara(speed);
//							sendflag = 1;
//							
//						}
//						else if((g_SlotNum % 200  == (15 +i)))
//						{
//
//							g_SymbolSpeed = DATA_SYMBOL_2M;
//							test_setSendPara(speed);
//							sendflag = 1;
//							
//						}
//					}					 
//				 }
//
//				if(sendflag == 0)
//				{
//					if(g_SlotNum % 200  == 0)//主站发入网时，从站对应速率档接收
//					{
//						g_SymbolSpeed = DATA_SYMBOL_16M;
//						setRecvPara(0);
//						
//					}
//					else//其它空闲时隙
//					{
//						setEmptyPara();
////							printf("空时隙g_SlotNum:%d\r\n", g_SlotNum % 200);
//					}
//				}
//				
//			}
//		}
//#endif



//XScuGic ScuGic;
//XScuGic_Config *ScuGicCfgPtr;
int init_task_work()
{

	
	g_Timeintr_Flag = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
    g_Dataintr_Flag = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
    


    vx_FGicPs_Set_PrioTrigType(SLOT_ISR_NUM, 120, 3);
    intConnect((VOIDFUNCPTR *) SLOT_ISR_NUM, isr_slotRelease, 0);
    intEnable(SLOT_ISR_NUM);
    
	vx_FGicPs_Set_PrioTrigType(MSG_ISR_NUM, 120, 3);
	intConnect((VOIDFUNCPTR *) MSG_ISR_NUM, isr_msgRecvive, 0);
	intEnable(MSG_ISR_NUM);
 
	//dataLinkRecvMsgQ = msgQCreate(MAXMSGNUM, MAX_READ_PL_BUF_LEN, MSG_Q_FIFO);
    //taskSpawn("datalinkRecvCtrl", 120, 0, 0x40000, (FUNCPTR)datalinkRecvTask, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    taskSpawn("test_slotParaTask", 100, 0, 0x40000, (FUNCPTR)slot_intr_Task , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    taskSpawn("readMsgTask", 105, 0, 0x40000, (FUNCPTR) data_intr_Task, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    udp_Task_Init();
    
    
    return 0;
}


/*
	pl 通道A 接收数据解析
*/
void datalinkRecvTask()
{

}
