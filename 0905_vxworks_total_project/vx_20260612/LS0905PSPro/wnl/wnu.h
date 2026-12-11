/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: wnu.h
*
* 功能说明: 平台定义结构体
*
* 修改历史: 
* 编号    日期          修改人               内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/
#ifndef WNU_H
#define WNU_H

//#include "sp_vos.h"
#include "hl_com.h"
#include "hl_dtss_dllist.h"

/****************宏定义******************/
#define C_HL_MAX_WNU_PDU_LEN                      (1500+100)

#define   C_HL_PRI_MAX                4                                  /*最大优先级,仅在WNU中使用，用于存储数据的优先级*/
#define   WNU_SDU                     0                                  /*本节点下发的SDU数据*/
#define   WNU_PDU_RELAY                     1                           /*本节点中继的PDU数据*/
#define   WNU_PDU_ISRT                      2                      /*本节点中继的PDU数据,需要跨网*/

#define   WNU_DATA_VALID    1                                       /*有效数据*/
#define   WNU_DATA_INVALID    0                                    /*无效数据*/
#define   WNU_PDU_VALID    1                                          /*有效PDU*/
#define   WNU_PDU_INVALID    0                                       /*无效PDU*/

#define WNU_SN_OUTSIDE_WS                2
#define WNU_SN_BEING_IN_WS               1
#define WNU_SN_ABSENT_IN_WS              0

#define   WNU_SND_SDU               1
#define   WNU_NOT_SND_SDU       0

#define  WNU_RCV_NORMAL           1
#define  WNU_RCV_INITIAL           0  


#define   WNU_RCVD_BUFF_SIZE    100

#define  C_SDU_DATA_RELEASE_TIMER_LGTH      (30)
#define  WNU_RCV_SDU_BUFFER_MAX_NUM          (1400)
#define  WNU_GROUP_NODE_NUM                (10)
#define  C_WNU_MAX_PTT_BUFFER_NUM           (3)
#define    WNU_SUB_NET_LEVEL_MAX 2              /*网络中存在的最大网络的等级*/
#define  C_HL_TX_PDU_MAX_BUFFER         1    /*最大存储发送PDU的数量*/
#define  C_HL_PTT_BUFFER_LEN           14496



#define  WNU_SINGLE_WINDOWS_SIZE   0                /*单播数据窗口大小16->0*/
#define  WNU_GROUP_WINDOWS_SIZE   256              /*组播数据窗口大小512*/
#define  WNU_PTT_WINDOWS_SIZE   128                   /*PTT数据窗口大小128*/
#define  WNU_GROUP_WINDOWS_PACK_NUM_MAX   100   /*窗口最多存200包*/

/*计数器定义*/
/*接收INITIAL计数器时长，用于接收实体的释放*/
#define  C_WNU_GROUP_INITIAL_TIME_LENGTH    (90)                    /*接收实体释放时间是2min*/
#define  C_WNU_INITIAL_TIME_LENGTH    (60)                    /*接收实体释放时间是1min*/
#define  C_WNU_SINGLE_INITIAL_TIME_LENGTH    (90)                    /*接收实体释放时间是2min*/
#define  C_WNU_PTT_INITIAL_TIME_LENGTH        (100)                 /*PTT计数器5s释放接收的PTT实体,精度50ms*/

/*接收REORDERING计数器时长，用于接收窗口的滑动*/
#define  C_WNU_PTT_REORDERING_TIME_LENGTH    (1 + 3)                /*计数器PTT T_Reordering的时长(100ms + 50ms),精度50ms*/
#define  C_WNU_SINGLE_BRD_REORDERING_TIME_LENGTH    (0)                /*计数器单播 T_Reordering的时长0s*/
#define  C_WNU_GROUP_BRD_REORDERING_TIME_LENGTH    (5)                /*计数器组播 T_Reordering的时长9s*/
#define  C_WNU_REORDERING_TIME_LENGTH    (5)                /*计数器T_Reordering的时长5s*/
/*发送实体计数器时长*/
#define  WNU_GROUP_BRD_ENTITY_RELEASE_LGTH     (180)                /*对于发送侧，组播实体释放定时器时长为36s*//*对于未建链业务，实体释放定时器时长*/   
#define  WNU_SINGLE_BRD_ENTITY_RELEASE_LGTH     (150)                /*对于发送侧，单播实体释放定时器时长为30s*//*对于未建链业务，实体释放定时器时长*/   
#define  WNU_PTT_ENTITY_RELEASE_LGTH     (100)                /*对于发送侧，PTT实体释放定时器时长为20S*/  

