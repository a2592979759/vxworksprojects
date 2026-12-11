#include <stdio.h>
#include <semLib.h>
#include <msgQLib.h>
#include "testFun.h"
#include "string.h"
#include "ddr.h"
#include "taskLibCommon.h"
#include "common_allfile.h"
#include "interlvPara.h"
typedef void (*DDRwriteFunPtr)(unsigned int ,unsigned int,unsigned int);
typedef void (*DDRwriteFunPtr1)(unsigned int ,unsigned int,unsigned short);

/* author:lqq
 * 功能：保证功能的前提下，简化下发交织表和解交织表的冗余逻辑，封装并且利于后续debug
 * 形参说明：
 * title    	： A 文件标识
 * path     	：为文件路径
 * tmpbuf   	：存文件内容数组
 * writelen	 	：需要写入对应ddr地址的长度
 * totallen 	：协议中规定的交织表和解交织表总长
 * DDRwriteFunc ：回调函数
 * DDRwriteFunc1：回调函数1
 * tableNum     ：表号，不同表间跨越的地址间隔。
 * addrlen      ：写入ddr地址中数据的长度，2byte or 4byte
 * */
void DDRwriteData(char *title,char *path,void *tmpbuf,int writelen,int totallen,DDRwriteFunPtr DDRwriteFunc,DDRwriteFunPtr1 DDRwriteFunc1,unsigned int tableNum,unsigned int addrlen)
{
	unsigned int i = 0;
	if(addrlen == 4)
	{
		GetIniString(title,path,(unsigned int*)tmpbuf,writelen,0);
		for (i = writelen; i < totallen; i++)
		{		
			*((unsigned int*)tmpbuf + i) = 0;
		}
		for (i = 0; i < totallen; i++)
		{		
			DDRwriteFunc(i*addrlen, tableNum, *((unsigned int*)tmpbuf + i));
		}
	}
	else if(addrlen == 2)
	{
		GetIniString(title,path,(unsigned short*)tmpbuf,writelen,1);
		for (i = writelen; i < totallen; i++)
		{		
			*((unsigned short*)tmpbuf + i)= 0;
		}
		for (i = 0; i < totallen; i++)
		{		
			DDRwriteFunc1(i*addrlen, tableNum, *((unsigned short*)tmpbuf + i));
		}
	}
	else
	{
		;
	}

	return ;
}

int GetIniString(char *title, char *filename, void *buf, int len,int flagset) 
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
		if ((1 == flag)){
			if(flagset == 0)
			{
				data = 0;
				for(j = 0; j < 32; j++)
				{
					data = data + ((sLine[j] - 48) << (31 - j));
				}
				*((unsigned int*)buf + i) = data;
				i++;	
			}
			else
			{
				sLine[(strlen(sLine) - 1)] = '\0';
				sscanf(wTmp,"%hd",((unsigned short*)buf + i));
				i++;
			}
		} else {
			if (0 == strncmp(sTitle, sLine, strlen(sTitle))) { // 长度依文件读取的为准
				flag = 1; // 找到标题位置
			}
		}
	}
	fclose(fp);
	return 0;
}

