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

#include "sys_type_def.h"
#include "sys_comm_def.h"
#include "main.h"



#define C_STAT_INFO_LEN              300
/*最大时隙数目*/
#define C_HL_MAX_SLOT_NUM                           (200)

#define C_HL_MAC_PDU_LEN        (1500)
#define C_HL_MAX_MAC_PDU_LEN                        (1024)

#define C_HL_MAX_NODE_NUM             (200)
#define C_HL_NODE_ID_MIN             (1)                      /*最小的节点ID*/
#define C_HL_NODE_ID_MAX            (C_HL_MAX_NODE_NUM)        /*最大的节点ID*/
#define C_HL_NBR_BRDCST_ADDR          (C_HL_NODE_ID_MAX+1)     /*  邻居广播地址 */
#define C_HL_ALL_BRDCST_ADDR          (C_HL_NODE_ID_MAX+2)    /*  全网广播地址 */
#define C_HL_MULTI_BRDCST_ADDR_MIN            (C_HL_MAX_NODE_NUM+3)   /*组播最小地址*/
#define C_HL_MULTI_BRDCST_ADDR_MAX            (C_HL_MAX_NODE_NUM+50)  /*组播最大地址*/


#define GATEWAY_NODE_MAX_NUM             (10)



/*承载数据的RB*/
#define C_HL_RB_UM_PTTVOICE                     (0)                           /*PTT话音*/
#define C_HL_RB_UM_MESSAGE                      (1)                           /*短消息*/
#define C_HL_RB_UM_VIDEO                        (2)                           /*视频*/
#define C_HL_RB_UM_DATA                         (3)                           /*普通数据*/



#define C_HL_NET_CTR_PDU_VALID_HEAD_LEN       (14)
#define C_HL_NET_CTR_PDU_DATA_LEN             (877)
#define C_MAX_IP_DATA_LEN                      (1600)
#define C_HL_MAX_SDU_LEN                      (3200)


#define C_NETWORK_MODE                       (1)
#define C_P2P_MODE                           (2)

#define C_PLMAC_MAX_FRAME_LEN        (6256)
#define C_WNCMAC_MAX_LEN        (100)

#define C_WNUWNC_BO_STAT_NODE_NUM   5
#define C_HL_PCH_DYN_CFG_NUM     (100)


#define C_SYS_NULL                          (0)

#define C_HL_HEADER_PARA_MAX_NUM              (20)
#define C_MAC_PDU_FLAG_OFFSET   2   /*MACPDU标志位*/
#define MAC_PDU_SRCID    0   /*SrcId*/
#define MAC_PDU_DSTID    1   /*DstId*/

#define C_MAC_MAX_SDU_NUM_IN_PDU    (30)
#define INT_WIDTHS   (32)
#define BYTE_WIDTHS  (8)

#define C_L2_MAX_HEADER_LEN   70
#define C_L2_MAX_LI_NUM   30
#define C_HL_MAX_LI_FALG_NUM   2
#define C_SID_AND_F_BYTE_NUM   2
//WNU需要使用的宏值
#define  GROUP_BRD_NET_NUM               "239.0.0.0"
#define  SINGLE_BRD_NET_NUM               "192.168.0.0"
#define  C_VALID_LENGTH     8


/*组播网段*/
#define  C_HL_MULTI_BRDCST_RANGE_MIN          0xE0000000
#define  C_HL_MULTI_BRDCST_RANGE_MAX          0xEF000000
#define  C_HL_MULTI_BRDCST_COMPENSATION           57
/*组播掩码*/
#define C_HL_MULTI_BRDCST_NET_MASK               0xFF000000

/* 是否为单播地址 */
#define IS_UNICAST_ADDR(u16Dst) ((((u16Dst)>=C_HL_NODE_ID_MIN) && ((u16Dst)<=C_HL_NODE_ID_MAX))?TRUE:FALSE)

typedef struct tag_STRU_HL_HEADER_PARA
{
     u8 u8ParameterID;
     u8 u8ParaLengthInBit;
	 u16 u16ParaOffsetInBit;
}STRU_HL_HEADER_PARA;

typedef struct  tag_STRU_HL_HEADER_INFO
{
    u8    u8PDUParaNum;                       /*协议头参数个数*/
    u8    u8HeaderLen;               /*Byte长度*/
    u8    au8Reserved[2];
    STRU_HL_HEADER_PARA astruHeaderPara[C_HL_HEADER_PARA_MAX_NUM];
}STRU_HL_HEADER_INFO;

