#include "common_allfile.h"
unsigned int g_uw_zhuojian_switch = 0;
unsigned int zj_sync_bit_8[336] = {1,1,0,1,0,0,0,1,1,0,0,1,0,1,1,0,0,1,1,1,0,1,0,1,1,0,0,1,0,0,1,0,1,1,1,1,1,0,1,0,1,1,1,0,0,1,1,1,1,0,0,0,0,0,0,1,0,0,0,0,0,1,0,0,0,0,1,1,0,1,0,1,1,1,0,1,0,0,1,1,0,1,1,0,1,0,0,0,1,0,0,1,0,1,1,1,1,0,0,1,1,0,1,1,1,1,1,1,0,0,1,0,1,0,1,0,0,1,0,1,1,0,0,1,0,0,0,0,0,1,0,0,0,1,0,1,0,0,0,1,1,0,1,1,1,1,1,0,0,0,0,1,0,0,0,1,0,0,1,1,0,0,0,1,0,1,0,1,1,0,1,0,1,1,0,0,1,1,0,0,1,0,1,1,0,1,1,1,0,0,1,1,1,1,0,1,1,1,1,0,1,0,1,1,1,1,1,1,0,0,0,0,0,0,0,1,1,0,0,1,0,0,1,1,0,1,1,0,0,1,0,0,0,1,1,0,0,1,0,1,0,0,0,0,0,0,1,0,1,1,1,1,0,0,1,1,1,0,0,1,0,1,1,1,1,0,0,0,0,1,1,0,0,1,0,0,1,0,1,0,0,1,1,1,1,0,0,1,0,1,1,0,1,0,1,1,0,1,1,0,1,1,1,1,0,0,1,0,1,1,1,0,0,1,0,1,0,1,0,1,1,1,0,0,1,1,0,1,1,0,1,0,0,1,1,0};
unsigned int zj_sync_bit_9[336] = {1,0,1,0,1,0,1,1,1,0,0,1,0,0,0,1,0,1,0,0,1,1,0,0,0,1,0,1,0,1,0,0,0,1,1,1,1,1,1,1,1,0,0,1,1,0,1,0,0,0,0,1,0,1,0,1,0,1,1,1,1,1,1,0,0,1,0,0,0,1,0,1,1,1,0,0,1,0,0,0,0,1,1,0,0,0,1,1,0,0,1,1,1,0,0,1,0,0,0,1,1,1,0,0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,0,1,1,0,0,1,0,0,0,0,1,1,0,1,1,0,1,0,0,0,1,1,1,1,1,0,0,0,0,1,0,1,0,0,1,0,1,0,1,0,1,0,1,0,0,0,1,0,0,1,1,0,1,1,0,1,0,0,1,1,0,1,1,0,0,0,0,1,0,1,1,1,0,1,1,0,0,0,1,1,0,0,1,1,0,0,1,1,1,1,0,1,1,0,1,1,0,1,1,0,1,1,1,1,0,1,0,1,1,0,0,1,0,0,1,0,0,0,1,1,1,0,1,0,1,1,0,1,1,1,0,0,1,0,0,1,0,1,1,1,0,1,0,1,1,0,1,1,0,0,1,0,0,0,1,1,0,1,1,0,0,0,1,0,1,0,0,1,1,0,1,0,1,1,1,1,1,0,1,1,1,0,0,0,0,0,0,1,1,0,1,1,1,1,1,0,1,0,0,1,0,0,0,1,1,1,1,1,1,0,1,1,0,0,1,0,1};
unsigned int zj_pilot_bit_8[48] = {1,0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,1,0,1,1,1,1,1,1,1,1,0,0,1,1,0,1,0,0,0,0,0,0,0,1,1,1,0,0,1,1,1};
unsigned int zj_pilot_bit_9[48] = {0,1,0,1,1,0,0,1,0,0,1,0,1,1,0,1,1,1,1,1,1,0,0,0,0,0,1,1,1,1,0,0,0,1,0,1,1,1,0,1,0,0,1,1,0,1,0,0};

