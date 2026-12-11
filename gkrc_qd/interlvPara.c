#include <stdio.h>
#include <semLib.h>
#include <msgQLib.h>
#include "testFun.h"
#include "string.h"
#include "ddr.h"
#include "taskLibCommon.h"

int csread = 1;

int GetIniString(char *title, char *filename, unsigned int *buf, int len) 
{
	FILE *fp;
	int flag = 0;
	int i = 0;
	int j = 0;
	unsigned int data = 0;
	char sTitle[64], *wTmp;
	char sLine[1024];
	sprintf(sTitle, "[%s]", title);

	if (NULL == (fp = fopen(filename, "r"))) {
		perror("fopen");
		return -1;
	}
	while ((NULL != fgets(sLine, 1024, fp))&&(i < len)) {
		// 这是注释行
		if (0 == strncmp("//", sLine, 2))
			continue;
		if ('#' == sLine[0])
			continue;
		wTmp = sLine;
		if ((1 == flag)) {
			data = 0;
			for(j = 0; j < 32; j++)
			{
				data = data + ((sLine[j] - 48) << (31 - j));
			}
			*(buf + i) = data;
			i++;
		} else {
			if (0 == strncmp(sTitle, sLine, strlen(sTitle))) { // 长度依文件读取的为准
				flag = 1; // 找到标题位置
			}
		}
	}
	fclose(fp);
	return 0;
}

