/*
 * Copyright(C) 2023 中兵通信科技股份有限公司软件部. All rights reserved.
 */ 
/* 
 * 	landingPnCal.c
 * 	 
 *    Author: ALian 2025-03-19
 *
 *    describe: 
 *          1. 着舰波形 同步码、导频码、加扰序列计算
 *          2.            
 *          
 *    		
 *          
 */
/*

    landing on the aircraft carrier

*/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "landPnCal.h"

#include "landingMac.h"

//#include "incude_test.h"
/*
    1ms: 
        500kbit/s  0 0 0 0 0 0 0 0 
        2Mbit/s  0 1 0 1 0 1 0 1 

    2ms: 
        500kbit/s  0 0 1 1 0 0 1 1 
        2Mbit/s  0 1 1 0 0 1 1 0 

    3ms: 
        500kbit/s  0 0 0 0 1 1 1 1 
        2Mbit/s  0 1 0 1 1 0 1 0 

    4ms: 
        500kbit/s  0 0 1 1 1 1 0 0 
        2Mbit/s  0 1 1 0 1 0 0 1 
*/
static unsigned int ScramblePNCal[2048] = {0};  //   65536/32=2048

unsigned char H_Rate_slot1Ms_500K_Walsh[] = {0, 0, 0, 0, 0 ,0 ,0, 0 };  //  0x0
unsigned char H_Rate_slot1Ms_2M_Walsh[] = {0, 1 ,0, 1, 0, 1 ,0 ,1  };   //  0x55

unsigned char H_Rate_slot2Ms_500K_Walsh[] = {0, 0 ,1, 1, 0, 0, 1, 1  }; //  0x33
unsigned char H_Rate_slot2Ms_2M_Walsh[] = {0, 1 ,1 ,0 ,0, 1, 1, 0 };    // 0x66

unsigned char H_Rate_slot3Ms_500K_Walsh[] = {0 ,0, 0 ,0 ,1 ,1, 1, 1 };  // 0x0f
unsigned char H_Rate_slot3Ms_2M_Walsh[] = {0 ,1 ,0 ,1, 1, 0,1 ,0};      // 0x5a

unsigned char H_Rate_slot4Ms_500K_Walsh[] = {0 ,0 ,1, 1, 1 ,1, 0, 0  }; // 0x3c
unsigned char H_Rate_slot4Ms_2M_Walsh[] = {0, 1 ,1 ,0 ,1, 0, 0, 1};     // 0x69


static void d_intBuf(unsigned int *buf, int len)
{
    int cnt;

    for(cnt = 0; cnt < len ;cnt++)
    {
        FLogPrintf(" %8x ",buf[cnt]);
        if(cnt %10 == 9)
        {
            FLogPrintf("\n" );
        }
    }
}

/* f(x)= x^24+x^7+x^6+x^5+x^4+x^2+1 */
 static void X_PnCalc(unsigned int XPN_InitState, unsigned int XPNLen, unsigned int *XPNCal)
{
	unsigned int ScramblePN_State;
	unsigned int ScramblePNCalPer;
	
	unsigned int ScramblePNCal_BitCnt;
	unsigned int ScramblePNCal_WordIndex;
	int ScramblePNCal_BitIndex;
	unsigned int D_N;
	
	int totalLen, CalCnt;
	
	ScramblePNCal_BitCnt    = 0;
	ScramblePNCal_WordIndex = 0;
	ScramblePNCal_BitIndex  = 0;
	D_N                     = 0;

	totalLen = XPNLen * 32;
	CalCnt = 0;

	XPNCal[ScramblePNCal_WordIndex] = 0;
	
	ScramblePN_State = XPN_InitState & 0x00FFFFFF;
	for(ScramblePNCal_BitCnt = 0; ScramblePNCal_BitCnt <= totalLen/24; ScramblePNCal_BitCnt++)
	{
		for(ScramblePNCal_BitIndex = 23; ScramblePNCal_BitIndex >= 0; ScramblePNCal_BitIndex--)
		{
			XPNCal[ScramblePNCal_WordIndex] |= (ScramblePN_State & 1) << (31 - CalCnt);
			
			CalCnt += 1;
			if(CalCnt >= 32)
			{
				ScramblePNCal_WordIndex += 1;
				XPNCal[ScramblePNCal_WordIndex] = 0;
				CalCnt = 0;
			}
            
			D_N = ((ScramblePN_State >> 7) ^ (ScramblePN_State >> 6) ^ (ScramblePN_State >> 5) ^ (ScramblePN_State >> 4) ^ (ScramblePN_State >> 2) ^ (ScramblePN_State >> 0)) & 1;
			ScramblePN_State = (D_N << 23) | (ScramblePN_State >> 1);
		}			
	}
	
	return ;
}

