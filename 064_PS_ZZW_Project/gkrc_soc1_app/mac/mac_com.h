/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: mac_com.h
*
* 功能说明: 平台公共函数
*
* 修改历史: 
* 编号    日期          修改人               内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/

#ifndef MAC_COM_H
#define MAC_COM_H

#include "xil_types.h"

/*******************************宏定义****************************************/
#define C_MAC_PDU_PROTOCOL_TYPE_BIT     (8)
#define C_MAC_PDU_TYPE_BIT              (8)
#define C_MAC_PDU_LEN_BIT               (16)
#define C_MAC_PDU_PRE_HOP_ID_BIT        (4)
#define C_MAC_PDU_NEXT_HOP_ID_BIT       (4)
#define C_MAC_PDU_DEST_ID_BIT           (4)
#define C_MAC_PDU_SRC_ID_BIT            (4)
#define C_MAC_PDU_WAVEBEAM_NO_BIT       (8)
#define C_MAC_PDU_SN_BIT                (16)
#define C_MAC_PDU_VALID_NUM_BIT         (8)
#define C_MAC_PDU_DATA_PACKET_SN_BIT    (8)
#define C_MAC_PDU_RESERVED_BIT          (2)
#define C_MAC_PDU_DATA_PACKET_LEN_BIT    (16)
#define C_MAC_PDU_FI_BIT                (2)
#define C_MAC_PDU_RETRANS_BIT           (1)

#define C_MAC_MAX_ENTITY_NUM             (20)
#define ENTITY_IDLE                      (0)
#define ENTITY_BUSY                      (1)

#define C_MAC_DATA_PACKET_MAX_SN          (256)
#define C_MAC_MAX_SLOT_NUM                 (30720)
#define C_MAC_FRAME_BIT_LEN              (7136)     /*7154-->7136*/
#define C_LINKSTATUS_TTL                 (250)		//生存期
#define C_RELAY_TTL                      (200)
#define C_NEIGER_INFO_TTL                 (3)



#define C_MAC_MICRO_SLOT_NUM_PREPARE_DATA  (2)

#define C_MICRO_TSN_MAX_NUM             8
#define C_TSN_MAX_NUM                   8
#define C_SFN_MAX_NUM                   480

#define C_HL_MAX_NODE_NUM             (8)
#define U8_INVALID                   (0xFF)
#define U16_INVALID                   (0xFFFF)
#define U32_INVALID                   (0xFFFFFFFF)
#define S16_INVALID                   (0x7FFF)

#define C_HL_NODE_FRAME_NUM           (60)
#define C_HL_RX_MAX_WAVEBEAM_NUM           (57)
#define C_SCN_RX_MAX_WAVEBEAM_NUM           (19)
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
#define C_HL_MAC_MAX_PDU_LEN        (1500)
#define C_MAX_RECV_WAVE_BEAM_NUM      (399)


