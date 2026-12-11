#include "stdlib.h"
#include "stdio.h"
#include "test.h"
unsigned short g_uw_zhuojian_switch = 0;
unsigned short sync_bit_speed_8[SYNCBITNUMBER_8]     = {1,1,0,1,0,0,0,1,1,0,0,1,0,1,1,0,0,1,1,1,0,1,0,1,1,0,0,1,0,0,1,0,1,1,1,1,1,0,1,0,1,1,1,0,0,1,1,1,1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,1,1,0,1,0,1,1,1,0,1,0,0,1,1,0,1,1,0,1,0,0,0,1,0,0,1,0,1,1,1,1,0,0,1,1,0,1,1,1,1,1,1,0,0,1,0,1,0,1,0,0,1,0,1,1,0,0,1,0,0,0,0,0,1,0,0,0,1,0,1,0,0,0,1,1,0,1,1,1,1,1,0,0,0,0,1,0,0,0,1,0,0,1,1,0,0,0,1,0,1,0,1,1,0,1,0,1,1,0,0,1,1,0,0,1,0,1,1,0,1,1,1,0,0,1,1,1,1,0,1,1,1,1,0,1,0,1,1,1,1,1,1,0,0,0,0,0,0,0,1,1,0,0,1,0,0,1,1,0,1,1,0,0,1,0,0,0,1,1,0,0,1,0,1,0,0,0,0,0,0,1,0,1,1,1,1,0,0,1,1,1,0,0,1,0,1,1,1,1,0,0,0,0,1,1,0,0,1,0,0,1,0,1,0,0,1,1,1,1,0,0,1,0,1,1,0,1,0,1,1,0,1,1,0,1,1,1,1,0,0,1,0,1,1,1,0,0,1,0,1,0,1,0,1,1,1,0,0,1,1,0,1,1,0,1,0,0,1,1,0};
unsigned short sync_bit_speed_9[SYNCBITNUMBER_9]     = {1,0,1,0,1,0,1,1,1,0,0,1,0,0,0,1,0,1,0,0,1,1,0,0,0,1,0,1,0,1,0,0,0,1,1,1,1,1,1,1,1,0,0,1,1,0,1,0,0,0,0,1,0,1,0,1,0,1,1,1,1,1,1,0,0,1,0,0,0,1,0,1,1,1,0,0,1,0,0,0,0,1,1,0,0,0,1,1,0,0,1,1,1,0,0,1,0,0,0,1,1,1,0,0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,0,1,1,0,0,1,0,0,0,0,1,1,0,1,1,0,1,0,0,0,1,1,1,1,1,0,0,0,0,1,0,1,0,0,1,0,1,0,1,0,1,0,1,0,0,0,1,0,0,1,1,0,1,1,0,1,0,0,1,1,0,1,1,0,0,0,0,1,0,1,1,1,0,1,1,0,0,0,1,1,0,0,1,1,0,0,1,1,1,1,0,1,1,0,1,1,0,1,1,0,1,1,1,1,0,1,0,1,1,0,0,1,0,0,1,0,0,0,1,1,1,0,1,0,1,1,0,1,1,1,0,0,1,0,0,1,0,1,1,1,0,1,0,1,1,0,1,1,0,0,1,0,0,0,1,1,0,1,1,0,0,0,1,0,1,0,0,1,1,0,1,0,1,1,1,1,1,0,1,1,1,0,0,0,0,0,0,1,1,0,1,1,1,1,1,0,1,0,0,1,0,0,0,1,1,1,1,1,1,0,1,1,0,0,1,0,1};
unsigned short sync_bit_speed_16[SYNCBITNUMBER_16]   = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,0,0,1,0,0,1,1,0,0,1,0,1,0,0,0,1,1,0,1,1,1,1,0,1,0,0,1,1,1,1,0,1,0,0,1,0,0,1,1,1,0,0,1,1,1,1,1,1,1,0,0,0,1,1,0,0,1,1,1,1,1,0,1,1,0,0,0,1,0,1,1,1,1,0,0,1,0,1,1,1,1,0,0,0,1,1,0,1,1,0,0,1,0,1,0,1};
unsigned short sync_bit_speed_14[SYNCBITNUMBER_14]   = {0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,1,0,1,0,1,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,1,1,0,1,0,1,1,0,0,1,1,0,1,0,1,1,1,0,0,0,0,0,0,0,0,0,0,1,1,0,1,0,1,0,1,0,1,1,1,0,0,0,1,0,0,1,0,0,0,1,0,1,1,0,1,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,1,1,1,1,1,1,0,0,1,0,1,0,0,1,0,1,1,1,1,0,1,0,0,1,0,0,0,1,1,1,0,0,1,1,1,0,1,0,0,1,0,0,0,1,0,0,1,0,0,0,1,0,1,1,1,1,1,1,1,1,1,0,0,1,0,1,1,0,1,0,0,1,1,0,0,0,0,1,0,1,0,0,1,0,1,1,1,1,1,0,0,1,1,1,1,0,1,0,0,0,1,1,0,1,1,0,0,0,1,1,0,1,0,1,1,0,0,1,1,1,0,0,1,0,0,1,1,1,1,0,1,1,1,1,1,0,0,0,0,1,1,0,1,0,1,0,1,1,1,0,1,0,0,1,0,0,0,1,0,1,0,1,1,1,1,1,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,1,0,1,0,1,1,1,0,1,0,1,0,1,1,0,1,1,0,1,1,1,0,0,0,0,0,1,1,1,1,1,1,0,1,0,1,1,1,0,0,1,0,0,1,0,0,1,1,0,0,1,1,0,0,1,0,1,0,0,1,0};

