#include <vxWorks.h>
#include <semLib.h>
#include <msgQLib.h>
#include <taskLib.h>
#include <ipProto.h>
#include <socket.h>
#include <in.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <wrn/coreip/arpa/inet.h>
#include <drv/timer/timerDev.h>
#include "bram.h"
#include "pldriver.h"
#include "debugSysLog.h"
#include "FiberRecv.h"
#include "pn_calc.h"
#include "mac.h"
#include "crc.h"
#include "common_allfile.h"
SEM_ID FreqMonitorTime;
SEM_ID semWriteFiber;           /* 写光纤ram寄存器互斥信号量 */ 
SEM_ID semIntFibre2Udp;
MSG_Q_ID fiberRecvQueue;        /* 收光纤队列 */
MSG_Q_ID fiberSendQueue;        /* 发光纤队列 */

unsigned int FiberLinkStat      = FIBER_STATUS_UNLINK;     /* 光纤链路状态 */
unsigned int LastFiberLinkStat  = FIBER_STATUS_UNLINK;     /* 上一次的光纤链路状态 */


TASK_ID RecvFiberProc_TaskID;

unsigned char radioState[32] = {0};
unsigned char radioFreqMonitor[1024] = {0};
char QDSoftWareVersion[192];
unsigned int test_freqCode[160] = {0};
unsigned int freqMonitorData[1771] = {0};
unsigned int QD_Load_State = 0;
double freqHopDouble[256] = {0};       //读频点文件使用,防止文件过超
static unsigned char SendFiberTaskBuf[MAXMSGLEN];

unsigned int debug_fiberIsr  = 0;

unsigned int debugCountWaitMsgQ = 0;/*接收处理任务等待计数*/
unsigned int debugCountGetMsgQ  = 0;
unsigned int debug_FiberRecFlag  = 0;
unsigned int Debug_freqCodeFlag = 0;
unsigned int freq_amend = 0;		//频点是否修改为固定值
unsigned int freq_amend_min = 0;
unsigned int freq_amend_max = 6;
unsigned int freq_amend_val[105] = {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};
unsigned int print_version = 2;
unsigned int print_state = 2;


/*
 * 函数名：intr_isr_fibretoudp_recv
 * 功     能：fibre2udp接收中断函数
 * 输入参数：无
 * 返回参数：无
 */
void intr_isr_fibretoudp_recv()
{
    semGive(semIntFibre2Udp);
    INT_FIBER_DBG("Enter Fibre2Udp Intr\n\r", 1, 2, 3, 4, 5, 6);
}

void RecvFiberTask()
{
	unsigned char *buf;
	unsigned int  msgLen,ackMsgLen;	
	unsigned int  cmdType;
    unsigned short frameLen, crcValue, crcframe;
    int fiberTaskRestartThread =  60;
	int ret;
	
    buf = (unsigned char *)malloc(MAXMSGLEN);
	if (buf == NULL)
    {
        logMsg("malloc RecvFiberTask buffer error\n",1, 2, 3, 4, 5, 6);
        return;
    }

	memset(buf, 0x00, MAXMSGLEN);

	while(1)
	{
		semTake(semIntFibre2Udp, WAIT_FOREVER);
		
		ret = FibreToPSProc(buf,&msgLen,&cmdType);
        if (ret != 0)
        {
            logMsg("Recv Fiber error\n\r", 1, 2, 3, 4, 5, 6);
            continue;
        }
        
        if (msgLen > MAXMSGLEN || msgLen < 2)
        {
            logMsg("Recv data len from Fiber illgal, msgLen = %d\n\r", msgLen, 2, 3, 4, 5, 6);
            continue;
        }

        if (Debug_FiberFlag) 
        {
            printf("Recv fiber, CMD Type   = %08x \n", cmdType );
    		printf("Recv CMD ,  cmdDataLen = %d \n", msgLen );
           
        }
        Debug_PrintDataArr("\n\nRecv fiber, CMD Type", cmdType, 4, Debug_FiberFlag);
        Debug_PrintDataArr("\n\nRecv fiber, msgLen", msgLen, 4, Debug_FiberFlag);
        Debug_PrintDataArr("\n\nRecv fiber, buf", buf, 200, Debug_FiberFlag);

        /* 防止RecvFibreProcTask任务异常挂起导致无法处理接收数据 */
        if (msgQNumMsgs(fiberRecvQueue) > fiberTaskRestartThread)
        {
            logMsg("Error, Restart RecvFibreProcTask.\n",1,2,3,4,5,6);
            logMsg("debugCountWaitMsgQ:%d, debugCountGetMsgQ:%d.\n",debugCountWaitMsgQ, debugCountGetMsgQ,3,4,5,6);
            taskRestart(RecvFiberProc_TaskID);
            /* 阈值加10，防止任务重启后又进入此处的重启任务状态 */
            fiberTaskRestartThread = fiberTaskRestartThread + 20;
        }
        
        ret = msgQSend(fiberRecvQueue,buf,msgLen,NO_WAIT ,MSG_PRI_NORMAL);
		if(ret == ERROR)
		{
			DebugQueue_fiberRecvQueue_Send_ERR++;
			continue;
		}

     } 

    return;
}


