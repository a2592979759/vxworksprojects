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
#include "autoTest.h"
#include "common_allfile.h"
#include "remoteUpdate.h"

static CompileVersionBCD compileVersionBCD;
static CompileVersion compileVersion;
static char PsVersion[VERSION_BUF_LEN];
static char PlVersion[VERSION_BUF_LEN];
static char FpgaF1Version[VERSION_BUF_LEN];
static char FpgaF3Version[VERSION_BUF_LEN];
static char channelVersion[VERSION_BUF_LEN];
static char Version[VERSION_BUF_LEN] = "V0.00.05/2023.10.10"; 
unsigned char QDPsVersion[VERSION_BUF_LEN];
unsigned char QDPlVersion[VERSION_BUF_LEN];
unsigned char QDFpgaF1Version[VERSION_BUF_LEN];
unsigned char QDFpgaF3Version[VERSION_BUF_LEN];
unsigned int PsVersionBCD = 0;
unsigned int PlVersionBCD = 0;
unsigned int FpgaF1VersionBCD = 0;
unsigned int QDPsVersionBCD = 0;
unsigned int QDPlVersionBCD = 0;
unsigned int QDFpgaF1VersionBCD = 0;
unsigned int QDFpgaF3VersionBCD = 0;
unsigned int QD_OpenClose_State = 0;
unsigned int QD_V7_K7_Load_Flag = 0;

void MatLabCtrlPowerTask();
void MatLabCtrlPowerTaskInit();

unsigned int DataDictionaryVersion[4] = {2023, 10, 7, 1}; //数据元素字典版本，年-月-日-序列号

char DspVersion[VERSION_BUF_LEN];
char SoftWareVersion[192];
void gpStatusAll();
void channelCtrlStatus();
void QDgpStatus();
void QDgpStatusAll();
void CardIDRead();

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
 * author:  lqq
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
 * 
 * 
 * 函数功能:获取各个软件的版本号
 */
