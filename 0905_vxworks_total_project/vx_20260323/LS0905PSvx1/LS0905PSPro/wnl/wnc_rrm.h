/*******************************************************************************
********************************************************************************
* 文件名称: wnc_rrm.h
********************************************************************************
* 功    能: 无线资源管理模块的头文件
* 说    明:
* 修改历史:
*******************************************************************************/

/******************************** 头文件保护开头 ***********************/
#ifndef WNC_RRM_H
#define WNC_RRM_H

/******************************** 包含文件声明 **************************/
/*系统其他模块头文件*/
#include "sys_type_def.h"
//#include "sys_hlpl.h"

/*链表头文件*/
#include "hl_dtss_comm.h"
#include "hl_dtss_dllist.h"

#include "hl_com.h"

#include "wnc.h"



#define O_PLWNC_SLOT_IND                   500
#define O_WNUWNC_BO_IND                    501
#define O_RRMMAC_RES_SIGNAL_IND            502
#define O_MACRRM_RES_SIGNAL_IND            503




#define C_AOMWNC_WORK_MODE_IND    0  //模拟测试
#define C_WNCAOM_WORK_MODE_RSP    1  //模拟测试

#define C_HL_MAX_DPCH_TFI_NUM     13

#define C_DPCH_NBR_DST_COMPRESS_RESNUM_THR         3
#define C_DPCH_UNICAST_COMPRESS_RESNUM_THR         2
#define C_SENSDPCH_NBR_DST_COMPRESS_RESNUM_THR     3
#define C_SENSDPCH_UNICAST_COMPRESS_RESNUM_THR     2

#define C_WNC_CODE_COMPRESS_MAX_DPCHNUM_LEN      5

#define C_WNC_NORMAL_MAX_DPCH_NUM    8
#define C_WNC_SENSE_MAX_DPCH_NUM     6

#define C_WNC_NTRSIGNAL_HEADER_BYTES     1
#define C_WNC_NTRSIGNAL_HEADER_MODBITS   3

#define C_WNC_NORMAL_REQ_SLOT_MAX_NUM     124
#define C_WNC_NORMAL_MAX_SLOTNUM_PER_DPCH 4


#define C_RRM_CFG_MAC_DYN_FORWARD_BURST         9
#define C_RRM_DELAY_CFG_DPCH_ADDIWAITING_SLOTS  0

#define C_RRM_DELAY_CFG_PTT_ADDIWAITING_SLOTS  1
#define C_RRM_DELAY_CFG_PARA_ADDIWAITING_SLOTS  0

#define C_WORK_MODE_ONLINE_NODE_SEND_MAX_TIMES  5

#define C_OFFLINE_NODE_COUNTER_MAX_NUM   20

#define C_RRM_MAX_SLOT_NUM_TEMP    360


#define C_HL_RRM_DPCH_BLK_NUM        C_WNC_DPCH_BLK_NUM      //暂定31个时频块
#define C_HL_SHARE_SIG_MAX_LEN       100
#define C_RRM_SUBNET_LEVEL_NUM         1
#define C_HL_PTT_DPCH_CFG_NUM        4
#define C_HL_PTT_DATA_LEN           3200
#define C_HL_PTT_SPLIT_NUM           (C_HL_PTT_DATA_LEN/800)


#define C_RRM_ENCODE_DPCH_WAIT_DEL    2
#define C_RRM_ENCODE_DPCH_BUSY    1
#define C_RRM_ENCODE_DPCH_IDLE    0

#define C_RRM_DELAY_DEL_TIMER_MAX_BO_NUM      8
#define C_RRM_NTR_BO_DELAY_DEL_TIMER_LEN    (25*C_RRM_DELAY_DEL_TIMER_MAX_BO_NUM) //和BO上报周期有关,待核实


#define C_RRM_BO_PRI_MAX_NUM      5

#define C_RRM_NTR_OCCUPY_SLOT_MAINTAIN_NUM   3

#define C_RRM_TS_PERIOD      200
#define C_RRM_JILIAN_SLOT_NUM      4

#define C_RRM_EXT_DELAY_DEL_TIMER_301  2        /*2帧*/



/******************************新改动*************************************/
#define C_WNC_PER_SLOT_TIME_LEN         31.25   //单位ms 20221128 yy moodify 640跳波形适应性修改
/* 计算所需时隙的浮点数最小值 */
#define C_WNC_F32_SLOT_NUM_MIN_VALUE     0.00001
/* 允许合并到NBR节点的时隙数，按照时隙块的比列进行 */
/*  申请的时隙数小于该值，表示可判断合并到NBR是否有利于减少时隙块数 */
#define C_WNC_COMMIT_MERGE_SLOT_BULK_RATIO		0.4
/*本地可保存的业务申请数量*/
#define C_WNC_RRM_MAX_EXT_REQ_NUM	20
//#define C_RRM_MACWNU_HEADER_BYTE_SIZE           (5)
#define C_RRM_NTY_DST_CPCH_OCCUPY      (0xcf) /*207, 另一个子网公传占用*/
#define C_RRM_NTY_DST_DPCH_OCCUPY      (0xce)/*206,  另一个子网业务占用*/
#define C_RRM_NTY_DST_PTTDPCH_OCCUPY   (0xcd)/*205, 另一个子网PTT 业务占用*/



/* 资源分配模式 */
#define C_WNC_RRM_EXT_PROC_MODE_NORMAL   0   /*正常分配模式*/
#define C_WNC_RRM_EXT_PROC_MODE_AVG      1   /*平均准静态分配模式*/