void testDDR()
{
	unsigned int temp1[CHANNAL_TABLE_LEN];
	unsigned int temp3[TURBO_TABLE_LEN];
	unsigned int temp5[CTC_TABLE_LEN];
	unsigned int temp7[HOP_FREQ_LEN];
	unsigned int temp8[PILOT_FREQ_LEN];
	unsigned int i;
#if 1	
	
/*
 * 信道交织表
 */
	GetIniString("A","/mmc0:1/Interwine/interleaver_64k_1.coe",temp1,12800);
	for (i = 12800; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		ddrChannalWrite(i*4, 0, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/interleaver_128k_2.coe",temp1,15240);
	for (i = 15240; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		ddrChannalWrite(i*4, 1, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/interleaver_256k_3.coe",temp1,10120);
	for (i = 10120; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		ddrChannalWrite(i*4, 2, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/interleaver_512k_4.coe",temp1,16160);
	for (i = 16160; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		ddrChannalWrite(i*4, 3, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/interleaver_1024k_5.coe",temp1,16160);
	for (i = 16160; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		ddrChannalWrite(i*4, 4, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/interleaver_5p3k_10.coe",temp1,2340);
	for (i = 2340; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		ddrChannalWrite(i*4, 5, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/interleaver_12k_11.coe",temp1,2880);
	for (i = 2880; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		ddrChannalWrite(i*4, 6, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/interleaver_18k_12.coe",temp1,2784);
	for (i = 2784; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		ddrChannalWrite(i*4, 7, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/interleaver_36k_13.coe",temp1,4320);
	for (i = 4320; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		ddrChannalWrite(i*4, 8, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/interleaver_128k_hop_15.coe",temp1,12288);
	for (i = 12288; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		ddrChannalWrite(i*4, 9, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/interleaver_128k_fix_17.coe",temp1,2544);
	for (i = 2544; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		ddrChannalWrite(i*4, 10, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/interleaver_256k_fix_18.coe",temp1,2544);
	for (i = 2544; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		ddrChannalWrite(i*4, 11, temp1[i]);
	}
	
/*
 * *************************************************************************
 * 信道解交织表
 */
	GetIniString("A","/mmc0:1/Interwine/deinterleaver_64k_1.coe",temp1,12800);
	for (i = 12800; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		deDdrChannalWrite(i*4, 0, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/deinterleaver_128k_2.coe",temp1,15240);
	for (i = 15240; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		deDdrChannalWrite(i*4, 1, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/deinterleaver_256k_3.coe",temp1,10120);
	for (i = 10120; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		deDdrChannalWrite(i*4, 2, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/deinterleaver_512k_4.coe",temp1,16160);
	for (i = 16160; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		deDdrChannalWrite(i*4, 3, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/deinterleaver_1024k_5.coe",temp1,16160);
	for (i = 16160; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		deDdrChannalWrite(i*4, 4, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/deinterleaver_5p3k_10.coe",temp1,2340);
	for (i = 2340; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		deDdrChannalWrite(i*4, 5, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/deinterleaver_12k_11.coe",temp1,2880);
	for (i = 2880; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		deDdrChannalWrite(i*4, 6, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/deinterleaver_18k_12.coe",temp1,2784);
	for (i = 2784; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		deDdrChannalWrite(i*4, 7, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/deinterleaver_36k_13.coe",temp1,4320);
	for (i = 4320; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		deDdrChannalWrite(i*4, 8, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/deinterleaver_128k_hop_15.coe",temp1,12288);
	for (i = 12288; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		deDdrChannalWrite(i*4, 9, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/deinterleaver_128k_fix_17.coe",temp1,2544);
	for (i = 2544; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		deDdrChannalWrite(i*4, 10, temp1[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/deinterleaver_256k_fix_18.coe",temp1,2544);
	for (i = 2544; i < CHANNAL_TABLE_LEN; i++)
	{		
		temp1[i] = 0;
	}
	for (i = 0; i < CHANNAL_TABLE_LEN; i++)
	{		
		deDdrChannalWrite(i*4, 11, temp1[i]);
	}
	
/*
 * ****************************************************************************
 * TurBo码内交织表
 */
	GetIniString("A","/mmc0:1/Interwine/Turbo_interleaver_64k_1.coe",temp3,512);
	for (i = 512; i < TURBO_TABLE_LEN; i++)
	{		
		temp3[i] = 0;
	}
	for (i = 0; i < TURBO_TABLE_LEN; i++)
	{
		ddrTurBoWrite(i*4, 0, temp3[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_interleaver_128k_2.coe",temp3,1024);
	for (i = 1024; i < TURBO_TABLE_LEN; i++)
	{		
		temp3[i] = 0;
	}
	for (i = 0; i < TURBO_TABLE_LEN; i++)
	{
		ddrTurBoWrite(i*4, 1, temp3[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_interleaver_256k_3.coe",temp3,2048);
	for (i = 2048; i < TURBO_TABLE_LEN; i++)
	{		
		temp3[i] = 0;
	}
	for (i = 0; i < TURBO_TABLE_LEN; i++)
	{
		ddrTurBoWrite(i*4, 2, temp3[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_interleaver_512k_4.coe",temp3,4048);
	for (i = 4048; i < TURBO_TABLE_LEN; i++)
	{		
		temp3[i] = 0;
	}
	for (i = 0; i < TURBO_TABLE_LEN; i++)
	{
		ddrTurBoWrite(i*4, 3, temp3[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_interleaver_1024k_5.coe",temp3,4048);
	for (i = 4048; i < TURBO_TABLE_LEN; i++)
	{		
		temp3[i] = 0;
	}
	for (i = 0; i < TURBO_TABLE_LEN; i++)
	{
		ddrTurBoWrite(i*4, 4, temp3[i]);
	}
	
/*
 * ******************************************************************************
 * TurBo码内解交织表
 */
	GetIniString("A","/mmc0:1/Interwine/Turbo_deinterleaver_64k_1.coe",temp3,512);
	for (i = 512; i < TURBO_TABLE_LEN; i++)
	{		
		temp3[i] = 0;
	}
	for (i = 0; i < TURBO_TABLE_LEN; i++)
	{
		deDdrTurBoWrite(i*4, 0, temp3[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_deinterleaver_128k_2.coe",temp3,1024);
	for (i = 1024; i < TURBO_TABLE_LEN; i++)
	{		
		temp3[i] = 0;
	}
	for (i = 0; i < TURBO_TABLE_LEN; i++)
	{
		deDdrTurBoWrite(i*4, 1, temp3[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_deinterleaver_256k_3.coe",temp3,2048);
	for (i = 2048; i < TURBO_TABLE_LEN; i++)
	{		
		temp3[i] = 0;
	}
	for (i = 0; i < TURBO_TABLE_LEN; i++)
	{
		deDdrTurBoWrite(i*4, 2, temp3[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_deinterleaver_512k_4.coe",temp3,4048);
	for (i = 4048; i < TURBO_TABLE_LEN; i++)
	{		
		temp3[i] = 0;
	}
	for (i = 0; i < TURBO_TABLE_LEN; i++)
	{
		deDdrTurBoWrite(i*4, 3, temp3[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_deinterleaver_1024k_5.coe",temp3,4048);
	for (i = 4048; i < TURBO_TABLE_LEN; i++)
	{		
		temp3[i] = 0;
	}
	for (i = 0; i < TURBO_TABLE_LEN; i++)
	{
		deDdrTurBoWrite(i*4, 4, temp3[i]);
	}
	
/*
 * ************************************************************************
 * CTC码内交织表
 */
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_interleaver_5p3k_10.coe",temp5,130);
	for (i = 130; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		ddrCTCWrite(i*4, 0, temp5[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_interleaver_12k_11.coe",temp5,240);
	for (i = 240; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		ddrCTCWrite(i*4, 1, temp5[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_interleaver_18k_12.coe",temp5,348);
	for (i = 348; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		ddrCTCWrite(i*4, 2, temp5[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_interleaver_36k_13.coe",temp5,240);
	for (i = 240; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		ddrCTCWrite(i*4, 3, temp5[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_interleaver_128k_hop_15.coe",temp5,1536);
	for (i = 1536; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		ddrCTCWrite(i*4, 4, temp5[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_interleaver_128k_fix_17.coe",temp5,508);
	for (i = 508; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		ddrCTCWrite(i*4, 5, temp5[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_interleaver_256k_fix_18.coe",temp5,1012);
	for (i = 1012; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		ddrCTCWrite(i*4, 6, temp5[i]);
	}
	
/*
 * *****************************************************************************
 * CTC码内交解织表
 */
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_deinterleaver_5p3k_10.coe",temp5,130);
	for (i = 130; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		deDdrCTCWrite(i*4, 0, temp5[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_deinterleaver_12k_11.coe",temp5,240);
	for (i = 240; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		deDdrCTCWrite(i*4, 1, temp5[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_deinterleaver_18k_12.coe",temp5,348);
	for (i = 348; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		deDdrCTCWrite(i*4, 2, temp5[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_deinterleaver_36k_13.coe",temp5,240);
	for (i = 240; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		deDdrCTCWrite(i*4, 3, temp5[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_deinterleaver_128k_hop_15.coe",temp5,1536);
	for (i = 1536; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		deDdrCTCWrite(i*4, 4, temp5[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_deinterleaver_128k_fix_17.coe",temp5,508);
	for (i = 508; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		deDdrCTCWrite(i*4, 5, temp5[i]);
	}
	GetIniString("A","/mmc0:1/Interwine/Turbo_CTC_deinterleaver_256k_fix_18.coe",temp5,1012);
	for (i = 1012; i < CTC_TABLE_LEN; i++)
	{		
		temp5[i] = 0;
	}
	for (i = 0; i < CTC_TABLE_LEN; i++)
	{
		deDdrCTCWrite(i*4, 6, temp5[i]);
	}
	
/*
 * ************************************************************************
 */
//	for (i = 0; i < HOP_FREQ_LEN; i++)
//	{		
//		temp7[i] = i;
//	}
//	for (i = 0; i < HOP_FREQ_LEN; i++)
//	{
//		ddrRecvHOPFreqWrite(i*4, 0, temp7[i]);
//	}
	
/*
 * ************************************************************************
 */
//	for (i = 0; i < PILOT_FREQ_LEN; i++)
//	{		
//		temp8[i] = i;
//	}
//	for (i = 0; i < PILOT_FREQ_LEN; i++)
//	{
//		ddrRecvPILOTFreqWrite(i*4, 0, temp8[i]);
//	}
	
	printf("!!!!!~~ DDR WRITE OK ~~!!!!!\n");
#endif

}

int ddrInit()
{
	int ret;
	ret = taskSpawn("testDDR",120,0,0x400000,(FUNCPTR)testDDR,0,0,0,0,0,0,0,0,0,0);
	printf("testddrfun is ok\r\n");
	return 0;
}