void getTotalVersion(void)
{
	unsigned int a,b,c,d,e,f,g,h;
    memset (PsVersion, 0, VERSION_BUF_LEN);
    memset (PlVersion, 0, VERSION_BUF_LEN);
    memset (FpgaF1Version, 0, VERSION_BUF_LEN);
    memset (FpgaF3Version, 0, VERSION_BUF_LEN);
	memset (channelVersion, 0, VERSION_BUF_LEN);
	
    getCompileVersion(&compileVersion);
    getCompileVersionBCD(&compileVersionBCD);
	printf("\nApp Version:  %04X.%02X.%02X ",compileVersionBCD.yearBCD,compileVersionBCD.monthBCD,compileVersionBCD.dayBCD);
	printf("%02X:%02X:%02X\n",compileVersionBCD.hourBCD,compileVersionBCD.minuteBCD,compileVersionBCD.secondBCD);
    readFpgaVersion(PlVersion, PL_FPGA_FILE_PATH);
    readFpgaVersion(FpgaF1Version, F1_FPGA_FILE_PATH);
#ifdef QD_APP   
    readFpgaVersion(FpgaF3Version, F3_FPGA_FILE_PATH);
#endif  
	sprintf(channelVersion, "2022.10.01");
	
    turnChar2BCD(&PsVersionBCD,PsVersion,16,4,1);
    turnChar2BCD(&PlVersionBCD,PlVersion,16,4,1);
    turnChar2BCD(&FpgaF1VersionBCD,FpgaF1Version,16,4,1);
   
	taskDelay(5);

    memset (&QDPsVersion, 0, VERSION_BUF_LEN);
    memset (&QDPlVersion, 0, VERSION_BUF_LEN);
    memset (&QDFpgaF1Version, 0, VERSION_BUF_LEN);
    memset (&QDFpgaF3Version, 0, VERSION_BUF_LEN);
    memcpy (&QDPsVersionBCD, QDSoftWareVersion, 4);
    memcpy (&QDPlVersionBCD, QDSoftWareVersion + 4, 4);
    memcpy (&QDFpgaF1VersionBCD, QDSoftWareVersion + 2 * 4, 4);
    memcpy (&QDFpgaF3VersionBCD, QDSoftWareVersion + 3 * 4, 4);
    
    printf("QDPsVersion:	2024.%x.%x  %x:%x\n",((QDPsVersionBCD & 0xFF000000)>>24),((QDPsVersionBCD & 0x00FF0000)>>16),((QDPsVersionBCD & 0x0000FF00)>>8),(QDPsVersionBCD & 0x000000FF));
    printf("QDPlVersion:	2024.%x.%x  %x:%x\n",((QDPlVersionBCD & 0xFF000000)>>24),((QDPlVersionBCD & 0x00FF0000)>>16),((QDPlVersionBCD & 0x0000FF00)>>8),(QDPlVersionBCD & 0x000000FF));
    printf("QDV7Version:	2024.%x.%x  %x:%x\n",((QDFpgaF1VersionBCD & 0xFF000000)>>24),((QDFpgaF1VersionBCD & 0x00FF0000)>>16),((QDFpgaF1VersionBCD & 0x0000FF00)>>8),(QDFpgaF1VersionBCD & 0x000000FF));
    printf("QDK7Version:	2024.%x.%x  %x:%x\n",((QDFpgaF3VersionBCD & 0xFF000000)>>24),((QDFpgaF3VersionBCD & 0x00FF0000)>>16),((QDFpgaF3VersionBCD & 0x0000FF00)>>8),(QDFpgaF3VersionBCD & 0x000000FF));
}
void getTotalVer(void)
{
    memset (&QDPsVersion, 0, VERSION_BUF_LEN);
    memset (&QDPlVersion, 0, VERSION_BUF_LEN);
    memset (&QDFpgaF1Version, 0, VERSION_BUF_LEN);
    memset (&QDFpgaF3Version, 0, VERSION_BUF_LEN);
    memcpy (&QDPsVersionBCD, QDSoftWareVersion, 4);
    memcpy (&QDPlVersionBCD, QDSoftWareVersion + 4, 4);
    memcpy (&QDFpgaF1VersionBCD, QDSoftWareVersion + 2 * 4, 4);
    memcpy (&QDFpgaF3VersionBCD, QDSoftWareVersion + 3 * 4, 4);
    
    return;
}
/*
PS PL 程序加载握手协议
*/
int checkZ7Status(void)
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
int main(void)
{
	int ret;
	int Create_OK = 0;
	int i,j;
    CardIDRead();
    CardIdNumber = CardIdNum[3];
    printf("主机写入的厂家识别号为%d\n",CardIdNumber);
    sysClkRateSet(1000);
    logMsg("\nSYS_CLK_RATE:%d\n", sysClkRateGet(), 2, 3, 4, 5, 6);
	logMsg("app running!\n\r", 1, 2, 3, 4, 5, 6);
	//16档收信号源数据，用于外部比对
#if 0
	for(i = 0;i < 936;i++)
	{
		j = i / 32;
		if(i >= 928)      
		{
			j = 29;
		}
		voice_scrmbdat_16[j] |= ((bit_dat_speed16[i] & 0x01) << (i%32));
	}
#endif
	if (access(PL_FPGA_FILE_PATH, F_OK) != 0)	  //pl 程序加载 配置文件不存在
	{
		logMsg("%s not exist.\n", PL_FPGA_FILE_PATH, 2, 3, 4, 5, 6);
        return -1;        
    } 
    testvx_update_bit2(PL_FPGA_FILE_PATH);
    taskDelay(sysClkRateGet()*2);
    ret = checkZ7Status();
    if (ret != 0)
	{
		logMsg("checkZ7Status is failure!\n\r", 1, 2, 3, 4, 5, 6);
		return ERROR;
	}
    BramCtrlWrite(40, CardIdNum[3]);   								//主机写厂家识别号，配置文件读取写入
    taskDelay(sysClkRateGet()/10);
	/* DMA中断初始化 */
	DmaIntInit();
	printf("IntInit End\n");
	/* DMA通道初始化 */
	DmaInit();
	printf("DmaInit End\n");
	/* GPIO初始化 */
	GpioEmioInit();
	printf("GpioEmioInit End\n");
	
	gpio_set_output_val(58, 0);
	gpio_set_output_val(58, 1);
	
	/* 加载 V7 bit文件 */
	vuBitCfgLoad(F1_FPGA_FILE_PATH,1);
	/* 加载 K7 bit文件 */
#ifdef QD_APP	
	vuBitCfgLoad(F3_FPGA_FILE_PATH,3);
#endif
	/* 防止打印乱码 */
	taskDelay(5); 
	getCompileVersionBCD(&compileVersionBCD);
	printf("\nApp Version:  %04X.%02X.%02X ",compileVersionBCD.yearBCD,compileVersionBCD.monthBCD,compileVersionBCD.dayBCD);
	printf("%02X:%02X:%02X\n",compileVersionBCD.hourBCD,compileVersionBCD.minuteBCD,compileVersionBCD.secondBCD);	
    sysClkRateSet(1000);
    printf("\nSYS_CLK_RATE:%d\n\n", sysClkRateGet());
    
    FibreRecvAckbackInit();/* pl中断时隙前初始化*/
    
	int_pldriver_work();

    taskDelay(5); 
    TODIntInit();    
    logMsg("TODIntInit is ok\n", 1, 2, 3, 4, 5, 6);
    halfSecIntInit();
    logMsg("halfSecIntInit is ok\n", 1, 2, 3, 4, 5, 6);
    taskDelay(5); 
    slotTableInit();
    taskDelay(5); 
    matlabAuto();
    MatLabCtrlPowerTaskInit();
    taskDelay(5); 
    DdrWriteInit();

    BramCtrlWrite(40, CardIdNum[3]);   								//主机写厂家识别号，配置文件读取写入
    taskDelay(sysClkRateGet()/10);
    BramCtrlWrite(8, 0xAFAFAFAF); 
#if 1
    for(int i = 0;i < 10000;i++)
    {
    	taskDelay(sysClkRateGet()/10000);
        if(0xffffffff == BramCtrlRead(20))
        {
            printf("前端厂家识别号为:%d\n",BramCtrlRead(44));   				//主机读前端的厂家识别号 
            break;
        }
    }
#else
    while(1)
    {
        if(0xffffffff == BramCtrlRead(20))
        {
            printf("前端厂家识别号为:%d\n",BramCtrlRead(44));   				//主机读前端的厂家识别号 
            printf("光纤时延值:%d\n",BramCtrlRead(14*4));   		
            break;
        }
    }
#endif
    readDoubleData(freqHopDouble);
	logMsg("App Init Successed.\n", 1, 2, 3, 4, 5, 6);
	while(1)
	{
		if(UpdateStart == 1)
		{
			RemoteUpdateInit();//开始初始化各个任务、信号量……
			UpdateStart = 0;
			Create_OK = 1;
			ctrlRemoteUpdate = 1;
		}
		if((UpdateReset == 1) && (Create_OK == 1) )
		{
			taskRestart(RuSendFiberProc_TaskID);
			UpdateReset = 0;
			
		}
		if(print_version == 1)
		{
			getTotalVersion();
			print_version = 0;
		}
		if(print_state == 1)
		{
			gpStatusAll();
			QDgpStatusAll();
			channelCtrlStatus();
			print_state = 0;
		}

		if(1 == QD_OpenClose_State_Swi)    	//开机缺省
		{
			QDgpStatus();
		}
		if(QD_OpenClose_State == 1)
		{
			NetTimeSwitch = 1;
			taskDelay(sysClkRateGet()*3);
			NetTimeSwitch = 0;
			printf("网络配置时间成功\n");
			QD_OpenClose_State = 0;
		}
		taskDelay(sysClkRateGet()*5);
		getTotalVer();
	}
	return 0;
}
void FiberDelayValShow()
{
    printf("光纤时延值:%d \n",BramCtrlRead(14*4)); 
}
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

