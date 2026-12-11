/*
 * Copyright(C) 2023 中兵通信科技股份有限公司软件部. All rights reserved.
 */ 
/* 
 * 	pn_calc.c
 * 	
 *    Author: geweiwei 2023-09-01
 *
 *    describe: 
 *          1. 数据加扰
 *          2. 跳频序列
 *          3. 同步序列
 *    		
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <string.h>
#include <time.h>
#include <sysLib.h>
#include <msgQLib.h>
#include <semLib.h>
#include <taskLib.h>

//#include "../commonprj.h"
#include "pn_calc.h"



/* 捷变序列和TOD */
uint32_t Var_seq_95_0[3] = {0x532B532B,0x532B532B,0x532B532B};
volatile uint32_t TOD_95_0[3] = {0x07E70001,0x00010001,0x00020003};

uint32_t ScramblePNCal[2048] = {0};  //   65536/32=2048

uint32_t XPN_InitState;
uint32_t YPN_InitState;
uint32_t XPNCal[WALSH_PN_LEN]; /* 704/24=30 */
uint32_t YPNCal[WALSH_PN_LEN];
uint32_t Seq_PN[WALSH_PN_LEN];

uint32_t Syn_seq[128] = {0};  //   
uint32_t Pilot_seq[24] = {0};  //


static uint32_t SyncPNCal[36]; /* 1152/32 */
static pnIdx_t  SyncPNCIndx[256];




uint32_t SyncPNMask_5p3K[25][2];
uint32_t SyncPNMask_12K[12][2];
uint32_t SyncPNMask_18K[12][2];
uint32_t SyncPNMask_36K[12][2];



/*
% 1.2.3.2 WALSH序列生成
	    WalshPN = [0,0,0,0,0,0,0,0;
	                0,0,0,0,1,1,1,1;
	                0,0,1,1,0,0,1,1;
	                0,0,1,1,1,1,0,0;
	                0,1,0,1,0,1,0,1;
	                0,1,0,1,1,0,1,0;
	                0,1,1,0,0,1,1,0;];
	   重复88次

*/
static uint32_t WalshPN_Cal[7][WALSH_PN_LEN] = {
		{0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000},
		{0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F,0x0F0F0F0F},
		{0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333,0x33333333},
		{0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C,0x3C3C3C3C},
		{0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555,0x55555555},
		{0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A,0x5A5A5A5A},
		{0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666,0x66666666}
        };

