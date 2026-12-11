#ifndef SOFTWAREVERSION_H_
#define SOFTWAREVERSION_H_


/*全局宏定义*/
#define VERSION_BUF_LEN 32


typedef struct 
{
	unsigned short yearBCD;
	unsigned char  monthBCD;
	unsigned char  dayBCD;
	unsigned char  hourBCD;
	unsigned char  minuteBCD;
	unsigned char  secondBCD;
}CompileVersionBCD;

typedef struct 
{
	unsigned short year;
	unsigned char  month;
	unsigned char  day;
	unsigned char  hour;
	unsigned char  minute;
	unsigned char  second;
}CompileVersion;


#define PS_APP_FILE_PATH     "//tffs0/LS0905PSPro.out"
#define PL_FPGA_FILE_PATH 	 "/sdcard1/cx9261_project_top.bit"



int plBitstreamParse(char *version, unsigned char *pBuf8);
int readFpgaVersion(char *FpgaVerison,  char *filePath);
void turnChar2BCD(unsigned int *BCDcode,char *VersionBCD,int len,unsigned int  intv,unsigned int flag);
void getTotalVersion(void);
void getTotalVer(void);

#endif /* SOFTWAREVERSION_H_ */
