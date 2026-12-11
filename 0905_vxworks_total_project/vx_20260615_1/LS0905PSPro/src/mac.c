#include "mac.h"
#include "main.h"





unsigned int g_printSendData = 500;
unsigned int g_puw_test_array[500] = {0};
unsigned int g_uw_test_debug_switch = 1;
/* author:lqq
 * 功能：数据拼接，32bit拆分为8bit,即unsigned int --> unsigned char
 * */
void data_handle(unsigned char *buf,unsigned int *tmparr,unsigned int arrlen,unsigned int buflen)
{
	unsigned int i,j;
	unsigned int arr_len = arrlen;
	/*防止溢出*/
	memset(buf,0,buflen);
	for (i = 0; i < arr_len; i++)
	{
		for(j = 0;j < 4;j++)
		{
			buf[i*4+j] = (*(tmparr + i) >> (j*8)) & 0xFF;
		}
	}
	return ;
}

unsigned char buffer[8192] = {0};
/*
 * author ：lqq
 * 功能：数据填充
 * */
void DataSrcFill(int waveMode)
{
//	switch(waveMode)
//	{
//		case ZF1P5_HOP_64K      :data_handle(buffer,turbo_scrmbdat_64k,(sizeof(turbo_scrmbdat_64k)/sizeof(turbo_scrmbdat_64k[0])),8192)											  ;break;
//		case ZF1P5_HOP_128K     :data_handle(buffer,turbo_scrmbdat_128k,(sizeof(turbo_scrmbdat_128k)/sizeof(turbo_scrmbdat_128k[0])),8192)										  ;break;
//		case ZF1P5_HOP_256K	    :data_handle(buffer,turbo_scrmbdat_256k,(sizeof(turbo_scrmbdat_256k)/sizeof(turbo_scrmbdat_256k[0])),8192)										  ;break;
//		case ZF1P5_HOP_512K     :data_handle(buffer,turbo_scrmbdat_512k,(sizeof(turbo_scrmbdat_512k)/sizeof(turbo_scrmbdat_512k[0])),8192)										  ;break;
//		case ZF1P5_HOP_1024K    :data_handle(buffer,turbo_scrmbdat_1024k,(sizeof(turbo_scrmbdat_1024k)/sizeof(turbo_scrmbdat_1024k[0])),8192)									  ;break;
//		case ZF1P5_HOP_2048K    :data_handle(buffer,turbo_scrmbdat_2048k,(sizeof(turbo_scrmbdat_2048k)/sizeof(turbo_scrmbdat_2048k[0])),8192)									  ;break;
//		case ZF1P5_HOP_4096K    :data_handle(buffer,turbo_scrmbdat_4096k,(sizeof(turbo_scrmbdat_4096k)/sizeof(turbo_scrmbdat_4096k[0])),8192)									  ;break;
//		default:break;
//	}
	return ;
}
unsigned int g_testDataSrc = 5;
void test_setSendPara(unsigned int waveMode)
{
//	unsigned int temp_buf[4096] = {0};
	int i = 0;
//    int len = rate2LenCrc(waveMode);
	int len = 782;//字节数
    switch(g_testDataSrc)
	{
		case 0:memset(buffer,0,8192),memset(buffer,0,len);break;
		case 1:memset(buffer,0,8192),memset(buffer,1,len);break;
		case 2:memset(buffer,0,8192),memset(buffer,0xff,len);break;
//		case 3:memset(buffer,0,8192),memcpy(buffer,randomDataSrc,len);break;
		case 4:memset(buffer,0,8192);for(i = 0 ;i < len;i++)buffer[i] = i;break;
		case 5:DataSrcFill(waveMode);break;
	default:break;
	}


    //setSendPara(waveMode,buffer, len);


    return ;
}

