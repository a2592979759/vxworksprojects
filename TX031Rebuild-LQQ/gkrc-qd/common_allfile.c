#include "common_allfile.h"
#include "stdlib.h"
#include "stdio.h"

unsigned short g_uw_zhuojian_switch = 0;
unsigned short sync_bit_speed_8[SYNCBITNUMBER_8]     = {1,1,0,1,0,0,0,1,1,0,0,1,0,1,1,0,0,1,1,1,0,1,0,1,1,0,0,1,0,0,1,0,1,1,1,1,1,0,1,0,1,1,1,0,0,1,1,1,1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,1,1,0,1,0,1,1,1,0,1,0,0,1,1,0,1,1,0,1,0,0,0,1,0,0,1,0,1,1,1,1,0,0,1,1,0,1,1,1,1,1,1,0,0,1,0,1,0,1,0,0,1,0,1,1,0,0,1,0,0,0,0,0,1,0,0,0,1,0,1,0,0,0,1,1,0,1,1,1,1,1,0,0,0,0,1,0,0,0,1,0,0,1,1,0,0,0,1,0,1,0,1,1,0,1,0,1,1,0,0,1,1,0,0,1,0,1,1,0,1,1,1,0,0,1,1,1,1,0,1,1,1,1,0,1,0,1,1,1,1,1,1,0,0,0,0,0,0,0,1,1,0,0,1,0,0,1,1,0,1,1,0,0,1,0,0,0,1,1,0,0,1,0,1,0,0,0,0,0,0,1,0,1,1,1,1,0,0,1,1,1,0,0,1,0,1,1,1,1,0,0,0,0,1,1,0,0,1,0,0,1,0,1,0,0,1,1,1,1,0,0,1,0,1,1,0,1,0,1,1,0,1,1,0,1,1,1,1,0,0,1,0,1,1,1,0,0,1,0,1,0,1,0,1,1,1,0,0,1,1,0,1,1,0,1,0,0,1,1,0};
unsigned short sync_bit_speed_9[SYNCBITNUMBER_9]     = {1,0,1,0,1,0,1,1,1,0,0,1,0,0,0,1,0,1,0,0,1,1,0,0,0,1,0,1,0,1,0,0,0,1,1,1,1,1,1,1,1,0,0,1,1,0,1,0,0,0,0,1,0,1,0,1,0,1,1,1,1,1,1,0,0,1,0,0,0,1,0,1,1,1,0,0,1,0,0,0,0,1,1,0,0,0,1,1,0,0,1,1,1,0,0,1,0,0,0,1,1,1,0,0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,0,1,1,0,0,1,0,0,0,0,1,1,0,1,1,0,1,0,0,0,1,1,1,1,1,0,0,0,0,1,0,1,0,0,1,0,1,0,1,0,1,0,1,0,0,0,1,0,0,1,1,0,1,1,0,1,0,0,1,1,0,1,1,0,0,0,0,1,0,1,1,1,0,1,1,0,0,0,1,1,0,0,1,1,0,0,1,1,1,1,0,1,1,0,1,1,0,1,1,0,1,1,1,1,0,1,0,1,1,0,0,1,0,0,1,0,0,0,1,1,1,0,1,0,1,1,0,1,1,1,0,0,1,0,0,1,0,1,1,1,0,1,0,1,1,0,1,1,0,0,1,0,0,0,1,1,0,1,1,0,0,0,1,0,1,0,0,1,1,0,1,0,1,1,1,1,1,0,1,1,1,0,0,0,0,0,0,1,1,0,1,1,1,1,1,0,1,0,0,1,0,0,0,1,1,1,1,1,1,0,1,1,0,0,1,0,1};
unsigned short sync_bit_speed_16[SYNCBITNUMBER_16]   = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,0,0,1,0,0,1,1,0,0,1,0,1,0,0,0,1,1,0,1,1,1,1,0,1,0,0,1,1,1,1,0,1,0,0,1,0,0,1,1,1,0,0,1,1,1,1,1,1,1,0,0,0,1,1,0,0,1,1,1,1,1,0,1,1,0,0,0,1,0,1,1,1,1,0,0,1,0,1,1,1,1,0,0,0,1,1,0,1,1,0,0,1,0,1,0,1};
unsigned short sync_bit_speed_14[SYNCBITNUMBER_14]   = {0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,1,0,1,0,1,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,1,1,0,1,0,1,1,0,0,1,1,0,1,0,1,1,1,0,0,0,0,0,0,0,0,0,0,1,1,0,1,0,1,0,1,0,1,1,1,0,0,0,1,0,0,1,0,0,0,1,0,1,1,0,1,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,1,1,1,1,1,1,0,0,1,0,1,0,0,1,0,1,1,1,1,0,1,0,0,1,0,0,0,1,1,1,0,0,1,1,1,0,1,0,0,1,0,0,0,1,0,0,1,0,0,0,1,0,1,1,1,1,1,1,1,1,1,0,0,1,0,1,1,0,1,0,0,1,1,0,0,0,0,1,0,1,0,0,1,0,1,1,1,1,1,0,0,1,1,1,1,0,1,0,0,0,1,1,0,1,1,0,0,0,1,1,0,1,0,1,1,0,0,1,1,1,0,0,1,0,0,1,1,1,1,0,1,1,1,1,1,0,0,0,0,1,1,0,1,0,1,0,1,1,1,0,1,0,0,1,0,0,0,1,0,1,0,1,1,1,1,1,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,1,0,1,0,1,1,1,0,1,0,1,0,1,1,0,1,1,0,1,1,1,0,0,0,0,0,1,1,1,1,1,1,0,1,0,1,1,1,0,0,1,0,0,1,0,0,1,1,0,0,1,1,0,0,1,0,1,0,0,1,0};

