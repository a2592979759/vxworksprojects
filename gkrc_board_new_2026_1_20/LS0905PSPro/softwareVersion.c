#include "main.h"
#include "softwareVersion.h"




static CompileVersion compileVersion;
static char PsVersion[VERSION_BUF_LEN];
static char PlVersion[VERSION_BUF_LEN];


unsigned int PsVersionBCD = 0;
unsigned int PlVersionBCD = 0;


char SoftWareVersion[20];


void getCompileVersionBCD(CompileVersionBCD* pCompileVersionBCD)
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

void getCompileVersion(CompileVersion* pCompileVersion)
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

int plBitstreamParse(char *version, unsigned char *pBuf8)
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
//	printf("  Part Number     = \"%s\" \n", dataptr);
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
//	printf("  Date            = \"%s\" \n", dataptr);
    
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
//	printf("  Time            = \"%s\" \n", dataptr);

    memcpy(version + dateLen, dataptr, length);
    
	dataptr += length;

	return 0;
}

int readFpgaVersion(char *FpgaVerison,  char *filePath)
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
    
//    printf("%s\n", filePath);
    ret = plBitstreamParse(FpgaVerison, fileBuf);
    if (ret != 0)
    {
        printf("Parse %s error.\n", filePath);
        return -1;
    }
    
//    printf("Version:%s\n\n", FpgaVerison);

    fclose(fp);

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

/*
 * 函数功能:获取各个软件的版本号
 */
void getTotalVersion(void)
{
	memset (PsVersion, 0, VERSION_BUF_LEN);
	memset (PlVersion, 0, VERSION_BUF_LEN);
	
	getCompileVersion(&compileVersion);
//	readFpgaVersion(PlVersion, PL_FPGA_FILE_PATH);

	
	turnChar2BCD(&PsVersionBCD,PsVersion,16,4,1);
//	turnChar2BCD(&PlVersionBCD,PlVersion,16,4,1);
//	taskDelay(5);
 
	printf("PsVersion:	2025.%.2x.%.2x  %.2x:%.2x\n",((PsVersionBCD & 0xFF000000)>>24),((PsVersionBCD & 0x00FF0000)>>16),((PsVersionBCD & 0x0000FF00)>>8),(PsVersionBCD & 0x000000FF));
//	printf("PlVersion:	2025.%.2x.%.2x  %.2x:%.2x\n",((PlVersionBCD & 0xFF000000)>>24),((PlVersionBCD & 0x00FF0000)>>16),((PlVersionBCD & 0x0000FF00)>>8),(PlVersionBCD & 0x000000FF));

}
void getTotalVer(void)
{  
	memset(SoftWareVersion, 0, sizeof(SoftWareVersion));
	
    memcpy(SoftWareVersion, &PsVersionBCD, 4);
    memcpy(SoftWareVersion + 4, &PlVersionBCD, 4);
  
    

    return;
}