/* f(x)= x^24+x^4+x^3+x^1+1 */
 static void Y_PnCalc(unsigned int YPN_InitState, unsigned int YPNLen, unsigned int *YPNCal)
{
	unsigned int ScramblePN_State;
	unsigned int ScramblePNCalPer;
	
	unsigned int ScramblePNCal_BitCnt;
	unsigned int ScramblePNCal_WordIndex;
	int ScramblePNCal_BitIndex;
	unsigned int D_N;
	
	int totalLen, CalCnt;
	
	ScramblePNCal_BitCnt    = 0;
	ScramblePNCal_WordIndex = 0;
	ScramblePNCal_BitIndex  = 0;
	D_N                     = 0;

	totalLen = YPNLen * 32;
	CalCnt = 0;

	YPNCal[ScramblePNCal_WordIndex] = 0;
	
	ScramblePN_State = YPN_InitState & 0x00FFFFFF;
	for(ScramblePNCal_BitCnt = 0; ScramblePNCal_BitCnt <= totalLen/24; ScramblePNCal_BitCnt++)
	{
		for(ScramblePNCal_BitIndex = 23; ScramblePNCal_BitIndex >= 0; ScramblePNCal_BitIndex--)
		{
			YPNCal[ScramblePNCal_WordIndex] |= (ScramblePN_State & 1) << (31 - CalCnt);
			
			CalCnt += 1;
			if(CalCnt >= 32)
			{
				ScramblePNCal_WordIndex += 1;
				YPNCal[ScramblePNCal_WordIndex] = 0;
				CalCnt = 0;
			}
            
			D_N = ((ScramblePN_State >> 4) ^ (ScramblePN_State >> 3) ^ (ScramblePN_State >> 1) ^ (ScramblePN_State >> 0)) & 1;
			ScramblePN_State = (D_N << 23) | (ScramblePN_State >> 1);
		}			
	}
	
	return ;
}
/*
    将320 bit (40 字节/ 10 int ) Seq1^walsh 得到随机序列
*/
static void seqXorWalsh(unsigned int *Seq_index, unsigned int *Seq1, unsigned int walsh)
{
    int cnt;

    for(cnt = 0; cnt < 10; cnt++)
    {
        *(Seq_index + cnt) = *(Seq1 + cnt) ^ walsh;
    }
}

int getLandingPnCal(unsigned int *Seq_index, unsigned int workMode)
{
    unsigned int GoldPN_Cal[GOLD_LEN_LANDING];

    unsigned int XPN_InitState;
    unsigned int YPN_InitState;

    unsigned int XPNCal[GOLD_LEN_LANDING + 1]; /* 704/24=30 */
    unsigned int YPNCal[GOLD_LEN_LANDING + 1];

    int i,ret ;
    ret = 0;

    XPN_InitState = 1;
    X_PnCalc(XPN_InitState, GOLD_LEN_LANDING, XPNCal);

    YPN_InitState = 1;
    Y_PnCalc(YPN_InitState, GOLD_LEN_LANDING, YPNCal);

    for (i = 0; i < GOLD_LEN_LANDING; i++)
    {
        GoldPN_Cal[i] = XPNCal[i] ^ YPNCal[i];
    }

    switch(workMode)
    {
        case LANDING_SLOT_1MS_500K  :
            seqXorWalsh( Seq_index, GoldPN_Cal ,WALSH_1MS_500K);
            break;
            
        case LANDING_SLOT_1MS_2M    : 
            seqXorWalsh( Seq_index, GoldPN_Cal ,WALSH_1MS_2M);
            break;
            
        case LANDING_SLOT_2MS_500K  : 
            seqXorWalsh( Seq_index, GoldPN_Cal ,WALSH_2MS_500K);
            break;
            
        case LANDING_SLOT_2MS_2M    :
            seqXorWalsh( Seq_index, GoldPN_Cal ,WALSH_2MS_2M);
            break;
            
        case LANDING_SLOT_3MS_500K  :   
            seqXorWalsh( Seq_index, GoldPN_Cal ,WALSH_3MS_500K);
            break;
            
        case LANDING_SLOT_3MS_2M    :
            seqXorWalsh( Seq_index, GoldPN_Cal ,WALSH_3MS_2M);
            break;
            
        case LANDING_SLOT_4MS_500K  :
            seqXorWalsh( Seq_index, GoldPN_Cal ,WALSH_4MS_500K);
            break;
            
        case LANDING_SLOT_4MS_2M    :
            seqXorWalsh( Seq_index, GoldPN_Cal ,WALSH_4MS_2M);
            break;
        
        default:
            ret = -1;
            FLogMsg("SynPilotPnCal_landing workMode(%d) err\n",workMode,2,3,4,5,6);
        break;
    }
    return ret;
}



