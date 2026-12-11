/* 
 * 	userAppMain.c
 * 	
 * 	Created on: 2023年7月4日
 *      Author: geweiwei
 *    describe: 主函数
         1. 版本信息处理
         2. 各模块初始化
    
 *
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vxWorks.h>
#include <ipProto.h>
#include <socket.h>
#include <math.h>

#include <stdio.h>
#include <semLib.h>
#include <msgQLib.h>
#include <taskLib.h>
#include <logLib.h>
#include <iv.h>
#include <intLib.h>

#include "common.h"
#include "dma.h"
#include "debugSysLog.h"
#include "mac.h"
#include "pldriver.h"
#include "selectMap.h"
#include "bram.h"
#include "gpreg.h"
#include "gpio_emio.h"
#include "FiberRecv.h"
#include "remoteUpdate.h"
#include "autoTest.h"
 
static CompileVersionBCD compileVersionBCD;
static CompileVersion compileVersion;
static char PsVersion[VERSION_BUF_LEN];
static char PlVersion[VERSION_BUF_LEN];
static char FpgaV7Version[VERSION_BUF_LEN];
static char FpgaK7Version[VERSION_BUF_LEN];
static char channelVersion[VERSION_BUF_LEN];
static char Version[VERSION_BUF_LEN] = "V0.00.05/2023.10.10"; 
unsigned int PsVersionBCD = 0;
unsigned int PlVersionBCD = 0;
unsigned int FpgaV7VersionBCD = 0;
unsigned int FpgaK7VersionBCD = 0;

SEM_ID semPowerSwitch_1;           /*远程开机信号量 */ 
SEM_ID semPowerSwitch_0;
#define QD_ID_CARD  123456
unsigned int DataDictionaryVersion[4] = {2023, 10, 7, 1}; //数据元素字典版本，年-月-日-序列号

char  DspVersion[VERSION_BUF_LEN];

void gpStatusAll();
void channelCtrlStatus();
void gpStatusAll01();
void gpStatusAll02();
void PSwitCtrlTaskInit();
void PowerSwiTaskClose();
void PowerSwiTaskOpen();
void PowerSwiTask1();
void PowerSwiTask0();
void CardIDRead();
void PowerSwitchCtrl(unsigned int Swit);
static void getCompileVersionBCD(CompileVersionBCD* pCompileVersionBCD)
{
	char CompileDateStr[] = __DATE__;
	char CompileTimeStr[] = __TIME__;
	const char *months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug","Sep", "Oct", "Nov", "Dec"};

	unsigned char i;
	unsigned char monthDec;
	
//	printf("%s %s\n",CompileDateStr,CompileTimeStr);
	
	pCompileVersionBCD->yearBCD  = (((CompileDateStr[ 7]-0x30) & 0xF)<<12) + (((CompileDateStr[ 8]-0x30) & 0xF) << 8)\
								  +(((CompileDateStr[ 9]-0x30) & 0xF)<< 4) + (((CompileDateStr[10]-0x30) & 0xF) << 0);
	pCompileVersionBCD->dayBCD   = (((CompileDateStr[ 4]-0x30) & 0xF)<< 4) + (((CompileDateStr[ 5]-0x30) & 0xF) << 0);
	*(CompileDateStr + 3) = 0;
	*(CompileDateStr + 6) = 0;	
  	for (i = 0; i < 12; i++)
  	{
    	if (!strcmp(CompileDateStr, months[i]))
    	{
    		monthDec = i + 1;
     	 	break;
    	}
  	}
  	pCompileVersionBCD->monthBCD = (((monthDec/10) & 0xF) << 4) + ((monthDec%10) & 0xF);  	
  	pCompileVersionBCD->hourBCD    = (((CompileTimeStr[ 0]-0x30) & 0xF)<< 4) + (((CompileTimeStr[ 1]-0x30) & 0xF) << 0);
  	pCompileVersionBCD->minuteBCD  = (((CompileTimeStr[ 3]-0x30) & 0xF)<< 4) + (((CompileTimeStr[ 4]-0x30) & 0xF) << 0);
  	pCompileVersionBCD->secondBCD  = (((CompileTimeStr[ 6]-0x30) & 0xF)<< 4) + (((CompileTimeStr[ 7]-0x30) & 0xF) << 0);
}

static void getCompileVersion(CompileVersion* pCompileVersion)
{
	char CompileDateStr[] = __DATE__;
	char CompileTimeStr[] = __TIME__;
	const char *months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug","Sep", "Oct", "Nov", "Dec"};

	unsigned char i;
	unsigned char monthDec;
	
//	printf("%s %s\n",CompileDateStr,CompileTimeStr);
	
	pCompileVersion->year  = atoi(CompileDateStr + 7);
  	*(CompileDateStr + 6) = 0;	
  	pCompileVersion->day   = atoi(CompileDateStr + 4);
	*(CompileDateStr + 3) = 0;	
  	for (i = 0; i < 12; i++)
  	{
    	if (!strcmp(CompileDateStr, months[i]))
    	{
    		monthDec = i + 1;
     	 	break;
    	}
  	}
  	pCompileVersion->month = monthDec;
  	
  	CompileTimeStr[2]=0;
  	pCompileVersion->hour    = atoi(CompileTimeStr + 0);
  	CompileTimeStr[5]=0;
  	pCompileVersion->minute  = atoi(CompileTimeStr + 3);
 	pCompileVersion->second  = atoi(CompileTimeStr + 6);

    sprintf(PsVersion, "%04d.%02d.%02d %02d:%02d:%02d", pCompileVersion->year, pCompileVersion->month, pCompileVersion->day, 
        pCompileVersion->hour, pCompileVersion->minute, pCompileVersion->second);

    return;
}