/*******************************结构体定义****************************************/
/*时隙状态枚举*/
typedef enum tag_ENUM_SLOT_STATE
{
    ENUM_SLOT_STATE_INIT = 0,         /*初始化状态*/
    ENUM_SLOT_STATE_SCN,             /*入网状态*/
	ENUM_SLOT_STATE_NET,             /*数传状态*/
	ENUM_SLOT_STATE_INVALID = 0xff
}ENUM_SLOT_STATE;
/*帧格式类型枚举*/	
typedef enum tag_ENUM_FRAME_FORMAT_TYPE
{
    ENUM_FRAME_FORMAT_TYPE_SWEEP = 9,         /*扫描帧*/
	ENUM_FRAME_FORMAT_TYPE_SWEEP_FDBK,       /*扫描反馈帧*/
	ENUM_FRAME_FORMAT_TYPE_TRACK,            /*跟踪帧*/
	ENUM_FRAME_FORMAT_TYPE_TRACK_FDBK,        /*跟踪反馈帧*/
	ENUM_FRAME_FORMAT_TYPE_DATA,             /*数据帧*/
	ENUM_FRAME_FORMAT_TYPE_DATA_FDBK,        /*数据反馈帧*/
	ENUM_FRAME_FORMAT_TYPE_INVALID = 0x7fffffff
}ENUM_FRAME_FORMAT_TYPE;
/*链路类型定义*/
typedef enum tag_ENUM_NEIGHBOUR_LINK_STATUS
{
    C_ENUM_INVALID_STATUS,                           /*与邻居节点无连接*/
    C_ENUM_SINGLE_LINK_STATUS,                   /*与邻居节点为单向链路*/
    C_ENUM_DOUBLE_LINK_STATUS,                 	 /*与邻居节点为双向链路*/
} ENUM_NEIGHBOUR_LINK_STATUS;	
typedef struct tag_STRUCT_RECV_WAVE_BEAM
{
    u8 u8SrcTxNo;    /*最优发送波束号，本节点收时，记录对方节点到本节点的最优发送波束号*/
    u8 u8SelfRxNo;    /*最优接收波束号，计算本节点收对方节点的最优接收波束号*/
    s16 s16RecvSNR;/*表示信号信噪比*/	
}STRUCT_RECV_WAVE_BEAM;
typedef struct tag_STRUCT_MAC_WAVE_BEAM_INFO
{
    u8 u8OptimalSrcTxNo;    /*最优发送波束号，本节点收时，记录对方节点到本节点的最优发送波束号*/
    u8 u8OptimalRxNo;    /*最优接收波束号，计算本节点收对方节点的最优接收波束号*/
    s16 s16RecvSignalSNR;/*表示入网超帧或数传超帧的最强信号信噪比*/	
	s16 s16RecvSweepSNR; /*入网阶段最强信号信噪比*/
	u16 u16Rvd;             /*预留*/
}STRUCT_MAC_WAVE_BEAM_INFO;

typedef struct tag_STRUCT_MAC_WAVE_BEAM_NEIGHBER_TABLE
{
    unsigned int bNeighber;      /*是否是邻节点*/
	unsigned int bRcvSweep;     /*是否收到扫描帧*/
	unsigned int bRcvTrack;     /*是否收到跟踪帧*/
    unsigned int bRcvFdbk;     /*是否收到反馈帧,反馈帧包括扫描反馈帧和跟踪反馈帧，收到反馈帧表示该节点已入网*/	
    u8 u8OptimalTxNo;     /*表示本节点到目的节点的最优发送波束号*/
	u8 u8LinkStatus;       /*链路状态，0-断开；1-单向；2-双向*/
	u8 u8LinkTtl;          /*链路状态生存期*/
	u8 u8NodeNetState;      /*节点网络状态*/
	u16 u16Sn;
	u8 au8NeigerConnectStatus[9];
	u8 u8NeigerInfoTtl;    /*邻节点连接信息生存期*/
	u16 u16RecvWaveBeamTotalNum;
	u16 u16Reserved;
	STRUCT_RECV_WAVE_BEAM struRecvWaveBeam[C_MAX_RECV_WAVE_BEAM_NUM];  /*记录接收到的每个波束对的信息*/

	STRUCT_MAC_WAVE_BEAM_INFO struMacRxWaveBeamInfo;               /*挑选出最佳波束对*/
	
}STRUCT_MAC_WAVE_BEAM_NEIGHBER_TABLE;
/*标志位枚举*/
typedef enum tag_ENUM_HL_SLOT_FLAG
{
    ENUM_SLOT_FLAG_0 = 0, /*数传超帧表示跟踪反馈帧接收*/
    ENUM_SLOT_FLAG_1,     /*数传超帧表示跟踪反馈帧发送*/
    ENUM_SLOT_FLAG_2,     /*数传超帧表示跟踪帧接收*/
    ENUM_SLOT_FLAG_3,     /*数传超帧表示数据帧接收*/
    ENUM_SLOT_FLAG_4,     /*数传超帧表示跟踪帧发送*/
    ENUM_SLOT_FLAG_5,     /*数传超帧表示数据帧发送*/
    ENUM_SLOT_FLAG_6,     /*入网超帧表示扫描帧发送*/
    ENUM_SLOT_FLAG_7,     /*入网超帧表示扫描帧接收*/
    ENUM_SLOT_FLAG_8,     /*入网超帧表示扫描反馈帧发送*/
    ENUM_SLOT_FLAG_9,     /*入网超帧表示扫描反馈帧接收*/
	ENUM_SLOT_FLAG_10,		/*数传超帧表示跟踪反馈确认帧接收*/
	ENUM_SLOT_FLAG_11,		/*数传超帧表示跟踪反馈确认帧发送*/

    ENUM_SLOT_FLAG_INVALID = 99
}ENUM_HL_SLOT_FLAG;
/*时隙类型枚举*/
typedef enum tag_ENUM_HL_SLOT_TYPE
{
    ENUM_SLOT_TYPE_SWEEP = 0,     /*扫描*/
    ENUM_SLOT_TYPE_SWEEP_FDBK,    /*扫描反馈*/
    ENUM_SLOT_TYPE_TRACK,         /*跟踪*/
    ENUM_SLOT_TYPE_TRACK_FDBK,    /*跟踪反馈*/
    ENUM_SLOT_TYPE_DATA,          /*数据*/
    ENUM_SLOT_TYPE_DATA_FDBK,     /*数据反馈*/
    
    ENUM_SLOT_TYPE_INVALID = 0x7fffffff
}ENUM_HL_SLOT_TYPE;
/*数据传输方向枚举*/
typedef enum tag_ENUM_HL_SERVICE_DIRECTION
{
    ENUM_SERVICE_DIRECTION_TX = 0,/*发送方向*/
    ENUM_SERVICE_DIRECTION_RX,    /*接收方向*/
    ENUM_SERVICE_DIRECTION_INVALID = 0x7fffffff
} ENUM_HL_SERVICE_DIRECTION;