int getLandingSynPilotPn(unsigned int *Syn_seq, unsigned int *Pilot_seq , unsigned int workMode)
{
    unsigned int Seq_index[50];

    memset(Seq_index,0,sizeof(Seq_index));
    getLandingPnCal(Seq_index,  workMode);
    
//    FLogPrintf("波形模式[%d]  \n",workMode );
//    d_intBuf(Seq_index, GOLD_LEN_LANDING );

    /*随机码前 1~256 位 作为同步码， 32字节，8int*/
    memcpy(Syn_seq, Seq_index, 32);

    /*500k 随机码前 257~360 位 作为导频码  8 字节，*/
    if((workMode == LANDING_SLOT_1MS_500K) || (workMode == LANDING_SLOT_2MS_500K)
        ||(workMode == LANDING_SLOT_3MS_500K) || (workMode == LANDING_SLOT_4MS_500K))
    {
        memcpy(Pilot_seq, Seq_index + 8, 8);

    }
    else if((workMode == LANDING_SLOT_1MS_2M) || (workMode == LANDING_SLOT_2MS_2M)
        ||(workMode == LANDING_SLOT_3MS_2M) || (workMode == LANDING_SLOT_4MS_2M)) 
        /*2M 随机码前 257~288 位 作为导频码，4字节*/
    {
        memcpy(Pilot_seq, Seq_index + 8, 4);
    }
    else
    {
        FLogMsg("getLandingSynPilotPn workMode(%d) err\n",workMode,2,3,4,5,6);
        return -1;
    }

   return 0;
}
/***************************************************************
 * 函数名： getRxLandingSynPilotPn
 * 输入：无
 * 输出：无
 * 返回值：无
 * 描述：计算收同步（PS2PL 协议序号24），导频
 ***************************************************************/