static int plBitstreamParse(char *version, unsigned char *pBuf8)
{
	unsigned int length, dateLen;
	//unsigned int swapsize = 0;
    int i;
	
	unsigned char * dataptr = (unsigned char *)pBuf8;
	
	/* 
	skip the first bytes of the bitsteam, their meaning is unknown 
	-------
	Field 1
	2 bytes 		 length 0x0009			 (big endian)
	9 bytes 		 some sort of header
	*/
	length = (*dataptr << 8) + *(dataptr + 1);
	dataptr += 2;	
	dataptr += length;

	/*
	get design name (identifier, length, string)
	-------
	Field 2
	2 bytes 		 length 0x0001
	1 byte			 key 0x61				 (The letter "a")
	*/
	length = (*dataptr << 8) + *(dataptr + 1);	
	dataptr += 2;
	if (*dataptr++ != 0x61) /* 'a'*/
	{
		printf("Design name id not recognized in bitstream \n");
		return -1;
	}

	/*
	Field 3
	2 bytes 		 length 0x000a			 (value depends on file name length)
	10 bytes		 string design name "xform.ncd" (including a trailing 0x00)
	*/
	length = (*dataptr << 8) + *(dataptr + 1);	
	dataptr += 2;
	//printf("  Design Filename = \"%s\" \n", dataptr);	
	dataptr += length;
	
	/* 
	get part number (identifier, length, string)
	-------
	Field 4
	1 byte			 key 0x62				 (The letter "b")
	2 bytes 		 length 0x000c			 (value depends on part name length)
	12 bytes		 string part name "v1000efg860" (including a trailing 0x00)
	*/
	if (*dataptr++ != 0x62)  /* 'b'*/
	{
		printf("Part number id not recognized in bitstream \n");
		return -1;
	}
	length = (*dataptr << 8) + *(dataptr + 1);
	dataptr += 2;
	printf("  Part Number     = \"%s\" \n", dataptr);
	dataptr += length;

	/* 
	get date (identifier, length, string) 
	-------
	Field 5
	1 byte			 key 0x63				 (The letter "c")
	2 bytes 		 length 0x000b
	11 bytes		 string date "2001/08/10"  (including a trailing 0x00)
	*/
	if (*dataptr++ != 0x63)  /* 'c'*/
	{
		printf("Date identifier not recognized in bitstream \n");
		return -1;
	}
	length = (*dataptr << 8) + *(dataptr+1);
	dataptr += 2;
	printf("  Date            = \"%s\" \n", dataptr);
    
    memcpy(version, dataptr, length);
    for(i = 0; i < length; i++)
    {
        if (version[i] == '/')
        {
            version[i] = '.';
        }
    }
    version[length - 1] = ' ';
    dateLen = length;
    
	dataptr += length;

	/* 
	get time (identifier, length, string)
	-------
	Field 6
	1 byte			 key 0x64				 (The letter "d")
	2 bytes 		 length 0x0009
	9 bytes 		 string time "06:55:04"    (including a trailing 0x00)
	*/
	if (*dataptr++ != 0x64)  /* 'd'*/
	{
		printf("Time identifier not recognized in bitstream \n");
		return -1;
	}
	length = (*dataptr << 8) + *(dataptr+1);
	dataptr += 2;
	printf("  Time            = \"%s\" \n", dataptr);

    memcpy(version + dateLen, dataptr, length);
    
	dataptr += length;

	return 0;
}

static int readFpgaVersion(char *FpgaVerison,  char *filePath)
{
    FILE *fp; 
    unsigned char fileBuf[128];
    int ret, len;

    fp = fopen(filePath, "r");
    if (fp == NULL)
    {
        printf("Open %s error.\n", filePath);
        return -1;
    }

    fseek(fp, 0, SEEK_SET); 
    
    len = fread(fileBuf, 1, 128, fp);
    if (len != 128)
    {
        printf("Read %s error.\n", filePath);
        return -1;
    }
    
    printf("%s\n", filePath);
    ret = plBitstreamParse(FpgaVerison, fileBuf);
    if (ret != 0)
    {
        printf("Parse %s error.\n", filePath);
        return -1;
    }
    
    printf("Version:%s\n\n", FpgaVerison);

    fclose(filePath);

    return 0;    

}

/*
 * data format：
 * 版本字符串中
 * 0123  ：   年
 * 56    ：   月
 * 89    ：   日
 * 11 12 :  时
 * 14 15 ：   分
 * 16 17 ：   秒
 * 函数功能：flag = 0将字符串中的年月日的ASCII值拼接为32位的无符号数,flag = 1将字符串中的月日时分的ASCII值拼接为32位的无符号数
 * author:  龙强强
 * 初版完成时间：2024-3-14 16:38:31
 * 后续修订：
 * version1：添加flag用于区分拼接不同的数据，分别满足ps打印与matlab上位机的需求。2024-3-14 16:57:05
 * version2：
 * */ 
void turnChar2BCD(unsigned int *BCDcode,char *VersionBCD,int len,unsigned int  intv,unsigned int flag)
{
	int i,interval,leftshift;
	int j = 0;
	if(flag == 0)
	{
		for(i = 0;i < len;i++)
		{
			if((i == 4) || (i == 7))     
			{
				continue;
			}
			else
			{
				j++;
				interval = intv;
				leftshift = 32 - intv * j;         
//				*BCDcode |= (atoi(*(VersionBCD + i)) << leftshift);			//移位拼接
				*BCDcode |= (((unsigned int)(*(VersionBCD + i)) - 48) << leftshift);			
			}
		}
	}
	
	else if(flag == 1)
	{
		for(i = 5;i < len;i++)
		{
			if((i == 7) || (i == 10)|| (i == 13))     
			{
				continue;
			}
			else
			{
				j++;
				interval = intv;
				leftshift = 32 - intv * j; 			
				*BCDcode |= (((unsigned int)(*(VersionBCD + i)) - 48) << leftshift);			
			}
		}
	}
	else
	{
		;
	}
	return ;
}

/**
 * 函数名:getTotalVersion
 * 
 * 作用:获取各个软件的版本号
 */