#define C_RRM_SIG_COMM_LEN           1
#define C_WNC_RRM_MAX_SIGNAL_LEN     50
#define C_RRM_SIGNAL_HEAD_LEN        2


#define C_RRM_MAX_NTR_SIG_NUM        (2)
#define C_RRM_MAX_RCV_NTR_SIG_NUM       (C_RRM_MAX_NTR_SIG_NUM)
#define C_RRM_MAX_DPCH_SIG_NUM        (1)
#define C_RRM_MAX_RCV_DPCH_SIG_NUM       (C_RRM_MAX_DPCH_SIG_NUM)


#define C_RRM_RES_REQ_SIG_MAX_SEQ     8

#define C_RRM_MAX_ALLOC_NUM           5
#define C_RRM_MAX_NODE_NUM            128
#define C_RRM_GATEWAY_MAX_NODE_NUM    20

#define C_RRM_PCH_DYN_CFG_NUM        (100) //使用该宏需注意: 不可随意增大宏值,确保局部变量使用时不会越栈,暂定,以后可优化该宏的用法
#define C_RRM_MAX_DPCH_NUM            31     //暂定31个时频块20251102
#define C_RRM_MAX_COMPRESS_NUM        100
#define C_RRM_ALLOC_MAX_INFO_NUM      5
#define C_HL_SIGNAL_IND_FORWARD_BURST 15

#define C_RRM_DELAY_EFFECT         1
#define C_RRM_NO_DELAY_EFFECT      0

#define C_RRM_WAIT_NBR_RSP_TX_MAX_SLOT (200 + 6)

#define C_WNC_CODE_SIGTYPE_LEN           2             /*信令类型*/
#define C_WNC_CODE_NODEID_LEN            8             /*目的节点ID*/
#define C_WNC_CODE_SUBNET_LEN            1             /*子网级别*/
#define C_WNC_CODE_CPCH_STATUS         2              /*公传资源状态*/
#define C_WNC_CODE_DPCH_STATUS         2              /*业务资源状态*/
#define C_WNC_CODE_SERVICE_PRI         2            /*业务优先级*/
#define C_WNC_CODE_SERVICE_PCH_TYPE       1           /*业务资源的资源使用类型*/
#define C_WNC_CODE_RES_NTY_COMPRESS_INDEX       5
#define C_WNC_CODE_RES_NTY_COMPRESS_NUM       6
#define C_WNC_CODE_MAX_DPCHNUM_LEN      6                /*业务资源块个数20180905 bng zxl modify for 软bit合并*/
#define C_WNC_CODE_CPCH_STATUS_FLAG    1      /*两帧公传资源状态是否一致标志位,1bit*/
#define C_WNC_CODE_DPCH_FREQ_NUM_FLAG          1      /*频率个数1bit*/
#define C_WNC_CODE_CPCH_NUM_IN_ONE_FN           4       /* u8比特数 */
#define C_WNC_CODE_U8_BITNUM           8       /* u8比特数 */
#define  C_WNC_CODE_NORMAL_OR_PING                 1
#define  C_WNC_CODE_TFI_LEN                 4
#define  C_WNC_CODE_TFI_FLAG                1
#define C_WNC_CODE_NODE_RVSE_FLAG    1
#define C_WNC_CODE_SELECT_FREQ_FLAG 1
#define C_WNC_CODE_SELECT_FREQ_INDEX 5
#define C_WNC_CODE_SELECT_FREQ_TTL     3
#define C_WNC_CODE_WIDTH_NA_FLAG     2          /*宽窄带标识*/
#define C_WNC_CODE_DELAY_CFG_FLAG     1          /*延迟配置生效标识*/
#define C_WNC_CODE_CP_SHORT_OR_LONG     1          /*长短cp标识*/
#define C_WNC_CODE_GROUPID_LEN            12             /*组播目的节点编码bit数*/
#define C_WNC_CODE_GROUPID            255                /*组播目的节点ID*/
#define C_WNC_CODE_GROUPID_IS_MORE_EIGHT_BIT  1          /*组播目的节点ID是否大于255*/
#define C_WNC_CODE_DEV_TYPE_LEN          2             /*设备类型*/
#define C_WNC_CODE_DPCH_COMPRESS_THR                         2    /*可压缩的门限*/




typedef enum tag_ENUM_RRM_DATA_SIG_TYPE
{
    ENUM_RRM_DATA_SIG_RES_REQ=0,
    ENUM_RRM_DATA_SIG_RES_RSP,
    ENUM_RRM_DATA_SIG_NTR_RES_RSP,
    ENUM_RRM_DATA_SIG_RES_NTY,
    ENUM_RRM_DATA_SIG_TYPE_INVALID = 0x7fffffff
}ENUM_RRM_DATA_SIG_TYPE;

/*资源模块信令的通用数据结构*/
typedef struct tag_STRU_RRM_NTR_DATA_INFO
{
    u8  u8Flag;          /*数据是否有效  0:无效  1:有效 空口不传输*/
    u8  u8Type;          /*信令类型,ENUM_RRM_DATA_SIG_TYPE 空口压缩为7bit*/
    u16 u16DataLen;      /*数据长度,单位:字节;  空口压缩为8bit*/
    u8  u8NextTypeFlag;  /*是否还有下一个TYPE 0:没有;  1:有.  空口压缩为1bit*/
    u8  au8Reserved[3];  /*预留*/
    u8  au8Data[C_WNC_RRM_MAX_SIGNAL_LEN];    /*编码后的数据*/
}STRU_RRM_NTR_DATA_INFO;