unsigned short pilot_bit_speed_8[PILOTBITNUMBER_8]   = {1,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,1,0,1,1,1,1,1,1,1,1,0,0,1,1,0,1,0,0,0,0,0,0,0,1,1,1,0,0,1,1,1};
unsigned short pilot_bit_speed_9[PILOTBITNUMBER_9]   = {0,1,0,1,1,0,0,1,0,0,1,0,1,1,0,1,1,1,1,1,1,0,0,0,0,0,1,1,1,1,0,0,0,1,0,1,1,1,0,1,0,0,1,1,0,1,0,0};
unsigned short pilot_bit_speed_16[PILOTBITNUMBER_16] = {0};
unsigned short pilot_bit_speed_14[PILOTBITNUMBER_14] = {1,0,0,1,0,1,1,0,1,1,0,0,1,1,0,0,0,1,1,1,1,1,1,0,1,0,0,0,1,0,0,0,0,0,1,1};                
unsigned int PN_syncBitSeq[] = {0xA0787878,0x269BF091,0xD485A8F1,0xBF3010AA,0xD53ED519,0x95570DE2,0x9CAE8DD8,0xEF89C95C,0xFF5867A6,0x5B59F8B4,0xB927101D,0x42E1BA96,0x7C844000,0xF85A6C79,0x215E54B5,0x17B554B7,0xDD395EEE,0xE096EC15,0x50888888,0xD66B0061,0x24755801,0x4FC0E05A,0x25CE25E9,0x65A7FD12,0x6C5E7D28,0x1F7939AC,0x0FA89756,0xABA90844,0x49D7E0ED,0xB2114A66,0x8C74B0F0,0x08AA9C89,0xD1AEA445,0xE745A447,0x2DC9AE1E,0x10661CE5,0x6CB4B4B4,0xEA573C5D,0x1849643D,0x73FCDC66,0x19F219D5,0x599BC12E,0x50624114,0x23450590,0x3394AB6A,0x97953478,0x75EBDCD1,0x8E2D765A,0xB0488CCC,0x3496A0B5,0xED929879,0xDB79987B,0x11F59222,0x2C5A20D9,0x9C444444,0x1AA7CCAD,0xE8B994CD,0x830C2C96,0xE902E925,0xA96B31DE,0xA092B1E4,0xD3B5F560,0xC3645B9A,0x6765C488,0x851B2C21,0x7EDD86AA,0x40B87C3C,0xC4665045,0x1D626889,0x2B89688B,0xE10562D2,0xDCAAD029,0x0AD2D2D2,0x8C315A3B,0x7E2F025B,0x159ABA00,0x7F947FB3,0x3FFDA748,0x36042772,0x452363F6,0x55F2CD0C,0xF1F3521E,0x138DBAB7,0xE84B103C,0xD62EEAAA,0x52F0C6D3,0x8BF4FE1F,0xBD1FFE1D,0x7793F444,0x4A3C46BF,0xEF81AC5F,0xF0F4129B,0x8663A997,0x3176CECF,0xD5C0CB51,0x38803A26,0x17DD6B8A,0x1785A833,0x324126A3,0xEF6064C4,0xA63B0AF7,0x490BCE14,0xFF871C06,0xFB47B424,0x373C3989,0x64FC55E8,0xAABA9F2E,0x25DA719E,0x565BD02E,0x0965B89B,0x1391F977,0x959CD94D,0x6D8C349A,0x9067EA0D,0xC4DBD4B3,0x0A50F482,0xE3192A17,0x91AAEF77,0xFFA13D50,0xD2F607EE,0x234454A1,0xBFB1054E,0x9D606D6D,0x446064AC,0x7C72F3F4,0x3FC3A07F,0x2D7DE4F0,0x3E770B26,0x4A535B77,0xBC739DDB,0xB71E2F50,0x58A16227,0xA1DDB5B7,0xDC0B2588,0x478834DA,0x7430A477,0x116B70D7,0xEDA1EAE4,0x2E60200D,0x8ACD2689,0xFA7884FD,0xD7203E5A,0xB4FC971C,0x91DF255D,0x82BB2396,0xBC37C4ED,0x5E45CE84,0x9D83A561,0xFC0F3B35,0x2D26E549,0xB111CE8C,0xD93DB7D7,0x2885D2FA,0x8F6319A6,0xBAD04C62,0xB98574B1,0x9C4984FE,0x3D11DB82,0x4ABF77CC,0xFFADAAB9,0xDE4F0270,0x704D9D2B,0xCA48B3E7,0xC5DDB4AA,0xE2F5F438,0x19DD84B1,0x24A7758A,0x72588AE2,0x8342523F,0xF5B88878,0x48CD7743,0x1EAE4EE9,0x02FF2126,0x2D9752E6,0x744FD8A3,0x03E55058,0x068E32B2,0x7D2821CF,0x8C1F70B2,0x34A53448,0x0BD8C622,0x848E1AF5,0x8A0A1623,0x8A1DC4A4,0xAC3F4DA0,0x8B87034D,0x8F430A58,0x411748F2,0xC125E12E,0x6D1E0200,0x58ACD397,0xAFB877B0,0x328DFBE5,0x3E310970,0x90B582A8,0x4BB08DE0,0x463DCAA5,0xE5150C27,0x165C7C8F,0x3B2495F4,0x4C5F6A1A,0xFD4DD3C7,0x0DA70B98,0xB0F370A3,0xFED04168,0xE2073EA5,0xAC6F6CE1,0xF7AFA6AC,0x0405A847,0x890FCA8C,0x15088888,0x1D66B006,0xA2475580,0x94FC0E05,0x225CE25E,0x865A7FD1,0xC6C5E7D2,0x61F7939A,0x40FA8975,0xDABA9084,0x649D7E0E,0xAB2114A6,0x9CE6DC57,0x8F7EAA27,0x6E3A2AD1,0x7D6CC2AC,0xAB88A3F7,0x15319705,0xF0FFF30B,0x7EC597E6,0xB5C52736,0x7155172D,0x00000FE0};
/* @author  	 :lqq
 * @time    	 :2024-9-24
 * @function	 :pn和pilot固定数据拼接
 * @arg			 :形参说明如下
 * syncOrPilotArr:最终拼接完成PN or Pilot数组
 * BitArr		 :PN or Pilot数组(0,1序列且Bit低下标 == 32bit的低位)
 * BitLen		 :BitArr的序列长度
 * BitStartPos	 :在pn序列中的bit起始位置(前档pn之和)
 * @version      :V1.3
 * @bug			 :在意图中不能实现覆盖拼接(拼接前值保证是0即可)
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
/*2024-9-20 14档接收各跳符号数与接收各跳周期数的计算*/
#define RECVBITNUMPRINT	1
#define TOTALHOPNUM    90U
#define SYNCHEADNUM    20U
#define DATAHOPNUM     70U
#define SYNCHEADELEM   184U
#define DATAHOPELEM    184U
int g_32_randomNum_arr[TOTALHOPNUM] 	   = {0};   			//前20用于同步头,后70用于数据跳
int g_32_randomNumAdjust_arr[TOTALHOPNUM]  = {0};	
unsigned int headTailFlag[TOTALHOPNUM] 	   = {0};				//前跳为0(+2L)，后跳为1(-2L);
unsigned int recvBitNum[TOTALHOPNUM]  	   = {0};
unsigned int recvPeriodNum[TOTALHOPNUM]    = {0};
unsigned int randomSyncHeadU0			   =   0;
unsigned int randomDataHopU0			   =   0;
unsigned int bitNumberSwitch = 0;
unsigned int bitNumberRandSwitch = 0;
unsigned int headTailFlagTest[TOTALHOPNUM] = {0,0,1,1,1,0,1,1,0,0,0,1,0,1,0,1,0,0,1,1,1,1,0,0,0,1,0,1,0,1,0,0,0,1,1,0,1,1,1,1,0,1,1,0,1,0,0,1,1,1,0,1,1,0,0,0,1,0,1,0,1,0,1,1,1,0,0,0,1,0,1,1,1,0,0,0,1,0,1,1,1,0,0,0,1,0,1,0,0,0};
unsigned int recvBitNumTest[TOTALHOPNUM]   = {152,200,104,128,216,152,120,192,264,112,152,232,240,256,176,168,248,136,216,216,152,224,152,192,200,104,168,168,104,160,168,256,256,176,240,200,128,216,120,168,264,112,136,208,128,112,152,256,264,208,160,208,256,128,120,200,112,192,216,224,264,176,160,168,144,224,144,136,200,208,192,224,144,144,152,240,216,112,232,160,176,248,160,208,200,216,248,232,240,104};
void recvBitAndPeriodNum()
{
	/*1、预设每跳的前后跳标识*/
	for(int i = 0;i < SYNCHEADNUM;i++)
	{
		if(i % 2 == 0)				//同步头偶数跳为前跳，奇数跳为后跳
		{
			headTailFlag[i] = 0;
		}
		else
		{
			headTailFlag[i] = 1;
		}	
	}
	for(int i = SYNCHEADNUM;i < TOTALHOPNUM;i++)
	{
		if(i % 2 == 0)				//数据跳偶数跳为后跳，奇数跳为前跳
		{
			headTailFlag[i] = 1;
		}
		else
		{
			headTailFlag[i] = 0;
		}	
	}
	/*2、设好随机数种子，计算出随机L取值区间为[-40,+40],并同步计算出2L*/
//	srand(time(NULL));
	srand(0x07E70001);
	for(int i = 0;i < TOTALHOPNUM;i++)
	{
		g_32_randomNum_arr[i]       = rand() % 81;
		g_32_randomNumAdjust_arr[i] = g_32_randomNum_arr[i] - 40;				
		g_32_randomNumAdjust_arr[i]*= 2;	
	}
	/*3、依据[31]的前后跳标识计算[30:0]的接收bit数(实际),数据结构中的接收bit数应该为两者拼接*/
	if(bitNumberRandSwitch == 1)
	{
		for(int i = 0;i < SYNCHEADNUM;i++)
		{
			if(headTailFlag[i] == 0)													//确保下标0为0
			{
				recvBitNum[i] = SYNCHEADELEM + g_32_randomNumAdjust_arr[i];				//前一跳和后一跳为同一组
			}
			else
			{
				recvBitNum[i] = SYNCHEADELEM - g_32_randomNumAdjust_arr[i-1];
			}
		}
		for(int i = SYNCHEADNUM;i < TOTALHOPNUM;i++)
		{
			if(headTailFlag[i] == 1)												    //确保下标0为1
			{
				recvBitNum[i] = DATAHOPELEM + g_32_randomNumAdjust_arr[i];
			}
			else
			{
				recvBitNum[i] = DATAHOPELEM - g_32_randomNumAdjust_arr[i-1];
			}
		}
	}
	else
	{
		for(int i = 0;i < TOTALHOPNUM;i++)
		{
			headTailFlag[i] = headTailFlagTest[i];
			recvBitNum[i]   = recvBitNumTest[i];
		}
	}
	/*4、依据接收各跳bit数计算接收各跳周期数*/
	for(int i = 0;i < SYNCHEADNUM;i++)
	{
		recvPeriodNum[i] = (40 + (recvBitNum[i]) * 2.5)*102.4 + randomSyncHeadU0;
	}
	for(int i = SYNCHEADNUM;i < TOTALHOPNUM;i++)
	{
		recvPeriodNum[i] = (40 + (recvBitNum[i] ) * 2.5)*102.4 + randomDataHopU0;
	}
	/*5、将预设每跳的前后跳标识与接收bit数(实际)按[31]与[30:0]进行拼接*/
	/*6、打印查看,数据验证*/
#if RECVBITNUMPRINT
	if(bitNumberSwitch > 0)
	{
		for(int i = 0;i < TOTALHOPNUM;)
		{
			printf("randomNum:%d %d %d %d %d\n",g_32_randomNumAdjust_arr[i+0],g_32_randomNumAdjust_arr[i+1],g_32_randomNumAdjust_arr[i+2],g_32_randomNumAdjust_arr[i+3],g_32_randomNumAdjust_arr[i+4]);
			printf("recvBitNum:%d %d %d %d %d\n",recvBitNum[i+0],recvBitNum[i+1],recvBitNum[i+2],recvBitNum[i+3],recvBitNum[i+4]);
			printf("recvPeriodNum:%d %d %d %d %d\n",recvPeriodNum[i+0],recvPeriodNum[i+1],recvPeriodNum[i+2],recvPeriodNum[i+3],recvPeriodNum[i+4]);
			if(i % 5 == 0)
			{
				printf("*****\n");
			}
			i += 5;
		}
		bitNumberSwitch--;
	}
#endif
	return;
}