void getTotalVersion()
{
	unsigned short crc;
	unsigned int a,b,c,d,e,f,g,h;
    memset (PsVersion, 0, VERSION_BUF_LEN);
    memset (PlVersion, 0, VERSION_BUF_LEN);
    memset (FpgaV7Version, 0, VERSION_BUF_LEN);
    memset (FpgaK7Version, 0, VERSION_BUF_LEN);

	
    getCompileVersion(&compileVersion);
    getCompileVersionBCD(&compileVersionBCD);
	printf("\nApp Version:  %04X.%02X.%02X ",compileVersionBCD.yearBCD,compileVersionBCD.monthBCD,compileVersionBCD.dayBCD);
	printf("%02X:%02X:%02X\n",compileVersionBCD.hourBCD,compileVersionBCD.minuteBCD,compileVersionBCD.secondBCD);	
    readFpgaVersion(PlVersion, PL_FPGA_FILE_PATH);
    readFpgaVersion(FpgaV7Version, F1_FPGA_FILE_PATH);
    readFpgaVersion(FpgaK7Version, F3_FPGA_FILE_PATH);
    
    turnChar2BCD(&PsVersionBCD,PsVersion,16,4,1);
    turnChar2BCD(&PlVersionBCD,PlVersion,16,4,1);
    turnChar2BCD(&FpgaV7VersionBCD,FpgaV7Version,16,4,1);
    turnChar2BCD(&FpgaK7VersionBCD,FpgaK7Version,16,4,1);
	taskDelay(5);  
 
    printf("PsVersion:	2024.%x.%x  %x:%x\n",((PsVersionBCD & 0xFF000000)>>24),((PsVersionBCD & 0x00FF0000)>>16),((PsVersionBCD & 0x0000FF00)>>8),(PsVersionBCD & 0x000000FF));
    printf("PlVersion:	2024.%x.%x  %x:%x\n",((PlVersionBCD & 0xFF000000)>>24),((PlVersionBCD & 0x00FF0000)>>16),((PlVersionBCD & 0x0000FF00)>>8),(PlVersionBCD & 0x000000FF));
    printf("V7Version:	2024.%x.%x  %x:%x\n",((FpgaV7VersionBCD & 0xFF000000)>>24),((FpgaV7VersionBCD & 0x00FF0000)>>16),((FpgaV7VersionBCD & 0x0000FF00)>>8),(FpgaV7VersionBCD & 0x000000FF));
    printf("K7Version:	2024.%x.%x  %x:%x\n",((FpgaK7VersionBCD & 0xFF000000)>>24),((FpgaK7VersionBCD & 0x00FF0000)>>16),((FpgaK7VersionBCD & 0x0000FF00)>>8),(FpgaK7VersionBCD & 0x000000FF));
    
    memcpy(SoftWareVersion, &PsVersionBCD, 4);
    memcpy(SoftWareVersion + 4, &PlVersionBCD, 4);
    memcpy(SoftWareVersion + 2 * 4, &FpgaV7VersionBCD, 4);
    memcpy(SoftWareVersion + 3 * 4, &FpgaK7VersionBCD, 4);

    crc = crc16_check(SoftWareVersion,(unsigned short )(190));
    SoftWareVersion[191] = (crc >> 8) & 0xFF;
    SoftWareVersion[190] = crc & 0xFF;

}
void getTotalVer()
{
	unsigned short crc;
	unsigned int a,b,c,d,e,f,g,h;
    memset (PsVersion, 0, VERSION_BUF_LEN);
    memset (PlVersion, 0, VERSION_BUF_LEN);
    memset (FpgaV7Version, 0, VERSION_BUF_LEN);
    memset (FpgaK7Version, 0, VERSION_BUF_LEN);

	
    getCompileVersion(&compileVersion);
    getCompileVersionBCD(&compileVersionBCD);
	printf("\nApp Version:  %04X.%02X.%02X ",compileVersionBCD.yearBCD,compileVersionBCD.monthBCD,compileVersionBCD.dayBCD);
	printf("%02X:%02X:%02X\n",compileVersionBCD.hourBCD,compileVersionBCD.minuteBCD,compileVersionBCD.secondBCD);	
    readFpgaVersion(PlVersion, PL_FPGA_FILE_PATH);
    readFpgaVersion(FpgaV7Version, F1_FPGA_FILE_PATH);
    readFpgaVersion(FpgaK7Version, F3_FPGA_FILE_PATH);
    
    turnChar2BCD(&PsVersionBCD,PsVersion,16,4,1);
    turnChar2BCD(&PlVersionBCD,PlVersion,16,4,1);
    turnChar2BCD(&FpgaV7VersionBCD,FpgaV7Version,16,4,1);
    turnChar2BCD(&FpgaK7VersionBCD,FpgaK7Version,16,4,1);
	taskDelay(5);  
 
    printf("PsVersion:	2024.%x.%x  %x:%x\n",((PsVersionBCD & 0xFF000000)>>24),((PsVersionBCD & 0x00FF0000)>>16),((PsVersionBCD & 0x0000FF00)>>8),(PsVersionBCD & 0x000000FF));
    printf("PlVersion:	2024.%x.%x  %x:%x\n",((PlVersionBCD & 0xFF000000)>>24),((PlVersionBCD & 0x00FF0000)>>16),((PlVersionBCD & 0x0000FF00)>>8),(PlVersionBCD & 0x000000FF));
    printf("V7Version:	2024.%x.%x  %x:%x\n",((FpgaV7VersionBCD & 0xFF000000)>>24),((FpgaV7VersionBCD & 0x00FF0000)>>16),((FpgaV7VersionBCD & 0x0000FF00)>>8),(FpgaV7VersionBCD & 0x000000FF));
    printf("K7Version:	2024.%x.%x  %x:%x\n",((FpgaK7VersionBCD & 0xFF000000)>>24),((FpgaK7VersionBCD & 0x00FF0000)>>16),((FpgaK7VersionBCD & 0x0000FF00)>>8),(FpgaK7VersionBCD & 0x000000FF));
    
    memcpy(SoftWareVersion, &PsVersionBCD, 4);
    memcpy(SoftWareVersion + 4, &PlVersionBCD, 4);
    memcpy(SoftWareVersion + 2 * 4, &FpgaV7VersionBCD, 4);
    memcpy(SoftWareVersion + 3 * 4, &FpgaK7VersionBCD, 4);

    crc = crc16_check(SoftWareVersion,(unsigned short )(190));
    SoftWareVersion[191] = (crc >> 8) & 0xFF;
    SoftWareVersion[190] = crc & 0xFF;

}
/*
PS PL 程序加载握手协议
*/
int checkZ7Status()
{
    int i;

    for (i = 0; i < 3000; i++)
    {
        if(BramCtrlRead(4) != 0x5F5F5F5F)
        {
            taskDelay(1);
            continue;
        }
        else
        {
            return 0;
        }
    }  
    return -1;
}
unsigned int CardIdNum[4] = {0}; 
unsigned int CardIdNumber = 0;
unsigned int g_uw_test_Mode = 1;
#if 1
int main(void)
{
	int ret;

    sysClkRateSet(1000);
    CardIDRead();
    CardIdNumber = CardIdNum[3];
    printf("前端写入的厂家识别号为%d\n",CardIdNumber);

    logMsg("\nSYS_CLK_RATE:%d\n", sysClkRateGet(), 2, 3, 4, 5, 6);
	logMsg("app running!\n\r", 1, 2, 3, 4, 5, 6);
	taskDelay(3); 
	if (access(PL_FPGA_FILE_PATH, F_OK) != 0)	  //pl 程序加载 配置文件不存在
	{
		logMsg("%s not exist.\n", PL_FPGA_FILE_PATH, 2, 3, 4, 5, 6);
        return -1;        
    } 
    testvx_update_bit2(PL_FPGA_FILE_PATH);

    taskDelay(sysClkRateGet());
    ret = checkZ7Status();
    if (ret != 0)
	{
		logMsg("checkZ7Status is failure!\n\r", 1, 2, 3, 4, 5, 6);
		return ERROR;
	}
    BramCtrlWrite(32,CardIdNumber);   	
    taskDelay(sysClkRateGet()/10);
	/* DMA中断初始化 */
	DmaIntInit();
	printf("IntInit End\n");
	taskDelay(4); 
	/* DMA通道初始化 */
	DmaInit();
	printf("DmaInit End\n");
	taskDelay(4); 
	/* GPIO初始化 */
	GpioEmioInit();
	printf("GpioEmioInit End\n");
#if 0
	/* 加载 V7 bit文件 */
	vuBitCfgLoad(F1_FPGA_FILE_PATH,1);
	/* 加载 K7 bit文件 */
#ifdef QD_APP	
	vuBitCfgLoad(F3_FPGA_FILE_PATH,3);
#endif
#endif
	/* 防止打印乱码 */
	taskDelay(5); 
	getCompileVersionBCD(&compileVersionBCD);
	printf("\nApp Version:  %04X.%02X.%02X ",compileVersionBCD.yearBCD,compileVersionBCD.monthBCD,compileVersionBCD.dayBCD);
	printf("%02X:%02X:%02X\n",compileVersionBCD.hourBCD,compileVersionBCD.minuteBCD,compileVersionBCD.secondBCD);	
    sysClkRateSet(1000);
    printf("\nSYS_CLK_RATE:%d\n\n", sysClkRateGet());
#if 0
    getTotalVersion();    //开机的时候加载
    gpStatusAll();
#endif 
	taskDelay(3); 
    FibreRecvAckbackInit();/* pl中断时隙前初始化*/
	int_pldriver_work();
	/* 应用启动动画 */
    TODIntInit();    
    logMsg("TODIntInit is ok\n", 1, 2, 3, 4, 5, 6);
    halfSecIntInit();
    logMsg("halfSecIntInit is ok\n", 1, 2, 3, 4, 5, 6);
    readTimeDelayInit();
    readFreqMonitorInit();
    ddrInit();

    BramCtrlWrite(32,CardIdNumber);   										//前端写厂家识别号，配置文件读取写入
    taskDelay(sysClkRateGet()/10);
    BramCtrlWrite(8, 0xAFAFAFAF); 
#if 1
    for(int i = 0;i < 10000;i++)
    {
    	taskDelay(sysClkRateGet()/10000);
        if(0xffffffff == BramCtrlRead(20))
        {
            printf("主机厂家识别号为:%d\n",BramCtrlRead(36));   				//前端读主机厂家识别号 
            break;
        }
    }
#else
    while(1)
    {
        if(0xffffffff == BramCtrlRead(20))
        {
            printf("主机厂家识别号为:%d\n",BramCtrlRead(36));   				//前端读主机厂家识别号 
            break;
        }
        
    }
#endif
	logMsg("App Init Successed.\n", 1, 2, 3, 4, 5, 6);
	taskDelay(5); 
	matlabAuto();//自动测试
	taskDelay(sysClkRateGet());    							//为信道状态上报预留时间
	channelCtrlStatus();
	RemoteUpdateInit();
	threadDefaultPare();
	PSwitCtrlTaskInit();
	PowerCtrlTaskInit();
	printf("PowerSwitchCtrlTaskInit  OK.\n");  
	logMsg("RemoteUpdate Init OK.\n", 1, 2, 3, 4, 5, 6);    //RemoteUpdateInit
//	g_u32_PowerSwitchProtect = 1;
//	semGive(semPowerSwi_1);
//	g_u32_PowerSwitchProtect = 3;
//	printf("bRamvalue is:%08x\n",BramCtrlRead(24));
//	printf("bRamvalue is:%08x\n",BramCtrlRead(28));
	while(1)
	{
		if(1 == g_uw_test_Mode)
		{
			gpStatusAll02();
		}
		else
		{
			gpStatusAll();
		}
		fiberSendRadioState(FIBER_DOWN_APPVERSION);
		taskDelay(sysClkRateGet());
		fiberSendRadioState(FIBER_DOWN_STATE);
		taskDelay(sysClkRateGet()*5);
	}
	return 0;
}
#else
int main(void)
{
	int ret;
    sysClkRateSet(1000);
    logMsg("\nSYS_CLK_RATE:%d\n", sysClkRateGet(), 2, 3, 4, 5, 6);
	logMsg("app running!\n\r", 1, 2, 3, 4, 5, 6);
	taskDelay(3); 
	if (access(PL_FPGA_FILE_PATH, F_OK) != 0)	  //pl 程序加载 配置文件不存在
	{
		logMsg("%s not exist.\n", PL_FPGA_FILE_PATH, 2, 3, 4, 5, 6);
        return -1;        
    } 
    testvx_update_bit2(PL_FPGA_FILE_PATH);

    taskDelay(sysClkRateGet());
    ret = checkZ7Status();

    taskDelay(sysClkRateGet()/10);
	/* DMA中断初始化 */
	DmaIntInit();
	printf("IntInit End\n");
	taskDelay(4); 
	/* DMA通道初始化 */
	DmaInit();
	printf("DmaInit End\n");
	taskDelay(4); 
	/* GPIO初始化 */
	GpioEmioInit();
	printf("GpioEmioInit End\n");
#if 1
	/* 加载 V7 bit文件 */
	vuBitCfgLoad(F1_FPGA_FILE_PATH,1);
	/* 加载 K7 bit文件 */
#ifdef QD_APP	
	vuBitCfgLoad(F3_FPGA_FILE_PATH,3);
#endif
#endif
	/* 防止打印乱码 */
	taskDelay(5); 
	getCompileVersionBCD(&compileVersionBCD);
	printf("\nApp Version:  %04X.%02X.%02X ",compileVersionBCD.yearBCD,compileVersionBCD.monthBCD,compileVersionBCD.dayBCD);
	printf("%02X:%02X:%02X\n",compileVersionBCD.hourBCD,compileVersionBCD.minuteBCD,compileVersionBCD.secondBCD);	
    sysClkRateSet(1000);
    printf("\nSYS_CLK_RATE:%d\n\n", sysClkRateGet());
    getTotalVersion();    //开机的时候加载
    gpStatusAll();
	taskDelay(3); 
    FibreRecvAckbackInit();/* pl中断时隙前初始化*/
	int_pldriver_work();
	/* 应用启动动画 */
    TODIntInit();    
    logMsg("TODIntInit is ok\n", 1, 2, 3, 4, 5, 6);
    halfSecIntInit();
    logMsg("halfSecIntInit is ok\n", 1, 2, 3, 4, 5, 6);
    readTimeDelayInit();
    ddrInit();
    taskDelay(sysClkRateGet()/10);

	logMsg("App Init Successed.\n", 1, 2, 3, 4, 5, 6);
	taskDelay(5); 
	taskDelay(sysClkRateGet());    							//为信道状态上报预留时间
	channelCtrlStatus();
	printf("PowerSwitchCtrlTaskInit  OK.\n");  
	while(1)
	{
		taskDelay(sysClkRateGet()*5);
	}
	return 0;
}