void DdrwriteTask()
{
	unsigned int temp1[CHANNAL_TABLE_LEN];
	unsigned short temp2[CHANNAL_TABLE_LEN];   //debug init全局
	unsigned int temp3[TURBO_TABLE_LEN];
	unsigned int temp5[CTC_TABLE_LEN];
	unsigned int i;
/*
 * 信道交织表
 */
	DDRwriteData("A",CHANNEL_SPEED_1_64K_PATH,temp1,12800,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,0,4);
	DDRwriteData("A",CHANNEL_SPEED_2_128K_PATH,temp1,15240,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,1,4);
	DDRwriteData("A",CHANNEL_SPEED_3_256K_PATH,temp1,10120,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,2,4);
	DDRwriteData("A",CHANNEL_SPEED_4_512K_PATH,temp1,16160,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,3,4);
	DDRwriteData("A",CHANNEL_SPEED_5_1024K_PATH,temp1,16160,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,4,4);
	DDRwriteData("A",CHANNEL_SPEED_6_2048K_PATH,temp2,48432,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,0,2);
	DDRwriteData("A",CHANNEL_SPEED_7_4096K_PATH,temp2,64544,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,1,2);
	DDRwriteData("A",CHANNEL_SPEED_8_ZHUOJIAN_PATH,temp1,3968,CHANNAL_TABLE_LEN,ddrChannalWrite2,ddrChannalWrite1,2,4);
	DDRwriteData("A",CHANNEL_SPEED_9_ZHUOJIAN_PATH,temp1,11216,CHANNAL_TABLE_LEN,ddrChannalWrite2,ddrChannalWrite1,3,4);
	DDRwriteData("A",CHANNEL_SPEED_10_5P3K_PATH,temp1,2340,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,5,4);
	DDRwriteData("A",CHANNEL_SPEED_11_12K_PATH,temp1,2880,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,6,4);
	DDRwriteData("A",CHANNEL_SPEED_12_18K_PATH,temp1,2784,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,7,4);
	DDRwriteData("A",CHANNEL_SPEED_13_36K_PATH,temp1,4320,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,8,4);
	DDRwriteData("A",CHANNEL_SPEED_14_PATH,temp1,936,CHANNAL_TABLE_LEN,ddrChannalWrite_speed_14,ddrChannalWrite1,0,4);
	DDRwriteData("A",CHANNEL_SPEED_15_128KHOP_PATH,temp1,12288,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,9,4);
	DDRwriteData("A",CHANNEL_SPEED_16_VOICE_PATH,temp1,936,CHANNAL_TABLE_LEN,ddrChannalWrite3,ddrChannalWrite1,0,4);
	DDRwriteData("A",CHANNEL_SPEED_17_128KFIX_PATH,temp1,2544,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,10,4);
	DDRwriteData("A",CHANNEL_SPEED_18_256KFIX_PATH,temp1,2544,CHANNAL_TABLE_LEN,ddrChannalWrite,ddrChannalWrite1,11,4);
/*
 * 信道解交织表
 */
	DDRwriteData("A",DECHANNEL_SPEED_1_64K_PATH,temp1,12800,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,0,4);
	DDRwriteData("A",DECHANNEL_SPEED_2_128K_PATH,temp1,15240,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,1,4);
	DDRwriteData("A",DECHANNEL_SPEED_3_256K_PATH,temp1,10120,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,2,4);
	DDRwriteData("A",DECHANNEL_SPEED_4_512K_PATH,temp1,16160,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,3,4);
	DDRwriteData("A",DECHANNEL_SPEED_5_1024K_PATH,temp1,16160,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,4,4);
	DDRwriteData("A",DECHANNEL_SPEED_6_2048K_PATH,temp2,48432,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,0,2);
	DDRwriteData("A",DECHANNEL_SPEED_7_4096K_PATH,temp2,64544,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,1,2);
	DDRwriteData("A",DECHANNEL_SPEED_8_ZHUOJIAN_PATH,temp1,3968,CHANNAL_TABLE_LEN,deDdrChannalWrite2,deDdrChannalWrite1,2,4);
	DDRwriteData("A",DECHANNEL_SPEED_9_ZHUOJIAN_PATH,temp1,11216,CHANNAL_TABLE_LEN,deDdrChannalWrite2,deDdrChannalWrite1,3,4);
	DDRwriteData("A",DECHANNEL_SPEED_10_5P3K_PATH,temp1,2340,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,5,4);
	DDRwriteData("A",DECHANNEL_SPEED_11_12K_PATH,temp1,2880,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,6,4);
	DDRwriteData("A",DECHANNEL_SPEED_12_18K_PATH,temp1,2784,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,7,4);
	DDRwriteData("A",DECHANNEL_SPEED_13_36K_PATH,temp1,4320,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,8,4);
	DDRwriteData("A",DECHANNEL_SPEED_14_PATH,temp1,936,CHANNAL_TABLE_LEN,deDdrChannalWrite_speed_14,deDdrChannalWrite1,0,4);
	DDRwriteData("A",DECHANNEL_SPEED_15_128KHOP_PATH,temp1,12288,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,9,4);
	DDRwriteData("A",DECHANNEL_SPEED_16_VOICE_PATH,temp1,936,CHANNAL_TABLE_LEN,deDdrChannalWrite3,deDdrChannalWrite1,0,4);
	DDRwriteData("A",DECHANNEL_SPEED_17_128KFIX_PATH,temp1,2544,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,10,4);
	DDRwriteData("A",DECHANNEL_SPEED_18_256KFIX_PATH,temp1,2544,CHANNAL_TABLE_LEN,deDdrChannalWrite,deDdrChannalWrite1,11,4);
/*
 * TurBo码内交织表
 */	
	DDRwriteData("A",TURBO_SPEED_1_64K_PATH,temp3,512,TURBO_TABLE_LEN,ddrTurBoWrite,deDdrChannalWrite1,0,4);
	DDRwriteData("A",TURBO_SPEED_2_128K_PATH,temp3,1024,TURBO_TABLE_LEN,ddrTurBoWrite,deDdrChannalWrite1,1,4);
	DDRwriteData("A",TURBO_SPEED_3_256K_PATH,temp3,2048,TURBO_TABLE_LEN,ddrTurBoWrite,deDdrChannalWrite1,2,4);
	DDRwriteData("A",TURBO_SPEED_4_512K_PATH,temp3,4048,TURBO_TABLE_LEN,ddrTurBoWrite,deDdrChannalWrite1,3,4);
	DDRwriteData("A",TURBO_SPEED_5_1024K_PATH,temp3,4048,TURBO_TABLE_LEN,ddrTurBoWrite,deDdrChannalWrite1,4,4);
	DDRwriteData("A",TURBO_SPEED_6_2048K_PATH,temp3,4048,TURBO_TABLE_LEN,ddrTurBoWrite1,deDdrChannalWrite1,0,4);
	DDRwriteData("A",TURBO_SPEED_7_4096K_PATH,temp3,4048,TURBO_TABLE_LEN,ddrTurBoWrite1,deDdrChannalWrite1,1,4);
	DDRwriteData("A",TURBO_SPEED_8_ZHUOJIAN_PATH,temp3,992,TURBO_TABLE_LEN,ddrTurBoWrite2,deDdrChannalWrite1,2,4);
	DDRwriteData("A",TURBO_SPEED_9_ZHUOJIAN_PATH,temp3,2816,TURBO_TABLE_LEN,ddrTurBoWrite2,deDdrChannalWrite1,3,4);
/*
 * TurBo码内解交织表
 */
	DDRwriteData("A",DETURBO_SPEED_1_64K_PATH,temp3,512,TURBO_TABLE_LEN,deDdrTurBoWrite,deDdrChannalWrite1,0,4);
	DDRwriteData("A",DETURBO_SPEED_2_128K_PATH,temp3,1024,TURBO_TABLE_LEN,deDdrTurBoWrite,deDdrChannalWrite1,1,4);
	DDRwriteData("A",DETURBO_SPEED_3_256K_PATH,temp3,2048,TURBO_TABLE_LEN,deDdrTurBoWrite,deDdrChannalWrite1,2,4);
	DDRwriteData("A",DETURBO_SPEED_4_512K_PATH,temp3,4048,TURBO_TABLE_LEN,deDdrTurBoWrite,deDdrChannalWrite1,3,4);
	DDRwriteData("A",DETURBO_SPEED_5_1024K_PATH,temp3,4048,TURBO_TABLE_LEN,deDdrTurBoWrite,deDdrChannalWrite1,4,4);
	DDRwriteData("A",DETURBO_SPEED_6_2048K_PATH,temp3,4048,TURBO_TABLE_LEN,deDdrTurBoWrite1,deDdrChannalWrite1,0,4);
	DDRwriteData("A",DETURBO_SPEED_7_4096K_PATH,temp3,4048,TURBO_TABLE_LEN,deDdrTurBoWrite1,deDdrChannalWrite1,1,4);
	DDRwriteData("A",DETURBO_SPEED_8_ZHUOJIAN_PATH,temp3,992,TURBO_TABLE_LEN,deDdrTurBoWrite2,deDdrChannalWrite1,2,4);
	DDRwriteData("A",DETURBO_SPEED_9_ZHUOJIAN_PATH,temp3,2816,TURBO_TABLE_LEN,deDdrTurBoWrite2,deDdrChannalWrite1,3,4);	
/*
 * CTC码内交织表
 */
	DDRwriteData("A",CTC_SPEED_10_5P3K_PATH,temp5,130,CTC_TABLE_LEN,ddrCTCWrite,deDdrChannalWrite1,0,4);	
	DDRwriteData("A",CTC_SPEED_11_12K_PATH,temp5,240,CTC_TABLE_LEN,ddrCTCWrite,deDdrChannalWrite1,1,4);	
	DDRwriteData("A",CTC_SPEED_12_18K_PATH,temp5,348,CTC_TABLE_LEN,ddrCTCWrite,deDdrChannalWrite1,2,4);	
	DDRwriteData("A",CTC_SPEED_13_36K_PATH,temp5,240,CTC_TABLE_LEN,ddrCTCWrite,deDdrChannalWrite1,3,4);	
	DDRwriteData("A",CTC_SPEED_14_PATH,temp5,234,CTC_TABLE_LEN,ddrCTCWrite_speed_14,deDdrChannalWrite1,0,4);
	DDRwriteData("A",CTC_SPEED_15_128KHOP_PATH,temp5,1536,CTC_TABLE_LEN,ddrCTCWrite,deDdrChannalWrite1,4,4);	
	DDRwriteData("A",CTC_SPEED_16_VOICE_PATH,temp5,234,CTC_TABLE_LEN,ddrCTCWrite1,deDdrChannalWrite1,0,4);
	DDRwriteData("A",CTC_SPEED_17_128KFIX_PATH,temp5,508,CTC_TABLE_LEN,ddrCTCWrite,deDdrChannalWrite1,5,4);	
	DDRwriteData("A",CTC_SPEED_18_256KFIX_PATH,temp5,1012,CTC_TABLE_LEN,ddrCTCWrite,deDdrChannalWrite1,6,4);	
/*
 * CTC码内交解织表
 */
	DDRwriteData("A",DECTC_SPEED_10_5P3K_PATH,temp5,130,CTC_TABLE_LEN,deDdrCTCWrite,deDdrChannalWrite1,0,4);	
	DDRwriteData("A",DECTC_SPEED_11_12K_PATH,temp5,240,CTC_TABLE_LEN,deDdrCTCWrite,deDdrChannalWrite1,1,4);	
	DDRwriteData("A",DECTC_SPEED_12_18K_PATH,temp5,348,CTC_TABLE_LEN,deDdrCTCWrite,deDdrChannalWrite1,2,4);	
	DDRwriteData("A",DECTC_SPEED_13_36K_PATH,temp5,240,CTC_TABLE_LEN,deDdrCTCWrite,deDdrChannalWrite1,3,4);	
	DDRwriteData("A",DECTC_SPEED_14_PATH,temp5,234,CTC_TABLE_LEN,deDdrCTCWrite_speed_14,deDdrChannalWrite1,0,4);
	DDRwriteData("A",DECTC_SPEED_15_128KHOP_PATH,temp5,1536,CTC_TABLE_LEN,deDdrCTCWrite,deDdrChannalWrite1,4,4);	
	DDRwriteData("A",DECTC_SPEED_16_VOICE_PATH,temp5,234,CTC_TABLE_LEN,deDdrCTCWrite1,deDdrChannalWrite1,0,4);
	DDRwriteData("A",DECTC_SPEED_17_128KFIX_PATH,temp5,508,CTC_TABLE_LEN,deDdrCTCWrite,deDdrChannalWrite1,5,4);	
	DDRwriteData("A",DECTC_SPEED_18_256KFIX_PATH,temp5,1012,CTC_TABLE_LEN,deDdrCTCWrite,deDdrChannalWrite1,6,4);
	
	printf("!!!!!~~ DDR WRITE OK ~~!!!!!\n");

	return ;
}

int DdrWriteInit()
{
	int ret;
	ret = taskSpawn("DdrwriteTask",120,0,0x800000,(FUNCPTR)DdrwriteTask,0,0,0,0,0,0,0,0,0,0);
	printf("DdrwriteTask is ok\r\n");
	return 0;
}