unsigned int zj_sync_bit_16[160]= {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,1,0,0,0,1,0,0,1,1,0,0,1,0,1,0,0,0,1,1,0,1,1,1,1,0,1,0,0,1,1,1,1,0,1,0,0,1,0,0,1,1,1,0,0,1,1,1,1,1,1,1,0,0,0,1,1,0,0,1,1,1,1,1,0,1,1,0,0,0,1,0,1,1,1,1,0,0,1,0,1,1,1,1,0,0,0,1,1,0,1,1,0,0,1,0,1,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
unsigned int zj_sync_bit_14[368]= {0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,1,0,1,0,1,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,1,1,0,1,0,1,1,0,0,1,1,0,1,0,1,1,1,0,0,0,0,0,0,0,0,0,0,1,1,0,1,0,1,0,1,0,1,1,1,0,0,0,1,0,0,1,0,0,0,1,0,1,1,0,1,0,0,0,0,0,0,1,1,1,0,0,0,0,0,0,1,1,1,1,1,1,0,0,1,0,1,0,0,1,0,1,1,1,1,0,1,0,0,1,0,0,0,1,1,1,0,0,1,1,1,0,1,0,0,1,0,0,0,1,0,0,1,0,0,0,1,0,1,1,1,1,1,1,1,1,1,0,0,1,0,1,1,0,1,0,0,1,1,0,0,0,0,1,0,1,0,0,1,0,1,1,1,1,1,0,0,1,1,1,1,0,1,0,0,0,1,1,0,1,1,0,0,0,1,1,0,1,0,1,1,0,0,1,1,1,0,0,1,0,0,1,1,1,1,0,1,1,1,1,1,0,0,0,0,1,1,0,1,0,1,0,1,1,1,0,1,0,0,1,0,0,0,1,0,1,0,1,1,1,1,1,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,1,0,1,0,1,1,1,0,1,0,1,0,1,1,0,1,1,0,1,1,1,0,0,0,0,0,1,1,1,1,1,1,0,1,0,1,1,1,0,0,1,0,0,1,0,0,1,1,0,0,1,1,0,0,1,0,1,0,0,1,0};
unsigned int zj_pilot_bit_16[48] = {0};
unsigned int zj_pilot_bit_14[36] = {1,0,0,1,0,1,1,0,1,1,0,0,1,1,0,0,0,1,1,1,1,1,1,0,1,0,0,0,1,0,0,0,0,0,1,1}; //14档可能需要倒顺序                  
/*默认处理，数组低位元素，放在拼接数组低位元素的低位。左边是第一个32bit的最低位，右边是第一个32bit的最高位，依次类推*/
void invertedSequence(unsigned int *arr,int len)	//是否需要颠倒序列
{
	
}
void convertarr(unsigned int* ptr1,unsigned int* ptr2,unsigned int len)
{
	unsigned int length = 0;
	unsigned int j = 0;
	unsigned int i = 0;
	unsigned int len_flag = 0;
	unsigned int len_temp = 0;
	length = len / 32;
	len_temp = (len % 32);
	if(len_temp != 0)
	{
		length += 1;
		len_flag = 1;
	}
	else
	{
		len_flag = 0;
	}
	if(len_flag == 1)
	{
		i = 0;
		j = 0;
		for(; i < length - 1 ; i++)
			{
				ptr2[i] = (ptr1[j + 0 ] << 31) | (ptr1[j + 1 ] << 30)| (ptr1[j + 2 ] << 29)| (ptr1[j + 3 ] << 28)|
						  (ptr1[j + 4 ] << 27) | (ptr1[j + 5 ] << 26)| (ptr1[j + 6 ] << 25)| (ptr1[j + 7 ] << 24)|
						  (ptr1[j + 8 ] << 23) | (ptr1[j + 9 ] << 22)| (ptr1[j + 10] << 21)| (ptr1[j + 11] << 20)|
						  (ptr1[j + 12] << 19) | (ptr1[j + 13] << 18)| (ptr1[j + 14] << 17)| (ptr1[j + 15] << 16)|
						  (ptr1[j + 16] << 15) | (ptr1[j + 17] << 14)| (ptr1[j + 18] << 13)| (ptr1[j + 19] << 12)|
						  (ptr1[j + 20] << 11) | (ptr1[j + 21] << 10)| (ptr1[j + 22] <<  9)| (ptr1[j + 23] <<  8)|
						  (ptr1[j + 24] <<  7) | (ptr1[j + 25] <<  6)| (ptr1[j + 26] <<  5)| (ptr1[j + 27] <<  4)|
						  (ptr1[j + 28] <<  3) | (ptr1[j + 29] <<  2)| (ptr1[j + 30] <<  1)| (ptr1[j + 31] <<  0);
				j += 32;
			}
		for(int k = 0 ; k < len_temp; k++)
		{
			ptr2[i] |= (ptr1[j + k] << (31 - k));
		}
		
	}
	else
	{
		i = 0;
		j = 0;
		for(; i < length ; i++)
		{
			ptr2[i] = (ptr1[j + 0 ] << 31) | (ptr1[j + 1 ] << 30)| (ptr1[j + 2 ] << 29)| (ptr1[j + 3 ] << 28)|
					  (ptr1[j + 4 ] << 27) | (ptr1[j + 5 ] << 26)| (ptr1[j + 6 ] << 25)| (ptr1[j + 7 ] << 24)|
					  (ptr1[j + 8 ] << 23) | (ptr1[j + 9 ] << 22)| (ptr1[j + 10] << 21)| (ptr1[j + 11] << 20)|
					  (ptr1[j + 12] << 19) | (ptr1[j + 13] << 18)| (ptr1[j + 14] << 17)| (ptr1[j + 15] << 16)|
					  (ptr1[j + 16] << 15) | (ptr1[j + 17] << 14)| (ptr1[j + 18] << 13)| (ptr1[j + 19] << 12)|
					  (ptr1[j + 20] << 11) | (ptr1[j + 21] << 10)| (ptr1[j + 22] <<  9)| (ptr1[j + 23] <<  8)|
					  (ptr1[j + 24] <<  7) | (ptr1[j + 25] <<  6)| (ptr1[j + 26] <<  5)| (ptr1[j + 27] <<  4)|
					  (ptr1[j + 28] <<  3) | (ptr1[j + 29] <<  2)| (ptr1[j + 30] <<  1)| (ptr1[j + 31] <<  0);
			j += 32;
		}
	}
	
	return ;
}

unsigned int zj_sync_bit_8_9[672];				
unsigned int zj_sync_bit_8_9_int[22];

unsigned int zj_sync_bit_8_send[11];
unsigned int zj_pilot_bit_8_send[2];
unsigned int zj_sync_bit_9_send[11];
unsigned int zj_pilot_bit_9_send[2];

/*16档2024-8-26 10:07:14*/
unsigned int zj_sync_bit_16_send[5];
unsigned int zj_pilot_bit_16_send[2];
unsigned int zj_sync_bit_14_send[12];
unsigned int zj_pilot_bit_14_send[2];

unsigned int zj_sync_bit_16_send_int[5];
unsigned int zj_sync_bit_14_send_int[12];
unsigned int zj_sync_bit_14_total_int[165];
unsigned int zj_pilot_bit_16_send_int[2];
unsigned int zj_pilot_bit_14_send_int[2];
void SyncAndPilot_Send_Init_8_9()
{
	unsigned j = 0;
	memset(zj_sync_bit_8_send,0,sizeof(zj_sync_bit_8_send));
	memset(zj_pilot_bit_8_send,0,sizeof(zj_pilot_bit_8_send));
	memset(zj_sync_bit_9_send,0,sizeof(zj_sync_bit_9_send));
	memset(zj_pilot_bit_9_send,0,sizeof(zj_pilot_bit_9_send));
	
	memset(zj_sync_bit_16_send,0,sizeof(zj_sync_bit_16_send));
	memset(zj_pilot_bit_16_send,0,sizeof(zj_pilot_bit_16_send));
	memset(zj_sync_bit_14_send,0,sizeof(zj_sync_bit_14_send));
	memset(zj_pilot_bit_14_send,0,sizeof(zj_pilot_bit_14_send));
	
	for(int i = 0;i < sizeof(zj_sync_bit_8)/4;i++)
	{
		j = i / 32;
		zj_sync_bit_8_send[j] |= (zj_sync_bit_8[i] << (i % 32));
		
	}
	for(int i = 0;i < sizeof(zj_pilot_bit_8)/4;i++)
	{
		j = i / 32;
		zj_pilot_bit_8_send[j] |= (zj_pilot_bit_8[i] << (i % 32));
	}
	for(int i = 0;i < sizeof(zj_sync_bit_9)/4;i++)
	{
		j = i / 32;
		zj_sync_bit_9_send[j] |= (zj_sync_bit_9[i] << (i % 32));
	}
	for(int i = 0;i < sizeof(zj_pilot_bit_9)/4;i++)
	{
		j = i / 32;
		zj_pilot_bit_9_send[j] |= (zj_pilot_bit_9[i] << (i % 32));
	}
	
	/*16档2024-8-26 10:07:14*/
	for(int i = 0;i < sizeof(zj_sync_bit_16)/4;i++)
	{
		j = i / 32;
		zj_sync_bit_16_send[j] |= (zj_sync_bit_16[i] << (i % 32));
	}
	for(int i = 0;i < sizeof(zj_pilot_bit_16)/4;i++)
	{
		j = i / 32;
		zj_pilot_bit_16_send[j] |= (zj_pilot_bit_16[i] << (i % 32));
	}
	/*14档2024-9-11 15:15:10*/
	for(int i = 0;i < sizeof(zj_sync_bit_14)/4;i++)
	{
		j = i / 32;
		zj_sync_bit_14_send[j] |= (zj_sync_bit_14[i] << (i % 32));
	}
	for(int i = 0;i < sizeof(zj_pilot_bit_14)/4;i++)
	{
		j = i / 32;
		zj_pilot_bit_14_send[j] |= (zj_pilot_bit_14[i] << (i % 32));
	}
	
	return;
}

void testFun_zj_sync_bit()
{
	int i,j;
	
	for(i = 0; i < 336 ; i++)
	{
		zj_sync_bit_8_9[i] = zj_sync_bit_8[i];
	}
	for(i = 0; i < 336 ; i++)
	{
		zj_sync_bit_8_9[i + 336] = zj_sync_bit_9[i];
	}
	
	
//	memcpy(zj_sync_bit_8_9_int,0,22);
	for(i = 0; i < 22; i++)
	{
		zj_sync_bit_8_9_int[i] = 0;
	}
	
	for(i = 0; i < 20; i++)
	{
		zj_sync_bit_8_9_int[0] += ((zj_sync_bit_8_9[i]&0x01) << (i + 12));
	}
	for(i = 20; i < 672; i++)
	{
		j = ((i - 20)/32 + 1);
		zj_sync_bit_8_9_int[j] += ((zj_sync_bit_8_9[i]&0x01) << ((i - 20)%32));
	}
}

unsigned int zj_pilot_bit_8_9[96];
unsigned int zj_pilot_bit_8_9_int[4];
void testFun_zj_pilot_bit()
{
	int i,j;
	
	for(i = 0; i < 48 ; i++)
	{
		zj_pilot_bit_8_9[i] = zj_pilot_bit_8[i];
	}
	for(i = 0; i < 48 ; i++)
	{
		zj_pilot_bit_8_9[i + 48] = zj_pilot_bit_9[i];
	}
	
//	memcpy(zj_pilot_bit_8_9_int,0,3);
	for(i = 0; i < 4; i++)
	{
		zj_pilot_bit_8_9_int[i] = 0;
	}
	
	for(i = 0; i < 29; i++)
	{
		zj_pilot_bit_8_9_int[0] += ((zj_pilot_bit_8_9[i]&0x01) << (i + 3));
	}
	for(i = 29; i < 96; i++)
	{
		j = ((i - 29)/32 + 1);;
		zj_pilot_bit_8_9_int[j] += ((zj_pilot_bit_8_9[i]&0x01) << ((i - 29)%32));
	}
}