#define  WNU_GROUP_BRD_RELAY_START_POS             4     /*组播数据格式编码中中继列表开始编码的位置*/


#define C_WNU_IPV4    4
#define C_WNU_IPHEADER_LEN    5
#define IPPROTO_UDP         17
#define IPPROTO_TCP          6
#define IPPROTO_ICMP         1
#define C_HL_WNU_ICMP_REQUEST          8
#define C_HL_WNU_ICMP_RELY             0
#define C_HL_WNU_ICMP_UNREACHABLE      3    /*目的不可达*/
/* ping请求 */
#define C_HL_ICMP_TYPE_REQ    C_HL_WNU_ICMP_REQUEST
/* ping响应 */
#define C_HL_ICMP_TYPE_RSP    C_HL_WNU_ICMP_RELY

#define  WNU_MOD_FIELD       4096                             /*最大数据域4096(12)*/



#define   IS_SINGLE_BRD(n)           (((n >= 1)&&(n <= C_HL_MAX_NODE_NUM))? TRUE : FALSE)  
#define   IS_GROUP_BRD(n)         (((n >= C_HL_MULTI_BRDCST_ADDR_MIN)&&(n <= C_HL_MULTI_BRDCST_ADDR_MAX) ) ? TRUE:FALSE)    /*目的地址为组播判断*/



/****************结构体定义*****************/
/*  外部IP数据类型 */
typedef enum tag_ENUM_WNU_EX_IP_SDU_TYPE
{
	ENUM_WNU_EX_IP_SDU_TYPE_COMMAND_R,		/* 0，指控报文(可靠) */
	ENUM_WNU_EX_IP_SDU_TYPE_COMMAND_U,		/* 1，指控报文(不可靠) */
	ENUM_WNU_EX_IP_SDU_TYPE_INTELLIGE_R,	/* 2，情报信息(可靠) */
	ENUM_WNU_EX_IP_SDU_TYPE_INTELLIGE_U,	/* 3，情报信息(不可靠) */
	ENUM_WNU_EX_IP_SDU_TYPE_MESSAGE,		/* 4，即时消息 */
	ENUM_WNU_EX_IP_SDU_TYPE_FILE,			/* 5，文件 */
	ENUM_WNU_EX_IP_SDU_TYPE_IMAGE,			/* 6，图像 */
	ENUM_WNU_EX_IP_SDU_TYPE_APP_SIG,		/* 7，文件反馈 */
	ENUM_WNU_EX_IP_SDU_TYPE_VOICE,			/* 8，语音 */
	ENUM_WNU_EX_IP_SDU_TYPE_VIDEO,			/* 9，视频 */
	ENUM_WNU_EX_IP_SDU_TYPE_PTT,			/* 10，PTT语音 */
	ENUM_WNU_EX_IP_SDU_TYPE_BE, 			/* 11或其它，尽力而外的业务 */
	ENUM_WNU_EX_IP_SDU_TYPE_ICMP_PING,		/* 12协议类型为ICMP，为ping业务*/
	ENUM_WNU_EX_IP_SDU_TYPE_ORIENTATION, 
	ENUM_WNU_EX_IP_SDU_TYPE_INVALID = 0x7fffffff
}ENUM_WNU_EX_IP_SDU_TYPE;

/*缓存区数据属性*/
typedef struct tag_STRU_WNU_SDU_ATTRIBUTE
{
    u16   u16SrcId;                          /*中继数据的时候源地址有效*/
    u16   u16DstId;                          /*目的地址 */
    u16   u16SduDataLength;                  /*数据长度*/

    u8   u8SduOrPdu;                       /*0:SDU; 1:PDU,WNU收到来自RLC层的需要中继的数据*/               	
    u8   u8Ttl;                                /*表示数据接收的ttl值,中继数据*/
    u8   u8DstMod;                           /* 0，控制面 1，AOM 2，应用 3，用户面 */
    u8   u8DataFlag;                         /*0:数据不可用， 1:数据可用*/
    SYS_BOOL   bRoute;                             /*是否需要路由*/
    u8   u8Pri;
	u8   u8SubnetFlag;
	u8   u8Rbid;
	u8   u8Rsv[2];

}STRU_WNU_SDU_ATTRIBUTE;