#endif
unsigned int changeGpClkSwitch(unsigned int switch_t)
{	
	unsigned int 	clk_switch 	 = 0;
	unsigned int    low_bit      = 0xfffffffe;
	switch_t					 = (switch_t & 0x1);
	clk_switch   				 = BramInfoRead(GP_BASE,0x20);
	low_bit						 = (clk_switch & low_bit);
	low_bit						 = (switch_t | low_bit);

	BramInfoWrite(GP_BASE,0x20,low_bit);
	printf("the clk_switch is:%d\n",low_bit);
	return low_bit;
}


void gpStatusAll()
{
	unsigned int  status_all 	 	 = 0;
	unsigned char power_load   	     = 0;
	unsigned char clk_load      	 = 0;
	unsigned char data_load   	  	 = 0;
	unsigned char k7_load     	 	 = 0;
	unsigned char v7_load    		 = 0;
	unsigned int  tempreture_all	 = 0;
	unsigned int  tempreture_z7 	 = 0;
	unsigned int  tempreture_k7 	 = 0;
	float tempreture_z7_actual  	 = 0;
	float tempreture_k7_actual   	 = 0;
	status_all           		 	 = BramInfoRead(GP_BASE,0);
	tempreture_all   				 = BramInfoRead(GP_BASE,0x0c);
	
	int i;
	
	memcpy(radioState, &status_all, 4);
	memcpy(radioState + 4, &tempreture_all, 4);
/*初始状态上报*/
	power_load = (status_all >> 4)&0x01;
	clk_load   = (status_all >> 3)&0x01;
	data_load  = (status_all >> 2)&0x01;
	k7_load    = (status_all >> 1)&0x01;
	v7_load	   = (status_all >> 0)&0x01;
	tempreture_z7 = (tempreture_all >> 16)&0xffff;
	tempreture_k7 = (tempreture_all)&0xffff;
	tempreture_z7_actual = (tempreture_z7 / 130.04) - 273.15;
	tempreture_k7_actual = (tempreture_k7 / 130.04) - 273.15;
	if(tempreture_z7_actual > 0){
		printf("z7温度为：%f 摄氏度\n",tempreture_z7_actual);
	}else{
		printf("z7温度获取异常\n");
	}
	if(tempreture_k7_actual > 0){
		printf("k7温度为：%f 摄氏度\n",tempreture_k7_actual);
	}else{
		printf("k7温度获取异常\n");
	}
	if(power_load == 1){
		printf("电源加载成功\n");
	}else {
		printf("电源未加载成功\n");
	}
	if(clk_load == 1){
		printf("时钟加载成功\n");
	}else {
		printf("时钟未加载成功\n");
	}
	if(data_load == 1){
		printf("数据加载成功\n");
	}else {
		printf("数据未加载成功\n");
	}
	if(k7_load == 1){
		printf("k7加载成功\n");
	}else {
		for(i = 0; i < 3; i++)
		{
			if(k7_load != 1)
			{
				vuBitCfgLoad(F3_FPGA_FILE_PATH,1);
				taskDelay(sysClkRateGet()/10); 
				status_all           		 	 = BramInfoRead(GP_BASE,0);
				memcpy(radioState, &status_all, 4);
				k7_load    = (status_all >> 1)&0x01;
			}
			else
			{
				break;
			}
		}
		if(k7_load == 1)
		{
			printf("k7加载成功\n");
		}
		else
		{
			printf("k7未加载成功\n");
		}
	}
	if(v7_load == 1){
		printf("v7加载成功\n");
	}else {
		for(i = 0; i < 3; i++)
		{
			if(v7_load != 1)
			{
				vuBitCfgLoad(F1_FPGA_FILE_PATH,1);
				taskDelay(sysClkRateGet()/10); 
				status_all           		 	 = BramInfoRead(GP_BASE,0);
				memcpy(radioState, &status_all, 4);
				v7_load	   = (status_all >> 0)&0x01;
			}
			else
			{
				break;
			}
		}
		if(v7_load == 1)
		{
			printf("v7加载成功\n");
		}
		else
		{
			printf("v7未加载成功\n");
		}
	}
}