static uint32_t reg_seq[144][2] = {
    {0x3F2DB95B,0x04700000},
    {0x21CCAEE0,0x68D00000},
    {0x12402F71,0x59F00000},
    {0xD8D2E9E6,0x28000000},
    {0xA7C04D4C,0x71600000},
    {0xF4BA12B9,0xA6700000},
    {0x02E1AC6E,0xB7000000},
    {0x51BF22E1,0xA0A00000},
    {0x1D641D21,0x23F00000},
    {0xC92A721D,0x9FB00000},
    {0x6A9B5F26,0x3B800000},
    {0xF9ED2EF1,0x0C800000},
    {0x7696E78E,0x82700000},
    {0x63E558B2,0x9FA00000},
    {0x27A869A3,0xE4600000},
    {0x98FCC16A,0xC8300000},
    {0xD377946A,0x0F400000},
    {0x8BC33D10,0x2AD00000},
    {0x3AC44B4E,0xBE200000},
    {0x67A3E540,0x3DA00000},
    {0x177E311E,0x16D00000},
    {0xD0517986,0x74A00000},
    {0x9EB40136,0x57100000},
    {0x0A2B4FB3,0x1F200000},
    {0x1B6BDD50,0x9DC00000},
    {0x2E4DF502,0x54C00000},
    {0x969C4E2B,0xE4800000},
    {0x8BE2EDE6,0x09500000},
    {0x0B913051,0x5EF00000},
    {0x5820794E,0x6AE00000},
    {0x15A9B1DC,0x40D00000},
    {0x6B9E5647,0x40500000},
    {0x74DE7272,0xAD000000},
    {0xA5D7F41C,0x39900000},
    {0xDD94C63C,0x16F00000},
    {0x87B9A824,0x1F200000},
    {0x23EC3EDE,0x8C500000},
    {0xE441AB6B,0xBCB00000},
    {0xAF478D21,0xBB900000},
    {0xD9D02873,0x5B400000},
    {0x27578648,0x4FF00000},
    {0x95464F49,0xFCE00000},
    {0x7FD232E8,0x66A00000},
    {0x2D07599D,0x68800000},
    {0xD052B00F,0x9BC00000},
    {0x328256DC,0x2EC00000},
    {0x9D55B600,0xF1B00000},
    {0x52DBBA31,0xC2F00000},
    {0x21923ABE,0x24700000},
    {0xE2885CCD,0xB4200000},
    {0x6E758345,0xB7A00000},
    {0xC2EEB312,0x97700000},
    {0x287DB0FD,0x9D400000},
    {0x0D6744F2,0xE5800000},
    {0x71947D60,0x68900000},
    {0x0632C5D4,0xFD400000},
    {0x385B1255,0xE2600000},
    {0xC6F145CD,0xF4A00000},
    {0x85F69C62,0x68200000},
    {0x15425864,0xFDA00000},
    {0x6A6AF10E,0x4F600000},
    {0xADBE7130,0x75500000},
    {0xA5C86FA9,0x81800000},
    {0x6307FA5C,0xBAA00000},
    {0x45DD2818,0x4F600000},
    {0x18BC4DAD,0x94200000},
    {0x3E739093,0x75400000},
    {0x1BE4D1E9,0x05300000},
    {0x4DC06B24,0x72F00000},
    {0xD94A7A3C,0x80C00000},
    {0xEE91BA29,0x1E500000},
    {0x71827E9F,0x2B200000},
    {0xCB876558,0x49100000},
    {0xB461EEE6,0x54100000},
    {0x8D85651A,0xFDD00000},
    {0x9F74329A,0x15900000},
    {0x2F71A0A2,0x6E100000},
    {0x851AEE52,0x44700000},
    {0x83E62FAD,0xF4800000},
    {0x0BA86346,0xEB600000},
    {0xDC0D1EB3,0xE5900000},
    {0x0EE7CD12,0x53500000},
    {0x362D7135,0x3C400000},
    {0x9A589D67,0xA8000000},
    {0x2E839FB4,0x98400000},
    {0xB606832D,0x53300000},
    {0x764B40E8,0xC7700000},
    {0x2542B21B,0x9E300000},
    {0xB84A4DE7,0xC5100000},
    {0x06E7C487,0x14D00000},
    {0xD6EBA2F0,0x93900000},
    {0xCFD9C56A,0x1B400000},
    {0xE462FD3D,0x61A00000},
    {0xB0E44BF1,0xDAE00000},
    {0xCA1FA513,0xAE800000},
    {0x604F9DD5,0x2D800000},
    {0x40674AE9,0xB4C00000},
    {0xACDCF3C0,0x6D500000},
    {0x01874EEA,0x2DC00000},
    {0x2F44875C,0x56F00000},
    {0x419EE247,0xC2500000},
    {0x472F43EE,0x09100000},
    {0xCEF966A3,0xE8400000},
    {0x78EAC369,0x12700000},
    {0x8FE32D23,0x50200000},
    {0xEEA53039,0x06300000},
    {0x97FB1E92,0xE2800000},
    {0x511A4EFC,0x4A400000},
    {0x01618B2B,0x76B00000},
    {0x39D375B4,0x76800000},
    {0x5CE17099,0xB5F00000},
    {0x3743A90F,0x77C00000},
    {0xEB619E14,0x22300000},
    {0xB31AA3C2,0x06D00000},
    {0x0F27BD4B,0x9B200000},
    {0x67A27441,0x49E00000},
    {0x56F70792,0x82700000},
    {0x22C4B7C3,0x45600000},
    {0x469FA146,0x4B400000},
    {0x396CE8E8,0x0D600000},
    {0x157707B6,0xDCA00000},
    {0xBBC73497,0x01100000},
    {0xCB42447A,0x8B700000},
    {0xF921A31A,0xA6700000},
    {0xD099FF55,0x86300000},
    {0xCB7D1116,0x38D00000},
    {0xE7B050AB,0x23200000},
    {0x442A3CB0,0xBF200000},
    {0xF4CF72AD,0x07400000},
    {0x97A74A09,0xF7500000},
    {0xCED1FD21,0x19700000},
    {0x9DAE7DC0,0x93C00000},
    {0x2C11E111,0xDAF00000},
    {0x807B954F,0x4C100000},
    {0xD0ACC039,0xAF800000},
    {0x8DEBEE43,0x64A00000},
    {0x0C5DC1E6,0x69400000},
    {0xC5056ED6,0x78900000},
    {0x28D0B925,0x3FA00000},
    {0x2AD72438,0xBFB00000},
    {0x1827B553,0x35800000},
    {0x20A9918F,0x63D00000},
    {0x56FCD1A7,0x90D00000},
    {0x914EF0C2,0xC1D00000}
};

static uint32_t Mask_12K[2] = {0x00000000,0x00000000};
static uint32_t Mask_18K[2] = {0x001FFC00,0x7FF00000};
static uint32_t Mask_36K[2] = {0x07E07C1F,0x81F00000};
static uint32_t Mask_5p3K[2] = {0x000003FF,0xFFF00000};


uint8_t Pilot_5p3To18k[14] = {0,1,1,1,  0,0,1,0,    0,1,0,0,  1,1};
uint8_t Pilot_36k[21] = {0,1,0,1,    1,1,0,0,    1,1,0,0,    0,1,0,0,   0,1,1,1, 1};
uint8_t Pilot_128k[36] = {1,0,0,1,   0,1,1,0,  1,1,0,0,  1,1,0,0,   0,1,1,1, 1,1,1,0,    1,0,0,0,   1,0,0,0,   0,0,1,1};

uint8_t fixFreq_128K[168] = {0,1,0,1,1,1,1,0,1,0,1,0,0,0,1,1,1,0,1,1,0,1,1,0,0,1,1,1,0,0,1,1,1,0,0,1,1,1,1,0,0,1,0,0,
                             0,1,0,1,0,1,0,1,0,1,1,1,1,1,1,0,1,1,1,1,0,0,0,1,1,0,0,0,1,0,1,1,0,1,0,1,0,1,0,0,0,1,0,1,
                             1,1,0,0,0,1,1,1,0,1,1,0,0,0,1,1,0,1,0,1,0,1,0,0,0,0,1,1,0,0,1,1,0,1,1,0,1,0,1,1,1,1,1,0,
                             1,1,1,0,1,1,1,1,1,1,0,0,0,1,0,1,0,0,0,1,0,0,0,1,1,1,0,1,0,1,0,1,1,0,1,0};
uint8_t fixFreq_256K[168] = {0,0,0,0,1,1,1,0,1,0,0,1,1,0,0,0,1,1,0,0,1,0,1,0,1,0,0,0,1,1,0,1,0,0,0,0,1,1,0,0,1,1,1,1,
                             1,1,1,1,1,1,1,1,0,0,0,0,1,1,1,1,0,1,1,0,0,1,1,1,1,1,1,0,1,0,0,1,1,0,1,0,0,0,1,1,0,1,1,1,
                             1,1,1,0,0,1,1,0,1,1,0,0,1,1,1,0,0,1,0,0,1,0,1,0,0,0,1,1,1,0,1,0,1,1,0,1,1,0,1,1,0,1,0,0,
                             1,1,1,0,1,0,0,0,1,0,1,0,1,0,1,0,1,0,0,0,1,1,1,0,0,0,0,0,0,1,1,1,1,1,1,1};