void gpStatusAll(void)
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
		printf("ZJz7温度为：%f 摄氏度\n",tempreture_z7_actual);
	}else{
		printf("ZJz7温度获取失败\n");
	}
	if(tempreture_k7_actual > 0){
		printf("ZJk7温度为：%f 摄氏度\n",tempreture_k7_actual);
	}else{
		printf("ZJk7温度获取失败\n");
	}

	if(power_load == 1){
		printf("ZJ电源加载成功\n");
	}else {
		printf("ZJ电源未加载成功\n");
	}
	if(clk_load == 1){
		printf("ZJ时钟加载成功\n");
	}else {
		printf("ZJ时钟未加载成功\n");
	}
	if(data_load == 1){
		printf("ZJ数据加载成功\n");
	}else {
		printf("ZJ数据未加载成功\n");
	}
	if(k7_load == 1){
		printf("ZJ主机无k7\n");
	}else {
		printf("ZJ主机无k7\n");
	}
	if(v7_load == 1){
		printf("ZJv7加载成功\n");
		ZJ_V7_OK = 1;
	}else {
		printf("ZJv7未加载成功\n");
		ZJ_V7_OK = 0;
	}
	return ;
}


void channelCtrlStatus(void)
{
	unsigned int  channel_status_all	 = 0;
	unsigned short tmp_arr[32];
	unsigned int i;
	memset(tmp_arr,0,sizeof(tmp_arr));
	memcpy(&channel_status_all, radioState + 8, 4);
	for(i = 31;i > 10;i--)
	{
		tmp_arr[i] = (channel_status_all >> i) & 0x01;     					 //保1
		if(tmp_arr[i] == 1)
		{
			switch(i)
			{
				case 31:printf("140v检测正常\n");break;
				case 30:printf("200v检测正常\n");break;
				case 29:printf("12v检测正常\n" );break;
				case 28:printf("-5v检测正常\n" );break;
				case 27:printf("主环本振正常\n");break;
				case 26:printf("副环本振正常\n");break;
				case 25:printf("辅收1本振正常\n");break;
				case 24:printf("辅收2本振正常\n");break;
				case 23:printf("辅收3本振正常\n");break;
				case 22:printf("辅收4本振正常\n");break;
				case 21:printf("二本振正常\n");break;
				case 20:printf("功率正常\n");break;
				case 19:printf("功率正常\n");break;
				case 18:printf("驻波比正常\n");break;
				case 17:printf("发中频正常\n");break;
				case 16:printf("功放激励正常\n");break;
				case 15:printf("功放温度正常\n");break;
				case 14:printf("信道温度正常\n");break;
				case 13:printf("电源温度正常\n");break;
				case 12:printf("信道控制温度正常\n");break;
				case 11:printf("工作波形为1.0波形\n");break;
			}
		}
		else
		{
			switch(i)
			{
				case 31:printf("140v检测异常\n");break;
				case 30:printf("200v检测异常\n");break;
				case 29:printf("12v检测异常\n" );break;
				case 28:printf("-5v检测异常\n" );break;
				case 27:printf("主环本振失锁\n");break;
				case 26:printf("副环本振失锁\n");break;
				case 25:printf("辅收1本振失锁\n");break;
				case 24:printf("辅收2本振失锁\n");break;
				case 23:printf("辅收3本振失锁\n");break;
				case 22:printf("辅收4本振失锁\n");break;
				case 21:printf("二本振失锁\n");break;
				case 20:printf("功率异常\n");break;
				case 19:printf("功率异常\n");break;
				case 18:printf("驻波比异常\n");break;
				case 17:printf("发中频异常\n");break;
				case 16:printf("功放激励异常\n");break;
				case 15:printf("功放温度异常\n");break;
				case 14:printf("信道温度异常\n");break;
				case 13:printf("电源温度异常\n");break;
				case 12:printf("信道控制温度异常\n");break;
				case 11:printf("工作波形为1.5波形\n");break;
			}
		}
	}
	if((tmp_arr[12]) && (tmp_arr[14]) && (tmp_arr[20]) && (tmp_arr[19]) && (tmp_arr[27]) && (tmp_arr[17]))
		{
			XD_OK = 1;
		}
		else
		{
			XD_OK = 0;
		}
	return ;
}

