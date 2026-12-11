/*******************************************************************************
********************************************************************************
* 文件名称: rlc.h
*
* 功能说明: 平台定义结构体
*
* 修改历史:
* 编号    日期          修改人               内容描述
* 001   20260120    liujisheng      创建基础版本
*******************************************************************************/
#ifndef RLC_H
#define RLC_H

#include "hl_com.h"

#define C_MAX_RB_NUM           (5)        /* 所有UE最大RB个数 */
#define C_RLC_ENTITY_MAX_TTL           (150) /*实体最大生存期*/
#define INS_IDLE         0
#define INS_BUSY         1
#define C_HL_MAX_SEQUENCE_NUM              (2048)   //SN序列号占11bit,最大是2047
//#define C_HL_MAX_SEQUENCE_NUM              (22) //速率档2M暂改为22

#define C_MAX_SID_NUM   20
#define C_RLC_MAX_LI_NUM_PER_SUBPDU      (20)
#define C_MAX_CRC_ERR_NUM_PER   5          //每个语音包连续误码的PDU数

#define C_RATE_2M_PTT_MAX_INDEX   10
#define C_RATE_5M_PTT_MAX_INDEX   4




typedef struct tag_STRU_RLC_UL_ASSEMBLE_SDU
{
    u16     u16DataLen;
	u8      u8CrcErrNum;
	u8      u8Reserved;
    u8     au8SduData[C_HL_MAX_SDU_LEN]; /*重组数据*/
} STRU_RLC_UL_ASSEMBLE_SDU;

typedef struct tag_STRU_RLC_UL_INS
{
    u8      u8Status;               /* 0：可用  1：占用 */
    u8      u8Ttl;                  /*实体生存期*/
    u16     u16VrUs;
    u32     u32EntityID;         /* 实体唯一标识*/
    STRU_RLC_UL_ASSEMBLE_SDU        struAssembleSdu;

} STRU_RLC_UL_INS;
typedef struct tag_STRU_RLC_DL_INS
{
    u8      u8Status;               /* 0：可用  1：占用 */
    u8      u8Ttl;                   /*实体生存期*/
    u16     u16VtUs;
    u32     u32EntityID;           /* 实体唯一标识*/
} STRU_RLC_DL_INS;

/*PDU信息头结构*/
typedef struct tag_STRU_MAC_PDU_HEADER_INFO
{
    u16 u16SrcIDOfPDU;
    u16 u16DstIdOfPDU;
}STRU_MAC_PDU_HEADER_INFO;

/*LI or SID FLAG*/
typedef struct tag_STRU_HL_PARSE_LI_FLAG
{
    u16 u16SID;
    SYS_BOOL bOtherDataFlag;
    u8 u8Reserved;
}STRU_HL_LI_PARSE_FLAG;

typedef struct tag_STRU_UM_RX_PARSE_INFO
{
    u8 u8RbId;
    u8 u8LINum;
    u16 u16LinkId;

    u16 u16LISum;
    u16 u16DstId;

    u16 u16Index;
    u16 u16SNFlag;

    u16 au16LI[C_RLC_MAX_LI_NUM_PER_SUBPDU];
    u16 u16SN;
    u16 u16FI;
}STRU_UM_RX_PARSE_INFO;


typedef struct tag_STRU_RLC_DATA_COUNT
{
    u32 u32DataTotalCount; /*数据总包数*/
    u32 u32DataLostCount;  /*数据丢失包数*/
}STRU_RLC_DATA_COUNT;



extern STRU_RLC_UL_INS g_astruRlcUlIns[C_MAX_RB_NUM];
extern STRU_RLC_DL_INS g_astruRlcDlIns[C_MAX_RB_NUM];
extern u32    g_au32DpchTfiByte[];
extern STRU_HL_HEADER_INFO g_struRlcSubpduMsgReduceHeader;
extern u32 g_u32RxAirTsn;


extern SYS_BOOL RLC_UM_AssemblePDU(STRU_RLC_DL_INS *pstruTxEntity, u8 *pu8SDUData, u16 u16SDUDatalen,u8 u8NewSduOrLeftSduFlag, void *pvoidPara);
extern u32 MAC_EntityManage_CreateKey(ENUM_HL_PCH_TYPE enumPchType,
    ENUM_HL_SERVICE_DIRECTION enumHlServiceDirection, u16 u16SrcId, u16 u16DstId, u8 u8RbId,
    u8 u8SubNetFlag);
extern void RLC_UM_RxParseSubpdu(STRU_RLC_UL_INS *pstruRxEntity,u8 *pu8Subpdu, u16 u16SubpduSize,u16 u16RealSrcId);
extern void WnuRxRlcDataInd(u8 *pu8data,u16 u16Len,u8 u8Rbid,u8 u8Subnetflag,u16 u16RlcSrcId,u16 u16RlcDstId);
#endif /*WNU_H*/