/*数据结点数据域部分*/
typedef  struct  tag_STRU_WNU_SDU_DATA 
{
    DTSS_DLLIST_NODE_T       struNextDLNode;               /*链表节点*/

    STRU_WNU_SDU_ATTRIBUTE   struWnuSduAttribute;          /*数据属性*/
    u32 u32Sequnce;                                        /*用于同一个下一跳，同一个优先级，用序列号区分不同的时间到来*/
    u32 u32SduDataReleaseTime;                            /* 用于释放sdu数据，如果此数据在30s内没有处理，则释放该数据*/ 
    //u16 u16FrameNum;                                      /* 当前帧号 */
    //u16 u16TimeSlotNum;                                   /* 当前时隙号 */	
	u16 u16Sduoffset;
	u16 u16Rvd;
    u8 *pu8SduData;                                       /*数据指针域*/

}STRU_WNU_SDU_DATA; 

typedef struct tag_STRU_WNU_PDU_DATA
{
    u8 u8DataFlag;                /*0:数据不可用， 1:数据可用*/
    u8 u8Type;                       /*Aom,WNC业务类型*/
    u8 u8ServiceType;	         /*MCM业务类型*/
    u8 u8rbid;
    u16 u16SrcId;
    u16 u16DstId;
    u16 u16LinkId;
    u16 u16dpidnext;
    u16 u16dataLen;   
    u16 u16PduOffset;           /*用于RLC分段数据*/
    u8 u8DstMod;                   /*目的模块*/
    u8 u8Pri;
    u8 u8PduIndex;
    u8 u8SubNetFlag;
    u8  au8data[C_HL_MAX_WNU_PDU_LEN];
}STRU_WNU_PDU_DATA;


typedef struct tag_STRU_WNU_PDU_LIST
{
    u8 u8PduNum;
    u8 au8Rsv[3];
    STRU_WNU_PDU_DATA  struWnuPdudata[C_HL_TX_PDU_MAX_BUFFER];

}STRU_WNU_PDU_LIST;


typedef struct tag_STRU_TX_WNU_PDU_LIST
{
    STRU_WNU_PDU_LIST     struWnuSingBrdPdudataList;                       /*存储单播PDU数据*/
    STRU_WNU_PDU_LIST     struWnuGoupBrdPdudataList;                       /*存储组播、邻居广播、全网广播PDU数据*/
    //STRU_WNU_PDU_LIST     struWnuMessagePdudataList;                       /*存储单播、组播PDU数据，短消息*/
    //STRU_WNU_PDU_LIST     struWnuPttPduDataList;                           /*存储PTT数据*/	
    //STRU_WNU_PDU_LIST     struWnuSingBrdPdudataListAmc;                    /*存储单播PDU数据*/
    //STRU_WNU_PDU_LIST     struWnuGoupBrdPdudataListAmc;                    /*存储组播、邻居广播、全网广播PDU数据*/                                  /*存储系统广播、资源通告消息*/
}STRU_TX_WNU_PDU_LIST;

/*组播实体的建立*/
typedef struct tag_STRU_WNU_GROUP_ENTITY
{   
    u16 u16SequnceNo;                                            /*组播实体的序列号*/
    u16 u16DstId;                                                        /*目的地址,若无效值，说明此实体无效*/
    u16 u16SrcId;
    u8 u8Pri;
    u8 u8Flag;
    u32 u32ReleaseCounter;                                       /*用于实体的释放，实体释放的时间为*/
}STRU_WNU_GROUP_ENTITY;


typedef struct tag_STRU_WNU_GROUP_PRI
{   
    STRU_WNU_GROUP_ENTITY struGroupEntity[C_HL_PRI_MAX];
}STRU_WNU_GROUP_PRI;