void RecvFibreProcTask()
{
	unsigned char *buf    = malloc(MAXMSGLEN);
	unsigned char *ackBuf = malloc(MAXMSGLEN);
	int            msgLen,ackMsgLen;
	
	unsigned short frameLen;
	unsigned short crcValue = 0;
	unsigned short crcframe;
	unsigned char  cmdType;
	
	if ((buf == NULL)||(ackBuf == NULL))
    {
        logMsg("malloc RecvFibreProcTask buffer error\n", 1, 2, 3, 4, 5, 6);
        return;
    }
	memset(buf    ,0x00,MAXMSGLEN);
	memset(ackBuf ,0x00,MAXMSGLEN);
	
	unsigned char ackFrameType;//ACk报文类型
	int ret;

	while(1)
	{
        memset(buf    ,0x00,MAXMSGLEN);
	    memset(ackBuf ,0x00,MAXMSGLEN);
        ackMsgLen = 0;
        debugCountWaitMsgQ++;
        msgLen = msgQReceive(fiberRecvQueue, buf, MAXMSGLEN, WAIT_FOREVER);
        debugCountGetMsgQ++;
		if(msgLen == ERROR)
		{
			DebugQueue_fiberRecvQueue_Recv_ERR++;
			continue;
		}
#ifdef ZJ_APP
        fiberRecRadioParse(buf,msgLen);
#endif
	}
    return ;
}

/*
    bram 地址读取 光纤 数据
*/
int FibreToPSProc(unsigned char *buf,unsigned int* pmsgLen,unsigned int* pcmdType)
{
    unsigned int i;
    unsigned int msgLenINT32;
    unsigned int TempVal;
    unsigned int typeAndLen; 
    
    msgLenINT32 = BramUDPRead(0);  //xxx bram 读函数 读出光纤传输数据总长度 
    if (msgLenINT32 > (MAXMSGLEN >> 2))  /* int类型的长度 */
    {
        logMsg("read fiber data len error(%d). \n", msgLenINT32, 2, 3, 4, 5, 6);
        return -1;
    }   

    typeAndLen = BramUDPRead(4);
    *pcmdType =  ((typeAndLen & 0xFF) << 8) | ((typeAndLen >> 8) & 0xFF);
    *pmsgLen =   (((typeAndLen >> 16) & 0xFF) << 8) | ((typeAndLen >> 24) & 0xFF);
    
    for(i = 1;i <= msgLenINT32;i++)     //读出数据
    {
        TempVal  = BramUDPRead(i*4);
        *(buf+0) = (TempVal    ) & 0xFF;
        *(buf+1) = (TempVal>> 8) & 0xFF;
        *(buf+2) = (TempVal>>16) & 0xFF;
        *(buf+3) = (TempVal>>24) & 0xFF;
        buf += 4;
    }

    return 0;
}


int sendFiber(unsigned char *buf,unsigned int len)
{
    int ret;
    ret = msgQSend(fiberSendQueue, buf, len, NO_WAIT, MSG_PRI_NORMAL);
	if(ret == ERROR)
	{
		logMsg("RecvDataFromPL msgQSend error\n", 1, 2, 3, 4, 5, 6);
        DebugQueue_dataSockSend_Send_ERR++;
		return -1;
	}
    return 0;
}