/*依据14档的bit数目计算总的14档pn*/
#define MAXBITNUMBER   264U
#define PNBITHEADMAX   (SYNCHEADNUM * MAXBITNUMBER)
unsigned short PN_bit_head[PNBITHEADMAX] = {0};			

void totalPNSpeed14()
{
	unsigned int check_PN_bit_cnt[SYNCHEADNUM] = {0};
	for(int i = 0;i < SYNCHEADNUM;i++)
	{
		if(headTailFlag[i] == 0)							//前跳
		{
			for(int j = 0;j < recvBitNum[i];j++)
			{
				PN_bit_head[i*MAXBITNUMBER+j] = sync_bit_speed_14[j];
			}
			for(int j = recvBitNum[i];j < MAXBITNUMBER;j++)
			{
				PN_bit_head[i*MAXBITNUMBER+j] = 0;
			}
		}
		else
		{
			for(int j = 0;j < recvBitNum[i];j++)
			{
				PN_bit_head[i*MAXBITNUMBER+j] = sync_bit_speed_14[(368-recvBitNum[i])+j];
			}
			for(int j = recvBitNum[i];j < MAXBITNUMBER;j++)
			{
				PN_bit_head[i*MAXBITNUMBER+j] = 0;
			}
		}
	}
	/*验证由经过拼接得到的值是否一致*/
#if RECVBITNUMPRINT
	if(bitNumberSwitch > 0)
	{
		for(int i = 0;i < SYNCHEADNUM;i++)
		{
			for(int j = 0;j < recvBitNum[i];j++)
			{
				if(PN_bit_head[i*MAXBITNUMBER+j] != sync_bit_speed_14[j])
				{
					check_PN_bit_cnt[i]++;
				}
			}
			if(check_PN_bit_cnt[i] != 0)
			{
				printf("errorPNbitNumber:%d\n",i);
			}
			else
			{
				printf("PNbitNumberRight\n");
			}
		}
		bitNumberSwitch--;
	}
#endif
	return;
}