typedef struct tag_STRU_WNU_STRIDE_NODE
{
    u8 u8StrideNum;
    u8 u8Rsv[3];
    u16 u16StrideIdList[GATEWAY_NODE_MAX_NUM];
}STRU_WNU_STRIDE_NODE;
typedef struct tag_STRU_WNU_RX_RELAY_LIST
{
    u8 u8RelayNum;                                               /*中继的总数*/
    u8 au8Rsv[3];                              
    u16  u16RelayId[GATEWAY_NODE_MAX_NUM];          /*对应于中继列表的索引，填写的中继列表*/
}STRU_WNU_RX_RELAY_LIST;


/*收到RLC的pdu数据，拆除pdu头，解析出PDU属性*/
typedef struct tag_STRU_WNU_DL_PDU_HEAD_ATTRIBUTE
{
    u16 u16SeqNum;                         /*WNU PDU头里的序列号*/
    u16 u16SrcId;                                /*源节点*/
    u16 u16DstId;                                /*目的节点*/
    u8 u8DstMod;                               /*目的模块*/
    u8 u8Pri;                                       /*优先级*/
    u8 u8Type;                    /*1，表示为建链业务的PDU；0，表示为非建链业务的PDU*/    
    u8 u8PduHeadLen;                         /*WNU PDU头的长度*/
    u8 u8PttType;                                 /*是否为PTT业务,仅用于组播，单播没有增加在单播数据的组播结构里*/
    u8 u8ServiceType;                         /*用于业务统计*/
    SYS_BOOL bRout;                                      /*是否需要路由，如果不需要路由，且RLC携带的目的地址为邻居广播，此数据PDU为邻居广播*/
    u8 u8Subnetflag;                           /*子网ID*/
    u8 u8ttl;                                          /*数据可以跨网的次数*/
    u8 u8SrcNetLev;                             /*数据源是在哪个子网，一级还是二级或者宽网节点*/
    u8 u8RbId;                                      /*业务无线承载*/
    u8 u8DataCmPOrNot;                              /*指示数据是否被压缩 */
	u8 u8PttRtpReduce;                          /*指示PTT RTP头是否压缩，0表示RTP压缩，1表示RTP头不压缩*/
    u8 u8ISTR;                                  /*表示该数据是否跨网，初始化为0; 2表示需要在一级上跨网，3表示需要在二级上跨网*/
    STRU_WNU_RX_RELAY_LIST   struWnuRelayList;                  /*目的地址为组播时，有效，存储组播中继列表*/
    STRU_WNU_STRIDE_NODE struWnuStrideNode;   /*存在跨网节点的数量*/
}STRU_WNU_DL_PDU_HEAD_ATTRIBUTE;
/*接收SDU的信息*/
typedef struct tag_STRU_WNU_RX_SDU_DATA
{   
    u16 u16SduLen;
    u8 u8DstMod;
    u8 u8Type;   
    u8 u8RcvNetFalg;        /*该数据从那个子网收来*/
    u8 u8Rsv[2];             /*u8Rsv[0]指示该数据是否被压缩20180711*/
    u8 u8RbId;
    u8 *pu8SduData;     
}STRU_WNU_RX_SDU_DATA;

typedef struct tag_WNU_RX_PDU_STATE
{
    u32 u32ReorderingTimer;   /*用计数器表示等待接收数据的时间*/
    u16 u16Vr_Uh;                    /*接收的PDU 的最大序列号*/
    u16 u16Vr_Ur;                    /*接收的PDU的重排序的开始位置*/
    u16 u16Vr_Ux;                    /*为触发定时器的PDU的值*/
    u16 u16WindowSize;	
    u8 u8RelayStateFlag;        /*中继数据有效*/
    u8 u8Rsv[3];
}WNU_RX_PDU_STATE;

/*接收PDU窗口内的SDU的信息*/
typedef struct tag_STRU_WNU_WS_SDU
{
    u8 u8WSRcvFlag;        /*滑窗内标内标志为1:已经收到;0:未收到*/
    u8 u8Rsv;
    u16 u16Rsv;                           
    STRU_WNU_RX_SDU_DATA astruWnuRxSduData;                        /*已经去掉WNU PDU 头的SDU*/
}STRU_WNU_WS_SDU;