/*资源记录,延迟待配置MAC的信息*/
typedef struct tag_STRU_RRM_DELAY_CFG_MAC
{
    u16  u16Index;         /*该变量位置索引*/
    u16  u16CfgResIdx;     /*待延迟配置的资源表的索引*/
    SYS_BOOL bValid;       /*该记录是否有效 TRUE: 处于待配置MAC的状态*/
    u8   u8Delay;          /*Delay的时间,单位: Ts*/
    u16  u16BlkRspIndex;   /*对应资源块响应数组的下标*/
    SYS_BOOL bWaitRsp;     /*该延迟配是否需等待邻居节点的响应消息*/
    u8   u8SubNetFlag;     /*该变量位置索引一致- 和待延迟配置的资源所在的子网以及等响应子网一致*/
    u8   u8ServType;       /*au8Resv[0]:业务类型*/
    u8   u8RealTimeServ;   /*1:实时业务 0:非实时业务*/
    u8   u8CounterRcver;   /*接收时隙延迟配置生效后,发端再次发起u8IsDelay=1的次数*/
	u8   u8HasConfirmedRcv;  /*,配置时隙为"接收"时有效,0xfd 已经回复过肯定确认 其它值 没有回复过肯定确认-该变量没有初始化,依赖于值的随机性*/
    u8   au8Rsv[2];
    STRU_SLOT_RES_INFO struCfgInfo;
    STRU_SLOT_RES_INFO struCfgInfoConfirmRcv;/*u8HasConfirmedRcv=0xfd时记录*/
}STRU_RRM_DELAY_CFG_MAC;



typedef enum tag_ENUM_RRM_SIGNAL_TYPE
{
    ENUM_RRM_SIGNAL_RES_REQ=0,     //资源请求
    ENUM_RRM_SIGNAL_RES_RSP,       //资源确认

    ENUM_RRM_SIGNAL_TYPE_INVALID = 0x7fffffff
}ENUM_RRM_SIGNAL_TYPE;



typedef struct tag_STRU_RRM_ALLOC_INFO
{
    u8  u8Pri;    //优先级
    u8  u8SpeedLevel; //速率档
    u16 u16DpchNum;
    u16 u16TsNum; //时隙数目
    u16 u16DstId; //目的地址,支持单播、全网广播、组播
}STRU_RRM_ALLOC_INFO;
typedef struct tag_STRU_RRM_ALLOC_INFO_LIST
{
    u16  u16Counter;
    u8   u8SendCnt;  //发送次数计数,暂不使用
    u8   u8Rsv;
    STRU_RRM_ALLOC_INFO astruAllocInfo[2*C_RRM_MAX_ALLOC_NUM];//按目的地址从小到高排序
}STRU_RRM_ALLOC_INFO_LIST;

typedef struct tag_STRU_WNC_BO_WAIT_DEL_INFO
{
    u8  u8bWaitingDel;
    u8  u8Rsv;
    u16 u16ContinueDelNum;
    u16 u16DpchNumHas;
    u16 u16SlotNumHas;
}STRU_WNC_BO_WAIT_DEL_INFO;



typedef struct tag_STRU_RRM_NTR_ONLINE_NODE//NTR通告在线节点列表
{
//    STRU_MSG_HEADER   struMsgHeader;
    u8  u8NodeId;
    u8  au8Rsv[2];
    u8  u8Type;      //1bit 0:预占时隙通告 1:资源确认消息,暂不编码
    u8  u8TTL;       //3bit 0~5,源节点填写的转发次数,暂不编码
    u8  u8SlotType;  //1bit 1:3时隙组 0:1时隙组
    u8  u8Scale;     //8bit 网络规模,主要用于校验,暂不编码
    u8  u8Mode;
    u8  au8BitMap[C_HL_MAX_NODE_NUM];//1bit*N(N为最大网络规模,典型值为48)
}STRU_RRM_NTR_ONLINE_NODE;


typedef struct tag_STRU_RRM_NTR_ALLOC_CONF//NTR通告资源确认消息
{
//    STRU_MSG_HEADER   struMsgHeader;
    u8   u8NodeId;
    u8   u8Type;      //1bit 0:预占时隙通告 1:资源确认消息
    u8   u8TTL;       //3bit 0~5,源节点填写的转发次数
    u8   u8Mode;       //字节对齐
    u8   au8ComPressIdx[C_RRM_MAX_COMPRESS_NUM];
    STRU_RRM_NTR_DPCH_INFO astruDpchInfo[C_RRM_MAX_DPCH_NUM];
}STRU_RRM_NTR_ALLOC_CONF;


typedef struct tag_STRU_RRM_RESREQ_DPCH_INFO
{
    u16  u16SlotNum;    //6bit 请求的时时隙数目,不超过最大业务时隙数
    u16  u16DpchNum;    //4bit 0~12,预申请资源数目,0代表删除资源
    u8   u8DstId;      //6bit 数据目的号,1~32单播
    u8   u8Pri;         //2bit 0~3,业务优先级
    u8   u8SpeedLevel;  //速率档
    u8   u8Rsv;     //字节对齐
}STRU_RRM_RESREQ_DPCH_INFO;

