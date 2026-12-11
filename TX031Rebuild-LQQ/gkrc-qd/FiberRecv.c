/* vxworks include files. */
#include <vxWorks.h>
#include <semLib.h>
#include <msgQLib.h>
#include <taskLib.h>
#include <ipProto.h>
#include <socket.h>
#include <in.h>
#include <stdio.h>
#include <string.h>
#include <wrn/coreip/arpa/inet.h>
#include <drv/timer/timerDev.h>

/* User Driver includes. */
#include "bram.h"

#include "pldriver.h"
#include "FiberRecv.h"

#include "pn_calc.h"
#include "mac.h"

#include "debugSysLog.h"
SEM_ID semWriteFiber;           /* 写光纤ram寄存器互斥信号量 */ 
SEM_ID semIntFibre2Udp;
MSG_Q_ID fiberRecvQueue;        /* 收光纤队列 */
MSG_Q_ID fiberSendQueue;        /* 发光纤队列 */
SEM_ID semPowerSwi_1;           /*远程开机信号量 */ 
SEM_ID semPowerSwi_0;
TASK_ID RecvFiberProc_TaskID;

static unsigned char SendFiberTaskBuf[MAXMSGLEN];

unsigned int FiberLinkStat      = FIBER_STATUS_UNLINK;  /* 光纤链路状态 */
unsigned int LastFiberLinkStat  = FIBER_STATUS_UNLINK;  /* 上一次的光纤链路状态 */
unsigned int SetDateFlag        = 0;                    /* 设置时间标志 */
unsigned int timeAdjustDisabled = 0;                    /* 设置TOD后，半秒内不能调整时间 */

char SoftWareVersion[192];                  /* 软件版本 */
unsigned char radioState[32] = {0};         /* 状态信息 */
unsigned char radioFreqMonitor[1024] = {0};   /* 频谱监测 */

unsigned int debugCountWaitMsgQ     = 0;
unsigned int debugCountGetMsgQ      = 0;

unsigned int debug_setRecParaCnt    = 0;
unsigned int debug_setSendParaCnt   = 0;

unsigned int uw_time_delay_switch = 0;
unsigned int uw_freqcode_switch   = 0;
unsigned int uw_freq_num[241] = {0};
unsigned int temp_freqcode[105] = {0};
unsigned int temp_send_freqcode[105] = {0};
unsigned int temp_timedelay[105] = {0};
unsigned int temp_send_timedelay[105] = {0};
unsigned int uw_send_time_delay[241]  = {0};
unsigned int uw_recv_time_delay[241]  = {0};
unsigned int index_tmp = 0;
unsigned int index_send_tmp = 0;
unsigned int index_tmp_temp = 0;
unsigned int index_send_tmp_temp = 0;
unsigned int flag_cnt  = 0;
/*
 * 函数名：intr_isr_fibretoudp_recv
 * 功     能：fibre2udp接收中断函数
 * 输入参数：无
 * 返回参数：无
 */
