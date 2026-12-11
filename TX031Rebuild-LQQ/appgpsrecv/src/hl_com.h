/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: hl_com.h
*
* 功能说明: 定义软件模块ID、任务名、任务优先级、堆栈大小等公共宏定义
*
* 修改历史: 
* 编号    日期          修改人               内容描述
* 001   20230601    liujisheng      创建基础版本
*******************************************************************************/
#ifndef HL_COM_H
#define HL_COM_H

//#include "sys_type_def.h"
//#include "sys_comm_def.h"
//#include "sp_vos.h"
#include "xil_types.h"
#define C_STAT_INFO_LEN              300

#define C_HL_MAC_MAX_PDU_LEN        (1500)
#define C_HL_MAX_NODE_NUM             (8)
#define C_HL_NBR_BRDCST_ADDR          (201)

#define C_HL_NODE_FRAME_NUM           (60)
#define C_HL_TX_MAX_WAVEBEAM_NUM           (63)
#define C_HL_RX_MAX_WAVEBEAM_NUM           (57)
#define C_HL_RX_WAVEBEAM_NO_MIN           (1)
#define C_HL_RX_WAVEBEAM_NO_MAX           (57)
#define C_HL_FIRST_TRACK_FRAME           (56)
#define C_HL_SECOND_TRACK_FRAME           (57)
#define C_HL_THIRD_TRACK_FRAME           (58)

#define C_TRACK_FDBK_WAVEBEAM_GAP           (5)

#define C_HL_NET_CTR_PDU_VALID_HEAD_LEN       (14)
#define C_HL_NET_CTR_PDU_DATA_LEN             (877)
#define C_MAX_IP_DATA_LEN                      (1600)

#define C_NETWORK_MODE                       (1)
#define C_P2P_MODE                           (2)

#define C_PLMAC_MAX_FRAME_LEN        (2048)


///*****************MAC和WNU之间的接口******************/
///*MAC上报数据结构体*/
//typedef struct tag_STRU_MACWNU_DATA_IND
//{
//    STRU_MSG_HEADER struMsgHeader;
//    u16 u16DstId;                 /*目的节点Id*/
//    u16 u16SourceId;              /*最初的源Id*/
//	u16 u16PreHopId;              /*上一跳ID*/
//	u16 u16NextHopId;             /*下一跳ID*/
//    u16 u16Tsn;                   /*空口时隙号*/
//    u16 u16DataLength;            /*数据长度*/
//    u8 au8ServiceData[C_HL_MAC_MAX_PDU_LEN];       /*业务数据*/
//}STRU_MACWNU_DATA_IND;

typedef struct tag_STRU_MACWNU_DATA_IND STRU_MACWNC_DATA_IND;
/*****************MAC和WNC之间的接口******************/


/*****************WNU和WNC之间的接口******************/
/*发送目的模块枚举*/
typedef enum tag_ENUM_HL_DST_MODULE
{
    ENUM_DST_MODULE_WNC=0,  /*WNC*/
    ENUM_DST_MODULE_AOM,    /*AOM*/
    ENUM_DST_MODULE_MCM,    /*MCM*/
    ENUM_DST_MODULE_WNU,    /*WNU*/
    ENUM_DST_MODULE_INVALID = 0x7fffffff
}ENUM_HL_DST_MODULE;

//typedef struct tag_STRU_WNCWNU_DATA_REQ
//{
//    STRU_MSG_HEADER struMsgHeader;
//    ENUM_HL_DST_MODULE   enumDstMod;
//    u16  u16SrcId;                     /*源节点ID*/
//	u16  u16DstId;                    /*目的节点ID*/
//    u8   u8Pri;					     /*优先级*/
//    SYS_BOOL bRoute;                /*是否需要路由*/
//    u16   u16Len;
//    u8   au8ServiceData[C_MAX_IP_DATA_LEN];
//}STRU_WNCWNU_DATA_REQ;

typedef struct tag_STRU_WNCWNU_DATA_REQ STRU_ULRWNU_DATA_REQ;


/* O_MCMWNU_IP_DATA_REQ */
//typedef struct tag_STRU_MCMWNU_IP_DATA_REQ
//{
//	STRU_MSG_HEADER struMsgHeader;	/* 系统消息头，u16Opcode固定取值为1 */
//	u8 au8IpData[C_MAX_IP_DATA_LEN];
//}STRU_MCMWNU_IP_DATA_REQ;
///* O_WNUMCM_IP_DATA_IND */
//typedef struct tag_STRU_WNUMCM_IP_DATA_IND
//{
//	STRU_MSG_HEADER struMsgHeader;	/* 系统消息头，u16Opcode固定取值为2 */
//	u8 au8IpData[C_MAX_IP_DATA_LEN];
//}STRU_WNUMCM_IP_DATA_IND;


/********************全局变量声明**************************/
extern u8 g_u8MyNodeId;
extern char g_au8path[20];

/************************函数声明***********************************/
u8 HL_GetHighBitValid(u8 u8Input, u8 u8BitLen);
u8 HL_GetValid(u8 u8Input, u8 u8BitLen);
void HL_BitFlowConvertU8Byte(u8 *u8pdata, u16 *StartBit,u8 *u8OutputV, u8 u8DatabitLen);
void HL_BitFlowBigConvertU32Byte(u8 *u8pdata, u16 *StartBit,u32 *u32OutputV, u8 u8DatabitLen);
void HL_u8ByteConvertbitFlow(u8 *u8pdata, u16 *StartBit,u8 u8InputV, u8 u8DatabitLen);
void HL_u32ByteBigConvertbitFlow(u8 *u8pdata, u16 *StartBit,u32 u32InputV, u8 u8DatabitLen);
u16 HL_Ip2Id(u32 u32Ip);
u16 SP_Ntohs(u16 u16Value);
u16 SP_Htons(u16 u16Value);
u32 SP_Ntohl(u32 u32Value);
u32 SP_Htonl(u32 u32Value);

#endif