void QDgpStatus(void)
{
	unsigned int  status_all 	 	 = 0;
	int i ;
	int tmp_arr[5] = {0};
	memcpy(&status_all, radioState, 4);
	for(i = 1;i >= 0;i--)
	{
		tmp_arr[i] = (status_all >> i) & 0x01;              					 //保1
		if(tmp_arr[i] == 1)
		{
			switch(i)
			{
				case 1:
					QD_K7_OK = 1;break;
				case 0:
					QD_V7_OK = 1;break;
			}
		}
		else
		{
			switch(i)
			{
				case 1:
					QD_K7_OK = 0;break;
				case 0:
					QD_V7_OK = 0;break;
			}
		}
	}
	if(QD_K7_OK == 1 && QD_V7_OK == 1)
	{
		QD_OpenClose_State = 1;
		QD_OpenClose_State_Swi = 0;
		
	}
    memset (&QDPsVersion, 0, VERSION_BUF_LEN);
    memset (&QDPlVersion, 0, VERSION_BUF_LEN);
    memset (&QDFpgaF1Version, 0, VERSION_BUF_LEN);
    memset (&QDFpgaF3Version, 0, VERSION_BUF_LEN);
    memcpy (&QDPsVersionBCD, QDSoftWareVersion, 4);
    memcpy (&QDPlVersionBCD, QDSoftWareVersion + 4, 4);
    memcpy (&QDFpgaF1VersionBCD, QDSoftWareVersion + 2 * 4, 4);
    memcpy (&QDFpgaF3VersionBCD, QDSoftWareVersion + 3 * 4, 4);
	
	return ;
}