void PSToFibreProc(unsigned char *buf,int msgLen,unsigned int cmdType)
{
	unsigned int i;
	unsigned int msgLenINT32;
	unsigned int TempVal;
	int j;
    int busyFreeStat;
	int loop;
    
    if (msgLen > MAXMSGLEN)
    {
        return ;
    }
	if((msgLen%4) == 0)
	{
		msgLenINT32 = ((unsigned int)msgLen >> 2) + 0;//除以 4 
	}
	else
	{
		msgLenINT32 = ((unsigned int)msgLen >> 2) + 1;//补齐 4
	}
    
    if (Debug_FiberFlag) 
    {
        printf("send fiber, all len :%02d \n", msgLenINT32 + 2 );
        printf("send fiber, CMD Type:0x%08x \n", cmdType );
        printf("PSToFiber data len is %d\n",msgLenINT32 );
        printf("PSToFiber data is:\n " );
        for (loop = 0;loop < msgLen;loop++)
        {
            printf("%02x ", *(buf+loop));
        }
        printf("\n");
    }

    semTake(semWriteFiber, WAIT_FOREVER);
    
	BramUDPWrite(0, msgLenINT32 + 2);  //写入光纤传输数据总长度             长度 以及 PL指令类型 后续被 pl 剪裁

	BramUDPWrite(4, (unsigned int)cmdType);  //写入 PL 指令类型 后续被 pl 剪裁

	BramUDPWrite(8, (unsigned int)msgLenINT32);  //到达 前端数据长度 （光纤收读写首地址长度）

	for(i = 3; i<= msgLenINT32 + 2; i++)     
	{
		TempVal = (*buf) + (*(buf+1) << 8) + (*(buf+2) << 16) + (*(buf+3) << 24);
		buf += 4;
		BramUDPWrite(i*4, TempVal);
	}

	gpio_set_output_val(55, 0);
	gpio_set_output_val(55, 1);
    
    semGive(semWriteFiber);

}

void SendFiberTask()
{
	int            msgLen;
	unsigned int  cmdType;
	
	while(1)
	{
        memset(SendFiberTaskBuf, 0x00, MAXMSGLEN);
        msgLen = msgQReceive(fiberSendQueue, SendFiberTaskBuf, MAXMSGLEN, WAIT_FOREVER);
		if(msgLen == ERROR)
		{
		    logMsg("fiberSendQueue recv error, err no:%d\n", msgLen, 2, 3, 4, 5, 6);
			continue;
		}
        cmdType = ((unsigned int)SendFiberTaskBuf[0] << 8) | SendFiberTaskBuf[1];
        msgLen =  ((        int)SendFiberTaskBuf[2] << 8) | SendFiberTaskBuf[3];

        PSToFibreProc(SendFiberTaskBuf, msgLen, cmdType);       
    }
}

