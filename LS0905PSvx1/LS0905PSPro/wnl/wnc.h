/*******************************************************************************
* 版权归大唐联诚信息系统技术有限公司所有，侵权必究                     
********************************************************************************
* 文件名称: hl_wnc.h   

********************************************************************************
* 功    能:   
*
* 说    明:     
*
*  修改历史:

*******************************************************************************/

/******************************** 头文件保护开头 ***********************/
#ifndef WNC_H
#define WNC_H

/******************************** 包含文件声明 **************************/
#include "hl_com.h"
#include "hl_dtss_dllist.h"

/******************************** 宏和常量定义 **************************/
#define C_WNC_BPCH_NUM                 54
#define C_WNC_DPCH_BLK_NUM             31           
#define C_WNC_PREDPCH_BLK_NUM          72

#define C_WNC_MAX_SIG_TYPE_NUM           (2)

/* 单个信令消息最大数目 */
#define C_WNC_MAX_TC_INFO           20
#define C_WNC_MAX_NODE_LIST_INFO    10

#define C_RRM_LINK_LEV_NUM   7

/******************************** 内部宏定义 ********************************/

/******************************** 定时器时长定义 ************************************/

/* 信令时隙传输的信令类型定义 */
#define C_WNC_SIGNAL_BCH_INFO       0
#define C_WNC_SIGNAL_HELLO_INFO     1

/* 单个信令最大长度,单位字节 */
#define C_WNC_MAX_SIGNAL_LEN        22   /* 窄带波形修改为22字节 2022-05-12 qiuxiaoli modify */


typedef struct tag_STRU_WNC_MSG_HEADER
{
    u16   u16MsgType;        /*0 hello 1 TC 2 跨网通告 3 节点列表通告4 群组----------------8bit*/
    u16   u16Tsn;               /*帧号，此字段不在空口传输，仅用于抄送日志*/
    u16   u16Sfn;               /*时隙号，此字段不在空口传输，仅用于抄送日志*/
    u16   u16DataLenth;   /*数据长度---------------------------------------------------------8bit*/
    u8    u8SrcId;             /*源地址--------------------------------------------------------------8bit*/
    u8    u8LiveSkip;         /*生存跳数-----------------------------------------------------------4bit*/
    u16 u16TcSn;              /*TC消息的序列号---------------------------------------------------------------16bit*/
}STRU_WNC_MSG_HEADER;

/******************************** 全局变量声明 ********************************/

/* 定时器结构定义*/
typedef struct tag_STRU_TIMER_MSG
{
//	STRU_MSG_HEADER	struMsgHeader;
	u16					u16Par;
	u8					au8Reserved[2];
}STRU_TIMER_MSG;


/* 链路管理记录的链路对应的信息，包括正在使用和已经尝试过的路由 */
typedef struct tag_STRU_WNC_LKMNG_RECORD_RT_INFO
{
	u8 u8Hops;		/* 跳数  */	
	u8 u8SubNetId;
	u16 u16NextHopId;	/* 下一跳节点ID */
}STRU_WNC_LKMNG_RECORD_RT_INFO;
/*=================================大规模组网增加==================================*/
/*节点类型*/
typedef enum tag_ENUM_NODE_TYPE
{
    ENUM_NODE_TYPE_MASTER_NODE = (u32)0,      /*主节点*/
    ENUM_NODE_TYPE_SLAVE_NODE,                   /*从节点*/
    ENUM_NODE_TYPE_INVALID = 0x7fffffff
}ENUM_NODE_TYPE;


/*===================================资源模块====================================*/

/*空口资源通告时隙状态*/
typedef enum tag_ENUM_SLOT_NTY_STATE
{
    ENUM_SLOT_NTY_IDLE = 0,
    ENUM_SLOT_NTY_SF_Snd,
    ENUM_SLOT_NTY_SF_Rcv,
    ENUM_SLOT_NTY_NBR_Snd,
    ENUM_SLOT_NTY_DEL,       /*业务公传暂时不用，删除过程通过"空闲"态指示*/
    ENUM_SLOT_NTY_CONFLICT,  /*公传时用*/
    ENUM_SLOT_NTY_NO_RcvSnd,/*主要用于跨网节点，当网关节点在一个子网上收发时或一个子网的时隙是公传，在另一个子网通告该状态*/
    ENUM_SLOT_NTY_INVALID,
    ENUM_SLOT_NTY_DEFINE_INVALID = 0x7fffffff
}ENUM_SLOT_NTY_STATE;