uint8_t Pilot_128To256k[32] = {1,1,1,0,   1,0,0,0,  0,1,1,0,  1,1,1,1,   0,1,0,1, 0,0,0,1,    1,0,0,1, 0,0,1,0};


/* f(x)= x^32+x^7+x^6+x^2+1 */
static void S_PnCalc(uint32_t ScramblePN_InitState, uint32_t ScramblePNLen, uint32_t *ScramblePNCal)
{
	uint32_t ScramblePN_State;
	uint32_t ScramblePNCalPer;

	uint32_t ScramblePNCal_WordIndex;
	int ScramblePNCal_BitIndex;
	uint32_t D_N;
	
	ScramblePN_State = ScramblePN_InitState;
		
	ScramblePNCal_WordIndex = 0;
	ScramblePNCal_BitIndex  = 0;
	D_N                     = 0;
	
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
	}

}

/* f(x)= x^24+x^7+x^6+x^5+x^4+x^2+1 */
static void X_PnCalc(uint32_t XPN_InitState, uint32_t XPNLen, uint32_t *XPNCal)
{
	uint32_t ScramblePN_State;
	uint32_t ScramblePNCalPer;
	
	uint32_t ScramblePNCal_BitCnt;
	uint32_t ScramblePNCal_WordIndex;
	int ScramblePNCal_BitIndex;
	uint32_t D_N;
	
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
static void Y_PnCalc(uint32_t YPN_InitState, uint32_t YPNLen, uint32_t *YPNCal)
{
	uint32_t ScramblePN_State;
	uint32_t ScramblePNCalPer;
	
	uint32_t ScramblePNCal_BitCnt;
	uint32_t ScramblePNCal_WordIndex;
	int ScramblePNCal_BitIndex;
	uint32_t D_N;
	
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

int scramblePnCalc(uint32_t *Var_seq, uint32_t *TOD, uint8_t netId, uint8_t waveMode, uint32_t *ScramblePNCal)
{
	uint32_t Var_seq_63_32;
	uint32_t TOD_95_64;
	uint32_t TOD_63_32;
	uint32_t TOD_31_0;
	uint32_t NetID;

    uint32_t ScramblePN_InitState;
	uint32_t ScramblePNLen;
	
	if (Var_seq == NULL || TOD == NULL || ScramblePNCal == NULL)
	{
		return -1;
	}
	
	if (waveMode > KJ1P5_HOP_5P3K)
	{
		return -1;
	}
	
	if (waveMode == KJ1P5_FIX_128K || waveMode == KJ1P5_FIX_256K)
	{
		NetID = netId + 1;
		ScramblePN_InitState = (NetID << 24) | (NetID << 16) | (NetID << 8) | NetID;
	}
	else
	{
		Var_seq_63_32 = Var_seq[1];
		TOD_95_64     = TOD[0];
		TOD_63_32     = TOD[1];
		TOD_31_0      = TOD[2];
		ScramblePN_InitState = Var_seq_63_32 ^ TOD_95_64 ^ TOD_63_32 ^ TOD_31_0;
		if(ScramblePN_InitState == 0)
		{
			ScramblePN_InitState += 1;
		}
	}

    /* 长度根据波形模式计算 */
    if ((waveMode == KJ1P5_HOP_5P3K) || (waveMode == KJ1P5_HOP_12K)
        || (waveMode == KJ1P5_HOP_18K) || (waveMode == KJ1P5_HOP_36K)
        || (waveMode == KJ1P5_FIX_128K) || (waveMode == KJ1P5_FIX_256K))
    {
        ScramblePNLen = 4096/32;  
    }
    else if ((waveMode == ZF1P5_HOP_64K) || (waveMode == ZF1P5_HOP_128K)
        || (waveMode == ZF1P5_HOP_256K) || (waveMode == ZF1P5_HOP_512K)
        || (waveMode == ZF1P5_HOP_1024K) || (waveMode == ZF1P5_HOP_2048K)
        || (waveMode == ZF1P5_HOP_4096K))
    {
        ScramblePNLen = 65535/32;  
    }
    else if (waveMode == KJ1P5_HOP_128K) 
    {
        ScramblePNLen = 8192/32;  
    }
    else 
    {
    	LOG_MSG0("波形错误!");
        return -1;
    }
    
	S_PnCalc(ScramblePN_InitState, ScramblePNLen, ScramblePNCal);
	
	return ScramblePNLen;
}



uint8_t sendDelayCalc(uint8_t netId, uint32_t var_seq_31_0)
{
	uint8_t Var_seq_7_0; 
	uint8_t sendDelay;

	Var_seq_7_0 = var_seq_31_0 & 0xFF;
	
	sendDelay = ((Var_seq_7_0 ^ netId) % 21) * 5; /* 单位us */
	
	return sendDelay;
}


int SynPilotPnCalc_HighHop(uint32_t *Var_seq, uint32_t *TOD, uint8_t waveMode, 
						uint32_t *Syn_seq, uint32_t *Pilot_seq)
{
	uint32_t  Var_seq_23_0;
	uint32_t  Var_seq_47_24;
	uint32_t  TOD_95_72;
	uint32_t  TOD_71_48;
	uint32_t  TOD_47_24;
	uint32_t  TOD_23_0;
    
	uint32_t GoldPN_Cal[WALSH_PN_LEN];
    //uint32_t Seq_PN[WALSH_PN_LEN];

    int i, index, WalshPNIndex;
    
	Var_seq_23_0  = Var_seq[2] & MASK_BITS_24;
    Var_seq_47_24 = ((Var_seq[1] & MASK_BITS_16) << 8) | (Var_seq[2] >> 24);

    TOD_23_0  = TOD[2] & MASK_BITS_24;
    TOD_47_24 = ((TOD[1] & MASK_BITS_16) << 8) | (TOD[2] >> 24);
    TOD_71_48 = ((TOD[0] & MASK_BITS_8) << 16) | (TOD[1] >> 16);
    TOD_95_72 = TOD[0] >> 8;
	
	XPN_InitState = Var_seq_23_0 ^ TOD_95_72 ^ TOD_71_48 ^ TOD_47_24 ^ TOD_23_0;
    if(XPN_InitState == 0)
	{
		XPN_InitState += 1;
	}
        
    X_PnCalc(XPN_InitState, WALSH_PN_LEN, XPNCal);
   
    YPN_InitState = Var_seq_47_24 ^ TOD_95_72 ^ TOD_71_48 ^ TOD_47_24 ^ TOD_23_0;
    if(YPN_InitState == 0)
	{
		YPN_InitState += 1;
	}

	Y_PnCalc(YPN_InitState, WALSH_PN_LEN, YPNCal);

    if(waveMode == ZF1P5_HOP_64K) 
    {
        WalshPNIndex = 0;
    } 
    else if(waveMode == ZF1P5_HOP_128K || waveMode == KJ1P5_HOP_128K) 
    {
        WalshPNIndex = 1;
    }
    else if(waveMode == ZF1P5_HOP_256K) 
    {
        WalshPNIndex = 2;
    }
    else if(waveMode == ZF1P5_HOP_512K) 
    {
        WalshPNIndex = 3;
    }
    else if(waveMode == ZF1P5_HOP_1024K)
    {
        WalshPNIndex = 4;
    }
    else if(waveMode == ZF1P5_HOP_2048K) 
    {
        WalshPNIndex = 5;
    }
    else if(waveMode == ZF1P5_HOP_4096K)
    {
        WalshPNIndex = 6;    
    }
    else
    {
        LOG_MSG0("波形错误!");
        return -1;
    }
  

    for (i = 0; i < WALSH_PN_LEN; i++)
    {
        GoldPN_Cal[i] = XPNCal[i] ^ YPNCal[i];
        Seq_PN[i]     = GoldPN_Cal[i] ^ WalshPN_Cal[WalshPNIndex][i];
    }

    if (waveMode == KJ1P5_HOP_128K) 
    {
        for (i = 0; i < 384/32; i++)
        {
    	    Syn_seq[i]   = Seq_PN[i];
        }
    }
    else
    {
        for (i = 0; i < 576/32; i++)
        {
    	    Syn_seq[i]   = Seq_PN[i];
        }

	    index = 0;
        for (i = 576/32; i < 704/32; i++)
        {
			
    	    Pilot_seq[index++]   = Seq_PN[i];
        }
    }
    
    return 0;

}

int SynPilotPnCalc_BaseHop(uint32_t *Var_seq, uint32_t *TOD, uint8_t netId, 
											uint8_t waveMode, uint32_t *Syn_seq)
{
    uint32_t Var_seq_95_64;
    uint32_t TOD_95_64;
    uint32_t TOD_63_32;
    uint32_t TOD_31_0;
    uint32_t NetID, Net_31_0;
    uint32_t SyncPN_InitState;
    uint8_t  SyncPNCIndx_B[256];

    uint32_t GoldPN_Cal[WALSH_PN_LEN];
    uint32_t Seq_PN[WALSH_PN_LEN];

    int i, j, index, PNIndex;
    uint8_t min, val, val_idx;


    if((waveMode != KJ1P5_HOP_5P3K) && (waveMode != KJ1P5_HOP_12K) 
        && (waveMode != KJ1P5_HOP_18K) && (waveMode != KJ1P5_HOP_36K))
    {
    	LOG_MSG0("波形错误!");
        return -1;
    }
        
    Var_seq_95_64 = Var_seq[0];
    TOD_95_64     = TOD[0];
    TOD_63_32     = TOD[1];
    TOD_31_0      = TOD[2];
    NetID = netId;
    Net_31_0 = (NetID << 24) | (NetID << 16) | (NetID << 8) | NetID;

    SyncPN_InitState = Var_seq_95_64 ^ Net_31_0 ^ TOD_95_64 ^ TOD_63_32 ^ TOD_31_0;
    if(SyncPN_InitState == 0)
    {
        SyncPN_InitState += 1;
    }

    S_PnCalc(SyncPN_InitState, 36, SyncPNCal);  //  1152/32=36

    for(i = 0; i < 256; i++)  
    {
        SyncPNCIndx[i].entryNum = 0;
    }

    /* 因相同数据的下标要顺序排列，因此不能采用冒泡算法 */
    /* 设计了一种快速排序算法：将数据映射到SyncPNCIndx，并依此存储下标序号（若存在重复的情况） */
    for(i = 0; i < 36; i++)  
    {
        index = (SyncPNCal[i] >> 24) & MASK_BITS_8;
        SyncPNCIndx[index].pnIdx[SyncPNCIndx[index].entryNum] = i * 4;
        SyncPNCIndx[index].entryNum += 1;

        index = (SyncPNCal[i] >> 16) & MASK_BITS_8;
        SyncPNCIndx[index].pnIdx[SyncPNCIndx[index].entryNum] = (i * 4) + 1;
        SyncPNCIndx[index].entryNum += 1;

        index = (SyncPNCal[i] >> 8) & MASK_BITS_8;
        SyncPNCIndx[index].pnIdx[SyncPNCIndx[index].entryNum] = (i * 4) + 2;
        SyncPNCIndx[index].entryNum += 1;

        index = SyncPNCal[i] & MASK_BITS_8;
        SyncPNCIndx[index].pnIdx[SyncPNCIndx[index].entryNum] = (i * 4) + 3;
        SyncPNCIndx[index].entryNum += 1;
        
    }

    /* 将存储的结果依此串起来，得到最终排序的结果 */
    index = 0;
    for (i = 0; i < 256; i++)
    {
        for (j = 0; j < SyncPNCIndx[i].entryNum; j++)
        {
            SyncPNCIndx_B[index++] = SyncPNCIndx[i].pnIdx[j];
        }
    }

	index = 0;
    if(waveMode == KJ1P5_HOP_5P3K) 
    {
        //SyncPNMask[0] = repmat(Mask4,25,1);
#if 0
        for(i = 0; i < 25; i++)
        {
            PNIndex = SyncPNCIndx_B[i];
            SyncPNMask_5p3K[i][0] = reg_seq[PNIndex][0] ^ Mask_5p3K[0];
            SyncPNMask_5p3K[i][1] = reg_seq[PNIndex][1] ^ Mask_5p3K[1];
			Syn_seq[index++] = SyncPNMask_5p3K[i][0];
			Syn_seq[index++] = SyncPNMask_5p3K[i][1];
			
        }
#else
        for(i = 13; i < 25; i++)
        {
            PNIndex = SyncPNCIndx_B[i];
            SyncPNMask_5p3K[i][0] = reg_seq[PNIndex][0] ^ Mask_5p3K[0];
            SyncPNMask_5p3K[i][1] = reg_seq[PNIndex][1] ^ Mask_5p3K[1];
			Syn_seq[index++] = SyncPNMask_5p3K[i][0];
			Syn_seq[index++] = SyncPNMask_5p3K[i][1];
			
        }
        for(i = 0; i < 13; i++)
        {
            PNIndex = SyncPNCIndx_B[i];
            SyncPNMask_5p3K[i][0] = reg_seq[PNIndex][0] ^ Mask_5p3K[0];
            SyncPNMask_5p3K[i][1] = reg_seq[PNIndex][1] ^ Mask_5p3K[1];
			Syn_seq[index++] = SyncPNMask_5p3K[i][0];
			Syn_seq[index++] = SyncPNMask_5p3K[i][1];
			
        }
        
#endif
    }
    else if(waveMode == KJ1P5_HOP_12K) 
    {
        //SyncPNMask = repmat(Mask1,12,1);
        for(i = 0; i < 12; i++)
        {
            PNIndex = SyncPNCIndx_B[i];
            SyncPNMask_12K[i][0] = reg_seq[PNIndex][0] ^ Mask_12K[0];
            SyncPNMask_12K[i][1] = reg_seq[PNIndex][1] ^ Mask_12K[1];
			Syn_seq[index++] = SyncPNMask_12K[i][0];
			Syn_seq[index++] = SyncPNMask_12K[i][1];
        }
    }
    else if(waveMode == KJ1P5_HOP_18K) 
    {
        //SyncPNMask = repmat(Mask2,12,1);
        for(i = 0; i < 12; i++)
        {
            PNIndex = SyncPNCIndx_B[i];
            SyncPNMask_18K[i][0] = reg_seq[PNIndex][0] ^ Mask_18K[0];
            SyncPNMask_18K[i][1] = reg_seq[PNIndex][1] ^ Mask_18K[1];
			Syn_seq[index++] = SyncPNMask_18K[i][0];
			Syn_seq[index++] = SyncPNMask_18K[i][1];
        }
    }
    else if(waveMode == KJ1P5_HOP_36K) 
    {
        //SyncPNMask = repmat(Mask3,12,1);
        for(i = 0; i < 12; i++)
        {
            PNIndex = SyncPNCIndx_B[i];
            SyncPNMask_36K[i][0] = reg_seq[PNIndex][0] ^ Mask_36K[0];
            SyncPNMask_36K[i][1] = reg_seq[PNIndex][1] ^ Mask_36K[1];
			Syn_seq[index++] = SyncPNMask_36K[i][0];
			Syn_seq[index++] = SyncPNMask_36K[i][1];
        }
    }
    else
    {
        LOG_MSG0("波形错误!");
        return -1;
    }
       
    return 0;

 }                  

int make_recPara_syncBitSeq(uint32_t *Syn_seq)
{  
    uint8_t syncBits[3500] = {0};
    uint32_t data1 = 0, data2 = 0, data3 = 0, data4 = 0;
    uint32_t tmp_32 = 0;
    int i = 0,j = 0;
    uint32_t currBits = 0,sp = 0;
    uint32_t KJ1P5_Synseq_128[12] = {0};
    uint32_t Pilot_seq[48] = {0};//暂时未用，仅仅未补充参数
    uint32_t local_sync_seq[384] = {0};//暂时未用，仅仅未补充参数

    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_64K, &Syn_seq[0], Pilot_seq);
    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_128K, &Syn_seq[18], Pilot_seq);
    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_256K, &Syn_seq[36], Pilot_seq);
    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_512K, &Syn_seq[54], Pilot_seq);
    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_1024K, &Syn_seq[72], Pilot_seq);
    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_2048K, &Syn_seq[90], Pilot_seq);
    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_4096K, &Syn_seq[108], Pilot_seq);

    SynPilotPnCalc_BaseHop(Var_seq_95_0, TOD_95_0, 0,  KJ1P5_HOP_5P3K, local_sync_seq);
    SynPilotPnCalc_BaseHop(Var_seq_95_0, TOD_95_0, 0,  KJ1P5_HOP_12K, local_sync_seq);
    SynPilotPnCalc_BaseHop(Var_seq_95_0, TOD_95_0, 0,  KJ1P5_HOP_18K, local_sync_seq);
    SynPilotPnCalc_BaseHop(Var_seq_95_0, TOD_95_0, 0,  KJ1P5_HOP_36K, local_sync_seq);