void FibreRecvAckbackInit(void)
{
	int ret;
	
	semIntFibre2Udp = semBCreate (SEM_Q_FIFO, SEM_EMPTY);

    semWriteFiber = semBCreate(SEM_Q_PRIORITY, SEM_FULL);
    if(semWriteFiber == SEM_ID_NULL)
	{
    	logMsg("semWriteFiber creat error\n", 1, 2, 3, 4, 5, 6);
		return ;
	}

    fiberRecvQueue = msgQCreate(MAXMSGNUM, MAXMSGLEN, MSG_Q_FIFO);
    if(fiberRecvQueue == MSG_Q_ID_NULL)
	{
		logMsg("cmdMSGQ fiberRecvQueue create failed\r\n", 1, 2, 3, 4, 5, 6);
		return ;
	}

    fiberSendQueue = msgQCreate(MAXMSGNUM, MAXMSGLEN, MSG_Q_FIFO);
    if(fiberSendQueue == MSG_Q_ID_NULL)
	{
		logMsg("cmdMSGQ fiberSendQueue create failed\r\n", 1, 2, 3, 4, 5, 6);
		return ;
	}
    
    FreqMonitorTime = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
	
	vx_FGicPs_Set_PrioTrigType(FIBER_ISR_NUM, 32, 3);
	logMsg("vx_FGicPs_Set_PrioTrigType ok\n\r", 1, 2, 3, 4, 5, 6);
	
	ret = intConnect((VOIDFUNCPTR *) (FIBER_ISR_NUM), (VOIDFUNCPTR) intr_isr_fibretoudp_recv, 0);
	if(ret == ERROR)
	{
		logMsg("FibreRecvAckbackInit intConnect error\n", 1, 2, 3, 4, 5, 6);
		return;
	}		
	ret = intEnable(FIBER_ISR_NUM);
	if(ret == ERROR)
	{
		logMsg("FibreRecvAckbackInit intEnable error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
    
    ret = taskSpawn("RecvFiberTask", 105, 0, 0x400000, (FUNCPTR)RecvFiberTask,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("RecvFiberTask creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}	
    
	RecvFiberProc_TaskID = taskSpawn("RecvFibreProcTask", 130, 0, 0x400000, (FUNCPTR)RecvFibreProcTask,0,0,0,0,0,0,0,0,0,0);
	if (RecvFiberProc_TaskID == TASK_ID_ERROR) 
	{
		logMsg("RecvFibreProcTask creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}

    ret = taskSpawn("SendFiberTask", 140, 0, 0x400000, (FUNCPTR)SendFiberTask,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("SendFiberTask creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}

    return;
}


#ifdef ZJ_APP
unsigned char test_netCode = 0x00;
unsigned int  test_freqcode_temp = 0;

int fiberSendWorksPara(int waveMode, int R_T_Flag)
{
    unsigned char data[3000] = {0};
    unsigned int  len = 0;
    unsigned int  cmd_len = 2;    
    unsigned int  i = 0;
    unsigned int  j = 0;
    unsigned int  k = 0;
    unsigned int  debug_freqCodeStart_buf = 0;
    chanCtrlPara_t ctrlPara;
    setChannalPara(&ctrlPara, R_T_Flag, waveMode);
    if(0 == R_T_Flag)
    {
    	sel_switch_check = 1;
    }
    else
    {
    	sel_switch_check = 0;
    }
    data[0] = 0x06 ;							 //FIBER_UP_PARA
    data[1] = 0xAB ;							 //FIBER_UP_PARA  光纤 数据类型

    data[4] = test_netCode;         			 //工作网号 1         字节

    memcpy(data + 5, TOD_95_0, 12);                     //TOD 16         字节

    memcpy(data + 17, Var_seq_95_0, 12);              //捷变序列 16        字节
    
    memcpy(data + 29, &ctrlPara, 4);				 //信道参数 4         字节

    if (g_freqMode == FREQ_MODE_FH) 
    {
        if( Debug_freqCodeFlag == 1 )
        {  
        	if(matlab_mode_400M_512M == 0)
        	{
            	debug_freqCodeStart_buf = debug_freqCodeStart;
            	for ( i = 0; i < 105; k++)
                {
                	test_freqcode_temp  = debug_freqCodeStart_buf + k * debug_freqCodeStep; 
    				if(test_freqcode_temp > 11641)  			//400M
    				{
    					k = 0;
    					debug_freqCodeStart_buf = 1;
    					test_freqcode_temp = debug_freqCodeStart_buf + k * debug_freqCodeStep;
    				}
    				if(((test_freqcode_temp >= 1) && (test_freqcode_temp < 2641)) || (test_freqcode_temp >= 4681))
    				{
    					test_freqCode[j++]  = test_freqcode_temp;
    					i++;
    				}   
                }
        	}
        	else
        	{
            	debug_freqCodeStart_buf = debug_freqCodeStart;
            	for ( i = 0; i < 105; k++)
                {
                	test_freqcode_temp  = debug_freqCodeStart_buf + k * debug_freqCodeStep; 
    				if(test_freqcode_temp > 16121)  //  扩展到512M 11641
    				{
    					k = 0;
    					debug_freqCodeStart_buf = 1;
    					test_freqcode_temp = debug_freqCodeStart_buf + k * debug_freqCodeStep;
    				}
    				if(((test_freqcode_temp >= 1) && (test_freqcode_temp < 2641)) || (test_freqcode_temp >= 4681))
    				{
    					test_freqCode[j++]  = test_freqcode_temp;
    					i++;
    				}   
                }
        	}

         }
        else if(Debug_freqCodeFlag == 2)	 				//7M间隔，35频点，固参测试
		{						
			for(i = 0; i < 10;i++)
			{
				test_freqCode[i]  = 1 + i * 280;    
			}
			for(i = 10;i < 35;i++)
			{
				test_freqCode[i]  = 4761 + ((i - 10) * 280);
			}
			for(i = 35;i < 105;i++)
			{
				test_freqCode[i]  = 0;
			}
		}
        else if(Debug_freqCodeFlag == 3)            	//频率码是读文件的形式
        {
        	for(i = 0;i < 105;i++)
        	{
            	test_freqCode[i] = (freqHopDouble[i]-108)*40+1;
        	}
        }
        else
        {
            CreateFreqCode(test_freqCode);
        }
    	if(freq_amend == 1)
    	{
    		for(i = freq_amend_min; i >= freq_amend_min && i <= freq_amend_max; i++)
    		{
    			test_freqCode[i] = freq_amend_val[i];
    		}
    	}
    }
    else
    {
        for ( i = 0; i < 105; i++)
        {
            test_freqCode[i]  = HLCfreqCode;      /*单载波和定频模式均使用该值*/
        }
    }

    memcpy(data + 33, &test_freqCode[0], 420);
    memcpy(data + 453,&syncStatFlagAll,sizeof(syncStatFlagAll));
    memcpy(data + 457,&send_dly_data,4);
    
    len = 461;

    data[2] = len >> 8;//数据类型长度
    data[3] = len;
    
    o_freq_monitor_set = 0;
    QD_reboot = 0;

    sendFiber(data,len);
    return 0;
}

void freqMonitorAnalysis(unsigned char *buf)
{
	int i,j;
	memset(freqMonitorData,0,sizeof(freqMonitorData));
	for(i = 0; i < 1771; i++)
	{
		j = i/8;
		freqMonitorData[i] = ((*(buf + j) >> (i%8)) & 0x01);
	}
}

unsigned short  fiber_crc1;
unsigned short  fiber_crc2;
int fiberRecRadioParse(unsigned char *data, int len)
{
    unsigned int  cmdType;
    unsigned int  tem;
    unsigned int  freq_len;
//    unsigned short  freq_crc1;
//    unsigned short  freq_crc2;
    unsigned int  msglen = 0;

    tem = data[0];
    cmdType = ( tem << 8) | data[1];
    
    tem = data[2];
    msglen = ( tem << 8) | data[3];

    msglen = msglen - 4;//减去 协议头 长度长
    switch(cmdType)
    {
        case FIBER_DOWN_FREQ:
        	freq_len = msglen - 2;        //减去crc的2byte长度
            memcpy(&radioFreqMonitor[0], &data[4], freq_len);                //频谱监测
            memcpy(&fiber_crc1, &data[msglen +2], 2);
            printf("FIBER_DOWN_FREQ ok\n");
            fiber_crc2 = crc16_check(radioFreqMonitor,1022);
            freqMonitorAnalysis(radioFreqMonitor);
        	if(fiber_crc1 != fiber_crc2)
        	{
        		printf("FIBER_DOWN_FREQ CRC_ERROR!!!\n");
        	}
//        	semGive(FreqMonitorTime);
            break;
        
        case FIBER_DOWN_STATE:
            memcpy( &radioState[0], &data[4], (msglen-2));       				//状态信息
            memcpy(&fiber_crc1, &data[msglen +2], 2);
            fiber_crc2 = crc16_check(radioState,30);
        	if(fiber_crc1 != fiber_crc2)
        	{
        		printf("FIBER_DOWN_STATE CRC_ERROR!!!\n");
        	}
        	if(print_state == 2)
        	{
        		print_state = 1;
        	}
            break;
        
        case FIBER_DOWN_APPVERSION:
            memcpy(&QDSoftWareVersion[0], &data[4], (msglen-2));          		//软件版本
            memcpy(&fiber_crc1, &data[msglen +2], 2);			
            fiber_crc2 = crc16_check(QDSoftWareVersion,190);
        	if(fiber_crc1 != fiber_crc2)
        	{
        		printf("FIBER_DOWN_APPVERSION CRC_ERROR!!!\n");
        	}
        	if(print_version == 2)
        	{
        		print_version = 1;
        	}
            break;
        case 0xAAAA:
            memcpy(&QD_Load_State, &data[4],1);       			//前端报给主机开机的状态 		
#if 0
            /*无须crc校验*/
            memcpy(&fiber_crc1, &data[msglen +2], 2);
            fiber_crc2 = crc16_check(QDSoftWareVersion,190);
        	if(fiber_crc1 != fiber_crc2)
        	{
        		printf("FIBER_DOWN_APPVERSION CRC_ERROR!!!\n");
        	}
        	if(print_version == 2)
        	{
        		print_version = 1;
        	}
#endif
        	if(1 == QD_Load_State)
        	{
            	printf("前端远程开机成功，前端为开机状态\n");	
            	NetTimeSwitch = 1;
            	taskDelay(sysClkRateGet()*12);
            	NetTimeSwitch = 0;
            	printf("网络时间配置完成\n");
        	}
        	else if(0 == QD_Load_State)
        	{
            	printf("前端远程关机成功，前端为关机状态\n");	
        	}
        	else
        	{
        		printf("主机感知到前端的开关机情况\n");	
        	}
            break;
            
        default:
        	logMsg("fiberRecDataParse  cmdType err ,not 0x0A05\n",1,2,3,4,5,6);
            break;
            
            
    }

    Debug_PrintDataArr("\n\nfiberRecDataParse", data, msglen, debug_FiberRecFlag);
    return 0;
}
void test_printfFiberRec(void)
{
    Debug_PrintDataArr("\n\nradioState", radioState, sizeof(radioState), 1);
    Debug_PrintDataArr("\n\nSoftWareVersion", QDSoftWareVersion, sizeof(QDSoftWareVersion), 1);
    Debug_PrintDataArr("\n\nradioFreqMonitor", radioFreqMonitor, sizeof(radioFreqMonitor), 1);
    return;
}
void test_clearFiberRec(void)
{
    memset(radioState,0x0,sizeof(radioState));
    memset(QDSoftWareVersion,0x0,sizeof(QDSoftWareVersion));
    memset(radioFreqMonitor,0x0,sizeof(radioFreqMonitor));
    test_printfFiberRec();
    return;
}

#endif

void showfreqCode()
{
	for(int i = 0;i < 105;){
		printf("freqcode: %d %d %d %d %d\n",test_freqCode[i],test_freqCode[i+1],test_freqCode[i+2],test_freqCode[i+3],test_freqCode[i+4]);
		i+=5;
	}
}

void freqAmend(unsigned int dev, unsigned int val)
{
	freq_amend_val[dev] = val;
}

void freqAmendAll(unsigned int val)
{
	int i = 0;
	for(i = 0; i < 105; i++)
	{
		freq_amend_val[i] = val;
	}
}

int readDoubleData(double *doublebuf)
{
	FILE *file;
	char line[256];		//每行最大容量
	double number;
	double *data;
	int count = 0;
	int capacity = 105; //初始容量
	int i;
	
	data = (double *)malloc(capacity * sizeof(double));
	if(data == NULL)
	{
		fprintf(stderr,"Memory allocation failed.\n");
		return 1;
	}
	
	file = fopen("/mmc0:1/freqHopData.txt","r+");
	if(file == NULL)
	{
		fprintf(stderr,"cannot open file freqHopData.txt\n");
		free(data);
		return 1;
	}
	while(fgets(line,sizeof(line),file) != NULL)
	{
//		line[strcspn(line,"\n")] = 0;
		if(count > capacity)
		{
			capacity *= 2;
			double *temp = realloc(data,capacity * sizeof(double));
			if(temp == NULL)
			{
				fprintf(stderr,"Memory allocation failed.\n");
				free(data);
				fclose(file);
				return 1;
			}
			data = temp;
		}
		//解析字符串中的小数
		if(sscanf(line,"%lf",&number) == 1)
		{
			data[count++] = number;
		}
		else
		{
			fprintf(stderr,"Error parsing number fron line:%s\n",line);
		}
	}
	fclose(file);
	
#if 0
	printf("read %d numbers:\n",count);
	for(i = 0;i < count;i++)
	{
		printf("file data:%g\n",data[i]);
	}
#endif
	for(i = 0;i < count;i++)
	{
		doublebuf[i] = data[i];
	}
	printf("read %d numbers:\n",count);
	for(i = 0;i < count;i++)
	{
		printf("doublebuf data:%g\n",doublebuf[i]);
	}
	free(data);
	return 0;
}