typedef struct tag_STRU_WNU_RX_WS_RELAY_LIST
{
    STRU_WNU_RX_RELAY_LIST   struWnuRelayList;                /*子网中继列表*/
    STRU_WNU_STRIDE_NODE struWnuStrideNode;   /*存在跨网节点的数量20180110*/
    u8 u8IsRelay;              /*用于组播和全网广播表示此数据是否中继1:已经中继，0表示未中继;0xFF:无效值*/
    u8 u8IsIsRT;             /*此节点是否跨网中继，0没有跨网，1存在跨网*/
    u8 u8Rsv[2];                           
}STRU_WNU_RX_WS_RELAY_LIST;

/*中继链表窗口里存储中继数据的地址*/
typedef struct tag_STRU_WNU_RX_WS_RELAY_ADDR_LIST
{
    STRU_WNU_RX_WS_RELAY_LIST *pstruWnuRxWsRelay;   
}STRU_WNU_RX_WS_RELAY_ADDR_LIST;

/*接收实体信息*/
typedef struct tag_STRU_WNU_RX_ENTITY
{
    WNU_RX_PDU_STATE struRxRelayPduState[WNU_SUB_NET_LEVEL_MAX];
    u32 u32ReorderingTimer;   /*用计数器表示等待接收数据的时间*/
    //u16 u16LinkId;                     /*对于建链业务，标识链路ID,其他业务为无效值*/
    u32 u32IntialTimer;            /*用计数器表示，初始化为无效值*/
    u16 u16Vr_Uh;                    /*接收的PDU 的最大序列号*/
    u16 u16Vr_Ur;                    /*接收的PDU的重排序的开始位置*/
    u16 u16Vr_Ux;                    /*为触发定时器的PDU的值*/
    u16 u16SrcId;                                                 /*源节点*/
    u16 u16DstId;                                /*目的节点*/
    u16 u16WindowSize;
    SYS_BOOL bIsUpdatedVrVh;    /*是否本次数据接收已经更新了Vr,Vh, TRUE:表示已经更新了；FALSE:表示未更新Vr,Vh*/
    u8 u8Pri;                             /*优先级*/
    u8 u8PduPriFlag;                             /*0:pdu_INVALID, 1:Pdu_Valid*/  
    SYS_BOOL bIsSndSduToMcm;             /*是否给MCM发送数据.TRUE:表示发送过数据，FALSE:表示没有发送过数据*/
    u8 u8ServiceType;     /*实体的业务类型*/
    u8 u8Rbid;
    u16 IsRelayTimer;        /*用于该PTT从中继状态到不中继状态需要时长2s,别的功能不用此参数，只用于ptt*/
    u16 u16PackNumInWindows; /*组播数据在缓存区中的数据达到200时，将收到的数据上交*/
    u16 u16PttSequencNum;   //PTT的RTP头的序列号
    u32 u32PttTimestamp;    //PTT的时间戳
    u8 u8PttMaxDelayTime;   //PTT最大延迟时间，如果出现的PTT叠加时间大于此值，PTT之后的数据不在等待，直接递交
    u8 u8Rsv[3];
    STRU_WNU_WS_SDU *pu8WSRcv;  /*如果实体存在需要申请接收窗口的大小，大小为WNU_WINDOWS_SIZE * sizeof(STRU_WNU_WS_SDU)*/      
    STRU_WNU_RX_WS_RELAY_ADDR_LIST *pstruRxWsRelayList[WNU_SUB_NET_LEVEL_MAX];/*0:如果实体存在，一级子网并且要中继数据，建立该数据的接收窗口，使用中继的窗口*sizeof(STRU_WNU_RX_WS_RELAY_LIST)*/	
                                                                                                                                  /*1如果实体存在，二级子网并且要中继数据，建立该数据的接收窗口，使用中继的窗口*sizeof(STRU_WNU_RX_WS_RELAY_LIST)*/		
}STRU_WNU_RX_ENTITY;


