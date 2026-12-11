#ifndef LANDING_MAC_H
#define LANDING_MAC_H

#include <semLib.h>

#define LANDING_SLOT_1MS_500K       19
#define LANDING_SLOT_2MS_500K       20
#define LANDING_SLOT_3MS_500K       21
#define LANDING_SLOT_4MS_500K       22

#define LANDING_SLOT_1MS_2M         23
#define LANDING_SLOT_2MS_2M         24
#define LANDING_SLOT_3MS_2M         25
#define LANDING_SLOT_4MS_2M         26

#define LANDING_ILLEGAL_RATE        0x1F

/*

1 时元 = 1000ms = 40 时帧 = 
1 时帧 = 25 ms  = 25 时隙（21上行时隙，4个下行时隙）
3个上行时隙为一个时隙组

*/


#define  LANDING_ONE_SHIYUAN_SLOT_NUM  	    1000	/* 一个时帧的时隙数 */
#define  LANDING_ONE_SHIYUAN_SHIZHEN_NUM  	40	/* 一个时帧的时隙数 */


typedef enum
{
    LANDING_SLOT_1MS_500K_DATALEN    = 40  ,    //  320 bit 40字节
    LANDING_SLOT_2MS_500K_DATALEN    = 113 ,    // 908 xxx113.5
    LANDING_SLOT_3MS_500K_DATALEN    = 186  ,   //1488
    LANDING_SLOT_4MS_500K_DATALEN    = 260 ,    //2084 XXX 260.5
    
    LANDING_SLOT_1MS_2M_DATALEN      = 182   , ///1456
    LANDING_SLOT_2MS_2M_DATALEN      = 502  , //4016
    LANDING_SLOT_3MS_2M_DATALEN      = 826  ,// 6608   
    LANDING_SLOT_4MS_2M_DATALEN      = 1148    //9184
}landingMsgLen;


typedef enum
{
    LANDING_SLOT_1MS_500K_DATALEN_CRC    = 42 , //  336  
    LANDING_SLOT_2MS_500K_DATALEN_CRC    = 115 ,// 924  
    LANDING_SLOT_3MS_500K_DATALEN_CRC    = 188 ,// 1504 
    LANDING_SLOT_4MS_500K_DATALEN_CRC    = 262 , //2100 

    LANDING_SLOT_1MS_2M_DATALEN_CRC      = 184 , //1472 
    LANDING_SLOT_2MS_2M_DATALEN_CRC      = 504 ,// 4032 
    LANDING_SLOT_3MS_2M_DATALEN_CRC      = 828 ,// 6624 
    LANDING_SLOT_4MS_2M_DATALEN_CRC      = 1150  //9200 
}landingMsgLenCrc;

//typedef enum
//{
//	LAND_SLOT_UP_UX,	    /* 上行时隙 */
//    LAND_SLOT_D1,	        /* 着舰时隙1 */
//    LAND_SLOT_D2,	        /* 着舰时隙2 */
//    LAND_SLOT_TATC,			/* 网管时隙 */
//    LAND_SLOT_DM,		    /* 监视时隙 */	
//    LAND_SLOT_MAX
//
//}landingSlotType;
typedef enum
{
    SENDPARA_IDLE          = 0 ,    //  336 
    SENDPARA_DATA_START    = 1539 , //  336  
    SENDPARA_FH_PATTERN    = 5635  // 924  
}sendParaStart_t;


typedef struct
{
    unsigned int CntPtr;        /*   */
    unsigned int slot[3000];        /*   */
} debug_TxSlot_t;

extern SEM_ID semSendDataZJ;                     /* 业务时隙信号量 */
extern SEM_ID semSetRecvParaZJ;                  /* 收参数设置信号量 */

extern unsigned  int g_ZJ_WaveMode ;


//**//
#define FLogMsg  logMsg

#define FLogPrintf  printf




void setSend_ZJ(  unsigned int sendRate);

void setSendPara_ZJ(int sendRate, unsigned char *data, int len, unsigned char netCode);

#endif



