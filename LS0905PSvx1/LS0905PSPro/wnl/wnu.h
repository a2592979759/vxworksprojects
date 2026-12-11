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
#define   C_HL_PRI_MAX                4                                  /*最大优先级,仅在WNU中使用，用于存储数据的优先级*/
#define   WNU_SDU                     0                                  /*本节点下发的SDU数据*/
#define   WNU_PDU_RELAY                     1                           /*本节点中继的PDU数据*/
#define   WNU_DATA_VALID    1                                       /*有效数据*/
#define   WNU_DATA_INVALID    0                                    /*无效数据*/
#define   WNU_PDU_VALID    1                                          /*有效PDU*/
#define   WNU_PDU_INVALID    0                                       /*无效PDU*/

#define  C_SDU_DATA_RELEASE_TIMER_LGTH      (4)
#define  WNU_RCV_SDU_BUFFER_MAX_NUM          (1400)
#define  WNU_GROUP_NODE_NUM                (10)
#define  C_WNU_MAX_PTT_BUFFER_NUM           (3)


#define   IS_SINGLE_BRD(n)           (((n >= 1)&&(n <= C_HL_MAX_NODE_NUM))? TRUE : FALSE)  



/****************结构体定义*****************/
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

    WNU_INVALID_ADDR = 0x7fffffff

}ENUM_WNU_ADDR_TABLE;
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
/****************全局变量声明****************/
//extern SEM_ID g_WNU_MutexSemTxSdu;
extern STRU_WNU_TX_SDU_LIST  g_WNU_SDU_List;
extern STRU_WNU_SDU_DST  g_WNU_SingleBrdDstEntity[C_HL_MAX_NODE_NUM + 1];
extern STRU_WNU_SDU_PRI    g_WNU_WholeBrdPri[C_HL_PRI_MAX]; 

/**************函数声明**************/
extern void WNU_Main(void *pvoidMsg);
extern void WNU_ProcessMicroSlotInd();
extern s32 Wnu_ProcMacDataInd(u8 *pu8Data);
extern SYS_STATUS WNU_DistributeMessage(STRU_MACWNU_DATA_IND *pstruMacWnuDataInd,u16 u16SrcId,u16 u16DstId,u8 u8DstMod);
extern SYS_STATUS WNU_GetBufferNumAndDeleteOverFlowData(u8 u8addrType,u16 u16SrcId,STRU_ULRWNU_DATA_REQ *pstruUlWnudataReq, STRU_WNU_TX_SDU *pstruWnuTxSdu);
extern void WNU_AddSduDataAtribute(u16 u16SrcId,u8 u8SduOrPdu,STRU_WNU_SDU_ATTRIBUTE *pstruSduAttribute,STRU_ULRWNU_DATA_REQ *pstruUlWnudataReq);
extern u32 WNU_GetSduDelaytime(STRU_WNU_SDU_ATTRIBUTE *pstruSduAttribute);
extern void WNU_AddList(u16 *u16DListNum, DTSS_DLLIST_T * pstruDlList, DTSS_DLLIST_NODE_T* pstruNewNode);
extern SYS_STATUS WNU_InsertListAccodingDstAndPri(u8 u8addrType,u16 u16SrcId,u16 u16DstID,u8 u8Pri,STRU_WNU_SDU_DATA *pstruWnuSdudata);
extern void WNU_ApplyBufferAndAddList(u16 u16SrcId,u8 u8SduOrPdu,u8 u8addrType, STRU_WNU_TX_SDU *pstruWnuTxSdu,STRU_ULRWNU_DATA_REQ *pstruUlWnudataReq,u8 *pu8buffer);
extern void WNU_SortDstID(u16 u16SrcId,u8 u8SduOrPdu,STRU_ULRWNU_DATA_REQ *pstruUlWnudataReq,u8 *pu8buffer);
extern void WNU_ProcDataReq(u16 u16SrcId,u8 u8SduOrPdu,u8 *pu8data,u8 *pu8buffer);
extern void WNU_IpDataReq(u8      *pu8Buffer,u16 u16Len);

extern SYS_STATUS WNU_Delete_SDU_PRI_NODE(u8 u8addrType, STRU_WNU_SDU_PRI_NODE *pstruWnuSduPriNode, u16 u16DstID, u8 u8Pri);
extern STRU_WNU_SDU_DATA *WNU_GetSduAccordingDstAndPri(u16 u16Dpid,u8 u8Pri,u16 *pu16Dpidnext);
extern STRU_WNU_SDU_DATA *WNU_GetSduInListInOrder(u8 u8addrType,u16 *pu16NextSkipId);
extern SYS_STATUS WNU_DeleteSdu(u8 u8addrType, STRU_WNU_SDU_DATA   *pstruWnuSduData);
extern u8 *WNU_GetPdchPdu(u8 u8SubNetFlag,u16 u16Dpid, u16 *pu16Dpidnext,u16 *pu16SourceId,u16 *pu16DestId, u16 *pu16Datalen, u8 u8Pri,u8 **pu8PduBuff,u8 *pu8NewSduOrLeftSduFlag);
extern STRU_WNU_SDU_PRI *WNU_GetSduRoadList(u8 u8addrType, STRU_WNU_SDU_ATTRIBUTE *pstruWnuSduAttribute);
extern STRU_WNU_SDU_PRI_NODE *WNU_GetSduRoadNode(STRU_WNU_SDU_DATA *pstruWnuSduData,STRU_WNU_SDU_PRI *pstruWnuSduPri);
extern void WNU_DeleteSduData( u8 u8addrType,STRU_WNU_SDU_DATA *pstruWnuSduData,STRU_WNU_SDU_PRI *pstruWnuSduPri,STRU_WNU_SDU_PRI_NODE *pstruSduPriNode);
extern void WNU_TxSduDataTimeOut(u8 u8addrType, STRU_WNU_TX_SDU *pstruWnuTxSdu);
extern u8 *MAC_GetSdu(u8 u8SubNetFlag,u16 u16dpid,u32 pchtype, u16 *pu16Dpidnext,u16 *pu16SourceId,u16 *pu16DestId, u16 *pu16Datalen, u8 **pu8PduBuff,u8 *pu8NewSduOrLeftSduFlag);

extern SYS_STATUS MAC_PopSdu(u16 u16Dpid,u16 u16Datalen,u8 *pu8PduBuff,u8 *u8Pttflag);
extern u32 WNU_GetBufferNum();
//extern void Wnu_print_linklist();
extern void Wnu_test_sendData();

extern void WNU_ParameterPriInit(STRU_WNU_SDU_PRI *pstruWnuSduPriHead);





#endif /*WNU_H*/