typedef struct tag_STRU_WNU_RX_PDU
{
    u16 u16LinkId;                                                /*链路信息*/
    u16 u16SrcId;                                                 /*源节点*/
    u16 u16DstId;                                /*目的节点*/
    u16 u16PduIndex;                                          /*初始化时完成赋值*/
    u8 u8PduDstFlag;
    u8 u8Pri;                             /*优先级*/
    u8 au8Rsv[2];
    STRU_WNU_RX_ENTITY    struWnuRxEntity;       /*按优先级分类的实体信息*/
}STRU_WNU_RX_PDU;
typedef struct tag_STRU_WNU_RX_PDU_BUFF
{
    u16 u16PduNum;                                  /*接收到的PDU数量*/
    u16 u16Rsv;
    STRU_WNU_RX_PDU struWnuRxPdu[WNU_RCVD_BUFF_SIZE];         /*接收的PDU缓存*/
      
}STRU_WNU_RX_PDU_BUFF;
typedef struct tag_STRU_WNU_RX_PDU_UNITE
{
    STRU_WNU_RX_PDU_BUFF struWnuRxSingleBrdPdu;  /*用于存储单播PDU数据*/
    STRU_WNU_RX_PDU_BUFF struWnuRxGroupBrdPdu;  /*用于存储组播、全网广播、邻居广播PDU数据*/

}STRU_WNU_RX_PDU_UNITE;



/*来自上层业务的数据结点*/
typedef struct tag_STRU_WNU_TX_SDU
{
    u16 u16DListNum;                                                   /*链表的数量*/
    u16 u16Rsv; 
    DTSS_DLLIST_T       struDLList;                                   /*链表的头指针和尾指针*/
    STRU_WNU_SDU_DATA   *pstruWnuSduData;                            /*数据域，保存结点的值*/
}STRU_WNU_TX_SDU;

typedef struct tag_STRU_WNU_TX_SDU_LIST 
{
    //SEM_ID                     semTxSdu;                                               /*信号量的使用*/
    u16 u16MaxBuffNum;                                                                      /*统计已经有的缓存数*/
    u16 u16Rsv;
    STRU_WNU_TX_SDU   struSingleBrdcstList;                              /*单播数据存入的链表*/
	STRU_WNU_TX_SDU   struWholeBrdcstList;                           /*全网广播存入的链表*/
}STRU_WNU_TX_SDU_LIST;

//同一目的地址相同优先级存储在一起
typedef struct tag_STRU_WNU_SDU_PRI_NODE
{
    DTSS_DLLIST_NODE_T   struNextDLNode;                   /*链表的节点*/
    STRU_WNU_SDU_DATA   *pstruWnuSduData;             /*链表里存储的数据SDU的地址*/
    
}STRU_WNU_SDU_PRI_NODE;

typedef struct tag_STRU_WNU_SDU_PRI
{
    DTSS_DLLIST_T       struDLList;                             /*链表的头指针和尾指针*/
    STRU_WNU_SDU_PRI_NODE   *pstruNextDLNode;                   /*链表节点的指针*/
    u16 u16SrcId;
    u16 u16DstId;	
    u32 u32ReleaseCounter;                                       /*用于单播实体释放的时间*/
    u16 u16DListNum;                                             /*节点总数量*/
    u16 u16SequnceNo;                                           /*此数据用于单播、PTT实体*/
    u8  u8Pri;                                                /*所存数据的优先级*/
    u8  u8Flag;                                                /*0:无效； 1: 有效*/
    u8  u8Rsv[2];                           
}STRU_WNU_SDU_PRI;


typedef struct tag_STRU_WNU_SDU_DST
{
    u8 u8DstFlag;                                                      /*0:目的地址无效，1:目的地址有效。实体释放时，这个无效*/
    u8 au8Rsv[3];     
    STRU_WNU_SDU_PRI    struSameDstAndPri[C_HL_PRI_MAX];               /*按优先级存储数据*/
}STRU_WNU_SDU_DST;
typedef enum tag_ENUM_WNU_ADDR_TABLE
{

    WNU_NBR_ADDR  = 0,               /*邻居广播寻址*/
    WNU_ALL_ADDR,                       /*全网广播寻址*/
    WNU_SINGLE_ADDR,                       /*单播目的地址寻址，dpid是单播地址时使用该寻址*/
    WNU_SINGLE_PRI_ADDR,                /*单播目的地址优先级寻址，dpid是邻居广播时使用该寻址*/
	WNU_GROUP_PRI_ADDR, 					   /*组播优先级寻址*/

    WNU_INVALID_ADDR = 0x7fffffff

}ENUM_WNU_ADDR_TABLE;
typedef enum tag_ENUM_WNU_RX_BUFFER_TABLE
{
	ENUM_WNU_SINGLE_BRD=0,	/*单播*/
	ENUM_WNU_GROUP_BRD,    /*组播*/
	ENUM_WNU_PTT,	       /*PTT*/
	ENUM_WNU_INVALID = 0x7fffffff
}ENUM_WNU_RX_BUFFER_TABLE;