void gpStatusAll01()
{
	unsigned int  status_all 	 	 = 0;
	unsigned char power_load   	     = 0;
	unsigned char clk_load      	 = 0;
	unsigned char data_load   	  	 = 0;
	unsigned char k7_load     	 	 = 0;
	unsigned char v7_load    		 = 0;
	unsigned int  tempreture_all	 = 0;
	unsigned int  tempreture_z7 	 = 0;
	unsigned int  tempreture_k7 	 = 0;
	float tempreture_z7_actual  	 = 0;
	float tempreture_k7_actual   	 = 0;
	status_all           		 	 = BramInfoRead(GP_BASE,0);
	tempreture_all   				 = BramInfoRead(GP_BASE,0x0c);
	
	int i;
	
	memcpy(radioState, &status_all, 4);
	memcpy(radioState + 4, &tempreture_all, 4);
/*初始状态上报*/
	power_load = (status_all >> 4)&0x01;
	clk_load   = (status_all >> 3)&0x01;
	data_load  = (status_all >> 2)&0x01;
	k7_load    = (status_all >> 1)&0x01;
	v7_load	   = (status_all >> 0)&0x01;
	tempreture_z7 = (tempreture_all >> 16)&0xffff;
	tempreture_k7 = (tempreture_all)&0xffff;
	tempreture_z7_actual = (tempreture_z7 / 130.04) - 273.15;
	tempreture_k7_actual = (tempreture_k7 / 130.04) - 273.15;
	if(tempreture_z7_actual > 0){
		printf("z7温度为：%f 摄氏度\n",tempreture_z7_actual);
	}else{
		printf("z7温度获取异常\n");
	}
	if(tempreture_k7_actual > 0){
		printf("k7温度为：%f 摄氏度\n",tempreture_k7_actual);
	}else{
		printf("k7温度获取异常\n");
	}
	if(power_load == 1){
		printf("电源加载成功\n");
	}else {
		printf("电源未加载成功\n");
	}
	if(clk_load == 1){
		printf("时钟加载成功\n");
	}else {
		printf("时钟未加载成功\n");
	}
	if(data_load == 1){
		printf("数据加载成功\n");
	}else {
		printf("数据未加载成功\n");
	}
	if(k7_load == 1){
		printf("k7加载成功\n");
	}else {
		printf("k7未加载成功\n");
	}
	if(v7_load == 1){
		printf("v7加载成功\n");
	}else {
		printf("v7未加载成功\n");
		
	}
}
void gpStatusAll02()
{
	unsigned int  status_all 	 	 = 0;
	unsigned char power_load   	     = 0;
	unsigned char clk_load      	 = 0;
	unsigned char data_load   	  	 = 0;
	unsigned char k7_load     	 	 = 0;
	unsigned char v7_load    		 = 0;
	unsigned int  tempreture_all	 = 0;
	unsigned int  tempreture_z7 	 = 0;
	unsigned int  tempreture_k7 	 = 0;
	float tempreture_z7_actual  	 = 0;
	float tempreture_k7_actual   	 = 0;
	status_all           		 	 = BramInfoRead(GP_BASE,0);
	tempreture_all   				 = BramInfoRead(GP_BASE,0x0c);
	
	int i;
	
	memcpy(radioState, &status_all, 4);
	memcpy(radioState + 4, &tempreture_all, 4);
/*初始状态上报*/
	power_load = (status_all >> 4)&0x01;
	clk_load   = (status_all >> 3)&0x01;
	data_load  = (status_all >> 2)&0x01;
	k7_load    = (status_all >> 1)&0x01;
	v7_load	   = (status_all >> 0)&0x01;
	tempreture_z7 = (tempreture_all >> 16)&0xffff;
	tempreture_k7 = (tempreture_all)&0xffff;
	tempreture_z7_actual = (tempreture_z7 / 130.04) - 273.15;
	tempreture_k7_actual = (tempreture_k7 / 130.04) - 273.15;
	if(tempreture_z7_actual > 0){
		;
	}else{
		printf("z7温度获取异常\n");
	}
	if(tempreture_k7_actual > 0){
		;
	}else{
		;
	}
	if(power_load == 1){
		;
	}else {
		;
	}
	if(clk_load == 1){
		;
	}else {
		;
	}
	if(data_load == 1){
		;
	}else {
		printf("数据未加载成功\n");
	}
	if(k7_load == 1){
		;
	}else {
		printf("k7未加载成功\n");
	}
	if(v7_load == 1){
		;
	}else {
		printf("v7未加载成功\n");
		
	}
}
void channelCtrlStatus(){
	unsigned int  channel_status_all	 = 0;
	
	unsigned int check_volt_140v    		    =  0;
	unsigned int check_volt_200v	 		    =  0;
	unsigned int check_volt_12v      	   		=  0;
	unsigned int check_volt_neg_5v		        =  0;				
	unsigned int m_loop_lose_lock               =  0;
	unsigned int s_loop_lose_lock	            =  0;
	unsigned int assist_loop_lose_lock_1        =  0;
	unsigned int assist_loop_lose_lock_2        =  0;
	unsigned int assist_loop_lose_lock_3        =  0;
	unsigned int assist_loop_lose_lock_4        =  0;
	unsigned int loop_lose_lock_2		        =  0;
	unsigned int power_too_high     		    =  0;
	unsigned int power_too_low			    	=  0;
	unsigned int SWR_status    	   		   		=  0;
	unsigned int send_mid_freq	   		    	=  0;
	unsigned int power_stimilate			    =  0;
	unsigned int power_tempreture		  	    =  0;
	unsigned int channel_tempreture             =  0;
	unsigned int d_power_tempreture  	        =  0;
	unsigned int channel_ctrl_tempreture        =  0;
	unsigned int work_wave_mode            		=  0;
	
	channel_status_all          	 	 = BramInfoRead(GP_BASE,0x04);
	memcpy(radioState + 8, &channel_status_all, 4);
	check_volt_140v    		 = (channel_status_all >> 31) & 0x01;
	check_volt_200v	 		 = (channel_status_all >> 30) & 0x01;
	check_volt_12v      	 = (channel_status_all >> 29) & 0x01;
	check_volt_neg_5v		 = (channel_status_all >> 28) & 0x01;
	
	m_loop_lose_lock         = (channel_status_all >> 27) & 0x01;
	s_loop_lose_lock	     = (channel_status_all >> 26) & 0x01;
	assist_loop_lose_lock_1  = (channel_status_all >> 25) & 0x01;
	assist_loop_lose_lock_2  = (channel_status_all >> 24) & 0x01;
	assist_loop_lose_lock_3  = (channel_status_all >> 23) & 0x01;
	assist_loop_lose_lock_4	 = (channel_status_all >> 22) & 0x01;
	loop_lose_lock_2		 = (channel_status_all >> 21) & 0x01;
	
	power_too_high     		 = (channel_status_all >> 20) & 0x01;
	power_too_low			 = (channel_status_all >> 19) & 0x01;
	
	SWR_status    	   		 = (channel_status_all >> 18) & 0x01;
	send_mid_freq	   		 = (channel_status_all >> 17) & 0x01;
	power_stimilate			 = (channel_status_all >> 16) & 0x01;
	power_tempreture		 = (channel_status_all >> 15) & 0x01;
	channel_tempreture       = (channel_status_all >> 14) & 0x01;
	d_power_tempreture  	 = (channel_status_all >> 13) & 0x01;
	
	channel_ctrl_tempreture  = (channel_status_all >> 12) & 0x01;
	work_wave_mode           = (channel_status_all >> 11) & 0x01;
	
	if(check_volt_140v == 1){
		printf("140v检测正常\n");
	}else{
		printf("140v检测异常\n");
	}
	if(check_volt_200v == 1){
		printf("200v检测正常\n");
	}else{
		printf("200v检测异常\n");
	}
	if(check_volt_12v == 1){
		printf("12v检测正常\n");
	}else{
		printf("12v检测异常\n");
	}
	if(check_volt_neg_5v == 1){
		printf("-5v检测正常\n");
	}else{
		printf("-5v检测异常\n");
	}
	if(m_loop_lose_lock == 1){
		printf("主环本振正常\n");
	}else{
		printf("主环本振失锁\n");
	}
	if(s_loop_lose_lock == 1){
		printf("副环本振正常\n");
	}else{
		printf("副环本振失锁\n");
	}
	if(assist_loop_lose_lock_1 == 1){
		printf("辅收1本振正常\n");
	}else{
		printf("辅收1本振失锁\n");
	}
	if(assist_loop_lose_lock_2 == 1){
		printf("辅收2本振正常\n");
	}else{
		printf("辅收2本振失锁\n");
	}
	if(assist_loop_lose_lock_3 == 1){
		printf("辅收3本振正常\n");
	}else{
		printf("辅收3本振失锁\n");
	}
	if(assist_loop_lose_lock_4 == 1){
		printf("辅收4本振正常\n");
	}else{
		printf("辅收4本振失锁\n");
	}
	if(loop_lose_lock_2 == 1){
		printf("二本振正常\n");
	}else{
		printf("二本振失锁\n");
	}
	if(power_too_high == 1){
		printf("功率正常\n");
	}else{
		printf("功率过高\n");
	}
	if(power_too_low == 1){
		printf("功率正常\n");
	}else{
		printf("功率过低\n");
	}
	if(SWR_status == 1){
		printf("驻波比正常\n");
	}else{
		printf("驻波比异常\n");
	}
	if(send_mid_freq == 1){
		printf("发中频正常\n");
	}else{
		printf("发中频异常\n");
	}
	if(power_stimilate == 1){
		printf("功放激励正常\n");
	}else{
		printf("功放激励异常\n");
	}
	if(power_tempreture == 1){
		printf("功放温度正常\n");
	}else{
		printf("功放温度异常\n");
	}
	if(channel_tempreture == 1){
		printf("信道温度正常\n");
	}else{
		printf("信道温度异常\n");
	}
	if(d_power_tempreture == 1){
		printf("电源温度正常\n");
	}else{
		printf("电源温度异常\n");
	}
	if(channel_ctrl_tempreture == 1){
		printf("信道控制温度正常\n");
	}else{
		printf("信道控制温度异常\n");
	}
	if(work_wave_mode == 1){
		printf("工作波形为1.0波形\n");
	}else{
		printf("工作波形为1.5波形\n");
	}
	
}