/*配置类型*/
typedef enum tag_ENUM_HL_CFG_TYPE
{
  ENUM_HL_CFG_TYPE_ADD = 0,
  ENUM_HL_CFG_TYPE_DEL,
  ENUM_HL_CFG_TYPE_RECFG,
  ENUM_HL_CFG_TYPE_INVALID = 0x7fffffff
}ENUM_HL_CFG_TYPE;
 /*数据传输方向枚举*/
typedef enum tag_ENUM_HL_SERVICE_DIRECTION
{
	ENUM_SERVICE_DIRECTION_NOTXRX = 0,/*不收不发*/
    ENUM_SERVICE_DIRECTION_TX,    /*发送方向*/
    ENUM_SERVICE_DIRECTION_RX,    /*接收方向*/
    ENUM_SERVICE_DIRECTION_INVALID = 0x7fffffff
} ENUM_HL_SERVICE_DIRECTION;
 typedef enum tag_ENUM_HL_SERVICE_PRI
{
    ENUM_HL_SERVICE_PRI_0=0,    /*优先级最高*/
    ENUM_HL_SERVICE_PRI_1,
    ENUM_HL_SERVICE_PRI_2,
    ENUM_HL_SERVICE_PRI_3,
    ENUM_HL_SERVICE_PRI_4,
    ENUM_HL_SERVICE_PRI_INVALID,
    ENUM_HL_SERVICE_PRI_DEFINE_INVALID = 0x7fffffff
}ENUM_HL_SERVICE_PRI;
/*物理信道类型枚举*/
typedef enum tag_ENUM_HL_PCH_TYPE
{
    ENUM_PCH_TYPE_NTRPCH = 0,        /*簇首专用信令信道*/
	ENUM_PCH_TYPE_SYNC,           /*广播同步信道*/
	ENUM_PCH_TYPE_NET_REQUEST,     /*迟入网节点入网请求信道*/
	ENUM_PCH_TYPE_CLUSTER_CTRL_1,  /*簇间控制时隙1：维护时间同步*/
	ENUM_PCH_TYPE_CLUSTER_CTRL_2,  /*簇间控制时隙2：动态资源分配*/
    ENUM_PCH_TYPE_PREDPCH,        /*预占信道*/
    ENUM_PCH_TYPE_DPCH,            /*数据信道*/
    ENUM_PCH_TYPE_PTTDPCH,            /*ptt信道*/
    ENUM_PCH_TYPE_INVALID = 0xff
}ENUM_HL_PCH_TYPE;
typedef enum tag_ENUM_WNCMAC_SLOT_CFG_TYPE
{
    ENUM_WNCMAC_SLOT_CFG_ADD = 0,
    ENUM_WNCMAC_SLOT_CFG_DEL,
    ENUM_WNCMAC_SLOT_CFG_UPDATE,
    ENUM_WNCMAC_SLOT_CFG_EXT_ADD,  //在已有配置的基础上追加
    ENUM_WNCMAC_SLOT_CFG_INVALID = 0x7fffffff
}ENUM_WNCMAC_SLOT_CFG_TYPE;
typedef struct tag_STRU_MACWNU_DATA_IND
{
    STRU_MSG_HEADER struMsgHeader;
    u16 u16DstId;                 /*目的节点Id*/
    u16 u16SourceId;              /*最初的源Id*/
	u16 u16PreHopId;              /*上一跳ID*/
	u16 u16NextHopId;             /*下一跳ID*/
    u16 u16Tsn;                   /*空口时隙号*/
    u16 u16DataLength;            /*数据长度*/
    u8 au8ServiceData[C_HL_MAC_PDU_LEN];       /*业务数据*/
}STRU_MACWNU_DATA_IND;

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

typedef struct tag_STRU_WNCWNU_DATA_REQ
{
//    STRU_MSG_HEADER struMsgHeader;
    ENUM_HL_DST_MODULE   enumDstMod;
    u16  u16SrcId;                     /*源节点ID*/
	u16  u16DstId;                    /*目的节点ID*/
    u8   u8Pri;					     /*优先级*/
    SYS_BOOL bRoute;                /*是否需要路由*/
	u8   u8Type;
	u8   u8SubNetFlag;
    u16   u16Len;
	u8   au8Rsv[2];
    u8   au8ServiceData[C_MAX_IP_DATA_LEN];
}STRU_WNCWNU_DATA_REQ;

