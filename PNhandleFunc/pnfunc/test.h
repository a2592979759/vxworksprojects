#ifndef _TEST_H_
#define _TEST_H_
#define GETLENVAL(x,n)   	 ((x%n)?((x/32)+1):(x/32))
#define SYNCBITNUMBER_8	  	  336U
#define SYNCBITNUMBER_9	  	  336U
#define SYNCBITNUMBER_16  	  144U
#define SYNCBITNUMBER_14  	  368U

#define PILOTBITNUMBER_8	  48U
#define PILOTBITNUMBER_9	  48U
#define PILOTBITNUMBER_16     16U
#define PILOTBITNUMBER_14     36U

#define SYNCBITSTARTPOS   	 (576*7+44*25+44*36+384+168*2)
#define PILOTBITSTARTPOS     (128*3+64*4+7*2+7*2+7*2+7*3+18*2+16*2+16*2)

#define SYNCBITSTARTZERO	(0)
#define SYNCBITSTARTPOS_8	(SYNCBITSTARTPOS)
#define SYNCBITSTARTPOS_9	(SYNCBITSTARTPOS_8  + SYNCBITNUMBER_8)
#define SYNCBITSTARTPOS_16  (SYNCBITSTARTPOS_9  + SYNCBITNUMBER_9)
#define SYNCBITSTARTPOS_14  (SYNCBITSTARTPOS_16 + SYNCBITNUMBER_16)

#define PILOTBITSTARTZERO	(0)
#define PILOTBITSTARTPOS_8	(PILOTBITSTARTPOS)
#define PILOTBITSTARTPOS_9	(PILOTBITSTARTPOS_8  + PILOTBITNUMBER_8)
#define PILOTBITSTARTPOS_16 (PILOTBITSTARTPOS_9  + PILOTBITNUMBER_9)
#define PILOTBITSTARTPOS_14 (PILOTBITSTARTPOS_16 + PILOTBITNUMBER_16)

extern unsigned short g_uw_zhuojian_switch;
extern unsigned short sync_bit_speed_8[SYNCBITNUMBER_8];
extern unsigned short sync_bit_speed_9[SYNCBITNUMBER_9];
extern unsigned short sync_bit_speed_16[SYNCBITNUMBER_16];
extern unsigned short sync_bit_speed_14[SYNCBITNUMBER_14];

extern unsigned short pilot_bit_speed_8[PILOTBITNUMBER_8];
extern unsigned short pilot_bit_speed_9[PILOTBITNUMBER_9];
extern unsigned short pilot_bit_speed_16[PILOTBITNUMBER_16];
extern unsigned short pilot_bit_speed_14[PILOTBITNUMBER_14];
extern unsigned short PN_bit_head[20*264];
void syncOrPilotConnect(unsigned int *syncOrPilotArr,unsigned short *BitArr,unsigned int BitLen,unsigned int BitStartPos);
void totalPNSpeed14();
void recvBitAndPeriodNum();
#endif
