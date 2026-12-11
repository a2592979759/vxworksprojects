/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: mac_rx_process.h
*
* 功能说明: 平台公共函数
*
* 修改历史: 
* 编号    日期          修改人               内容描述
* 001   20230605    liujisheng      创建基础版本
*******************************************************************************/

#ifndef MAC_RX_PROCESS_H
#define MAC_RX_PROCESS_H



#include "xil_types.h"
#include "mac_com.h"
#include "base_com.h"
/****************函数声明***************/
void MAC_RxCCData();


/* 系统消息头 */
typedef struct tag_STRU_MSG_HEADER
{
    u32             u16MsgType;      /* 消息类型 */
    u32             u16MsgLength;    /* 消息长度 */
    u8             u16MicroSlotNum;  /* 当前微时隙号 */
    u8             u16TimeSlotNum;  /* 当前时隙号 */
//	u8             u16SuperFrameNum;/*当前超帧号*/
    u16             u16FrameNum;     /* 当前时帧号 */




}STRU_MSG_HEADER;

/*MAC上报数据结构体*/
typedef struct tag_STRU_MACWNU_DATA_IND
{
    STRU_MSG_HEADER struMsgHeader;
    u16 u16DstId;                 /*目的节点Id*/
    u16 u16SourceId;              /*最初的源Id*/
	u16 u16PreHopId;              /*上一跳ID*/
	u16 u16NextHopId;             /*下一跳ID*/
    u16 u16Tsn;                   /*空口时隙号*/
    u16 u16DataLength;            /*数据长度*/
    u8 au8ServiceData[C_HL_MAC_MAX_PDU_LEN];       /*业务数据*/
}STRU_MACWNU_DATA_IND;

typedef struct tag_STRU_WNCWNU_DATA_REQ
{
    STRU_MSG_HEADER struMsgHeader;
    ENUM_HL_DST_MODULE   enumDstMod;
    u16  u16SrcId;                     /*源节点ID*/
	u16  u16DstId;                    /*目的节点ID*/
    u8   u8Pri;					     /*优先级*/
    unsigned int bRoute;                /*是否需要路由*/
    u16   u16Len;
    u8   au8ServiceData[C_MAX_IP_DATA_LEN];
}STRU_WNCWNU_DATA_REQ;

typedef struct tag_STRU_WNCWNU_DATA_REQ STRU_ULRWNU_DATA_REQ;


/* O_MCMWNU_IP_DATA_REQ */
typedef struct tag_STRU_MCMWNU_IP_DATA_REQ
{
	STRU_MSG_HEADER struMsgHeader;	/* 系统消息头，u16Opcode固定取值为1 */
	u8 au8IpData[C_MAX_IP_DATA_LEN];
}STRU_MCMWNU_IP_DATA_REQ;
/* O_WNUMCM_IP_DATA_IND */
typedef struct tag_STRU_WNUMCM_IP_DATA_IND
{
	STRU_MSG_HEADER struMsgHeader;	/* 系统消息头，u16Opcode固定取值为2 */
	u8 au8IpData[C_MAX_IP_DATA_LEN];
}STRU_WNUMCM_IP_DATA_IND;

typedef struct  tag_STRU_PLMAC_DATA
{
    STRU_MSG_HEADER struMsgHeader;                   /* 消息头*/
    u8            u8Crc;                             /* CRC指示*/
	u8            u8Rvd;                             /*预留*/
    u16           u16SuperSfn;                       /* 超级帧号*/
    u16           u16Sfn;                            /* 时帧号*/
    u16           u16Tsn;                             /* 时隙号*/
	u16           u16MicroTsn;                         /*微时隙号*/
    s16           s16RfRscp;                         /* 射频信号功率 */

	u8            u8SlotState;                     /*时隙状态，入网状态或数传状态*/
	u8            u8FrameFlag;                      /*时隙收发标志位*/
	u8            au8Rvd[2];
    u32           u32TbsLength;                      /* 数据部分字节数*/

	u8            au8Data[C_PLMAC_MAX_FRAME_LEN];
} STRU_PLMAC_DATA;

s32 Mac_Rx_WaveBeam_Manage(STRU_PLMAC_DATA *pstruPlMacData,u8 u8SrcId,u8 u8DstId,u8 u8FrameType,s16 s16Rfrscp,u8 u8SendWaveBeamNo,u8 u8OptimalSrcTxWaveBeamNo,u8 u8SelfRecvWaveBeamNo);
s32 Mac_RxParseServiceDataPduHead(STRU_PLMAC_DATA *pstruPlMacData);
s32 Mac_RxParseServiceDataPdu(STRU_PLMAC_DATA *pstruPlMacData);
s32 Mac_RxParseNetCtrPdu(STRU_PLMAC_DATA *pstruPlMacData);
void Mac_TxDataToWnl(u8 u8FrameType,u8 u8SrcId,u8 u8DstId,u8 u8PreHopId,u8 u8NextHopId,u8 *pu8Data,u16 u16DataLen,u16 u16AirTsn);

