#include <stdio.h>
#include <time.h>
#include <clock.h>
#include <taskLib.h>

#define MASK_BITS_1         1

///待优化时间，相关函数
///
///setRecvPara_ZJ
///
///setSend_ZJ

int overTurn32Bit(unsigned int *data, unsigned int len)
{
    int  i = 0, j = 0, sp = 0;
    unsigned int data_8 = 0,data_16 = 0,data_24 = 0,data_32 = 0;
    unsigned int tmp_32 = 0,result = 0;
    unsigned char tmp_bit[32] = {0};

    for (i = 0; i < len; i++)
    {
        tmp_32 = data[i];
        for(j = 0; j < 32; j++)
        {
            tmp_bit[j] = (tmp_32 >> j) & MASK_BITS_1;
        }

        sp = 0;  
        data_8 = (tmp_bit[sp    ] << 7) | (tmp_bit[sp + 1] << 6) |
                 (tmp_bit[sp + 2] << 5) | (tmp_bit[sp + 3] << 4) |
                 (tmp_bit[sp + 4] << 3) | (tmp_bit[sp + 5] << 2) |
                 (tmp_bit[sp + 6] << 1) | (tmp_bit[sp + 7] << 0);
        sp = sp + 8;
        data_16 = (tmp_bit[sp    ] << 7 ) | (tmp_bit[sp + 1] << 6) |
                  (tmp_bit[sp + 2] << 5 ) | (tmp_bit[sp + 3] << 4) |
                  (tmp_bit[sp + 4] << 3 ) | (tmp_bit[sp + 5] << 2) |
                  (tmp_bit[sp + 6] << 1 ) | (tmp_bit[sp + 7] << 0);
        sp = sp + 8;
        data_24 = (tmp_bit[sp    ] << 7 ) | (tmp_bit[sp + 1] << 6) |
                  (tmp_bit[sp + 2] << 5 ) | (tmp_bit[sp + 3] << 4) |
                  (tmp_bit[sp + 4] << 3 ) | (tmp_bit[sp + 5] << 2) |
                  (tmp_bit[sp + 6] << 1 ) | (tmp_bit[sp + 7] << 0);
        sp = sp + 8;
        data_32 = (tmp_bit[sp    ] << 7 ) | (tmp_bit[sp + 1] << 6) |
                  (tmp_bit[sp + 2] << 5 ) | (tmp_bit[sp + 3] << 4) |
                  (tmp_bit[sp + 4] << 3 ) | (tmp_bit[sp + 5] << 2) |
                  (tmp_bit[sp + 6] << 1 ) | (tmp_bit[sp + 7] << 0);
        sp = sp + 8;

        result= (data_8 << 24 ) | (data_16 << 16 ) | (data_24 << 8 ) | (data_32 << 0 );                   
        
        data[i] = result;        
    }

    return 0;
}

int d_SysTickStr(char *str, int flag)
{
    unsigned int ticks,timeMsec ;
    struct timespec time;
    
    time.tv_sec = 0;
    time.tv_nsec = 0;

    ticks = tick_get();
    ticks_to_timespec(ticks, &time);
    timeMsec = time.tv_nsec / 1000000;
    
    if(flag == 1)
    {
        logMsg("d_SysTickStr %16s :%d(s),%d(ms) \n",str ,time.tv_sec,timeMsec,4,5,6);
    }
    
    return ticks;
}


void setRecvPara_ZJ( )
{
 	unsigned int 	syncBitSeqSpeed14[500];		//同步跳比特序列
	unsigned int 	pilotBitSeq[48];			//导频序列

    getRxLandingSync(syncBitSeqSpeed14);
    getRxLandingSynPilotPn(syncBitSeqSpeed14, pilotBitSeq);

    return ;
}


void setSend_ZJ(  unsigned int sendRate)
{
	unsigned int    sendSyncCode[120];		//发射同步码           NULL
	unsigned int    launchPilot[8];		    //发射导频              NULL

    getLandingSynPilotPn(sendSyncCode, launchPilot ,  sendRate);
    overTurn32Bit(sendSyncCode,120);
    overTurn32Bit(launchPilot,8); 

}