#if 0 
    for(i = 0; i < 25; i++)
    {  
    	tmp_32 = SyncPNMask_5p3K[i][0];
    	for (j = 31; j >= 0; j--)
    	{ 
    	   syncBits[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
    	}
    	
    	tmp_32 = SyncPNMask_5p3K[i][1];
    	for (j = 31; j >= 20; j--)
    	{ 
    	   syncBits[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
    	}  	
    }
#else
    for(i = 13; i < 25; i++)
    {  
    	tmp_32 = SyncPNMask_5p3K[i][0];
    	for (j = 31; j >= 0; j--)
    	{ 
    	   syncBits[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
    	}
    	
    	tmp_32 = SyncPNMask_5p3K[i][1];
    	for (j = 31; j >= 20; j--)
    	{ 
    	   syncBits[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
    	}  	
    }
    for(i = 0; i < 13; i++)
    {  
    	tmp_32 = SyncPNMask_5p3K[i][0];
    	for (j = 31; j >= 0; j--)
    	{ 
    	   syncBits[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
    	}
    	
    	tmp_32 = SyncPNMask_5p3K[i][1];
    	for (j = 31; j >= 20; j--)
    	{ 
    	   syncBits[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
    	}  	
    }
    
#endif
    for(i = 0; i < 12; i++)
    {  
    	tmp_32 = SyncPNMask_12K[i][0];
    	for (j = 31; j >= 0; j--)
    	{ 
    	   syncBits[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
    	}
    	
    	tmp_32 = SyncPNMask_12K[i][1];
    	for (j = 31; j >= 20; j--)
    	{ 
    	   syncBits[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
    	}
    	
    }

    for(i = 0; i < 12; i++)
    {  
    	tmp_32 = SyncPNMask_18K[i][0];
    	for (j = 31; j >= 0; j--)
    	{ 
    	   syncBits[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
    	}
    	
    	tmp_32 = SyncPNMask_18K[i][1];
    	for (j = 31; j >= 20; j--)
    	{ 
    	   syncBits[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
    	}
    	
    }

    for(i = 0; i < 12; i++)
    {  
    	tmp_32 = SyncPNMask_36K[i][0];
    	for (j = 31; j >= 0; j--)
    	{ 
    	   syncBits[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
    	}
    	
    	tmp_32 = SyncPNMask_36K[i][1];
    	for (j = 31; j >= 20; j--)
    	{ 
    	   syncBits[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
    	}

   }
    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, KJ1P5_HOP_128K, &KJ1P5_Synseq_128[0], Pilot_seq); 
    for(i = 0; i < 12; i++)
    {  
        tmp_32 = KJ1P5_Synseq_128[i];
        for (j = 31; j >= 0; j--)
        { 
            syncBits[currBits++] = (tmp_32 >> j) & MASK_BITS_1;
        }
    }
    for(i = 0; i < 168; i++)
    {  
        syncBits[currBits++] = fixFreq_128K[i];
    }
    for(i = 0; i < 168; i++)
    {  
       syncBits[currBits++] = fixFreq_256K[i];
    }

/**/
	for ( sp = 0,i=0; sp < currBits;)
	{	 
		data1 =	(syncBits[sp    ] << 7) | (syncBits[sp + 1] << 6) |
				(syncBits[sp + 2] << 5) | (syncBits[sp + 3] << 4) |
				(syncBits[sp + 4] << 3) | (syncBits[sp + 5] << 2) |
				(syncBits[sp + 6] << 1) | (syncBits[sp + 7] << 0);
		sp = sp + 8;
		data2 =	(syncBits[sp    ] << 7) | (syncBits[sp + 1] << 6) |
				(syncBits[sp + 2] << 5) | (syncBits[sp + 3] << 4) |
				(syncBits[sp + 4] << 3) | (syncBits[sp + 5] << 2) |
				(syncBits[sp + 6] << 1) | (syncBits[sp + 7] << 0);
		sp = sp + 8;
		data3 =	(syncBits[sp    ] << 7) | (syncBits[sp + 1] << 6) |
				(syncBits[sp + 2] << 5) | (syncBits[sp + 3] << 4) |
				(syncBits[sp + 4] << 3) | (syncBits[sp + 5] << 2) |
				(syncBits[sp + 6] << 1) | (syncBits[sp + 7] << 0);
		sp = sp + 8;
		data4 =	(syncBits[sp    ] << 7) | (syncBits[sp + 1] << 6) |
				(syncBits[sp + 2] << 5) | (syncBits[sp + 3] << 4) |
				(syncBits[sp + 4] << 3) | (syncBits[sp + 5] << 2) |
				(syncBits[sp + 6] << 1) | (syncBits[sp + 7] << 0);
        sp =sp + 8;

		Syn_seq[126 + i] = (data1 << 24 ) | (data2 << 16) | (data3 << 8) | (data4 << 0);	
        i++;				 
	}
  return 0;
}



int make_recvPara_pilotBitSeq(uint32_t *Pilot_seq)
{  

    uint8_t syncBits[150] = {0};
    uint32_t data1 = 0,data2 = 0,data3 = 0,data4 = 0;
    uint32_t tmp_32;
    uint32_t i = 0,j = 0;
    uint32_t currBits = 0,sp = 0;
    uint32_t KJ1P5_Synseq_128[12] = {0};
    uint32_t Syn_seq[384] = {0};//暂时未用，仅仅未补充参数

    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_64K, Syn_seq,&Pilot_seq[0]);
    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_128K, Syn_seq,&Pilot_seq[4]);
    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_256K, Syn_seq,&Pilot_seq[8]);
    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_512K, Syn_seq,&Pilot_seq[12]);
    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_1024K, Syn_seq,&Pilot_seq[14]);
    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_2048K, Syn_seq,&Pilot_seq[16]);
    SynPilotPnCalc_HighHop(Var_seq_95_0, TOD_95_0, ZF1P5_HOP_4096K, Syn_seq,&Pilot_seq[18]);

    for(i = 0; i < 14; i++)
    {  
    	syncBits[currBits++] = Pilot_5p3To18k[i];        
    }

    for(i = 0; i < 14; i++)
    {  
    	syncBits[currBits++] = Pilot_5p3To18k[i];        
    }

    for(i = 0; i < 14; i++)
    {  
    	syncBits[currBits++] = Pilot_5p3To18k[i];        
    }

    for(i = 0; i < 21; i++)
    {  
    	syncBits[currBits++] = Pilot_36k[i];            
    }
    
    for(i = 0; i < 36; i++)
    {  
    	syncBits[currBits++] = Pilot_128k[i];            
    }
    
    for(i = 0; i < 32; i++)
    {  
    	syncBits[currBits++] = Pilot_128To256k[i];           
    }

    for(i = 0; i < 32; i++)
    {  
    	syncBits[currBits++] = Pilot_128To256k[i];           
    }
    
	for ( sp = 0,i=0; sp < currBits;)
	{	 
		data1 =	(syncBits[sp    ] << 7) | (syncBits[sp + 1] << 6) |
				(syncBits[sp + 2] << 5) | (syncBits[sp + 3] << 4) |
				(syncBits[sp + 4] << 3) | (syncBits[sp + 5] << 2) |
				(syncBits[sp + 6] << 1) | (syncBits[sp + 7] << 0);
		sp =sp+8;
		data2 =	(syncBits[sp    ] << 7 ) | (syncBits[sp + 1] << 6) |
				(syncBits[sp + 2] << 5 ) | (syncBits[sp + 3] << 4) |
				(syncBits[sp + 4] << 3 ) | (syncBits[sp + 5] << 2) |
				(syncBits[sp + 6] << 1 ) | (syncBits[sp + 7] << 0);
		sp =sp+8;
		data3 =	(syncBits[sp    ] << 7 ) | (syncBits[sp + 1] << 6) |
				(syncBits[sp + 2] << 5 ) | (syncBits[sp + 3] << 4) |
				(syncBits[sp + 4] << 3 ) | (syncBits[sp + 5] << 2) |
				(syncBits[sp + 6] << 1 ) | (syncBits[sp + 7] << 0);
		sp =sp+8;
		data4 =	(syncBits[sp    ] << 7 ) | (syncBits[sp + 1] << 6) |
				(syncBits[sp + 2] << 5 ) | (syncBits[sp + 3] << 4) |
				(syncBits[sp + 4] << 3 ) | (syncBits[sp + 5] << 2) |
				(syncBits[sp + 6] << 1 ) | (syncBits[sp + 7] << 0);
        sp =sp+8;

		Pilot_seq[20 + i] = (data1 << 24 ) | (data2 << 16 ) | (data3 << 8 ) | (data4 << 0 );	
        i++;				 
	}
    return 0;
}

int loadFixSync(int waveMode, uint32_t *fixSync)
{
    uint8_t syncBits[200] = {0};
    uint32_t data1 = 0,data2 = 0,data3 = 0,data4 = 0;
    uint32_t i = 0;
    uint32_t currBits = 0,sp = 0;

    if(waveMode == KJ1P5_FIX_128K)
    {
         for(i = 0; i < 168; i++)
        {  
            syncBits[currBits++] = fixFreq_128K[i];
        }
    }
    else if(waveMode == KJ1P5_FIX_256K)
    {
        for(i = 0; i < 168; i++)
        {  
           syncBits[currBits++] = fixFreq_256K[i];
        }

    }
    else
    {
        return -1;
    }
    
	for ( sp = 0,i=0; sp < currBits;)
	{	 
		data1 =	(syncBits[sp    ] << 7) | (syncBits[sp + 1] << 6) |
				(syncBits[sp + 2] << 5) | (syncBits[sp + 3] << 4) |
				(syncBits[sp + 4] << 3) | (syncBits[sp + 5] << 2) |
				(syncBits[sp + 6] << 1) | (syncBits[sp + 7] << 0);
		sp =sp+8;
		data2 =	(syncBits[sp    ] << 7 ) | (syncBits[sp + 1] << 6) |
				(syncBits[sp + 2] << 5 ) | (syncBits[sp + 3] << 4) |
				(syncBits[sp + 4] << 3 ) | (syncBits[sp + 5] << 2) |
				(syncBits[sp + 6] << 1 ) | (syncBits[sp + 7] << 0);
		sp =sp+8;
		data3 =	(syncBits[sp    ] << 7 ) | (syncBits[sp + 1] << 6) |
				(syncBits[sp + 2] << 5 ) | (syncBits[sp + 3] << 4) |
				(syncBits[sp + 4] << 3 ) | (syncBits[sp + 5] << 2) |
				(syncBits[sp + 6] << 1 ) | (syncBits[sp + 7] << 0);
		sp =sp+8;
		data4 =	(syncBits[sp    ] << 7 ) | (syncBits[sp + 1] << 6) |
				(syncBits[sp + 2] << 5 ) | (syncBits[sp + 3] << 4) |
				(syncBits[sp + 4] << 3 ) | (syncBits[sp + 5] << 2) |
				(syncBits[sp + 6] << 1 ) | (syncBits[sp + 7] << 0);
        sp =sp+8;

		fixSync[i] = (data1 << 24 ) | (data2 << 16 ) | (data3 << 8 ) | (data4 << 0 );	
        i++;				 
	}



}
int loadFixPilot(uint32_t *fixPilot)
{
    uint8_t syncBits[50] = {0};
    uint32_t data1 = 0,data2 = 0,data3 = 0,data4 = 0;
    uint32_t i = 0;
    uint32_t currBits = 0,sp = 0;

    for(i = 0; i < 32; i++)
    {  
    	syncBits[currBits++] = Pilot_128To256k[i];           
    }
    
	data1 =	(syncBits[sp    ] << 7) | (syncBits[sp + 1] << 6) |
			(syncBits[sp + 2] << 5) | (syncBits[sp + 3] << 4) |
			(syncBits[sp + 4] << 3) | (syncBits[sp + 5] << 2) |
			(syncBits[sp + 6] << 1) | (syncBits[sp + 7] << 0);
	sp =sp+8;
	data2 =	(syncBits[sp    ] << 7 ) | (syncBits[sp + 1] << 6) |
			(syncBits[sp + 2] << 5 ) | (syncBits[sp + 3] << 4) |
			(syncBits[sp + 4] << 3 ) | (syncBits[sp + 5] << 2) |
			(syncBits[sp + 6] << 1 ) | (syncBits[sp + 7] << 0);
	sp =sp+8;
	data3 =	(syncBits[sp    ] << 7 ) | (syncBits[sp + 1] << 6) |
			(syncBits[sp + 2] << 5 ) | (syncBits[sp + 3] << 4) |
			(syncBits[sp + 4] << 3 ) | (syncBits[sp + 5] << 2) |
			(syncBits[sp + 6] << 1 ) | (syncBits[sp + 7] << 0);
	sp =sp+8;
	data4 =	(syncBits[sp    ] << 7 ) | (syncBits[sp + 1] << 6) |
			(syncBits[sp + 2] << 5 ) | (syncBits[sp + 3] << 4) |
			(syncBits[sp + 4] << 3 ) | (syncBits[sp + 5] << 2) |
			(syncBits[sp + 6] << 1 ) | (syncBits[sp + 7] << 0);
    sp =sp+8;

	fixPilot[i] = (data1 << 24 ) | (data2 << 16 ) | (data3 << 8 ) | (data4 << 0 );	

}



int overTurn32Bit(uint32_t *data,uint32_t len)
{
    int  i = 0, j = 0, sp = 0;
    uint32_t data_8 = 0,data_16 = 0,data_24 = 0,data_32 = 0;
    uint32_t tmp_32 = 0,result = 0;
    uint8_t tmp_bit[32] = {0};

    for (i = 0;i < len; i++)
    {
        tmp_32 = data[i];
        for(j = 0; j < 32;j++)
        {
            tmp_bit[j] = (tmp_32 >> j) & MASK_BITS_1;
        }

        for ( sp = 0; sp < 32;)
        {    
            data_8 = (tmp_bit[sp    ] << 7) | (tmp_bit[sp + 1] << 6) |
                     (tmp_bit[sp + 2] << 5) | (tmp_bit[sp + 3] << 4) |
                     (tmp_bit[sp + 4] << 3) | (tmp_bit[sp + 5] << 2) |
                     (tmp_bit[sp + 6] << 1) | (tmp_bit[sp + 7] << 0);
            sp =sp+8;
            data_16 = (tmp_bit[sp    ] << 7 ) | (tmp_bit[sp + 1] << 6) |
                      (tmp_bit[sp + 2] << 5 ) | (tmp_bit[sp + 3] << 4) |
                      (tmp_bit[sp + 4] << 3 ) | (tmp_bit[sp + 5] << 2) |
                      (tmp_bit[sp + 6] << 1 ) | (tmp_bit[sp + 7] << 0);
            sp =sp+8;
            data_24 = (tmp_bit[sp    ] << 7 ) | (tmp_bit[sp + 1] << 6) |
                      (tmp_bit[sp + 2] << 5 ) | (tmp_bit[sp + 3] << 4) |
                      (tmp_bit[sp + 4] << 3 ) | (tmp_bit[sp + 5] << 2) |
                      (tmp_bit[sp + 6] << 1 ) | (tmp_bit[sp + 7] << 0);
            sp =sp+8;
            data_32 = (tmp_bit[sp    ] << 7 ) | (tmp_bit[sp + 1] << 6) |
                      (tmp_bit[sp + 2] << 5 ) | (tmp_bit[sp + 3] << 4) |
                      (tmp_bit[sp + 4] << 3 ) | (tmp_bit[sp + 5] << 2) |
                      (tmp_bit[sp + 6] << 1 ) | (tmp_bit[sp + 7] << 0);
            sp =sp+8;

            result= (data_8 << 24 ) | (data_16 << 16 ) | (data_24 << 8 ) | (data_32 << 0 );                   
        } 
        data[i] = result;        
    }
}


int test_make()
{
    int i;
    uint32_t Pilot_seq[100] = {0},Syn_seq[500] = {0};
    make_recvPara_pilotBitSeq(Pilot_seq);
    make_recPara_syncBitSeq(Syn_seq);

    printf("\nPilot_seq\n  ");
    for(i = 0; i < 100; i++)
    {
        printf("%x  ",Pilot_seq[i]);
    }
    printf("\nSyn_seq\n  ");
    for(i = 0; i < 500;i++)
    {
        printf("%x  ",Syn_seq[i]);
    }
    overTurn32Bit(Pilot_seq,100);
    overTurn32Bit(Syn_seq,500);
    printf("\nPilot_seq\n  ");
    for(i = 0; i < 100; i++)
    {
        printf("%x  ",Pilot_seq[i]);
    }
    printf("\nSyn_seq\n  ");
    for(i = 0; i < 500; i++)
    {
        printf("%x  ",Syn_seq[i]);
    }
}