typedef struct tag_STRU_WNCWNU_DATA_REQ STRU_ULRWNU_DATA_REQ;


/* O_MCMWNU_IP_DATA_REQ */
typedef struct tag_STRU_MCMWNU_IP_DATA_REQ
{
//	STRU_MSG_HEADER struMsgHeader;	/* 系统消息头，u16Opcode固定取值为1 */
	u8 au8IpData[C_MAX_IP_DATA_LEN];
}STRU_MCMWNU_IP_DATA_REQ;
/* O_WNUMCM_IP_DATA_IND */
typedef struct tag_STRU_WNUMCM_IP_DATA_IND
{
//	STRU_MSG_HEADER struMsgHeader;	/* 系统消息头，u16Opcode固定取值为2 */
	u8 au8IpData[C_MAX_IP_DATA_LEN];
}STRU_WNUMCM_IP_DATA_IND;
typedef struct tag_STRU_TRAFFIC_STAT_DST
{
    u16 u16DstId;               /*业务的真正目的地址,单播/组播/广播*/
    u8  u8Pri;                  /*业务优先级，预留，填0*/
    u8  u8ServiceType;          /*业务类型，预留,目前默认填0*/ 
	u8  u8SubNetFlag;         /*数据在簇内还是簇间传输，1-簇内，0-簇间，2-簇内和簇间都传输(网关节点)*/
	u8  au8Rvd[3];
    u32 u32BufferTotal;        /*统计周期内接收到的业务的数据总量*/
    u32 u32BufferLeft;         /*统计周期内Buffer内剩余数据总量*/
}STRU_TRAFFIC_STAT_DST;
typedef struct tag_STRU_WNU_BO_STAT
{
    u32  u32TrafficNum;       /*业务统计个数*/
	u16  u16Interval;
	u16  u16Rsv;
    STRU_TRAFFIC_STAT_DST astDstTrafficStat[C_WNUWNC_BO_STAT_NODE_NUM]; /*业务统计的最大缓存,按照目的地址来缓存*/
}STRU_WNU_BO_STAT;
typedef struct tag_STRU_WNUWNC_BO_IND
{
	STRU_WNU_BO_STAT struWnuBoStat; /*BO统计信息*/
}STRU_WNUWNC_BO_IND;

/*公传时隙配置和业务时隙配置时隙块信息*/
typedef struct tag_STRU_SLOT_RES_COMMON_INFO
{
    u16 u16TsOffset;
    u16 u16TsPeriod;
    ENUM_HL_SERVICE_DIRECTION enumSlotStatus;
    ENUM_HL_PCH_TYPE enumPchType;
}STRU_SLOT_RES_COMMON_INFO;

typedef struct tag_STRU_SLOT_RES_CHANNEL_INFO
{
    u8 u8MultiPeriod;         /*1:正常周期，2:周期加倍，3:周期3倍，4:周期4倍*/
    u8 u8OccupyLoc;          /*0-第0帧开始 1-下一帧 2-下下一帧 3最后一帧*/
    u8 u8FreqUse;            /*0: 一级子网 1:二级子网*/
    u8 u8PttPriNode;         /*PTT的节点优先级*/
    u16 u16PttSrcId;         /*PTT源*/
    u16 u16PttGroupId;       /*PTT组*/
    u16 u16DstIdRcv;         /*时隙方向为接收时代表发端真正的发送地址*/
    u16 u16DstId;            /*下一跳ID，HL统一定义*/
    u8  u8ServType;          /* 用于信道划分*/
	u8  u8Pri;
	u8  au8Pading[2];        /*等邻居显式响应时,用来记录调试信息*/
}STRU_SLOT_RES_CHANNEL_INFO;