typedef struct tag_STRU_MAC_TS_CHANNEL_INFO
{
	u16 u16DstId; /*发送时表示目的节点ID，接收时表示接收节点ID*/

}STRU_MAC_TS_CHANNEL_INFO;

typedef struct tag_STRU_MAC_TS_INFO
{
    u8 u8SlotState;  /*时隙状态,1-入网状态 2-数传状态*/
    u8 u8FrameFlag; /*时隙收发标志位*/
    u16 u16Corres_NodeId;   /*发送时表示目的节点ID，接收时表示接收节点ID*/
}STRU_MAC_TS_INFO;
typedef struct tag_STRU_MAC_TS_TABLE
{
    u16 u16MaxSlotNum;
	u16 u16Reserved;
    STRU_MAC_TS_INFO *pstruMacTsInfo;
}STRU_MAC_TS_TABLE;

/*网络控制帧的帧头格式*/
typedef struct tag_STRU_MAC_NET_CTR_PDU_HEAD
{
    u8 u8ProtocolType;/*协议类型*/
	u8 u8FrameType;     /*帧类型*/
	u8 au8Rvd[2];       /*四字节对齐，预留*/
	u32 u32PduLen;     /*帧长度,单位是bit*/
	u8 u8PreHopId; /*上一跳节点*/
	u8 u8NextHopId;/*下一跳节点*/
	u8 u8DestId;    /*目的节点ID*/
	u8 u8SrcId;     /*源节点ID*/
	u16 u16SendWaveBeamNo; /*发波束号*/
	u16 u16OppositeNodeOptimalTxWaveBeamNo;/*对端最优发射波束号*/
	u16 u16PduSN;      /*帧序列号*/
	u8 u8Reserved;    /*预留2bit*/
	u8 u8Rvd1;       /*四字节对齐，预留*/
}STRU_MAC_NET_CTR_PDU_HEAD;
/*数据帧的帧头格式*/
typedef struct tag_STRU_MAC_DATA_PDU_HEAD
{
    u8 u8ProtocolType;/*协议类型*/
	u8 u8FrameType;     /*帧类型*/
	u8 au8Rvd[2];       /*四字节对齐，预留*/
	u32 u32PduLen;     /*帧长度*/
	u8 u8PreHopId; /*上一跳节点*/
	u8 u8NextHopId;/*下一跳节点*/
	u8 u8DestId;    /*目的节点ID*/
	u8 u8SrcId;     /*源节点ID*/
	u16 u16PduSN;    /*数据帧序号*/
	u8 u8ValidPacketNum;/*数据帧中有效的数据包总个数*/
	u8 u8DataPacketSn;/*数据块在数据帧中的序号*/
	u8 u8Reserved;    /*预留2bit*/
	u8 u8Rvd1[2];    /*四字节对齐，预留*/
	u8 u8TxBeamNo;    /*最优发波束号*/
	u16 u16DataPacketLen;/*数据包长度13bit*/
	u8 u8FI;             /*该数据包分片类型，00-表示没有分片，01-表示是第一个分片，10表示是最后一个分片，11表示是中间分片*/
	u8 u8RetransFlag;    /*是否是重传包*/
}STRU_MAC_DATA_PDU_HEAD;
/*点对点通信模式数据帧的帧头格式*/
#if 0
typedef struct tag_STRU_MAC_P2P_DATA_PDU_HEAD
{
    u8 u8ProtocolType;/*协议类型*/
	u8 u8FrameType;     /*帧类型*/
	u8 au8Rvd[2];       /*四字节对齐，预留*/
	u32 u32PduLen;     /*帧长度*/
	u8 u8DestId;    /*目的节点ID*/
	u8 u8SrcId;     /*源节点ID*/
	u8 u8ValidPacketNum;/*数据帧中有效的数据包总个数*/
	u8 u8DataPacketSn;/*数据块在数据帧中的序号*/
	u8 u8FixTxWaveBeamNo; /*固定天线发方向*/
	u8 u8FixRxWaveBeamNo; /*固定天线收方向*/
	u8 u8Reserved;    /*预留2bit*/
	u8 u8Rvd1;    /*四字节对齐，预留*/
	u16 u16DataPacketLen;/*数据包长度13bit*/
	u8 u8FI;             /*该数据包分片类型，00-表示没有分片，01-表示是第一个分片，10表示是最后一个分片，11表示是中间分片*/
	u8 u8RetransFlag;    /*是否是重传包*/
}STRU_MAC_P2P_DATA_PDU_HEAD;
#endif
typedef struct tag_STRU_MAC_P2P_DATA_PDU_HEAD
{
    u8 u8ProtocolType;/*协议类型*/
	u8 u8FrameType;     /*帧类型*/
	u8 au8Rvd[2];       /*四字节对齐，预留*/
	u32 u32PduLen;     /*帧长度*/
	u8 u8PreHopId; /*上一跳节点*/
	u8 u8NextHopId;/*下一跳节点*/
	u8 u8DestId;    /*目的节点ID*/
	u8 u8SrcId;     /*源节点ID*/
	u16 u16PduSN;    /*数据帧序号*/
	u8 u8ValidPacketNum;/*数据帧中有效的数据包总个数*/
	u8 u8DataPacketSn;/*数据块在数据帧中的序号*/
	u8 u8Reserved;    /*预留2bit*/
	u8 u8Rvd1[2];    /*四字节对齐，预留*/
	u8 u8TxBeamNo;    /*最优发波束号*/
	u16 u16DataPacketLen;/*数据包长度13bit*/
	u8 u8FI;             /*该数据包分片类型，00-表示没有分片，01-表示是第一个分片，10表示是最后一个分片，11表示是中间分片*/
	u8 u8RetransFlag;    /*是否是重传包*/

}STRU_MAC_P2P_DATA_PDU_HEAD;

