#include <stdio.h>
#include <stdlib.h>
#include <taskLib.h>
#include <fcntl.h>
#include <rebootLib.h>
#include <stat.h>
#include <string.h>
#include <unistd.h>
#include <drv/timer/timerDev.h>
#include "selectMap.h"
#include "common.h"
#include "dma.h"
#include "gpreg.h"
#include "common_allfile.h"

void vuCfgLoad(char * fileName,int dev) {
	FILE *fp;
	char *fileBuf;
	struct stat statbuf;
	int fileLen = 0;
	stat(fileName, &statbuf);
	BoardInit();
	FpgaSelectmpSel(dev);
	fileLen = statbuf.st_size;
	printf("VU CFG File Size:%d\n\r",fileLen);
	if ((fp = fopen(fileName, "r")) == NULL) {
		printf("vuCfgLoad Open File Failed\n\r");
		return;
	}
	fileBuf = (char *) malloc(statbuf.st_size);
	fread(fileBuf, fileLen, 1, fp);
	fclose(fp);
	if(ERROR == DmaSend(fileBuf, fileLen))
	{
		printf("VU CFG DMA Timeout\n\r");
		return;
	}
	free(fileBuf);

	printf("VU CFG Finish\n\r");
}

void vuBitCfgLoad(char * fileName,int dev) {

	FILE *fp;
	char *fileBuf;
	char *pBuf;
	struct stat statbuf;
	int i;
	int fileLen = 0;
	char bitInfo[256];
	int timeBase = 0,dateBase = 0;
	if(-1 == stat(fileName, &statbuf))
	{
		;
	}
	FpgaSelectmpSel(dev);
	fileLen = statbuf.st_size;
	if(fileLen)
	printf("VU CFG File Size:%d\n\r",fileLen);

	if ((fp = fopen(fileName, "r")) == NULL) {
		printf("vuBitCfgLoad Open File Failed\n\r");
		return;
	}

	fileBuf = (char *) malloc(statbuf.st_size);
	fread(fileBuf, fileLen, 1, fp);			//filelen与1的位置似乎不对
	fclose(fp);
	pBuf = fileBuf;
	for(i = 0; i < 256; i++)
	{
		if(*pBuf == 0xFF)
		{
			break;
		}
		if(*pBuf == 'c')
		{
			dateBase = i;
		}
		if(*pBuf == 'd')
		{
			timeBase = i;
		}
		bitInfo[i] = *pBuf++;
	}
	printf("VU------date:%s\r\n",&bitInfo[dateBase+3]);
	printf("VU------time:%s\r\n",&bitInfo[timeBase+3]);

//	SelectMapPacket(0,0);
	if(ERROR == DmaSend(fileBuf, fileLen))
	{
		free(fileBuf);
		printf("VU CFG DMA Timeout\n\r");
		DmaReset();

	}
	else{
		printf("VU CFG Finish\n\r");
		free(fileBuf);
	}
	taskDelay(sysClkRateGet()*2);
	FpgaSelectmpLow();
}

/* *
 * 当bit文件超过64MB采用该函数分包下发
 * fileName		：文件路径
 * DMA_BASE_ADDR：DMA通道选择
 * */
void otherBitCfgLoad(char * fileName, int dev, unsigned int DMA_BASE_ADDR) {

	FILE *fp;
	char *fileBuf;
	char *pBuf;
	struct stat statbuf;
	int i;
	int fileLen = 0;
	char bitInfo[256];
	int timeBase = 0,dateBase = 0;
	char *printName = fileName + 8;
	int packCount = 0, sendLen = 0, remainLen = 0, writeLen = 0;
	
	if(-1 == stat(fileName, &statbuf))
	{
		;
	}
	FpgaSelectmpSel(dev);
	fileLen = statbuf.st_size;
	if(fileLen)
	printf("%s File Size:%d\n\r",printName,fileLen);

	if ((fp = fopen(fileName, "r")) == NULL) {
		printf("otherBitCfgLoad Open %s File Failed\n\r",printName);
		return;
	}

	fileBuf = (char *) malloc(statbuf.st_size);
	fread(fileBuf, fileLen, 1, fp);
	fclose(fp);
	pBuf = fileBuf;
	for(i = 0; i < 256; i++)
	{
		if(*pBuf == 0xFF)
		{
			break;
		}
		if(*pBuf == 'c')
		{
			dateBase = i;
		}
		if(*pBuf == 'd')
		{
			timeBase = i;
		}
		bitInfo[i] = *pBuf++;
	}
	printf("%s------Date:%s\r\n",printName,&bitInfo[dateBase+3]);
	printf("%s------Time:%s\r\n",printName,&bitInfo[timeBase+3]);

	sendLen = fileLen - i;
	
	remainLen = sendLen % SELECTMAP_ONE_PACKET_LEN;
	if(remainLen != 0)
		packCount = (sendLen / SELECTMAP_ONE_PACKET_LEN) + 1;
	else
		packCount = sendLen / SELECTMAP_ONE_PACKET_LEN;

	for(i = 0;i < packCount;i += 1)
	{
		printf("SelectMap Send Status:%d  %d  %d\n",i+1,packCount-(i+1),packCount);
		SelectMapPacket((packCount-1),i);

		writeLen = SELECTMAP_ONE_PACKET_LEN;
		if((remainLen != 0) && (i == (packCount-1)))
			writeLen = remainLen;

		if(ERROR == DmaSendSelect(DMA_BASE_ADDR, (pBuf+i*SELECTMAP_ONE_PACKET_LEN), writeLen))
		{
			printf("%s DMA Send Timeout\n",printName);
			DmaReset();
			break;
		}
	}
	if(i == packCount)
		printf("%s Loaded Finish\n",printName);
	else
		printf("%s Loaded Failed\n",printName);
	
	free(fileBuf);
//	FpgaSelectmpLow();
	*(unsigned int *)(0X7AA00024) = 0;
}

void sendV7Bit(char mode)
{
	if(mode == 0)
		vuBitCfgLoad("/mmc0:1/TX017_QDSZ_V7_TOP.bit",1);
	else	
		otherBitCfgLoad("/mmc0:1/TX017_QDSZ_V7_TOP.bit",1,DMA0_BASE_ADDR);
}

void sendK7Bit()
{
	otherBitCfgLoad("/mmc0:1/TX017_QDSZ_K7_TOP.bit",1,DMA1_BASE_ADDR);
}