void QDgpStatusAll(void)
{
	unsigned int  status_all 	 	 = 0;
	unsigned int  tempreture_all	 = 0;
	float tempreture_z7_actual  	 = 0;
	float tempreture_k7_actual   	 = 0;
	int i ;
	int tmp_arr[5] = {0};
	memcpy(&status_all, radioState, 4);
	memcpy(&tempreture_all, radioState + 4, 4);
	for(i = 4;i >= 0;i--)
	{
		tmp_arr[i] = (status_all >> i) & 0x01;              					 //保1
		if(tmp_arr[i] == 1)
		{
			switch(i)
			{
				case 4:printf("QD电源加载成功\n");break;
				case 3:printf("QD时钟加载成功\n");break;
				case 2:printf("QD数据加载成功\n");break;
				case 1:printf("QDk7加载成功\n") ;
					QD_K7_OK = 1;break;
				case 0:printf("QDv7加载成功\n") ;
					QD_V7_OK = 1;break;
			}
		}
		else
		{
			switch(i)
			{
				case 4:printf("QD电源未加载成功\n");break;
				case 3:printf("QD时钟未加载成功\n");break;
				case 2:printf("QD数据未加载成功\n");break;
				case 1:printf("QDk7未加载成功\n") ;
					QD_K7_OK = 0;break;
				case 0:printf("QDv7未加载成功\n") ;
					QD_V7_OK = 0;break;
			}
		}
	}
#if 1
	if(QD_K7_OK == 1 && QD_V7_OK == 1)
	{
		QD_OpenClose_State = 1;
	}
#endif
	tempreture_z7_actual = (((tempreture_all >> 16)&0xffff) / 130.04) - 273.15;
	tempreture_k7_actual = (((tempreture_all) & 0xffff) / 130.04) - 273.15;
	if(tempreture_z7_actual > 0)
	{
		printf("QDz7温度为：%f 摄氏度\n",tempreture_z7_actual);
	}
	else
	{
		printf("QDz7温度获取异常\n");
	}
	if(tempreture_k7_actual > 0)
	{
		printf("QDk7温度为：%f 摄氏度\n",tempreture_k7_actual);
	}
	else
	{
		printf("QDk7温度获取异常\n");
	}
	return ;
}

void setLandingMode(int type)
{
	if(type == 1)
	{
		gpio_set_output_val(60,1);
		g_uw_zhuojian_switch = 1;
		printf("当前配置为着舰模式\n");
	}
	else if(type == 0)
	{
		gpio_set_output_val(60,0);
		g_uw_zhuojian_switch = 0;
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

void freqMonitorSet(void)
{
	int t1 = 0;
	int t2 = 0;
	int t = 0;
	
	t1 = tickGet();
	
	o_freq_monitor_set = 1;
	
	semTake(FreqMonitorTime,WAIT_FOREVER);
	
	t2 = tickGet();
	
	t = t2 - t1;
	
	printf("用时：%d\n",t);
}
void testgpiofun(void)
{
	gpio_set_output_val(60,1);
	taskDelay(sysClkRateGet()/5);
	gpio_set_output_val(60,0);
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
	if(4 != fscanf(fp,"%d\n%d\n%d\n%d\n",&CardIdNum[0],&CardIdNum[1],&CardIdNum[2],&CardIdNum[3]))
	{
		printf("CardIDRead error\n");
	}
	else
	{
		printf("the IP is:%d.%d.%d.%d\n",CardIdNum[0],CardIdNum[1],CardIdNum[2],CardIdNum[3]);
	}
	return ;
}

void MatLabCtrlPowerTask()
{
	while(1)
	{
		semTake(semPower,WAIT_FOREVER);
		if(g_u32_PowerOpenClose == 0x00)
		{
			g_u32_PowerSwitch = 0;
		}
		else if(g_u32_PowerOpenClose == 0xf0)
		{
			g_u32_PowerSwitch = 1;
		}
		else
		{
			;
		}
	}
}
void MatLabCtrlPowerTaskInit()
{
	int ret;
	ret = taskSpawn("MatLabCtrlPowerTask", 120, 0, 0x400000, (FUNCPTR)MatLabCtrlPowerTask,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("MatLabCtrlPowerTask creat error\n", 1, 2, 3, 4, 5, 6);
		return;
	}	
	return ;
}