/*数据帧的帧头格式*/
typedef struct tag_STRU_MAC_ASSEMBLE_INFO
{
    u8  u8PreFiEnd;
	u8  au8Reserved[3];
	u16 u16PreSN;
    u16 u16DataLength; /*数据长度*/
    u8  au8SduData[C_HL_MAC_MAX_PDU_LEN]; /*重组数据*/
}STRU_MAC_ASSEMBLE_INFO;
typedef struct tag_STRU_MAC_RX_ENTITY
{
    u8  u8Status;   /*1:占用；0-没有占用*/
	u8  u8Ttl;      /*生存期*/
	u16 u16VrUs;     /*下一个要接收的数据包的序列号*/
	u32 u32EntityID; /*实体唯一标识*/
	STRU_MAC_ASSEMBLE_INFO struMacAssembleInfo;
}STRU_MAC_RX_ENTITY;
typedef struct tag_STRU_MAC_TX_ENTITY
{
    u8  u8Status;   /*1:占用；0-没有占用*/
	u8  u8Ttl;      /*生存期*/
	u16 u16VtUs;     /*下一个要接收的数据包的序列号*/
	u32 u32EntityID; /*实体唯一标识*/

}STRU_MAC_TX_ENTITY;


typedef struct tag_STRU_MAC_RELAY_DESTID_INFO
{
	u8       u8RelayDestId;
	u8       u8Ttl;
	u8       au8Reserved[2];
} STRU_MAC_RELAY_DESTID_INFO;