unsigned short pilot_bit_speed_8[PILOTBITNUMBER_8]   = {1,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,1,0,1,1,1,1,1,1,1,1,0,0,1,1,0,1,0,0,0,0,0,0,0,1,1,1,0,0,1,1,1};
unsigned short pilot_bit_speed_9[PILOTBITNUMBER_9]   = {0,1,0,1,1,0,0,1,0,0,1,0,1,1,0,1,1,1,1,1,1,0,0,0,0,0,1,1,1,1,0,0,0,1,0,1,1,1,0,1,0,0,1,1,0,1,0,0};
unsigned short pilot_bit_speed_16[PILOTBITNUMBER_16] = {0};
unsigned short pilot_bit_speed_14[PILOTBITNUMBER_14] = {1,0,0,1,0,1,1,0,1,1,0,0,1,1,0,0,0,1,1,1,1,1,1,0,1,0,0,0,1,0,0,0,0,0,1,1};                

/* @author  	 :lqq
 * @time    	 :2024-9-24
 * @function	 :pn和pilot固定数据拼接
 * @arg			 :形参说明如下
 * syncOrPilotArr:最终拼接完成PN or Pilot数组
 * BitArr		 :PN or Pilot数组(0,1序列且Bit低下标 == 32bit的低位)
 * BitLen		 :BitArr的序列长度
 * BitStartPos	 :在pn序列中的bit起始位置(前档pn之和)
 * @version      :V1.2
 * @全拼接验证完成:2024-9-26 14:41:07
 * */
void syncOrPilotConnect(unsigned int *syncOrPilotArr,unsigned short *BitArr,unsigned int BitLen,unsigned int BitStartPos)
{
	unsigned int i = 0,j = 0;
	unsigned int bitSendTotalArr[384] = {0};										
	unsigned int syncOrPioltLen		  = 0;
	unsigned int occupyNum_32bit      = 0;
	unsigned int BitLenReal			  = 0;
	unsigned int occupyOverBitNum     = BitStartPos%32; 	
	occupyOverBitNum = 32 - occupyOverBitNum;	
	syncOrPioltLen	= GETLENVAL((BitLen+BitStartPos),32);
	BitLenReal 	 	= GETLENVAL(BitLen,32);
	occupyNum_32bit = GETLENVAL(BitStartPos,32);
	if(syncOrPioltLen > 512)																
	{
		printf("arrary length out of range\n");
		return ;
	}
	if((occupyOverBitNum % 32) != 0)
	{
		if(occupyOverBitNum < BitLen)
		{
			for(i = 0;i < occupyOverBitNum;i++)
			{
				bitSendTotalArr[0] += ((BitArr[i] & 0x01) << (i+32-occupyOverBitNum));				//Bit低下标 == 32bit的低位
			}
			for(i = occupyOverBitNum;i < BitLen;i++)
			{
				j = ((i - occupyOverBitNum)/32 + 1);
				bitSendTotalArr[j] += ((BitArr[i] & 0x01) << ((i - occupyOverBitNum)%32));
			}
		}
		else
		{
			for(i = 0;i < BitLen;i++)
			{
				bitSendTotalArr[0] += ((BitArr[i] & 0x01) << (i+32-occupyOverBitNum));		
			}
		}
		syncOrPilotArr[occupyNum_32bit-1] = syncOrPilotArr[occupyNum_32bit-1] | bitSendTotalArr[0];
		for(i = 0;i < BitLenReal;i++)
		{
			syncOrPilotArr[occupyNum_32bit+i] = syncOrPilotArr[occupyNum_32bit+i] | bitSendTotalArr[i+1];
		}
	}
	else
	{
		for(i = 0;i < BitLen;i++)
		{
			j = (i/32);
			bitSendTotalArr[j] += (BitArr[i] & 0x01) << (i%32);
		}
		for(i = 0;i < BitLenReal;i++)
		{
			syncOrPilotArr[occupyNum_32bit+i] = bitSendTotalArr[i];
		}
	}	
}