void setLandingMode(int type)
{
	if(type == 1)
	{
		gpio_set_output_val(60,1);
		printf("当前配置为着舰模式\n");
	}
	else if(type == 0)
	{
		gpio_set_output_val(60,0);
		printf("当前配置正常模式\n");
	}
	else
	{
		printf("输入非法\n");
	}
}
/*内外同步指示配置*/
void InOutSyncShow(unsigned int type)
{
	if(type == 1)
	{
		gpio_set_output_val(66,1);
		printf("当前配置为外同步模式\n");
	}
	else if(type == 0)
	{
		gpio_set_output_val(66,0);
		printf("当前配置为内同步模式\n");
	}
	else
	{
		printf("输入非法\n");
	}
	return ;
}

/*内同步状态指示配置*/
void InSideSyncShow(unsigned int type)
{
	if(type == 1)
	{
		gpio_set_output_val(67,1);
		printf("同步\n");
	}
	else if(type == 0)
	{
		gpio_set_output_val(67,0);
		printf("未同步\n");
	}
	else
	{
		printf("输入非法\n");
	}
	return ;
}

void setFreqMonitor()
{
	gpio_set_output_val(59,1);
	taskDelay(sysClkRateGet()/50);
	gpio_set_output_val(59,0);
	taskDelay(sysClkRateGet()/50);
	gpio_set_output_val(59,1);
}
void PowerSwiTaskOpen()
{
	unsigned int   cmd_len = 4;
	unsigned char  data[64] = {0};
	unsigned char  OK_flag  = 1;
	unsigned int   len      = 0;
	while(1)
	{
		semTake(semPowerSwitch_1,WAIT_FOREVER);
		if(0x11111111 == BramCtrlRead(24))
		{
			/*加载 V7 bit文件 */
			vuBitCfgLoad(F1_FPGA_FILE_PATH,1);
			/*加载 K7 bit文件 */
			vuBitCfgLoad(F3_FPGA_FILE_PATH,3);
			taskDelay(sysClkRateGet()/200); 
		    getTotalVersion();    
			taskDelay(sysClkRateGet()); 
		    gpStatusAll();
			taskDelay(sysClkRateGet()/200); 
			printf("远程开机成功\n");
#if 0
            data[0] = 0xAA ; 
            data[1] = 0xAA ; 
            memcpy(&data[4], &OK_flag, 1);       	//给主机回开机成功包  
            len = cmd_len + sizeof(OK_flag);
            data[2] = len >> 8;						//数据类型长度 0 ~ 65,535
            data[3] = len;
		    sendFiber(data,len);   
		    g_u8_CheckPower = 1;
			printf("sendFiber OK\n");
#endif
		}
		else
		{
			printf("远程开机失败\n");
		}

	}
	
	return ;
}