void intr_isr_fibretoudp_recv()
{
	semGive(semIntFibre2Udp);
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
    
	msgLenINT32 = BramUDPRead(0);  /* xxx bram 读函数 读出光纤传输数据总长度 */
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
		msgLenINT32 = ((unsigned int)msgLen >> 2) + 0;/* 除以 4  */ 
	}
	else
	{
		msgLenINT32 = ((unsigned int)msgLen >> 2) + 1;/* 补齐 4 */ 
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
    if(1 == g_u8_CheckPower)
    {
    	g_u8_CheckPower = 0;
    	printf("cmdType:%d (msgLenINT32 + 2):%d \n",cmdType,(msgLenINT32 + 2));
    	
    }
    
    semTake(semWriteFiber, WAIT_FOREVER);
    
	BramUDPWrite(0, msgLenINT32 + 2);  /* 写入光纤传输数据总长度 指令内容长度再加 UDP指令类型 UDP指令长度 */ 

	BramUDPWrite(4, (unsigned int)cmdType);  /* 写入UDP指令类型 */ 

	BramUDPWrite(8, (unsigned int)msgLenINT32);  /* 写入UDP指令长度*/  

	for( i = 3;i <= (msgLenINT32 + 2); i++)      /* 写入数据*/
	{
		TempVal = (*buf) + (*(buf+1) << 8) + (*(buf+2) << 16) + (*(buf+3) << 24);
		buf += 4;
		BramUDPWrite(i * 4 , TempVal);
	}

	gpio_set_output_val(55, 0);
	gpio_set_output_val(55, 1);
    
    semGive(semWriteFiber);
	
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

unsigned int OK_state = 1;	
int fiberSendRadioState(unsigned short cmdType)
{
    unsigned char data[2048] = {0};
    unsigned int len = 0;
    unsigned int CMD_len = 4;
    unsigned short crc = 0;

    switch(cmdType)
    {
        case FIBER_DOWN_FREQ:
            data[0] = 0x07 ; 
            data[1] = 0xAB ; 
            memcpy(&data[4], radioFreqMonitor, sizeof(radioFreqMonitor));            //频谱监测   
            len = CMD_len + sizeof(radioFreqMonitor)  ;
            break;

        case FIBER_DOWN_STATE:
            data[0] = 0x07 ; 
            data[1] = 0xAC ; 

            crc = crc16_check(radioState,(unsigned short )(30));
            radioState[31] = (crc >> 8) & 0xFF;
            radioState[30] = crc & 0xFF;
            memcpy(&data[4], radioState, sizeof(radioState));      //状态信息
            len = CMD_len + sizeof(radioState) ;
            break;

        case FIBER_DOWN_APPVERSION:
            data[0] = 0x07 ; 
            data[1] = 0xAD ; 

            memcpy(&data[4], SoftWareVersion, sizeof(SoftWareVersion));  //软件版本     
            len = CMD_len + sizeof(SoftWareVersion);
            break;
            
        case 0X07AE:
            data[0] = 0x07 ; 
            data[1] = 0xAE ; 

            memcpy(&data[4], &OK_state,1);      
            len = CMD_len + sizeof(OK_state);
            break;
        default:
            FIBER_DEBUG("fiberRecDataParse  cmdType err ,not \n",1,2,3,4,5,6);
            break;
    }

    data[2] = len >> 8;		//数据类型长度 0 ~ 65,535
    data[3] = len;
    
    sendFiber(data,len);    
    return 0;
}
unsigned int syncStatFlagAll = 0;
unsigned int g_u32_CntProtect = 0;
unsigned int g_u32_PowerSwitchProtect = 3;
unsigned int g_u32_PowerSwitchProtect1 = 0;
unsigned int g_u32_PowerSwitchProtect0 = 0;
unsigned int g_u32_chanPower  =  3;  
int fiberRecParaParse(unsigned char *data, int len)
{
    chanCtrlPara_t chanpara = {0};
    unsigned int  cmd_len = 2;
    unsigned int  cmdType;
    unsigned int  tem;
    unsigned char test_netCode = 0x0;
    int waveMode = 0, i = 0, local_len = 0;
        
    uint8_t buffer[5000] = {0};
    uint8_t data1 =0;
    unsigned int data2 =0;

    tem = data[0];
    cmdType = ( tem << 8) | data[1];

    if(cmdType == FIBER_UP_PARA)
    {
        test_netCode = data[4] ;              //工作网号 1         字节

        memcpy(&TOD_95_0[0], data + 5, 12);                     //TOD 16         字节

        memcpy( &Var_seq_95_0[0], data + 17, 12);                //捷变序列 16        字节
  
        memcpy(&chanpara, data + 29, 4);
        
        waveMode = chanpara.chanRate; 			//工作波形 速率档
        if(chanpara.resv3 == 0)    			
        {
        	gpio_set_output_val(56, 0);
        }
        else
        {
        	gpio_set_output_val(56, 1);			/*单载波输出*/	
        }

        g_freqMode = chanpara.chanWrkMd ; //工作模式 
        g_u32_chanPower = chanpara.chanPower;
        if(chanpara.resv == 1)
        {
        	/*FIXME:已知bug,主机控制节奏以及函数调用延时问题,考虑使用信号量*/
        	setFreqMonitor();  			
        }
        if(chanpara.resv1 == 1)
        {
        	reboot();
        }
        memcpy(&send_dly_data,data + 457,4);

        if((chanpara.resv2 == 1) && (g_u32_PowerSwitchProtect1 == 0))
        {
        	g_u32_PowerSwitchProtect1++;
            g_u32_PowerSwitchProtect0 = 0;
        	g_u32_PowerSwitchProtect = 1;
//        	logMsg("chanpara.resv2:%d\n",chanpara.resv2,1,2,3,4,5);
        	semGive(semPowerSwi_1);
        }
        else if((chanpara.resv2 == 0) && (g_u32_PowerSwitchProtect0 == 0))
        {
        	g_u32_PowerSwitchProtect0++;
            g_u32_PowerSwitchProtect1 = 0;
        	semGive(semPowerSwi_0);
        	g_u32_PowerSwitchProtect = 0;
        }
        else
        {
//        	logMsg("chanpara.resv2:%d\n",chanpara.resv2,1,2,3,4,5);
        	;
        }
        g_u32_CntProtect++;
        if(g_u32_CntProtect == 1000)
        {
        	g_u32_CntProtect = 300;
        }
        test_changePara(waveMode,g_freqMode);
        if(flag_cnt != 0){
        	printf("waveMode:%d  g_freqMode:%d\r\n",waveMode,g_freqMode);
        	flag_cnt--;
        }
        if((waveMode == 8) || (waveMode == 9))
        {
        	gpio_set_output_val(60,1);
        }
        else
        {
        	gpio_set_output_val(60,0);
        }
        waveModeToSlotLen();//xxx  根据波形速率 更改 发时隙块长度
        local_len = rate2LenCrc(waveMode);
        /* 解 光纤 信道参数 收发状态  与 跳频序列 */
        if(chanpara.R_T_Status == CHANNEL_SEND)// 配置 信道 发参数
        {
            memcpy(&g_sendParaData.freqCode[0], data + 33,  420);// 跳频频率码 160 * 4 字节 copy 到发参数 全局
            	/*跳频模式，进行频率码接收，处理后处理时延*/
			for(int i = 0;i < 105;i++)
			{
				temp_send_freqcode[i] = g_sendParaData.freqCode[i];
			}
            if(((ZF1P5_HOP_64K <= waveMode) && (waveMode <= ZF1P5_HOP_1024K)) || waveMode == 8)
            {
            	memcpy(uw_send_time_delay,uw_send_time_delay_2P5M,sizeof(uw_recv_time_delay));
            }
            else if(((waveMode == ZF1P5_HOP_2048K) || (waveMode == ZF1P5_HOP_4096K)) || waveMode == 9)
            {
            	memcpy(uw_send_time_delay,uw_send_time_delay_5P6M,sizeof(uw_recv_time_delay));
            }
            else if((KJ1P5_HOP_5P3K <= waveMode)&& (waveMode <= KJ1P5_HOP_36K))
            {
            	memcpy(uw_send_time_delay,uw_send_time_delay_80K,sizeof(uw_recv_time_delay));
            }
            else if((waveMode == KJ1P5_HOP_128K) || (waveMode == KJ1P5_FIX_128K) || (waveMode == KJ1P5_FIX_256K))
            {
            	memcpy(uw_send_time_delay,uw_send_time_delay_1M,sizeof(uw_recv_time_delay));
            }
			for(int i = 0;i < 105;i++)
			{  		  
			   index_send_tmp_temp = 0;
			   index_send_tmp      = 0;
			   if(temp_send_freqcode[i] != 0)
			   {
				   index_send_tmp = (((temp_send_freqcode[i]-1+20) / 40) + 108);
				   if(index_send_tmp == 174)
				   {
					   index_send_tmp = 173;
				   }
				   else if(index_send_tmp == 400)
				   {
					   index_send_tmp = 399;
				   }
				   if(index_send_tmp < 174)
				   {
					   index_send_tmp_temp =  (index_send_tmp - 108 );
					   temp_send_timedelay[i]  =  uw_send_time_delay[index_send_tmp_temp];
				   }
				   else if((index_send_tmp >= 225) && (index_send_tmp < 400))
				   {
					   index_send_tmp_temp =  (index_send_tmp - 108- 51);
					   temp_send_timedelay[i]  =  uw_send_time_delay[index_send_tmp_temp];
				   }
				   else
				   {
					   temp_send_timedelay[i]  = 	uw_send_time_delay[240];
				   }
			   }
			   else
			   {
				   temp_send_timedelay[i] = 0;
			   }
		   }        
				setSendPara(waveMode, buffer, local_len);
				debug_setSendParaCnt++;    
        }
        else if(chanpara.R_T_Status == CHANNEL_RECV)	// 配置 信道 收参数
        {	
        	hopRecvTimeDelay();
            memcpy(&recvParaDataCmd.freqCode[0], data + 33,  420);	// 跳频频率码 160 * 4 字节 copy 到发参数 全局
            memcpy(&syncStatFlagAll,data + 453,sizeof(syncStatFlagAll));
			for(int i = 0;i < 105;i++)
			{
				temp_freqcode[i] = recvParaDataCmd.freqCode[i];
			}
            if((waveMode == ZF1P5_HOP_2048K) || (waveMode == ZF1P5_HOP_4096K) || (waveMode == 9))
            {
            	memcpy(uw_recv_time_delay,uw_recv_time_delay_5P6M,sizeof(uw_recv_time_delay));
            }
            else
            {
            	memcpy(uw_recv_time_delay,uw_recv_time_delay_2P5M,sizeof(uw_recv_time_delay));
            }
			for(int i = 0;i < 105;i++)
			{
				index_tmp_temp = 0;
			    index_tmp      = 0;
			    if(temp_freqcode[i] != 0)
			    {
				    index_tmp = (((temp_freqcode[i]-1+20) / 40) + 108);
				    if(index_tmp == 174)
				    {
					    index_tmp = 173;
				    }
				    else if(index_tmp == 400)
				    {
					    index_tmp = 399;
				    }
				    if(index_tmp < 174)
				    {
					    index_tmp_temp =  (index_tmp - 108 );
					    temp_timedelay[i]  =	  uw_recv_time_delay[index_tmp_temp];
				    }
				    else if((index_tmp >= 225) && (index_tmp < 400))
				    {
					    index_tmp_temp =  (index_tmp - 108- 51);
					    temp_timedelay[i]  =	uw_recv_time_delay[index_tmp_temp];
				    }
				    else
				    {
					    temp_timedelay[i]  =	uw_recv_time_delay[240];
				    }
			    }
			    else
			    {
				    temp_timedelay[i] = 0;
			    }
		   }
			setRecvPara();
			debug_setRecParaCnt++;
        }
    }
    else
    {
    	FIBER_DEBUG("fiberRecDataParse  cmdType err ,not 0x0A05\n",1,2,3,4,5,6);
    }
    return 0;
}

void hopRecvTimeDelay()
{
	unsigned int temp1 = 0;
	for(int i = 0;i < 241;i++){
		temp1 = (uw_freq_point[i] - 108)*40 + 1;
	    uw_freq_num[i] = temp1;
	}
}

unsigned char g_u8_CheckPower = 0;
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
        if(1 == g_u8_CheckPower)
        {
        	printf("cmdType:%d msgLen:%d \n",cmdType,msgLen);
        }

        PSToFibreProc(SendFiberTaskBuf, msgLen, cmdType);        
    }
}