typedef struct tag_STRU_RRM_RES_REQ_SIG//节点发送的资源申请请求
{
    u8                u8SrcId;           //源节点
    u8                u8Type;           //信令类型
    u16               u16InfoNum;      //3bit
    STRU_RRM_RESREQ_DPCH_INFO  astruResReqDpchInfo[C_RRM_ALLOC_MAX_INFO_NUM];
}STRU_RRM_RES_REQ_SIG;


typedef enum tag_ENUM_SLOT_OCCUPY_STATE
{
	ENUM_SLOT_STATE_IDLE = 0,
	ENUM_SLOT_STATE_BUSY,
	ENUM_SLOT_STATE_WAITING_DEL,
	ENUM_SLOT_STATE_SF_Snd,
	ENUM_SLOT_STATE_SF_Rcv,
	ENUM_SLOT_STATE_TESTINVALID = 0x7fffffff
}ENUM_SLOT_OCCUPY_STATE;


typedef struct tag_STRU_RRM_RES_USER_INFO
{
    u16 u16SrcId;                     //请求节点
    u16 u16DstId;
    u8  u8PchType;                   //信道类型
    u8  u8ServType;
	u8  u8SpeedLevel;
	u8  u8ServPri;                  //业务优先级 预留
	u8  u8IsDelay;
	u8  au8Rvd[3];
}STRU_RRM_RES_USER_INFO;
typedef struct tag_STRU_RRM_DPCH_INFO
{
    ENUM_SLOT_OCCUPY_STATE enumSlotState;
	u16 u16TsOffset;
	u16 u16TsPeriod;
    u16 u16TsNum;                  /*一帧内该资源块所包含的时隙数目*/
    u16 u16OccupyNodeId;
    u8  u8jilian_slotnum;          /*级联时隙个数*/
    u8  u8IsConfirm;               /*是否已确认*/
    u8  u8ResIdx;                /*对应的数组下标*/
    u8  u8UserNum;
    STRU_RRM_RES_USER_INFO struResUserInfo;
}STRU_RRM_DPCH_INFO;
typedef struct tag_STRU_RRM_DPCH_LIST
{
    u16 u16ResNum; /*共享资源块数目*/
    u8  au8Pading[2];
    STRU_RRM_DPCH_INFO astruDpchInfo[C_WNC_DPCH_BLK_NUM];
}STRU_RRM_DPCH_LIST;

typedef struct tag_STRU_RRM_PREDPCH_INFO
{
    ENUM_SLOT_OCCUPY_STATE enumSlotState;
	u16 u16TsOffset;
	u16 u16TsPeriod;
    u8  u8SubNetFlag;
    u8  u8TsLocNum;		  	      /* Ts Info的数量 */
    u16 u16ResIdx;                /*对应的数组下标*/
    u8  u8TsNum;                  /*一帧内该资源块所包含的3时隙组数目*/
    u8  u8Pading;                 /*填充*/
    u16 u16OccupyNodeId;
}STRU_RRM_PREDPCH_INFO;
typedef struct tag_STRU_RRM_PREDPCH_LIST
{
    u16 u16ResNum; /*预占块数目*/
    u8  au8Pading[2];
    STRU_RRM_PREDPCH_INFO astruDpchInfo[C_WNC_PREDPCH_BLK_NUM];
}STRU_RRM_PREDPCH_LIST;



typedef struct tag_STRU_WNC_RRM_RES_EXT_BO_INFO
{
    SYS_BOOL bBoValid;                //预留
	u8       u8Reserved;              //C_RRM_CTRL_CHANCE_BO_IND 有效时用来存储BO是否有效,处理过BO指示后该值置为0
	STRU_WNUWNC_BO_IND struBoInd;
}STRU_WNC_RRM_RES_EXT_BO_INFO;
typedef struct tag_STRU_WNC_RRM_EXT_PROC_GLOBAL_PARA
{
	void *pvoidExtReqMem;				/*记录外部申请的内存*/
	DTSS_DLLIST_T *pstruFreeReqList;		/*可用的保存资源申请链表, STRU_WNC_RRM_EXT_PROC_REQ_NODE*/
	DTSS_DLLIST_T *pstruBusyBoReqList;		/*已分配的业务资源申请链表*/
	DTSS_DLLIST_T *pstruTempBoReqList;		/*已分配的临时业务资源申请链表, STRU_WNC_RRM_EXT_PROC_REQ_NODE*/

	STRU_WNC_RRM_RES_EXT_BO_INFO struBoInfo;	   /*bo信息*/
}STRU_WNC_RRM_EXT_PROC_GLOBAL_PARA;


typedef struct tag_STRU_RRM_DPCH_INFO_A
{
    DTSS_DLLIST_NODE_T struDlNode;
    STRU_RRM_DPCH_INFO struDpchInfo;
    SYS_BOOL bCanSerch;    /*标识当前频率该位置的资源是否被查找过,主要用于申请
	                          TRUE-可以被查找 FALSE-已查找过 不必再查
	                          每次两个频点查找之前默认是TRUE,查找过程中相互置位,查找结束即恢复TRUE*/
    u8  au8Reserved[3];
}STRU_RRM_DPCH_INFO_A;
typedef struct tag_STRU_RRM_DPCH_INFO_LIST
{
       u32 u32ResNum;          /*DPCH业务信道个数*/
       //STRU_RRM_DPCH_INFO_A aastruResUserInfo[C_HL_RRM_DPCH_BLK_NUM];
	   STRU_RRM_DPCH_INFO_A aastruResUserInfo[1];
}STRU_RRM_DPCH_INFO_LIST;