void PowerSwiTaskClose()
{
	unsigned int   cmd_len  = 4;
	unsigned char  data[64] = {0};
	unsigned char  OK_flag  = 0;
	unsigned int   len      = 0;
	while(1)
	{
		semTake(semPowerSwitch_0,WAIT_FOREVER);
		if(0x22222222 == BramCtrlRead(28))
		{
			gpStatusAll01();
			printf("远程关机成功\n");
#if 0
            data[0] = 0xAA ; 
            data[1] = 0xAA ; 
            memcpy(&data[4], &OK_flag, 1);       	//给主机回关机成功包  
            len = cmd_len + sizeof(OK_flag);
            data[2] = len >> 8;						//数据类型长度 0 ~ 65,535
            data[3] = len;
		    sendFiber(data,len); 
		    g_u8_CheckPower = 1;
			printf("sendFiber OK\n");
#endif
			
		}
		else
		{
			printf("远程关机失败\n");
		}
	}
	
	return ;
}
void PowerSwiTask1()
{
	while(1)
	{
		semTake(semPowerSwi_1,WAIT_FOREVER);
//		logMsg("openPower\n",1,2,3,4,5,6);
		if(g_u32_PowerSwitchProtect == 1)				//避免上电信号量误触发
		{
			PowerSwitchCtrl(1);
		}
	}
	return ;
}
void PowerSwiTask0()
{
	while(1)
	{
		semTake(semPowerSwi_0,WAIT_FOREVER);
//		logMsg("ClosePower\n",1,2,3,4,5,6);
		if(g_u32_PowerSwitchProtect == 0)    				//避免上电信号量误触发
		{
			PowerSwitchCtrl(0);
		}
	}
	return ;
}
#if 0
unsigned int PowerSwitchCnt_1 = 0;							 //开机状态自检的次数，达到4次即2s则判定为光纤建链
unsigned int PowerSwitchCnt_0 = 0;							 //关机状态自检的次数，达到4次即2s则判定为光纤未建链
unsigned int PowerSwitchCnt = 0;							 //每0.5秒计数一次，达4次将状态自检计数器与自身清空
void PowerSwiSelfCheck()									//前端自检当前光纤的建链状态
{
	unsigned int regStatus = 0;
	while(1)
	{
		taskDelay(sysClkRateGet()/2);
		regStatus = BramInfoRead(GP_BASE,0);
		if((((regStatus >> 1)&0x01) == 1) && (((regStatus >> 0)&0x01) == 1))		//开机状态
		{
			if(0 == BramCtrlRead(20))												//光纤未建链
			{
				PowerSwitchCnt_0++;
				if(PowerSwitchCnt_0 == 4)
				{
					PowerSwitchCnt_0 = 0;
					g_u32_PowerSwitchProtect = 0;
					semGive(semPowerSwi_0);
				}
			}
		}
		if((((regStatus >> 1)&0x01) == 0) && (((regStatus >> 0)&0x01) == 0))		//关机状态,此功能在主机控制PS关机的时候会有冲突,会强制开机
		{
			if(0xffffffff == BramCtrlRead(20))										//光纤建链
			{
				PowerSwitchCnt_1++;
				if(PowerSwitchCnt_1 == 4)
				{
					PowerSwitchCnt_1 = 0;
					g_u32_PowerSwitchProtect = 1;
					semGive(semPowerSwi_1);
				}
			}
		}
		PowerSwitchCnt++;
		if(PowerSwitchCnt == 4)									
		{
			PowerSwitchCnt   = 0;
			PowerSwitchCnt_0 = 0;
			PowerSwitchCnt_1 = 0;
		}
	}
	return ;
}
#endif