/*IP首部*/
typedef  struct tag_STRU_IP_HEADER
{
	u8			   u8VerLen;		/*IP的版本号和IP报头长度*/
	u8			   u8Tos;			  /*服务的类型*/
	u16 		  u16TotalLen;	 /*IP数据的总长度*/
	u16 		  u16Ident; 	   /*唯一的标识符*/
	u16 		  u16Flags; 	   /*分段标志*/
	u8			   u8TTL;			  /*生存期*/
	u8			   u8Proto; 		 /*协议类型(TCP、UDP等)*/
	u16 		  u16CheckSum;/*校验和*/
	u32 		  u32SourceIP;	/*源IP地址*/
	u32 		  u32DestIP;	  /*目的IP地址*/
}STRU_IP_HEADER;

/*定义UDP首部*/
typedef   struct tag_STRU_UDP_HEADER
{
	u16 	u16SrcPort;
	u16 	u16DstPort;
	u16 	u16Len;
	u16 	u16CheckSum;
}STRU_UDP_HEADER;
typedef struct tag_STRU_TCP_HEADER   //定义TCP首部
{
    u16    u16SrcPort;
    u16    u16DstPort;
    u16    u16Seq;
    u32    u32Ack;
    u8     u8Len;
    u8     u8Flag;
    u16   u16Win;
    u16   u16CheckSum; 
    u16   u16Urp;
}STRU_TCP_HEADER;

typedef struct tag_STRU_ICMP_HEADER   //定义ICMP
{
    u8    u8Type;
    u8    u8Code;
    u16   u16CheckSum; 
    u16   u16Id;
	u16   u16Seq;
}STRU_ICMP_HEADER;

/*用于统计从MCM接收和发送业务的数量*/
typedef struct tag_STRU_WNU_STAT_MCM_TRAFFIC
{
    u32 u32McmWnuNum;    /*MCM--》WNU数据*/
    u32 u32WnuMcmNum;    /*WNU--》MCM数据*/
    u32 u32WnuRlcNum;    /*WNU--》RLC数据*/
    u32 u32RlcWnuNum;    /*RLC--》WNU数据*/
    u32 u32PTTMcmWnuNum;    /*MCM--》WNU数据*/
    u32 u32PTTWnuMcmNum;    /*WNU--》MCM数据*/
    u32 u32PTTWnuRlcNum;    /*WNU--》RLC数据*/
    u32 u32PTTRlcWnuNum;    /*RLC--》WNU数据*/
	
}STRU_WNU_STAT_MCM_TRAFFIC;