/*******************************data save********************************************/
/*空闲资源块选择算法类型*/
typedef enum tag_ENUM_WNC_RRM_ALLOC_ALG_TYPE
{
	ENUM_WNC_RRM_ALLOC_ALG_TYPE_BLK = 0,      /*顺序选择占用*/
	ENUM_WNC_RRM_ALLOC_ALG_TYPE_BLK_RAND,     /*随机选择*/
	ENUM_WNC_RRM_ALLOC_ALG_TYPE_INVALID,
	ENUM_WNC_RRM_ALLOC_ALG_TYPE_TESTINVALID = 0x7fffffff
}ENUM_WNC_RRM_ALLOC_ALG_TYPE;

typedef struct tag_STRU_RRM_NTR_DATA_NODE_INFO
{
    u32  u32Idx;
    u8   u8Pri;         //0~3,业务优先级
    u8   u8SubNetFlag;
    u8   u8SrcId;
    u8   u8DstId;         //数据目的号,1~32单播
    u16  u16ReqDpchNum;    //0~12,预申请资源数目
    u16  u16ProcDpchNum;   //记录已有资源数目
    u16  u16ReqSlotNum;
    u16  u16ProcSlotNum;
    u8   u8bWaitingDel;
    u8   u8Speedlev;
    u16  u16WaitingSlot;
}STRU_RRM_NTR_DATA_NODE_INFO;
typedef struct tag_STRU_RRM_NTR_DATA_NODE
{
    DTSS_DLLIST_NODE_T struNode;
    STRU_RRM_NTR_DATA_NODE_INFO struNtrDataInfo;
}STRU_RRM_NTR_DATA_NODE;

typedef struct tag_STRU_RRM_NTR_DATA_PARA
{
	void *pvoidNtrDataMem;				          /*记录外部申请的内存*/
	DTSS_DLLIST_T *pstruFreeNtrDataList;		      /*可用的保存资源申请链表, STRU_RRM_NTR_DATA_NODE*/
	DTSS_DLLIST_T *pstruBusyNtrDataList;          /*待分配数据资源的节点链表, STRU_RRM_NTR_DATA_NODE*/
	DTSS_DLLIST_T *pstruTempBusyNtrDataList;      /*待分配数据资源的节点链表, STRU_RRM_NTR_DATA_NODE*/
}STRU_RRM_NTR_DATA_PARA;


typedef struct tag_STRU_RRM_SELF_OCCUPY_RES_INFO
{
    ENUM_WNCMAC_SLOT_CFG_TYPE enumSlotConfigType;
	ENUM_HL_SERVICE_DIRECTION enumServDirct;
    u8 u8FreqUse;          /*配置MAC 时隙状态所在子网*/
    u8 u8KeepCfgRvseFreq;  /*是否保留另一个子网的配置信息,1:保留,0:不保留*/
    u8 au8Reserved[2];
    STRU_RRM_RES_USER_INFO struResUserInfo;  /*占用该资源的用户对信息*/
}STRU_RRM_SELF_OCCUPY_RES_INFO;

typedef struct tag_STRU_SELF_RES_STATE_NODE_DPCH
{
    u16      u16ResIdx;        /*待配置MAC的业务资源块索引*/
    u8       u8SkipTTL;
    u8       u8IsNtrNode;
    u16      u16AirSfn;         /*空口帧号*/
    u16      u16AirTsn;        /*空口时隙号*/
    STRU_RRM_SELF_OCCUPY_RES_INFO struSelfOccupyInfoPre;   /*上一次配置MAC的信息*/
    STRU_RRM_SELF_OCCUPY_RES_INFO struSelfOccupyInfoTemp;
}STRU_SELF_RES_STATE_NODE_DPCH;


typedef enum tag_ENUM_RES_ALLOC_STATE
{
  ENUM_RRM_WAITING = 0,
  ENUM_RRM_WAITING_YES,
  ENUM_RRM_WAITING_NO,
  ENUM_RRM_WAITING_INVALID = 0xff
}tag_ENUM_RES_ALLOC_STATE;
typedef struct tag_STRU_NBR_CNF_INFO
{
    u8 u8Type;      /*0等待响应 1 成功2失败*/
    u8 u8Reserved;
    u16 u16NodeId;  /*邻居节点*/
}STRU_NBR_CNF_INFO;
typedef struct tag_STRU_RRM_DELAY_CFG_BLK_RSP_INFO
{
    u16  u16Index;            /*该资源块的索引,0~业务资源块个数-1*/
    u8   u8SubNetFlag;        /* 该资源块的索引, 所在子网*/
    u8   u8DelaySubNetFlag;   /*对应延迟配置的数组下标*/
    u8   u8Reserved;
    u8   u8PriPttNode;
    u16  u16DelayCfgIndex;    /*对应延迟配的数组下标*/
    u16  u16MinWaitSlot;      /*认为资源块申请成功至少等待的时隙个数*/
    u16  u16MaxWaitSlot;      /*该资源块等响应的最大时间,超过该时间未成功即认为失败*/
    u8   u8AllocResult;       /*申请结果 0-等待中 1 成功 2失败*/
    SYS_BOOL bLink;           /*是否建链*/
    u16  u16LinkId;           /*链路ID*/
    u16  u16PttSrcId;
    u16  u16PttGroupId;
    u8   u8PttPri;
    SYS_BOOL bPtt;           /*是否PTT业务*/
    u16   u16DstId;          /*20200522,add,目的ID,用来识别是单播业务(下一跳节点ID),组播业务(组播ID),广播业务(广播ID)*/
    u8    u8WaitingState;    /*0: 无效 1:正在等待响应 2:肯定响应 3:反对响应*/
    u8    u8Rsv;
    u16   u16NodeNum;        /*回响应的邻居节点个数*/
    u8    u8RcvNum;          /*收到肯定确认的条数*/
    u8    u8SendNum;         /*ttl=1发送的次数*/
    u8    au8Rsv[2];
    STRU_NBR_CNF_INFO astruNbrCnfInfo[42];
}STRU_RRM_DELAY_CFG_BLK_RSP_INFO;