int getRxLandingSynPilotPn(unsigned int *Syn_seq, unsigned int *Pilot_seq  )
{
    unsigned int temSyn_seq[80];    //8int * 8; 64int
    unsigned int temPilot_seq[16];  //2int * 4 + 1int * 4 ;12int

    unsigned int NewV7_Syn_seq[80];    //8int * 8;
    unsigned int NewV7_Pilot_seq[16];  //2int * 4 + 1int * 4 

    unsigned int currBits, tmp_32 ;
    unsigned char SyncBitsNewV7[2048] = {0};
    unsigned char PilotBitsNewV7[512] = {0};
    int i, j, sp;
    unsigned int Syn_seqStart, Pilot_seqStart; 
    unsigned int data1 = 0, data2 = 0, data3 = 0, data4 = 0;

    memset(temSyn_seq, 0, sizeof(temSyn_seq));
    memset(temPilot_seq, 0, sizeof(temPilot_seq));
    memset(NewV7_Syn_seq, 0, sizeof(NewV7_Syn_seq));
    memset(NewV7_Pilot_seq, 0, sizeof(NewV7_Pilot_seq));
    memset(SyncBitsNewV7, 0, sizeof(SyncBitsNewV7));
    memset(PilotBitsNewV7, 0, sizeof(PilotBitsNewV7));

    getLandingSynPilotPn(temSyn_seq + (8 * 0), temPilot_seq + (2 * 0),  LANDING_SLOT_1MS_500K);
    getLandingSynPilotPn(temSyn_seq + (8 * 1), temPilot_seq + (2 * 1),  LANDING_SLOT_2MS_500K);
    getLandingSynPilotPn(temSyn_seq + (8 * 2), temPilot_seq + (2 * 2),  LANDING_SLOT_3MS_500K);
    getLandingSynPilotPn(temSyn_seq + (8 * 3), temPilot_seq + (2 * 3),  LANDING_SLOT_4MS_500K);
    
    getLandingSynPilotPn(temSyn_seq + (8 * 4), temPilot_seq + 8    ,  LANDING_SLOT_1MS_2M);
    getLandingSynPilotPn(temSyn_seq + (8 * 5), temPilot_seq + 8 + 1,  LANDING_SLOT_2MS_2M);
    getLandingSynPilotPn(temSyn_seq + (8 * 6), temPilot_seq + 8 + 2,  LANDING_SLOT_3MS_2M);
    getLandingSynPilotPn(temSyn_seq + (8 * 7), temPilot_seq + 8 + 3,  LANDING_SLOT_4MS_2M);

    memcpy(&Syn_seq[ZJ_SYNC_ALL_BYTE_START], temSyn_seq, ZJ_SYNC_BYTE_LEN);
#if 0

    currBits = 0;

    for(i = 0; i < 64; i++)
    {  
        tmp_32 = temSyn_seq[i];
        for (j = 31; j >= 0; j--)
        { 
            SyncBitsNewV7[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
        }
    }
    /*
    13532bit 开始填充同步码，422.875  第一个半字节 Syn_seq[422] & 0xF0000000, 4bit,
    */
    
    data1 = 0, data2 = 0, data3 = 0, data4 = 0;
    sp = 0;
    data4 = (SyncBitsNewV7[sp + 0] << 4) | (SyncBitsNewV7[sp + 1] << 5) |
            (SyncBitsNewV7[sp + 2] << 6) | (SyncBitsNewV7[sp + 3] << 7);
  
    Syn_seqStart = (data1 << 0 ) | (data2 << 8) | (data3 << 16) | (data4 << 24);  

    for ( sp = 4,i=0; sp < currBits;)
    {    
    	data1 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data2 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data3 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data4 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp =sp + 8;

    	NewV7_Syn_seq[ i] = (data1 << 0 ) | (data2 << 8) | (data3 << 16) | (data4 << 24);    
    	i++;                 
    }
    Syn_seq[422] = Syn_seqStart;
    memcpy(&Syn_seq[423], NewV7_Syn_seq, 64*4);
#endif
    /*
    951bit 导频码，118.875字节，29.71875 int  Pilot_seq[29] & 0xF0000000, 0~22bit, 23~31为同步 9bit
    */
    
    memcpy(&Pilot_seq[ZJ_PILOT_BYTE_START], temPilot_seq, ZJ_PILOT_BYTE_LEN);
#if 0
    currBits = 0;
    for(i = 0; i < 12; i++)
    {  
        tmp_32 = temPilot_seq[i];
        for (j = 31; j >= 0; j--)
        { 
            PilotBitsNewV7[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
        }
    }

    data1 = 0, data2 = 0, data3 = 0, data4 = 0;
    sp = 0;
    data3 = (PilotBitsNewV7[sp + 0] << 7);
    sp = sp + 1;
    data4 = (PilotBitsNewV7[sp    ] << 0) | (PilotBitsNewV7[sp + 1] << 1) |
    	    (PilotBitsNewV7[sp + 2] << 2) | (PilotBitsNewV7[sp + 3] << 3) |
    	    (PilotBitsNewV7[sp + 4] << 4) | (PilotBitsNewV7[sp + 5] << 5) |
    	    (PilotBitsNewV7[sp + 6] << 6) | (PilotBitsNewV7[sp + 7] << 7);
    
    Pilot_seqStart = (data1 << 0 ) | (data2 << 8) | (data3 << 16) | (data4 << 24);  
    
    for ( sp = 9,i = 0; sp < currBits;)
    {    
    	data1 = (PilotBitsNewV7[sp    ] << 0) | (PilotBitsNewV7[sp + 1] << 1) |
    			(PilotBitsNewV7[sp + 2] << 2) | (PilotBitsNewV7[sp + 3] << 3) |
    			(PilotBitsNewV7[sp + 4] << 4) | (PilotBitsNewV7[sp + 5] << 5) |
    			(PilotBitsNewV7[sp + 6] << 6) | (PilotBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data2 = (PilotBitsNewV7[sp    ] << 0) | (PilotBitsNewV7[sp + 1] << 1) |
    			(PilotBitsNewV7[sp + 2] << 2) | (PilotBitsNewV7[sp + 3] << 3) |
    			(PilotBitsNewV7[sp + 4] << 4) | (PilotBitsNewV7[sp + 5] << 5) |
    			(PilotBitsNewV7[sp + 6] << 6) | (PilotBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data3 = (PilotBitsNewV7[sp    ] << 0) | (PilotBitsNewV7[sp + 1] << 1) |
    			(PilotBitsNewV7[sp + 2] << 2) | (PilotBitsNewV7[sp + 3] << 3) |
    			(PilotBitsNewV7[sp + 4] << 4) | (PilotBitsNewV7[sp + 5] << 5) |
    			(PilotBitsNewV7[sp + 6] << 6) | (PilotBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data4 = (PilotBitsNewV7[sp    ] << 0) | (PilotBitsNewV7[sp + 1] << 1) |
    			(PilotBitsNewV7[sp + 2] << 2) | (PilotBitsNewV7[sp + 3] << 3) |
    			(PilotBitsNewV7[sp + 4] << 4) | (PilotBitsNewV7[sp + 5] << 5) |
    			(PilotBitsNewV7[sp + 6] << 6) | (PilotBitsNewV7[sp + 7] << 7);
    	sp =sp + 8;

    	NewV7_Pilot_seq[ i] = (data1 << 0 ) | (data2 << 8) | (data3 << 16) | (data4 << 24);    
    	i++;                 
    }
    Pilot_seq[29] = Pilot_seqStart;
    memcpy(&Pilot_seq[30], NewV7_Pilot_seq, 12*4);

//    FLogPrintf("\n 同步 :0x%08x, 0x%08x\n", Syn_seqStart,NewV7_Syn_seq[0]);
//    d_intBuf(temSyn_seq,80 );
//
//    FLogPrintf("\n 导频 :0x%08x, 0x%08x\n",Pilot_seqStart,NewV7_Pilot_seq[0] );
//    d_intBuf(temPilot_seq,16 );
#endif
    return 0;
}


/***************************************************************
 * 函数名： getRxLandingSynPilotPn
 * 输入：无
 * 输出：无
 * 返回值：无
 * 描述：计算收同步（PS2PL 协议序号24），导频
 ***************************************************************/
int getRxLandingSync(unsigned int *Syn_seq)
{
    unsigned int temSyn_seq[80];    //8int * 8; 64int
    unsigned int temPilot_seq[16];  //2int * 4 + 1int * 4 ;12int

    unsigned int NewV7_Syn_seq[80];    //8int * 8;
    unsigned int NewV7_Pilot_seq[16];  //2int * 4 + 1int * 4 

    unsigned int currBits, tmp_32 ;
    unsigned char SyncBitsNewV7[2048] = {0};
    unsigned char PilotBitsNewV7[512] = {0};
    int i, j, sp;
    unsigned int Syn_seqStart, Pilot_seqStart; 
    unsigned int data1 = 0, data2 = 0, data3 = 0, data4 = 0;

    memset(temSyn_seq, 0, sizeof(temSyn_seq));
    memset(temPilot_seq, 0, sizeof(temPilot_seq));
    memset(NewV7_Syn_seq, 0, sizeof(NewV7_Syn_seq));
    memset(NewV7_Pilot_seq, 0, sizeof(NewV7_Pilot_seq));
    memset(SyncBitsNewV7, 0, sizeof(SyncBitsNewV7));
    memset(PilotBitsNewV7, 0, sizeof(PilotBitsNewV7));

    getLandingSynPilotPn(temSyn_seq + (8 * 0), temPilot_seq + (2 * 0),  LANDING_SLOT_1MS_500K);
    getLandingSynPilotPn(temSyn_seq + (8 * 1), temPilot_seq + (2 * 1),  LANDING_SLOT_2MS_500K);
    getLandingSynPilotPn(temSyn_seq + (8 * 2), temPilot_seq + (2 * 2),  LANDING_SLOT_3MS_500K);
    getLandingSynPilotPn(temSyn_seq + (8 * 3), temPilot_seq + (2 * 3),  LANDING_SLOT_4MS_500K);
    
    getLandingSynPilotPn(temSyn_seq + (8 * 4), temPilot_seq + 8    ,  LANDING_SLOT_1MS_2M);
    getLandingSynPilotPn(temSyn_seq + (8 * 5), temPilot_seq + 8 + 1,  LANDING_SLOT_2MS_2M);
    getLandingSynPilotPn(temSyn_seq + (8 * 6), temPilot_seq + 8 + 2,  LANDING_SLOT_3MS_2M);
    getLandingSynPilotPn(temSyn_seq + (8 * 7), temPilot_seq + 8 + 3,  LANDING_SLOT_4MS_2M);

    memcpy(&Syn_seq[ZJ_SYNC_BYTE_START], temSyn_seq, ZJ_SYNC_BYTE_LEN);

#if 0
    currBits = 0;

    for(i = 0; i < 64; i++)
    {  
        tmp_32 = temSyn_seq[i];
        for (j = 31; j >= 0; j--)
        { 
            SyncBitsNewV7[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
        }
    }
    /*
    8620 bit 开始填充同步码，269.375  第一个半字节 Syn_seq[422] & 0xF0000000, 4bit,
    */
    
    data1 = 0, data2 = 0, data3 = 0, data4 = 0;
    sp = 0;
    data2 = (SyncBitsNewV7[sp + 0] << 4) | (SyncBitsNewV7[sp + 1] << 5) |
    		(SyncBitsNewV7[sp + 2] << 6) | (SyncBitsNewV7[sp + 3] << 7);
	sp = sp + 4;
	data3 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
	sp = sp + 8;
	data4 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
	sp = sp + 8;
  
    Syn_seqStart = (data1 << 0 ) | (data2 << 8) | (data3 << 16) | (data4 << 24);  

    for ( sp = 20,i=0; sp < currBits;)
    {    
    	data1 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data2 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data3 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data4 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp =sp + 8;

    	NewV7_Syn_seq[ i] = (data1 << 0 ) | (data2 << 8) | (data3 << 16) | (data4 << 24);    
    	i++;                 
    }
    Syn_seq[269] = Syn_seqStart;
    memcpy(&Syn_seq[270], NewV7_Syn_seq, 64*4);
#endif

    return 0;
}

////////////////////////////////////////////////

int getALLRxLandingPnCal(unsigned int *Syn_seq, unsigned int *Pilot_seq)
{
    unsigned int GoldPN_Cal[GOLD_LEN_LANDING];

    unsigned int XPN_InitState;
    unsigned int YPN_InitState;

    unsigned int XPNCal[GOLD_LEN_LANDING + 1]; /* 704/24=30 */
    unsigned int YPNCal[GOLD_LEN_LANDING + 1];

    unsigned int Seq_index_1MS_500K[50];
    unsigned int Seq_index_2MS_500K[50];
    unsigned int Seq_index_3MS_500K[50];
    unsigned int Seq_index_4MS_500K[50];
    unsigned int Seq_index_1MS_2M[50];
    unsigned int Seq_index_2MS_2M[50];
    unsigned int Seq_index_3MS_2M[50];
    unsigned int Seq_index_4MS_2M[50];


    int i,ret ,cnt;
    ret = 0;

    XPN_InitState = 1;
    X_PnCalc(XPN_InitState, GOLD_LEN_LANDING, XPNCal);

    YPN_InitState = 1;
    Y_PnCalc(YPN_InitState, GOLD_LEN_LANDING, YPNCal);

    for (i = 0; i < GOLD_LEN_LANDING; i++)
    {
        GoldPN_Cal[i] = XPNCal[i] ^ YPNCal[i];
    }

    for(cnt = 0; cnt < 10; cnt++)
    {
        Seq_index_1MS_500K[cnt] = GoldPN_Cal[cnt] ^ WALSH_1MS_500K;
        Seq_index_2MS_500K[cnt] = GoldPN_Cal[cnt] ^ WALSH_2MS_500K;
        Seq_index_3MS_500K[cnt] = GoldPN_Cal[cnt] ^ WALSH_3MS_500K;
        Seq_index_4MS_500K[cnt] = GoldPN_Cal[cnt] ^ WALSH_4MS_500K;
        
        Seq_index_1MS_2M[cnt] = GoldPN_Cal[cnt] ^ WALSH_1MS_2M;
        Seq_index_2MS_2M[cnt] = GoldPN_Cal[cnt] ^ WALSH_2MS_2M;
        Seq_index_3MS_2M[cnt] = GoldPN_Cal[cnt] ^ WALSH_3MS_2M;
        Seq_index_4MS_2M[cnt] = GoldPN_Cal[cnt] ^ WALSH_4MS_2M;
    }

    /*随机码前 1~256 位 作为同步码， 32字节，8 int*/
    memcpy(Syn_seq + 0, Seq_index_1MS_500K, 32);
    memcpy(Syn_seq + 8, Seq_index_2MS_500K, 32);
    memcpy(Syn_seq + 16, Seq_index_3MS_500K, 32);
    memcpy(Syn_seq + 24, Seq_index_4MS_500K, 32);
    
    memcpy(Syn_seq + 32, Seq_index_1MS_2M, 32);
    memcpy(Syn_seq + 40, Seq_index_2MS_2M, 32);
    memcpy(Syn_seq + 48, Seq_index_3MS_2M, 32);
    memcpy(Syn_seq + 56, Seq_index_4MS_2M, 32);
    
    memcpy(Pilot_seq + 0, Seq_index_1MS_500K + 8, 8);
    memcpy(Pilot_seq + 2, Seq_index_2MS_500K + 8, 8);
    memcpy(Pilot_seq + 4, Seq_index_3MS_500K + 8, 8);
    memcpy(Pilot_seq + 6, Seq_index_4MS_500K + 8, 8);
    
    memcpy(Pilot_seq + 8, Seq_index_1MS_2M + 8, 4);
    memcpy(Pilot_seq + 9, Seq_index_2MS_2M + 8, 4);
    memcpy(Pilot_seq + 10, Seq_index_3MS_2M + 8, 4);
    memcpy(Pilot_seq + 11, Seq_index_4MS_2M + 8, 4);

    return ret;
}

unsigned int debug_RxSync = 0;
/***************************************************************
 * 函数名： getRxLandingSynPilotPn
 * 输入：无
 * 输出：无
 * 返回值：无
 * 描述：计算收同步（PS2PL 协议序号24），导频
 ***************************************************************/
int getAllRxLandingSynPilotPn(unsigned int *AllSyn_seq, unsigned int *Pilot_seq ,unsigned int *Syn_seq )
{
    unsigned int temSyn_seq[80];    //8int * 8; 64int
    unsigned int temPilot_seq[16];  //2int * 4 + 1int * 4 ;12int

    unsigned int NewV7_Syn_seq[80];    //8int * 8;
    unsigned int NewV7_Pilot_seq[16];  //2int * 4 + 1int * 4 

    unsigned int currBits, tmp_32 ;
    unsigned char SyncBitsNewV7[2048] = {0};
    unsigned char PilotBitsNewV7[512] = {0};
    int i, j, sp;
    unsigned int Syn_seqStart, Pilot_seqStart; 
    unsigned int data1 = 0, data2 = 0, data3 = 0, data4 = 0;

    memset(temSyn_seq, 0, sizeof(temSyn_seq));
    memset(temPilot_seq, 0, sizeof(temPilot_seq));
    memset(NewV7_Syn_seq, 0, sizeof(NewV7_Syn_seq));
    memset(NewV7_Pilot_seq, 0, sizeof(NewV7_Pilot_seq));
    memset(SyncBitsNewV7, 0, sizeof(SyncBitsNewV7));
    memset(PilotBitsNewV7, 0, sizeof(PilotBitsNewV7));

    getALLRxLandingPnCal(temSyn_seq, temPilot_seq);

if(debug_RxSync ==1)
{
    currBits = 0;

    for(i = 0; i < 64; i++)
    {  
        tmp_32 = temSyn_seq[i];
        for (j = 31; j >= 0; j--)
        { 
            SyncBitsNewV7[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
        }
    }
    /*
    13532bit 开始填充同步码，422.875  第一个半字节 AllSyn_seq[422] & 0xF0000000, 4bit,
    */
    
    data1 = 0, data2 = 0, data3 = 0, data4 = 0;
    sp = 0;
    data4 = (SyncBitsNewV7[sp + 0] << 4) | (SyncBitsNewV7[sp + 1] << 5) |
            (SyncBitsNewV7[sp + 2] << 6) | (SyncBitsNewV7[sp + 3] << 7);
  
    Syn_seqStart = (data1 << 0 ) | (data2 << 8) | (data3 << 16) | (data4 << 24);  

    for ( sp = 4,i=0; sp < currBits;)
    {    
    	data1 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data2 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data3 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data4 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp =sp + 8;

    	NewV7_Syn_seq[ i] = (data1 << 0 ) | (data2 << 8) | (data3 << 16) | (data4 << 24);    
    	i++;                 
    }
    AllSyn_seq[422] = Syn_seqStart;
    memcpy(&AllSyn_seq[423], NewV7_Syn_seq, 64*4);

    /*
    8620 bit 开始填充同步码，269.375  第一个半字节 Syn_seq[422] & 0xF0000000, 4bit,
    */
    
    data1 = 0, data2 = 0, data3 = 0, data4 = 0;
    sp = 0;
    data2 = (SyncBitsNewV7[sp + 0] << 4) | (SyncBitsNewV7[sp + 1] << 5) |
    		(SyncBitsNewV7[sp + 2] << 6) | (SyncBitsNewV7[sp + 3] << 7);
	sp = sp + 4;
	data3 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
	sp = sp + 8;
	data4 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
	sp = sp + 8;
  
    Syn_seqStart = (data1 << 0 ) | (data2 << 8) | (data3 << 16) | (data4 << 24);  

    for ( sp = 20,i=0; sp < currBits;)
    {    
    	data1 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data2 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data3 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data4 = (SyncBitsNewV7[sp    ] << 0) | (SyncBitsNewV7[sp + 1] << 1) |
    			(SyncBitsNewV7[sp + 2] << 2) | (SyncBitsNewV7[sp + 3] << 3) |
    			(SyncBitsNewV7[sp + 4] << 4) | (SyncBitsNewV7[sp + 5] << 5) |
    			(SyncBitsNewV7[sp + 6] << 6) | (SyncBitsNewV7[sp + 7] << 7);
    	sp =sp + 8;

    	NewV7_Syn_seq[ i] = (data1 << 0 ) | (data2 << 8) | (data3 << 16) | (data4 << 24);    
    	i++;                 
    }
    Syn_seq[269] = Syn_seqStart;
    memcpy(&Syn_seq[270], NewV7_Syn_seq, 64*4);

    /*
		951bit 导频码，118.875字节，29.71875 int  Pilot_seq[29] & 0xF0000000, 0~22bit, 23~31为同步 9bit
    */

    currBits = 0;
    for(i = 0; i < 12; i++)
    {  
        tmp_32 = temPilot_seq[i];
        for (j = 31; j >= 0; j--)
        { 
            PilotBitsNewV7[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
        }
    }

    data1 = 0, data2 = 0, data3 = 0, data4 = 0;
    sp = 0;
    data3 = (PilotBitsNewV7[sp + 0] << 7);
    sp = sp + 1;
    data4 = (PilotBitsNewV7[sp    ] << 0) | (PilotBitsNewV7[sp + 1] << 1) |
    	    (PilotBitsNewV7[sp + 2] << 2) | (PilotBitsNewV7[sp + 3] << 3) |
    	    (PilotBitsNewV7[sp + 4] << 4) | (PilotBitsNewV7[sp + 5] << 5) |
    	    (PilotBitsNewV7[sp + 6] << 6) | (PilotBitsNewV7[sp + 7] << 7);
    
    Pilot_seqStart = (data1 << 0 ) | (data2 << 8) | (data3 << 16) | (data4 << 24);  
    
    for ( sp = 9,i = 0; sp < currBits;)
    {    
    	data1 = (PilotBitsNewV7[sp    ] << 0) | (PilotBitsNewV7[sp + 1] << 1) |
    			(PilotBitsNewV7[sp + 2] << 2) | (PilotBitsNewV7[sp + 3] << 3) |
    			(PilotBitsNewV7[sp + 4] << 4) | (PilotBitsNewV7[sp + 5] << 5) |
    			(PilotBitsNewV7[sp + 6] << 6) | (PilotBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data2 = (PilotBitsNewV7[sp    ] << 0) | (PilotBitsNewV7[sp + 1] << 1) |
    			(PilotBitsNewV7[sp + 2] << 2) | (PilotBitsNewV7[sp + 3] << 3) |
    			(PilotBitsNewV7[sp + 4] << 4) | (PilotBitsNewV7[sp + 5] << 5) |
    			(PilotBitsNewV7[sp + 6] << 6) | (PilotBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data3 = (PilotBitsNewV7[sp    ] << 0) | (PilotBitsNewV7[sp + 1] << 1) |
    			(PilotBitsNewV7[sp + 2] << 2) | (PilotBitsNewV7[sp + 3] << 3) |
    			(PilotBitsNewV7[sp + 4] << 4) | (PilotBitsNewV7[sp + 5] << 5) |
    			(PilotBitsNewV7[sp + 6] << 6) | (PilotBitsNewV7[sp + 7] << 7);
    	sp = sp + 8;
    	data4 = (PilotBitsNewV7[sp    ] << 0) | (PilotBitsNewV7[sp + 1] << 1) |
    			(PilotBitsNewV7[sp + 2] << 2) | (PilotBitsNewV7[sp + 3] << 3) |
    			(PilotBitsNewV7[sp + 4] << 4) | (PilotBitsNewV7[sp + 5] << 5) |
    			(PilotBitsNewV7[sp + 6] << 6) | (PilotBitsNewV7[sp + 7] << 7);
    	sp =sp + 8;

    	NewV7_Pilot_seq[ i] = (data1 << 0 ) | (data2 << 8) | (data3 << 16) | (data4 << 24);    
    	i++;                 
    }
    Pilot_seq[29] = Pilot_seqStart;
    memcpy(&Pilot_seq[30], NewV7_Pilot_seq, 12*4);

//    FLogPrintf("\n 同步 :0x%08x, 0x%08x\n", Syn_seqStart,NewV7_Syn_seq[0]);
//    d_intBuf(temSyn_seq,80 );
//
//    FLogPrintf("\n 导频 :0x%08x, 0x%08x\n",Pilot_seqStart,NewV7_Pilot_seq[0] );
//    d_intBuf(temPilot_seq,16 );
}
    return 0;
}



////////////////////////////////////////////////////////////////////////////////
/* f(x)= x^32+x^7+x^6+x^2+1 */
static void S_PnCalcXorData(unsigned int  ScramblePN_InitState,  
   unsigned int  *ScramblePNCal, unsigned char *userData, unsigned int  len)
{
    unsigned int  ScramblePN_State;
    unsigned int  ScramblePNCalPer;

    unsigned int  ScramblePNCal_WordIndex;
    int ScramblePNCal_BitIndex;
    unsigned int  D_N;
    unsigned int  dataSp;
    unsigned int  ScramblePNLen;
    unsigned int  *dataPtr;
    
    ScramblePN_State = ScramblePN_InitState;
        
    ScramblePNCal_WordIndex = 0;
    ScramblePNCal_BitIndex  = 0;
    D_N                     = 0;
    dataSp                  = 0;
    
    ScramblePNLen = len /4;
    
    if(len % 4 != 0)
    {
        ScramblePNLen = ScramblePNLen + 1; // 加扰数据可能会超  
    }
    
    for(ScramblePNCal_WordIndex = 0; ScramblePNCal_WordIndex < ScramblePNLen; ScramblePNCal_WordIndex++)
    {
        ScramblePNCalPer = 0;
    
        for(ScramblePNCal_BitIndex = 31; ScramblePNCal_BitIndex >= 0; ScramblePNCal_BitIndex--)
        {
            ScramblePNCalPer |= (ScramblePN_State & 1) << ScramblePNCal_BitIndex;
            
            D_N = ((ScramblePN_State >> 7) ^ (ScramblePN_State >> 6) ^ (ScramblePN_State >> 2) ^ (ScramblePN_State >> 0)) & 1;
            ScramblePN_State = (D_N << 31) | (ScramblePN_State >> 1);
        }
        
        ScramblePNCal[ScramblePNCal_WordIndex] = ScramblePNCalPer;

        userData[dataSp] = (( ScramblePNCalPer >> 24 ) & 0xFF ) ^ userData[dataSp];
        dataSp++;
        if(dataSp == len)
        {
            break;
        }
        
        userData[dataSp] = (( ScramblePNCalPer >> 16 ) & 0xFF ) ^ userData[dataSp];
        dataSp++;
        if(dataSp == len)
        {
            break;
        }
        
        userData[dataSp] = (( ScramblePNCalPer >> 8  ) & 0xFF ) ^ userData[dataSp];
        dataSp++;
        if(dataSp == len)
        {
            break;
        }
        
        userData[dataSp] = (( ScramblePNCalPer >> 0  ) & 0xFF ) ^ userData[dataSp];
        dataSp++;
        if(dataSp == len)
        {
            break;
        }
        
    }
}

int ZJ_ScrambleXorData( unsigned char *userData, unsigned int len, unsigned int waveMode)
{
    unsigned int  ScramblePN_InitState;

    if((waveMode < LANDING_SLOT_1MS_500K) || (waveMode > LANDING_SLOT_4MS_2M))
    {
        FLogMsg("ZJ_ScrambleXorData waveMode(%d) err \n",waveMode,2,3,4,5,6);
        return -1;
    }
  
    /*xxx 网控器控制 ,当前默认 1 */
    ScramblePN_InitState = 1;

    /* 长度根据 需要加解扰 数据长度来定 */
    S_PnCalcXorData(ScramblePN_InitState, ScramblePNCal, userData, len);
}





/*
测试模块
*/

void testSyncPilot()
{
    unsigned int Seq_index[100];

    unsigned int Syn_seq[1000];

    unsigned int Pilot_seq[1000];
    int i;
    
//    memset(Seq_index,0,sizeof(Seq_index));
//    for(i = 19; i < 26; i++)
//    {
//        FLogPrintf("波形模式[%d]  \n",i );
//        getLandingPnCal(Seq_index, i);
//        d_intBuf(Seq_index, 40 );
//    }

    memset(Syn_seq,0,sizeof(Syn_seq));
    memset(Pilot_seq,0,sizeof(Pilot_seq));
//    for(i = 19; i < 26; i++)
//    {
//        getLandingSynPilotPn( Syn_seq, Pilot_seq ,  i);
//        FLogPrintf("\nSeq_index :%d\n",i );
//        d_intBuf(Syn_seq, 10);
//        FLogPrintf("\nPilot_seq :%d \n",i );
//        d_intBuf(Pilot_seq,10 );
//
//    }
    getRxLandingSynPilotPn( Syn_seq,  Pilot_seq  );
    FLogPrintf("\n   \n" );

    d_intBuf(Syn_seq, 500);
     FLogPrintf("\n  \n" );
    d_intBuf(Pilot_seq,150 ); 
}