/*===================================资源模块====================================*/


/*===================================WNC内部====================================*/

#define C_HL_RES_REG_TYPE_ALLOC 0
#define C_HL_RES_REG_TYPE_ALLOC_ADDITIONAL 1

/*资源请求的信息*/
typedef struct tag_WNC_RRM_PROC_RES_REQ_INFO
{
  u8  u8Pri;                  /* 业务优先级 */
  u8  u8CfgType;              /* ENUM_HL_CFG_TYPE, add or recfg or del*/
  u8  u8ServType;             /* ENUM_HL_RRM_SERV_TYPE */
  u8  u8SubNetFlag;
  u16 u16DstId;               /* 下一跳接收节点 */
  u16 u16ReqSlotNum;          /* 如果是add，该字段表示业务所需的时隙数量(非时隙块)，如果是重配，该字段暂不用 */
  u16 u16ProcSlotNum;         /* 实际申请、重配或删除的时隙资源数量 */
  u8 u8speedlevel;                   /*速率档*/
  u8 u8RegType;               /*0 正常申请 1 追加申请 默认为0*/
  u32 u32TimerTs;             /*该请求等待的时间 单位 时隙*/  
  u8  u8IsPing;               /*1:是ping包*/
  u8  au8Rsvd[3];             /*对齐预留位 */  
}WNC_RRM_PROC_RES_REQ_INFO;

typedef enum tag_ENUM_HL_RRM_SERV_TYPE
{
    ENUM_HL_RRM_SERV_TYPE_PTT = 1,       /*PTT*/
    ENUM_HL_RRM_SERV_TYPE_DATA,          /*数据报业务*/  
    ENUM_HL_RRM_SERV_TYPE_INVALID,    
    ENUM_HL_RRM_SERV_TYPE_DEFINE_INVALID = 0x7fffffff
}ENUM_HL_RRM_SERV_TYPE;



/*===================================WNC内部====================================*/


/******************************** 外部函数原形声明 ****************************/

typedef struct tag_STRU_WNC_RRM_EXT_PROC_REQ_INFO
{
    u32 u32Idx;
    WNC_RRM_PROC_RES_REQ_INFO struReq;
    f32 f32TempSlotNum;    
	SYS_BOOL bDelWait;     
	u8  u8NodeState;  /*0:节点待处理 1:等待发送信令 2:已发信令,等待删除节点*/
	u8  au8Rsv[2];
	u32 u32DelWaitTimer;
}STRU_WNC_RRM_EXT_PROC_REQ_INFO;

typedef struct tag_STRU_WNC_RRM_EXT_PROC_REQ_NODE
{
    DTSS_DLLIST_NODE_T struNode;
    STRU_WNC_RRM_EXT_PROC_REQ_INFO struReqInfo;
}STRU_WNC_RRM_EXT_PROC_REQ_NODE;


typedef struct tag_STRU_RRM_NTR_DPCH_INFO
{
    u8  u8State;      //1bit 0:空闲 1:被占用 2:删除
    u8  u8Pri;        //2bit 0~3,节点申请时填写的业务优先级,u8State==1时填写.
    u16 u16SrcId;    //6bit 被确认节点 u8State==1时填写. 1~32    
    u16 u16DstId; 
    SYS_BOOL bIsNoCompress; 
    u8  u8SpeedLevel;
	u8  u8IsDelay;  //0-立即生效；1-延迟生效
	u8  au8Rvd[3];
}STRU_RRM_NTR_DPCH_INFO;
typedef struct tag_STRU_RRM_DPCH_COMPRESS_INDEX
{
    u8 u8IndexNumCounter;  // 该信息包含的相同DPCH 块个数
    u8 u8IsDpchCompress;       // 在不做PTT 块编码时, 是否进行Dpch Compress 编码
    u8 u8IsNbr;  
    u8 u8Rsv;
    u8  au8IndexRecord[C_WNC_DPCH_BLK_NUM];
    STRU_RRM_NTR_DPCH_INFO    struDpchSort; //该DPCH 信息
}STRU_RRM_DPCH_COMPRESS_INDEX;



/***********************临时添加定义**************************************************************/



/******************************** 头文件保护结尾 ******************************/


#endif /* WNC_H */

/******************************** 头文件结束 **********************************/