/*******************************data save********************************************/



typedef struct tag_STRU_RRM_RES_DEL_PARA
{
    u8  u8ServType;
    u8  u8SubNetFlag;
    u16 u16SrcId;
    u16 u16DstId;
    u8  u8Pri;
    u8  u8bLink;
    u16 u16LinkId;
    u16 u16DelTsNum;

}STRU_RRM_RES_DEL_PARA;

typedef struct tag_STRU_RRM_DIRCT_PREEMP_RES_INFO
{
    u16 u16DirctCnt;
    u16 u16PreemCnt;
    u16 au16DirctResIdx[C_HL_RRM_DPCH_BLK_NUM];    /*可直接占用的资源块索引*/
    u16 au16PreemResIdx[C_HL_RRM_DPCH_BLK_NUM];    /*可抢占占用的资源块索引*/
}STRU_RRM_DIRCT_PREEMP_RES_INFO;

/*以下用于资源申请*/
typedef struct tag_STRU_RRM_BLK_PREEMP_INFO
{
    u8 u8SubNetFlag;                         /*需要被抢占的用户对所在的频率-> for multinet 所在子网*/
    SYS_BOOL bLink;                          /*被抢占用户对是否建链业务 FALSE:不是 TRUE:是*/
    u16 u16UserPairIdx;                      /*被抢占的用户对所在全局变量中astruResUserInfo的下标*/
    ENUM_HL_SERVICE_PRI enumServPri;         /*被抢占的用户对的优先级*/
    u8 u8PchType;                            /*0 dpch 1 pttdpch*/
    u8 u8PriPttNode;
    u16 u16PttSrcId;
    u16 u16PttGroupId;
    u8  au8Reserved[2];
}STRU_RRM_BLK_PREEMP_INFO;

typedef struct tag_STRU_RRM_RES_AVABLE_INFO
{
    u16 u16ResIdx;                      /*对应的时频块索引号*/
    u16 u16TsNum;                       /*一个时频块所包含的时隙个数*/
    SYS_BOOL bPreemp;                   /*FALSE:可直接占用,即空闲或和其它不冲突,不需抢占 TRUE: 可抢占*/
    SYS_BOOL bLink;                     /*被抢占用户对中最高优先级的用户对是不是建链业务 FALSE:不是 TRUE:是*/
    u16 u16PairNum;                     /*需要抢占的用户对的个数,当u8bDircOccupy为FALSE时才有效*/
    ENUM_HL_SERVICE_PRI ePri;           /*被抢占的用户对中最高优先级*/
    u8 u8PchType;
    u8 u8PriPttNode;
	u8 u8SpeedLevel;
    u8 au8Reserved;
    u8 u8AvgFlagSamePri;               /*相同优先级是否需要均衡,1:需要 0:不需要*/
    u8 au8Pading[3];
    STRU_RRM_BLK_PREEMP_INFO astBlkPreemp[C_RRM_MAX_NODE_NUM*2];
}STRU_RRM_RES_AVABLE_INFO;

typedef struct tag_STRU_RRM_RES_AVABLE_INFO_NODE
{
    DTSS_DLLIST_NODE_T struDlNode;
    STRU_RRM_RES_AVABLE_INFO stBlkInfo;
}STRU_RRM_RES_AVABLE_INFO_NODE;

typedef struct tag_STRU_RRM_RES_AVABLE_INFO_LIST
{
	STRU_RRM_RES_AVABLE_INFO_NODE  astDirctOccupBlk[C_HL_RRM_DPCH_BLK_NUM]; /*可直接占用的资源块信息*/
	STRU_RRM_RES_AVABLE_INFO_NODE  astPreempBlk[C_HL_RRM_DPCH_BLK_NUM];     /*可抢占的资源块信息*/
}STRU_RRM_RES_AVABLE_INFO_LIST;

typedef struct tag_STRU_RRM_RES_AVABLE_LIST_ALL
{
    DTSS_DLLIST_T *pstDirctOccupBlk;
    DTSS_DLLIST_T *pstPreempBlk;
    DTSS_DLLIST_T *pstPreempBlkTemp;
    DTSS_DLLIST_T *pstSelfSendPreempBlk;
}STRU_RRM_RES_AVABLE_LIST_ALL;


//typedef STRU_WNCAOM_ONLINE_NODE_IND STRU_RRM_ONLINE_NODE_IND;
typedef enum tag_ENUM_RRM_ONLINE_NODE_STATE
{
    ENUM_RRM_ONLINE_NODE_STATE_USING=1,
    ENUM_RRM_ONLINE_NODE_STATE_PREPARING,
    ENUM_RRM_ONLINE_NODE_STATE_INVALID = 0x7fffffff
}ENUM_RRM_ONLINE_NODE_STATE;
typedef struct tag_STRU_RRM_ONLINE_NODE_PARA
{
	u16  u16OnlineNodeNum;  /*在线节点个数*/
	u8   u8State;           /*1:在用状态 2:准备生效中*/
	u8   au8Rsv[3];
	u16  u16TTL;            /*距离生效的时间,单位slot*/
	u16  au16NodeId[C_HL_MAX_NODE_NUM];  /*在线节点列表*/
} STRU_RRM_ONLINE_NODE_PARA;