typedef struct tag_STRU_SLOT_RES_INFO
{
    ENUM_WNCMAC_SLOT_CFG_TYPE enumSlotConfigType;/*add del update*//*4btyes*/
    STRU_SLOT_RES_COMMON_INFO struSlotResCommonInfo; /*12bytes*/
    STRU_SLOT_RES_CHANNEL_INFO struSlotResChannelInfo;/*16bytes*/
}STRU_SLOT_RES_INFO;
/*======O_WNCMAC_DYN_RESOURCE_CFG=====*/
typedef struct tag_STRU_RRM_WNCMAC_DYN_RESOURCE_CFG
{
//    STRU_MSG_HEADER struMsgHeader;
    u32 u32DynCfgNum;
    STRU_SLOT_RES_INFO astruDpchCfg[C_HL_PCH_DYN_CFG_NUM];/*只配本节点自己发、自己收的状态，默认不发不收*/
}STRU_RRM_WNCMAC_DYN_RESOURCE_CFG;
/*********************************数据结构定义**************************/
/*PDU或SUBPDU信息结构*/
typedef struct tag_STRU_HL_PROTOCAL_DATA_UNIT
{
    u16 u16HeaderLength;               /*PDU或者SUBPDU头长度*/
    u16 u16DataLength;                 /*PDU或者SUBPDU数据长度*/
    u16 u16SumLiNum;                   /*SUBPDU或者SDU总的数据LI个数*/
    u16 u16SelfDataLiNum;              /*自身信令的Li个数*/
    u16 au16LI[C_L2_MAX_LI_NUM];       /*存放SID或者LI*/
    u8 au8Header[C_L2_MAX_HEADER_LEN];  /*PDU或者SUBPDU头内容*/
    u8 au8Data[C_HL_MAX_MAC_PDU_LEN];       /*PDU或者SUBPDU数据内容*/
}STRU_HL_PROTOCAL_DATA_UNIT;

/*LI or SID FLAG*/
typedef struct tag_STRU_HL_LI_FLAG
{
    u8 u8LIOffset;
    //SYS_BOOL bSelfDataLIFlag;
    SYS_BOOL abLIFlag[C_HL_MAX_LI_FALG_NUM];
}STRU_HL_LI_FLAG;

/*
typedef struct tag_STRU_SUBPDU_HEADER_INFO
{
    u16 u16DC;
    u16 u16FD;
    u16 u16Flag;
    u16 u16RbId;
    u16 u16DstId;
    u16 u16LinkId;
    u16 u16SN;
    u16 u16pad;
}STRU_SUBPDU_HEADER_INFO;
*/
typedef struct tag_STRU_SUBPDU_HEADER_INFO
{
    u16 u16DC;
    u16 u16HeadFI;
    u16 u16TailFI;
    u16 u16RbId;
    u16 u16LinkId;
    u16 u16DstId;
    u16 u16SN;
    u16 u16pad;
}STRU_SUBPDU_HEADER_INFO;
typedef struct tag_STRU_SUBPDU_HEADER_REDUCE_INFO
{
    u16 u16DC;
    u16 u16HeadFI;
    u16 u16TailFI;
    u16 u16RbId;
    u16 u16DstId;
    u16 u16SN;
    u16 u16pad[2];
}STRU_SUBPDU_HEADER_REDUCE_INFO;
/**************RLC结构体*************/
typedef struct tag_STRU_RLC_PACK_PARA
{
    u8 u8RbId;
    u8 u8TFI;
    u8 u8SubNetFlag;
    u8 u8PttPriNode;        /*PTT的节点优先级*/
    u8 u8ServType;
	u8 u8Pri;
	u8 u8Rvd[2];
    u16 u16PttSrcId;        /*PTT源*/
    u16 u16PttGroupId;   /*PTT组*/
    u16 u16DstIdRcv;      /*时隙方向为接收时代表发端真正的发送地址*/
    u16 u16DstId;
    u16 u16LeftSize;
    u16 u16PackSDULen;
	u32 u32PCHType;
}STRU_RLC_PACK_PARA;
typedef struct tag_STRU_MAC_TS_INFO
{
    u8 u8PttFlag;  /*是否是PTT时隙,1-PTT 0-普通数据*/
    u8 u8PttIndex; /*PTT话音的时隙索引号 2M是0~21,5M是0~8*/
    u16 u16Corres_NodeId;   /*发送时表示目的节点ID，接收时表示接收节点ID*/
	u8 u8ServiceDirection;  /*业务收发方向0-不收不发，1-发，2-收*/
	u8 u8FreqUse; /*0-簇间；1-簇内*/
	u8 u8jilianflag; /*0-表示级联时隙的非最后一个时隙；1-表示级联时隙的最后一个时隙*/
	u8 u8Speedlevel;  /*速率档1~15*/
	u8 u8OccupyId;
	u8 u8Rvd[3];
}STRU_MAC_TS_INFO;
typedef struct tag_STRU_MAC_TS_TABLE
{
    u16 u16MaxSlotNum;
	u16 u16Reserved;
    STRU_MAC_TS_INFO *pstruMacTsInfo;
}STRU_MAC_TS_TABLE;