void PSwitCtrlTaskInit()
{
	int ret;
	semPowerSwitch_1 = semBCreate (SEM_Q_FIFO, SEM_EMPTY);
    if(semPowerSwitch_1 == SEM_ID_NULL)
	{
    	logMsg("semPowerSwitch_1 creat error\n", 1, 2, 3, 4, 5, 6);
		return ;
	}
	semPowerSwitch_0 = semBCreate (SEM_Q_FIFO, SEM_EMPTY);
    if(semPowerSwitch_0 == SEM_ID_NULL)
	{
    	logMsg("semPowerSwitch_0 creat error\n", 1, 2, 3, 4, 5, 6);
		return ;
	}
    ret = taskSpawn("PowerSwitchTask1", 120, 0, 0x400000, (FUNCPTR)PowerSwiTaskOpen,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("PowerSwiTaskOpen creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}	
    ret = taskSpawn("PowerSwitchTask0", 120, 0, 0x400000, (FUNCPTR)PowerSwiTaskClose,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("PowerSwiTaskClose creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}	
    ret = taskSpawn("PowerSwiTask1", 120, 0, 0x400000, (FUNCPTR)PowerSwiTask1,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("PowerSwiTask1 creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}	
    ret = taskSpawn("PowerSwiTask0", 120, 0, 0x400000, (FUNCPTR)PowerSwiTask0,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("PowerSwiTask0 creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
#if 0
    ret = taskSpawn("PowerSwiSelfCheck", 120, 0, 0x400000, (FUNCPTR)PowerSwiSelfCheck,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("PowerSwiTask0 creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
#endif
	return ;
}


void PowerSwitchCtrl(unsigned int Swit)
{
	if(1 == Swit)
	{
		gpio_set_output_val(68,1);
		taskDelay(sysClkRateGet()/50);
		gpio_set_output_val(68,0);   	//远程开机
//		BramCtrlRead(24);   			//远程开机响应，读取值为0x11111111/
		for(int i = 0;i < 3000;i++)
		{
			taskDelay(sysClkRateGet()/1000);
			if(0x11111111 == BramCtrlRead(24))
			{
				printf("value is:%08x\n",BramCtrlRead(24));
				semGive(semPowerSwitch_1);
				break;
			}
			else
				;
		}
		
	}
	else if(0 == Swit)
	{
		gpio_set_output_val(69,1); 		//远程关机
		taskDelay(sysClkRateGet()/50);
		gpio_set_output_val(69,0);
//		BramCtrlRead(28);   			//远程关机响应，读取值为0x22222222
		for(int i = 0;i < 3000;i++)
		{
			taskDelay(sysClkRateGet()/1000);
			if(0x22222222 == BramCtrlRead(28))
			{
				printf("value is:%08x\n",BramCtrlRead(28));
				semGive(semPowerSwitch_0);
				break;
			}
			else
				;
		}
	}
	else
	{
		;
	}
	return;
}

void CardIDRead()
{
	FILE *fp;
	fp = fopen("/mmc0:1/CardID.coe","r");
	if(NULL == fp)
	{
		perror("open CardId file error\n");
	}
	fscanf(fp,"%d\n%d\n%d\n%d\n",&CardIdNum[0],&CardIdNum[1],&CardIdNum[2],&CardIdNum[3]);
	printf("the IP is:%d.%d.%d.%d\n",CardIdNum[0],CardIdNum[1],CardIdNum[2],CardIdNum[3]);

	return ;
}


