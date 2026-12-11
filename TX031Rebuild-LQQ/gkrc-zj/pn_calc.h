#ifndef _PN_CALC_H
#define _PN_CALC_H

#include "redef.h"

#include "mac.h"


extern unsigned int start_freqhop; 
extern unsigned int interval_freqhop;
extern unsigned int matlabHopTableMode;
extern unsigned int matlab_mode_400M_512M;
extern unsigned int sel_switch_check ;
extern unsigned int pn_keep_switch;
#define WALSH_PN_LEN    22 /* 704/32=22 */
#define XY_CAL_PN_LEN   30 /* 704/24=22 */
#define TEST_PN_CHANGE     0
#define INDEXTABLELEN    384						//256
typedef struct 
{   
    uint8_t entryNum;
    uint8_t pnIdx[144];
} pnIdx_t;


extern uint32_t Var_seq_95_0[3];
extern volatile uint32_t TOD_95_0[3];
extern volatile uint32_t TOD_95_0_TEST[3];


int scramblePnCalc(uint32_t *Var_seq, uint32_t *TOD, uint8_t netId, uint8_t waveMode, uint32_t *ScramblePNCal);

uint8_t sendDelayCalc(uint8_t netId, uint32_t var_seq_31_0);


int SynPilotPnCalc_HighHop(uint32_t *Var_seq, uint32_t *TOD, uint8_t waveMode, 
						uint32_t *Syn_seq, uint32_t *Pilot_seq);


int SynPilotPnCalc_BaseHop(uint32_t *Var_seq, uint32_t *TOD, uint8_t netId, uint8_t waveMode, uint32_t *Syn_seq);

int overTurn32Bit(uint32_t *data,uint32_t len);

int dataXorScramble( uint32_t *data, int datalen, uint32_t *ScramblePNCal, int scram_len);

int loadFixSync(int waveMode, uint32_t *fixSync);

int loadFixPilot(uint32_t *fixPilot);

int CreateFreqCode(uint32_t *freqCode);

#endif