/****************全局变量声明****************/
//extern SEM_ID g_WNU_MutexSemTxSdu;
extern STRU_WNU_TX_SDU_LIST  g_WNU_SDU_List;
extern STRU_WNU_SDU_DST  g_WNU_SingleBrdDstEntity[C_HL_MAX_NODE_NUM + 1];
extern STRU_WNU_SDU_PRI    g_WNU_WholeBrdPri[C_HL_PRI_MAX]; 
extern STRU_WNU_BO_STAT g_WNU_BoStat;
/**************函数声明**************/
extern void WNU_Main(void *pvoidMsg);
extern void WNU_ProcessMicroSlotInd();
extern s32 Wnu_ProcMacDataInd(u8 *pu8Data);
extern SYS_STATUS WNU_DistributeMessage(STRU_WNU_RX_SDU_DATA *pstruRxSduData,u16 u16SrcId,u16 u16DstId,u8 u8DstMod);
extern SYS_STATUS WNU_GetBufferNumAndDeleteOverFlowData(u8 u8addrType,u16 u16SrcId,STRU_ULRWNU_DATA_REQ *pstruUlWnudataReq, STRU_WNU_TX_SDU *pstruWnuTxSdu);
extern void WNU_AddSduDataAtribute(u16 u16SrcId,u8 u8SduOrPdu,STRU_WNU_SDU_ATTRIBUTE *pstruSduAttribute,STRU_ULRWNU_DATA_REQ *pstruUlWnudataReq);
extern u32 WNU_GetSduDelaytime(STRU_WNU_SDU_ATTRIBUTE *pstruSduAttribute);
extern void WNU_AddList(u16 *u16DListNum, DTSS_DLLIST_T * pstruDlList, DTSS_DLLIST_NODE_T* pstruNewNode);
extern SYS_STATUS WNU_InsertListAccodingDstAndPri(u8 u8addrType,u16 u16SrcId,u16 u16DstID,u8 u8Pri,STRU_WNU_SDU_DATA *pstruWnuSdudata);
extern void WNU_ApplyBufferAndAddList(u16 u16SrcId,u8 u8SduOrPdu,u8 u8addrType, STRU_WNU_TX_SDU *pstruWnuTxSdu,STRU_ULRWNU_DATA_REQ *pstruUlWnudataReq,u8 *pu8buffer);
extern void WNU_SortDstID(u16 u16SrcId,u8 u8SduOrPdu,STRU_ULRWNU_DATA_REQ *pstruUlWnudataReq);
extern void WNU_ProcDataReq(u16 u16SrcId,u8 u8SduOrPdu,u8 *pu8data,u8 *pu8buffer);
extern void WNU_IpDataReq(u8      *pu8Buffer,u16 u16Len,u8 u8Datatype);

extern SYS_STATUS WNU_Delete_SDU_PRI_NODE(u8 u8addrType, STRU_WNU_SDU_PRI_NODE *pstruWnuSduPriNode, u16 u16DstID, u8 u8Pri);
extern STRU_WNU_SDU_DATA *WNU_GetSduAccordingDstAndPri(u16 u16Dpid,u8 u8Pri,u16 *pu16Dpidnext);
extern STRU_WNU_SDU_DATA *WNU_GetSduInListInOrder(u8 u8addrType,u16 *pu16NextSkipId);
extern SYS_STATUS WNU_DeleteSdu(u8 u8addrType, STRU_WNU_SDU_DATA   *pstruWnuSduData);
extern u8 *WNU_GetPdchPdu(u8 u8SubNetFlag,u16 u16Dpid,u8 *pu8rbid, u16 *pu16Dpidnext,u16 *pu16Datalen, u8 u8Pri,u8 **pu8PduBuff,u8 *pu8NewSduOrLeftSduFlag);
extern STRU_WNU_SDU_PRI *WNU_GetSduRoadList(u8 u8addrType, STRU_WNU_SDU_ATTRIBUTE *pstruWnuSduAttribute);
extern STRU_WNU_SDU_PRI_NODE *WNU_GetSduRoadNode(STRU_WNU_SDU_DATA *pstruWnuSduData,STRU_WNU_SDU_PRI *pstruWnuSduPri);
extern void WNU_DeleteSduData( u8 u8addrType,STRU_WNU_SDU_DATA *pstruWnuSduData,STRU_WNU_SDU_PRI *pstruWnuSduPri,STRU_WNU_SDU_PRI_NODE *pstruSduPriNode);
extern void WNU_TxSduDataTimeOut(u8 u8addrType, STRU_WNU_TX_SDU *pstruWnuTxSdu);
extern u8 *MAC_GetSdu(u8 u8SubNetFlag,u16 u16dpid,u8 u8Pri,u8 *pu8Rbid, u16 *pu16Dpidnext,u16 *pu16Datalen, u8 **pu8PduBuff,u8 *pu8NewSduOrLeftSduFlag);

extern SYS_STATUS MAC_PopSdu(u8 u8SubnetFlag,u16 u16Dpid,u16 u16Datalen,u8 u8Rbid,u8 *pu8PduBuff,u8 *u8Pttflag);
extern u32 WNU_GetBufferNum();
//extern void Wnu_print_linklist();
extern void Wnu_test_sendData();

extern void WNU_ParameterPriInit(STRU_WNU_SDU_PRI *pstruWnuSduPriHead);

extern void udp_data_send_to_pc_task(unsigned char *send_msg_q_buf,unsigned int msgQLen);



#endif /*WNU_H*/