typedef struct tag_STRU_NODE_RES_INFO
{
    u16  u16SrcId;
    u16  u16DstId;
    u16  u16ReqDpchNum;
    u16  u16ReqTsNum;
    u16  u16ProcDpchNum;
    u16  u16ProcTsNum;
    u16  u16ReqDpchNumPreemp;
    u8   au8Rsv[2];
} STRU_NODE_RES_INFO;

typedef struct tag_STRU_RES_ALLOC_STAT_INFO
{
//	STRU_MSG_HEADER struMsgHeader;
	u16  u16NodeInfoNum;
	u8   au8Rsv[2];
    STRU_NODE_RES_INFO astruNodeInfo[C_HL_MAX_NODE_NUM+1];
} STRU_RES_ALLOC_STAT_INFO;

/*资源申请或者处理资源通告消息时按资源块记录被抢占的资源块信息*/
typedef struct tag_STRU_RRM_PREEMP_SELF_INFO
{
    u16 u16ResBlkIdx;    /*资源块所在全局变量数组的下标*/
    u8  u8SubNetFlag;               /*0或者1->for multinet:一级子网或二级子网*/
    SYS_BOOL bAlloc;      /*TRUE-可以继续申请，FALSE-不能再申请*/
    u16 u16TsNum;         /*该资源块包含的时隙数*/
    u16 u16Reserved;
    STRU_RRM_RES_USER_INFO struResUserInfo;
}STRU_RRM_PREEMP_SELF_INFO;
typedef struct tag_STRU_RRM_PREEMP_SELF_BLK_RECORD
{
    u16 u16BlkNum;           /*被抢的资源块数目*/
    u8 u8SubNetFlag;           /*被抢资源所在的子网*/
    u8 u8Reserved;
    STRU_RRM_PREEMP_SELF_INFO astPreempSelfInfo[C_HL_RRM_DPCH_BLK_NUM];
}STRU_RRM_PREEMP_SELF_BLK_RECORD;

typedef struct tag_STRU_DPCH_USE_NTY
{
    ENUM_SLOT_NTY_STATE enumSlotNtyStateFreq1;/*频率f1上的时隙状态 2bit*/
    ENUM_SLOT_NTY_STATE enumSlotNtyStateFreq2;/*频率f2上的时隙状态 2bit 作PTT信道时不用 复用作DPCH时用到*/
    ENUM_HL_SERVICE_PRI enumServPri;          /*业务优先级 2bit*/
    u16 u16PttSrcId;                          /*业务发起源ID 8bit 暂时不用*/
    u16 u16NodeId;                            /*节点ID，源或目的 8bit*/
    u16 u16GroupId;                           /*组ID 8bit 暂时不用*/
    u16 u16NodeIdInUse;                       /*记录空口实际携带的节点ID,*/
    u8  u8PchType;                            /*0-DPCH 1-PTT 1bit*/
    u8  u8PriPttNode;                         /*记录PTT的节点优先级*/
	u8  u8Speedlev;
    u8  au8Reserved;                       /*au8Reserved[0] 记录amc tfi, au8Reserved[1]记录设备形态*/
    u16 u16DstIdRvseNet;                     /*本地记录了,实际没有用到*/
    u8   u8DirctRvseNet;                     /*空口对另一个子网的时隙方向编码时,代表另一个子网的时隙方向,0:发送1:接收*/
    u8   u8SendRvseNodeInfo;                 /*开关,空口是否对另一个子网的时隙方向编码了*/
	SYS_BOOL bIsNoCompress;
	u8   u8IsDelay;  // u8IsDelay:延迟配置mac 时间(单位:帧)

}STRU_DPCH_USE_NTY;


typedef struct tag_STRU_WNC_PDU_RES_NTY
{
//    STRU_MSG_HEADER struMsgHeader;	           /*16bit+15bit*/
    u16 u16NodeId;                             /*本节点ID 8bit*/
    u8 u8NetFlag;                              //子网标识
    u8 au8Pading[3];
    u8 u8SeqNo;                                 /*6bit 需要压缩的数量*/
    u8 au8Reserved[2];                     //au8Reserved[1] 标识是否对tfi 编码
    u8 u8SendRvseNodeInfo;
    u16 u16DpchBlkNum;                         /*DPCH资源块个数 总共的数量 */
    SYS_BOOL bExsitPtt;                   /*PTT信道是否存在 1bit C_RRM_PTTDPCH_PLAN_SUPPORT_NOT_RESERVED有效时含义:当前网络中是否有PTT业务在线*/
    SYS_BOOL bPttComp;                    /*目前空口不携带 PTT信道是否复用作DPCH 1 bit bExsitPtt==TRUE时该字段有效:,默认FALSE,空口不带*/

    u8 au8ComPressIdx[C_HL_PTT_DPCH_CFG_NUM * 25];     /*需要压缩的索引位置*/
    u16                  au16NodeId[C_HL_RRM_DPCH_BLK_NUM];      /*和astruCpchStatus对应*/
    STRU_DPCH_USE_NTY astruDpchUseNty[C_HL_RRM_DPCH_BLK_NUM];    /*13bit*80*/
}STRU_WNC_PDU_RES_NTY;

