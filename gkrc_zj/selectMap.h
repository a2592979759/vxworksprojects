#ifndef _SELECT_MAP_
#define _SELECT_MAP_
#include "debugSysLog.h"
#define SELECTMAP_ONE_PACKET_LEN	(0x3E00000)	//按62MB拆分下发

void vuCfgLoad(char * fileName,int dev);
void vuBitCfgLoad(char * fileName,int dev);
void otherBitCfgLoad(char * fileName, int dev, unsigned int DMA_BASE_ADDR);
int loadFPGAProgram();
void loadFpgaBit(int waveMode);
int  statusMonitorInit();


#define WDT_RESET			(0xE002500C)

#ifdef DEBUG_SMALL_PS2PL
typedef enum { 
	V15_WAVE_MODE,      /* 1.5波形模式 */
	V10_WAVE_MODE       /* 1.0波形模式 */
} CurrtWaveMode_t;

#endif


#define SWAP16(X)		((((X)&0xFF00)>>8)|(((X)&0xFF)<<8))
#define SWAP32(X)		((((X)&0xFF000000)>>24)|(((X)&0xFF)<<24)|(((X)&0xFF0000)>>8)|(((X)&0xFF00)<<8))

#endif