/*******************************全局变量声明和定义****************************************/


extern STRUCT_MAC_WAVE_BEAM_NEIGHBER_TABLE g_struMacWaveBeamNeighberTable[C_HL_MAX_NODE_NUM+1];
extern STRU_MAC_RX_ENTITY g_astruMacRxEntity[C_MAC_MAX_ENTITY_NUM];
extern STRU_MAC_TS_TABLE g_struMacSlotTable;
extern STRU_MAC_RELAY_DESTID_INFO g_astruMacRelayDestIdInfo[C_HL_MAX_NODE_NUM];
extern u8 g_u8MacRelayDestIdNum;
extern u8 g_u8RelayCnt;
extern u8 g_au8NodeOnline[C_HL_MAX_NODE_NUM+1];
extern STRUCT_RECV_WAVE_BEAM g_struRecvWaveBeam[3600];
extern u32 g_u32RecvWaveBeamNum;
extern u32 g_u32SweepNum;
extern u32 g_u32SweepFdbkNum;
extern u32 g_u32TrackNum;
extern u32 g_u32TrackFdbkNum;



extern u8    systype;  /*1:组网模式；2：点对点模式*/
//extern int node_id;
extern u8 neighber_node_id[4];
//extern int frame_flag;
//extern int speed_level;
//extern ZZW_SYSTEM_CONFIG_TYPE     gSystemConfig;
/*******************************函数声明****************************************/

extern u32 MAC_SetEntityID(ENUM_HL_SERVICE_DIRECTION enumHlServiceDirection, u16 u16SrcId, u16 u16DstId);
extern STRU_MAC_TS_INFO *Mac_SlotManage_GetSlotInfo(u16 u16SuperFrame,u16 u16Frame,u16 u16Tsn);
u8 Mac_ReturnWaveBeamNo(u8 u8NodeId,u8 u8SlotState,u8 u8Frameflag,u16 u16SuperFrame,u16 u16Frame,u16 u16Tsn,u16 u16MicroTsn);
u8 MacRecordValidNodeNum();
unsigned int MacIfRecvSweepFrame(u8 u8NodeId);
unsigned int MacIfRecvTrackFrame(u8 u8NodeId);
unsigned int MacIfRecvFdbkFrame(u8 u8NodeId);
void MacRestoryNeighberTableRecvFlag();
unsigned int MacIfNeighberNodeOnline(u8 u8NodeId);
void MacUpdateNeighberLinkStatusLife();


void MacGetLostNeighberId(u8 *pu8Num,u8 *pu8LostNeighberList);

void MacPrintNeighberTxRxWaveBeam();
void MacInitGlobalPara();

//void MAC_GetSfnTsnOfNextMicroSlot(u8 u8NextNIndex, u16 *pu16NextSuperSfn, u16 *pu16NextSfn, u16 *pu16NextTsn, u16 *pu16NextMicroTsn);

STRU_MAC_TX_ENTITY * Mac_getTxEntity(u8 u8PreId,u8 u8NextId);




#endif /*MAC_COM_H*/