/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: sys_comm_def.h
*
* 功能说明: 定义软件模块ID、任务名、任务优先级、堆栈大小等公共宏定义
*
* 修改历史:
* 编号    日期          修改人               内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/
#ifndef SYS_COMM_DEF_H
#define SYS_COMM_DEF_H

#define AOM_DEBUG_INFO_LOG_PATH     "debuginfo"

/* AP软件模块ID宏定义 */
#define C_MODULE_ID_AP_BASE                 (10)                                /* BCP处理器模块ID定义起始          */
#define C_MODULE_ID_AP_DATA                 (C_MODULE_ID_AP_BASE + 1)
/***************高层软件模块ID宏定义*****************************/
#define C_MODULE_ID_BASE                   30
#define C_MODULE_ID_MAC_SEND               (C_MODULE_ID_BASE+1)
#define C_MODULE_ID_MAC_RECV               (C_MODULE_ID_BASE+2)
#define C_MODULE_ID_WNL_WNC                (C_MODULE_ID_BASE+3)
#define C_MODULE_ID_WNL_WNU                (C_MODULE_ID_BASE+4)
#define C_MODULE_ID_CCM_SEND                (C_MODULE_ID_BASE+5)

/***************DSP模块ID宏定义*****************************/
#define C_MODULE_ID_DSP_BASE                   60
#define C_MODULE_ID_DSP_BCM                   (C_MODULE_ID_DSP_BASE+1)
#define C_MODULE_ID_DSP_CCDL                  (C_MODULE_ID_DSP_BASE+2)
#define C_MODULE_ID_DSP_CCUL                  (C_MODULE_ID_DSP_BASE+3)

#define C_HL_TASKNAME_tMACSEND                 ("tMACSEND")
#define C_HL_TASKPRIO_tMACSEND                   (60)
#define C_HL_TASKSTACK_tMACSEND                 (100000)

#define C_HL_TASKNAME_tMACRECV                 ("tMACRECV")
#define C_HL_TASKPRIO_tMACRECV                   (115)
#define C_HL_TASKSTACK_tMACRECV                 (200000)

#define C_HL_TASKNAME_tWNC                 ("tWNC")
#define C_HL_TASKPRIO_tWNC                   (120)
#define C_HL_TASKSTACK_tWNC                 (200000)

#define C_HL_TASKNAME_tWNU                 ("tWNU")
#define C_HL_TASKPRIO_tWNU                   (130)
#define C_HL_TASKSTACK_tWNU                 (200000)

#define O_DDMAC_MICRO_SLOT_IND              1000
#define O_DDMACRECV_MICRO_SLOT_IND              1001
#define O_CCMAC_DATA_IND                    1002
#define O_MACCC_DATA_IND                    1003

#define O_DDWNC_MICRO_SLOT_IND              2000

#define O_DDWNU_MICRO_SLOT_IND              3000

/***********MAC->WNC之间的消息流(300-399)************/
#define O_MACWNC_BASE                      (300)
#define O_MACWNC_DATA_IND                      (O_MACWNC_BASE+1) /*MAC给WNC上报控制帧数据体*/

/***********WNC->MAC之间的消息流(400-499)************/
#define O_WNCMAC_BASE                      (400)
#define O_WNCMAC_TM_DATA_IND                      (O_WNCMAC_BASE+1) /*WNC给MAC下发控制帧数据体*/
/***********MAC->WNU之间的消息流(500-599)************/
#define O_MACWNU_BASE                      (500)
#define O_MACWNU_DATA_IND                      (O_MACWNU_BASE+1) /*MAC给WNU上报数据帧数据包*/
/***********WNU->MAC之间的消息流(600-699)************/
#define O_WNUMAC_BASE                      (600)
#define O_WNUMAC_SDU_DATA                      (O_WNUMAC_BASE+1) /*WNU给MAC下发SDU的数据包*/
/***********WNC->WNU之间的消息流(700-799)************/

/***********WNU->WNC之间的消息流(800-899)************/

/***********WNC内部之间的消息流(900-999)************/

/*********MCM和WNU之间的消息流***********/
#define O_MCMWNU_BASE   (0)
#define O_MCMWNU_IP_DATA_REQ          (O_MCMWNU_BASE + 1)    /* MCM给WNU下发消息 */
#define O_WNUMCM_IP_DATA_IND          (O_MCMWNU_BASE + 2)    /* WNU给MCM上报消息 */

/*宏定义公共变量*/
#define U8_INVALID                   (0xFF)
#define U16_INVALID                   (0xFFFF)
#define U32_INVALID                   (0xFFFFFFFF)
#define S16_INVALID                   (0x7FFF)


#endif /*SYS_COMM_DEF_H*/

#endif

