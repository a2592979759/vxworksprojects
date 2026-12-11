#include <stdio.h>
#include <semLib.h>
#include <msgQLib.h>
#include "testFun.h"
#include "mac.h"
#include "debugSysLog.h"
#include "pldriver.h"
#include "FiberRecv.h"

/*
    光纤 测试 发数据
*/
void test_sendFiber(int num)
{
    int i = 0 ;
    logMsg("test_sendFiber begin\n",1,2,3,4,5,6);

    for(i = 0; i < 32 ; i++){
        radioState[i] = i;
    }
    for(i = 0; i < 32 ; i++){
        radioFreqMonitor[i] = i;
    }
    for(i = 0; i < 192 ; i++){
//        SoftWareVersion[i] = i;    //测试4时，暂时屏蔽当前功能，会导致主机crc错误
    }
    if(num == 1){
        fiberSendRadioState(FIBER_DOWN_FREQ);      /*  前端 ————> 主机     频谱*/
    }  
    if(num == 2){
        fiberSendRadioState(FIBER_DOWN_STATE);     /*  前端 ————> 主机     状态*/
    }
    if(num == 3){    
        fiberSendRadioState(FIBER_DOWN_APPVERSION);/*  前端 ————> 主机     软件版本*/
    }
    if(num == 4){    
        fiberSendRadioState(0x07AE);    				//直接回包，验证无误
    }
    logMsg("test_sendFiber over\n",1,2,3,4,5,6);
}

/*
test setSendPara
*/
void test_setSendPara(int waveMode)
{
	uint8_t buffer[5000] = {0};
	int i =0,sp =0;
	uint8_t data1 =0;
    int len, seq;
    
    len = rate2Len(waveMode);

   if (testDataSrc == DEBUG_DATA_SRC_0)
    {
        memset(buffer, 0, len);
    }
    else if (testDataSrc == DEBUG_DATA_SRC_1)
    {
        memset(buffer, 0xFF, len);
    }
    else if (testDataSrc == DEBUG_DATA_SRC_RANDOM)
    {
        memcpy(buffer, randomDataSrc, len);
    }
    else  if (testDataSrc == DEBUG_DATA_SRC_INC)
    {
        seq = 1;
        for(i = 0; i < len; i++)
        {
            seqDataSrc[i] = seq;
            seq++;
        }
        memcpy(buffer, seqDataSrc, len);
    }
    else
    {
        if(waveMode == ZF1P5_HOP_64K)
       {
           for ( i = 0; i < sizeof(g_uca_High_Hop_64K_SCData); i++)
           {    
        	    data1 = g_uca_High_Hop_64K_SCData[i];
        		buffer[i] = data1;
				 
           }	
       }else if(waveMode ==  KJ1P5_HOP_128K )
       {
           for ( i = 0 ; i < sizeof(g_uca_High_Fix_128K_SCData); i++)
           {    
				data1 = g_uca_High_Fix_128K_SCData[i];
				buffer[i] = data1;
				 
           }	
       }else if(waveMode == ZF1P5_HOP_256K)
       {
           for ( i = 0 ; i < sizeof(g_uca_High_Hop_256K_SCData); i++)
           {    
				data1 = g_uca_High_Hop_256K_SCData[i];
				buffer[i] = data1;
			 
           }	
       }
    }
    
	setSendPara(waveMode, buffer, len);
	
}

void test_printfRecCode(void)
{
    char Debug_flag = 1;

    Debug_PrintDataArr("rec Para", &recvParaDataCmd, 4000, Debug_flag);   
    
    Debug_PrintDataArr("\n\freqCode", recvParaDataCmd.freqCode, 600, Debug_flag);

    taskDelay(5);
    Debug_flag = 0;
    return;

}


void writeFileTest()
{
	FILE *fp;
	int i = 0;
	unsigned char data[4096] = {0};
	
	for(i = 0; i < 4096; i++)
	{
		data[i] = i;
	}
	
	if (NULL == (fp = fopen("/mmc0:1/write-test.bit", "wb"))) {
		perror("fopen");
		return ;
	}
	
	printf("--------------------\n");
	
//	fputs(data,fp);
	

	fwrite(data,4096,1,fp);
	
	fclose(fp);
	
}



























