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


/*****************MAC和WNU之间的接口******************/

/******************************** 数据结构定义 ********************************/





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