/******************************** 全局变量声明 ********************************/
extern STRU_HL_PROTOCAL_DATA_UNIT g_struMacPduInfo;
extern STRU_HL_PROTOCAL_DATA_UNIT g_struRlcSubpduInfo;
extern STRU_HL_HEADER_INFO g_struMACPDUMsgHeader;

/******************************** 外部函数原形声明 ****************************/
extern void HL_ProtocolManage_GetHeaderValueForParse(u8 *pu8Subpdu,STRU_HL_HEADER_INFO *pstruMsgHeader,\
                          u16 *pu16OutputValue);
extern void HL_ProtocolManage_SetFixedHeader(STRU_HL_PROTOCAL_DATA_UNIT *pstruPDUInfo, u16 *pu16HeaderValue,STRU_HL_HEADER_INFO *pstruMsgHeader);

extern void HL_ProtocolManage_SetAmRlcFixedHeader(u8 *pu8Data, u16 *pu16HeaderValue,STRU_HL_HEADER_INFO *pstruMsgHeader);

extern u16 HL_ProtocolManage_CalcUesdSize(STRU_HL_PROTOCAL_DATA_UNIT *pstruL2ProtocalDataUnit);

extern void HL_ProtocolManage_PackProtocalData(STRU_HL_PROTOCAL_DATA_UNIT *pstruL2ProtocalDataUnit);

extern void HL_ProtocolManage_UpdateProtocalData(STRU_HL_PROTOCAL_DATA_UNIT *pstruL2ProtocalDataUnit, u8 *pu8Data, u16 u16DataLen);

extern void HL_ProtocolManage_UpdateProtocalHeaderLI(STRU_HL_PROTOCAL_DATA_UNIT *pstruL2ProtocalDataUnit, u16 u16DataLen);

extern void HL_ProtocolManage_PackProtocalDataHeader(STRU_HL_PROTOCAL_DATA_UNIT *pstruPDUInfo,u16 *pu16HeaderValue, STRU_HL_HEADER_INFO *pstruHlHeaderInfo,u8 u8LIOffset, SYS_BOOL bFollowLIFlag);
extern void HL_ProtocolManage_PackHeaderLI(STRU_HL_PROTOCAL_DATA_UNIT *pstruPDUInfo, u8 u8LIOffset, SYS_BOOL bFollowLIFlag);

extern STRU_MAC_TS_INFO *Mac_SlotManage_GetSlotInfo(u16 u16Tsn);
/******************************** 头文件保护结尾 ******************************/


/********************全局变量声明**************************/
extern u8 g_u8MyNodeId;
extern char g_au8path[20];
extern u8 g_u8SpeedLevel;

/************************函数声明***********************************/
u8 HL_GetHighBitValid(u8 u8Input, u8 u8BitLen);
u8 HL_GetValid(u8 u8Input, u8 u8BitLen);
void HL_BitFlowConvertU8Byte(u8 *u8pdata, u16 *StartBit,u8 *u8OutputV, u8 u8DatabitLen);
void HL_BitFlowConvertU32Byte(u8 *u8pdata, u16 *StartBit,u32 *u32OutputV, u8 u8DatabitLen);
void HL_u8ByteConvertbitFlow(u8 *u8pdata, u16 *StartBit,u8 u8InputV, u8 u8DatabitLen);
void HL_u32ByteConvertbitFlow(u8 *u8pdata, u16 *StartBit,u32 u32InputV, u8 u8DatabitLen);

u16 HL_Ip2Id(u32 u32Ip);
u16 SP_Ntohs(u16 u16Value);
u16 SP_Htons(u16 u16Value);
u32 SP_Ntohl(u32 u32Value);
u32 SP_Htonl(u32 u32Value);
//uint32_t PY_CRC_32_M(uint8_t *di, uint32_t len);



//typedef struct tag_STRU_MACWNU_DATA_IND STRU_MACWNC_DATA_IND;
extern SYS_STATUS SP_GetSfnTsn(u16 *pu16SuperSfn, u16 *pu16Tsn);
extern char g_au8path[20];
extern void AOM_DebugInfo(char *param,...);

void RRM_ReturnPara(u32 u16tsn,u8 *pu8Frametype,u8 *pu8RxTxFlag,u8 *pu8speedlev,u8 *pu8OccupyId);
void MacInitGlobalPara();



#endif
