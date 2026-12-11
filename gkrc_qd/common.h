#ifndef _COMMON_H
#define _COMMON_H

#define SWAP16(X)		((((X)&0xFF00)>>8)|(((X)&0xFF)<<8))
#define SWAP32(X)		((((X)&0xFF000000)>>24)|(((X)&0xFF)<<24)|(((X)&0xFF0000)>>8)|(((X)&0xFF00)<<8))

#define VERSION_BUF_LEN 32

#define QD_APP
//#define ZJ_APP

#ifdef ZJ_APP
#define PL_FPGA_FILE_PATH  "/mmc0:1/TX017_ZJSZ_Z7_TOP.bit"
#define F1_FPGA_FILE_PATH  "/mmc0:1/TX017_ZJSZ_V7_TOP.bit"
#endif
#ifdef QD_APP
#define PL_FPGA_FILE_PATH  "/mmc0:1/TX017_QDSZ_Z7_TOP.bit"
#define F1_FPGA_FILE_PATH  "/mmc0:1/TX017_QDSZ_V7_TOP.bit"
#define F3_FPGA_FILE_PATH  "/mmc0:1/TX017_QDSZ_K7_TOP.bit"
#endif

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

#endif