void RecvFiberTask()
{
	unsigned char *buf;
	unsigned int  msgLen,ackMsgLen;	
	unsigned int  cmdType;
    unsigned int   cmdLen;
	unsigned int   i;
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
           // cmdLen	= (*(buf+1)<<8) + (*(buf+2));
            printf("Recv fiber, CMD Type   = %08x \n", cmdType );
    		printf("Recv CMD ,  cmdDataLen = %d \n", msgLen );
           
    		for (i = 0; i < msgLen; i++)
    		{
    			printf("%02x ",*(buf + i) );
    		}
    		printf("\n" );
        }
#if 0        
        //1. CRC校验
		frameLen = (*(buf + 1)<< 8) + (*(buf + 2));
		crcValue = crc16(buf, msgLen - 2);
		crcframe = (((*(buf + 3 + frameLen) << 8 )& 0x0000ff00) | ((*(buf + 4 + frameLen))& 0x000000ff)); 
		if(crcValue != crcframe)
		{
			//CRC校验错     //本条无需下送光纤 直接返回UDP
			logMsg("CRC ERROR:0x%x 0x%x\r\n", crcValue, crcframe, 3, 4, 5, 6);
            continue;
		}
#endif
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

        fiberRecParaParse(buf,msgLen);
	}

    return ;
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
    
	RecvFiberProc_TaskID = taskSpawn("RecvFibreProcTask", 105, 0, 0x400000, (FUNCPTR)RecvFibreProcTask,0,0,0,0,0,0,0,0,0,0);
	if (RecvFiberProc_TaskID == TASK_ID_ERROR) 
	{
		logMsg("RecvFibreProcTask creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}

    ret = taskSpawn("SendFiberTask", 105, 0, 0x400000, (FUNCPTR)SendFiberTask,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("SendFiberTask creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}

    return;
}
unsigned int tempbuf[241] = {0};
int readTimeDelayTable(char *filename,unsigned int *fbuf,int len)
{
	FILE *fp; 
	int i = 0;
	char fLine[1024];
	char *wTmp;
	if(NULL == (fp = fopen(filename,"r")))
	{
		perror("fopen");
		return -1;
	}
	while((NULL != fgets(fLine,1024,fp)) && (i < len))
	{
		wTmp = fLine;
		sscanf(wTmp,"%d",(fbuf+i));
		i++;
	}
	fclose(fp);
	return 0;
}

void readTimeDelay()
{
	int tempdata = 0;
	unsigned int i = 0;
	
	memset(tempbuf,0,sizeof(tempbuf));
	tempdata = readTimeDelayTable("/mmc0:1/timeDelay/timeDelay_send_2P5M.txt",tempbuf,241);
	if(tempdata < 0)
	{
		printf("readTimeDelayTable_send_2P5M open Error\n");
	}
	memcpy(uw_send_time_delay_2P5M,tempbuf,sizeof(tempbuf));
	
	memset(tempbuf,0,sizeof(tempbuf));
	tempdata = readTimeDelayTable("/mmc0:1/timeDelay/timeDelay_send_5P6M.txt",tempbuf,241);
	if(tempdata < 0)
	{
		printf("readTimeDelayTable_send_5P6M open Error\n");
	}
	memcpy(uw_send_time_delay_5P6M,tempbuf,sizeof(tempbuf));
	
	memset(tempbuf,0,sizeof(tempbuf));
	tempdata = readTimeDelayTable("/mmc0:1/timeDelay/timeDelay_send_80K.txt",tempbuf,241);
	if(tempdata < 0)
	{
		printf("readTimeDelayTable_send_80K open Error\n");
	}
	memcpy(uw_send_time_delay_80K,tempbuf,sizeof(tempbuf));
	
	memset(tempbuf,0,sizeof(tempbuf));
	tempdata = readTimeDelayTable("/mmc0:1/timeDelay/timeDelay_send_1M.txt",tempbuf,241);
	if(tempdata < 0)
	{
		printf("readTimeDelayTable_send_1M open Error\n");
	}
	memcpy(uw_send_time_delay_1M,tempbuf,sizeof(tempbuf));
	
	memset(tempbuf,0,sizeof(tempbuf));
	tempdata  = readTimeDelayTable("/mmc0:1/timeDelay/timeDelay_recv_2P5M.txt",tempbuf,241);
	if(tempdata < 0)
	{
		printf("readTimeDelayTable_recv_2P5M open Error\n");
	}
	memcpy(uw_recv_time_delay_2P5M,tempbuf,sizeof(tempbuf));
	
	memset(tempbuf,0,sizeof(tempbuf));
	tempdata = readTimeDelayTable("/mmc0:1/timeDelay/timeDelay_recv_5P6M.txt",tempbuf,241);
	if(tempdata < 0)
	{
		printf("readTimeDelayTable_recv_5P6M open Error\n");
	}
	memcpy(uw_recv_time_delay_5P6M,tempbuf,sizeof(tempbuf));	
	
	memset(tempbuf,0,sizeof(tempbuf));
	tempdata  = readTimeDelayTable("/mmc0:1/timeDelay/timeDelay_recv_80K.txt",tempbuf,241);
	if(tempdata < 0)
	{
		printf("readTimeDelayTable_recv_80K open Error\n");
	}
	memcpy(uw_recv_time_delay_80K,tempbuf,sizeof(tempbuf));
	
	memset(tempbuf,0,sizeof(tempbuf));
	tempdata  = readTimeDelayTable("/mmc0:1/timeDelay/timeDelay_recv_1M.txt",tempbuf,241);
	if(tempdata < 0)
	{
		printf("readTimeDelayTable_recv_1M open Error\n");
	}
	memcpy(uw_recv_time_delay_1M,tempbuf,sizeof(tempbuf));
}
int readTimeDelayInit()
{
	int ret;
	ret = taskSpawn("readTimeDelay",120,0,0x400000,(FUNCPTR)readTimeDelay,0,0,0,0,0,0,0,0,0,0);
	printf("readTimeDelay is ok\r\n");
	return 0;
}
void PowerCtrlTaskInit()
{
	int ret;
	semPowerSwi_1 = semBCreate (SEM_Q_FIFO, SEM_EMPTY);
    if(semPowerSwi_1 == SEM_ID_NULL)
	{
    	logMsg("semPowerSwi_1 creat error\n", 1, 2, 3, 4, 5, 6);
		return ;
	}
	semPowerSwi_0 = semBCreate (SEM_Q_FIFO, SEM_EMPTY);
    if(semPowerSwi_0 == SEM_ID_NULL)
	{
    	logMsg("semPowerSwi_0 creat error\n", 1, 2, 3, 4, 5, 6);
		return ;
	}

	return ;
}