typedef struct  tag_STRU_WNCMAC_DATA
{
	u16        u16Datalen;
	u16        u16Rvd;
	u8         au8Data[C_WNCMAC_MAX_LEN];
} STRU_WNCMAC_DATA;


/******************************新改动*************************************/
extern SYS_STATUS MAC_RxParseServiceDataPDU(ENUM_HL_PCH_TYPE enumHlPchType,u8 *pu8Data, u16 u16AirTsn,u8 u8SpeedLevel);
extern SYS_STATUS MAC_RxProcCrcErrorServiceDataPDU(ENUM_HL_PCH_TYPE enumHlPchType,u8 *pu8Data, u16 u16AirTsn,u8 u8SpeedLevel);
void WNU_SplitPTT();

extern s32 RRM_MsgProcMain(u16 u16MsgType,u8 u8PchType,void *pvMsg);
extern s32 RRM_Init();
extern SYS_BOOL RRM_bIsGatewayNode();
extern void RRM_GetSlotNum(void *pstReqInfo, u16 * pu16TsNum, u16 * pu16BlkNum, u8 u8IsNtrNode);
extern void RRM_ResExtListChange2Zero(DTSS_DLLIST_T *pstruList);

extern void WNC_PrintStringData(u16 u16Len, u8 *pu8StringData, u8 *pu8DescData);
extern STRU_RRM_NTR_DATA_NODE_INFO *RRM_NtrDataIfMatchSrcDstPri(u8 u8SrcId, STRU_RRM_RESREQ_DPCH_INFO struReqDpchInfo, DTSS_DLLIST_T *pstruList);
extern STRU_RRM_NTR_DATA_NODE_INFO *RRM_NtrDataGetFreeResReqNode();
extern void RRM_NtrDataAddNewReqNodeInfo(STRU_RRM_NTR_DATA_NODE_INFO *pstruNtrDataInfo, STRU_RRM_RESREQ_DPCH_INFO	struResReqDpchInfo, u8 u8SrcId);
extern void RRM_NtrDataInsertNode2BusyList(STRU_RRM_NTR_DATA_NODE_INFO * pstruResReqInfo, DTSS_DLLIST_T * pstruList);
extern void RRM_ResExtUpdateSendSignalFlagBo(STRU_WNUWNC_BO_IND struBoInd, u8 u8SubNetFlag);
extern void RRM_NtrUpdateReqInfoDelAllSelfRes();
/******************************** 宏和常量定义 **************************/




/******************************** 类型定义 ********************************/

extern u32    g_au32NtrRcvResRequestTTL[C_HL_MAX_NODE_NUM+1];

extern STRU_RRM_DPCH_LIST      g_struRrmDpchList;
extern STRU_RRM_PREDPCH_LIST   g_struRrmPreDpchList;
extern STRU_RRM_DPCH_LIST      g_struRrmDpchListBak;


extern STRU_RRM_NTR_DATA_INFO g_astruRrmNtrSndDataInfo[C_RRM_MAX_NTR_SIG_NUM];
extern STRU_RRM_NTR_DATA_INFO g_astruRrmNtrRcvDataInfo[C_RRM_MAX_RCV_NTR_SIG_NUM];
extern STRU_RRM_NTR_DATA_INFO g_astruRrmDpchSndDataInfo[C_RRM_MAX_DPCH_SIG_NUM];
extern STRU_RRM_NTR_DATA_INFO g_astruRrmDpchRcvDataInfo[C_RRM_MAX_RCV_DPCH_SIG_NUM];

extern u8     g_u8RrmNeedSendSignal;
extern u8     g_u8RrmRcvRequestSignalFlag;
extern u8     g_u8SendRequestSuccess;
extern u32    g_u32ResReqNodeTTL;
extern u8     g_au8RESReqSeq[C_HL_MAX_NODE_NUM+1];
extern u32    g_u32ResReqSigSeq;
extern u32    g_u32BoDelayDelContinueSlots;



extern STRU_WNC_RRM_EXT_PROC_GLOBAL_PARA g_struWncRrmExtProcGlobalPara;
extern STRU_RRM_NTR_DATA_PARA            g_struWncRrmNtrDataGlobalPara;


extern STRU_RRM_ALLOC_INFO_LIST   g_struRrmReqInfo;
extern STRU_RRM_ALLOC_INFO_LIST   g_struRrmReqInfoConfirm;
extern STRU_WNC_BO_WAIT_DEL_INFO   g_aastruResReqWaitingDelNode[C_HL_MAX_NODE_NUM+1][C_RRM_BO_PRI_MAX_NUM];

extern STRU_RRM_RES_AVABLE_INFO_LIST g_struRrmResAvableList;
extern STRU_RRM_RES_AVABLE_LIST_ALL g_struRrmResAvableListAll;

extern u8    g_u8MyNodeId;

extern u8     g_u8MessageTfi;

extern u8     g_u8UpperPriOffset3;

extern f32    g_f32BoTransBuffMaxTime;
extern u8     g_u8L2HeaderByteSize;
extern u32    g_au32DpchTfiByte[];
extern u8     g_u8TsNumPerDpch;
extern u32    g_u32BoDelayDelContinueNum;
extern u8     g_u8StaticTdmaSwitch;

/******************************** 全局变量声明 ********************************/


/******************************** 外部函数原形声明 ****************************/

/********************************头文件保护结尾******************************/

#endif /*WNC_RRM_H*/

/******************************** 头文件结束 **********************************/





