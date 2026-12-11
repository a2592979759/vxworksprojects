
/*******************************************************************************
********************************************************************************
* 文件名称: wnc_rrm_comm.c
********************************************************************************
* 功    能:  无线资源管理模块的公共模块,负责外部接口处理
* 说    明:
* 修改历史:

*******************************************************************************/

/*************************** 包含文件声明 ******************************/
#include "wnc_rrm.h"
//#include "unistd.h"


/*********************** 全局变量定义/初始化 ************************/
#define _FILE_ ("wnc_rrm_comm.c")

extern SendMsg_t g_SendMsg;

extern SYS_BOOL g_bFirstEnterNetsearch;
extern u16 g_u16RrmNodeId;
extern STRU_WNCMAC_DATA g_struWncMacData;
extern u8 g_u8RrmNeedSendRspSignal;
extern u8 g_u8slotdelay;
extern u8 g_u8slotdelay1;
extern u8 g_u8TestFlag;



u8     g_u8StaticTdmaSwitch = 0;
u32    g_u32ModeTestCounter = U32_INVALID;
u32    g_u32NtrpchIndCounter = 0;
u8     g_u8OnlineNodeSendRatio = 5;

u32    g_u32BoDelayDelContinueNum = 2;
u32    g_u32BoDelayDelContinueNumTemp = 10;
u32    g_u32BoDelayDelContinueSlots = 200;

u32    g_u32ReqResStartCounter = 0;
u32    g_u32NtrIdTTL = 0;
u32    g_u32NtrIdInitTTL = 2;
u16    g_u16NtrIdRcvSignalMaintain = U16_INVALID;
u16    g_bNtrChangedFlag = 0;

u8     g_u8MessageTfi = 8;
u8     g_u8SigleMulticastLowRate = 9;

u8     g_u8UpperPriOffset3 = 1;

f32    g_f32BoTransBuffMaxTime = 0.5;
u8     g_u8L2HeaderByteSize = 6;


u32    g_u32ResReqNodeTTL = 30;


//u32    g_au32DpchTfiByte[]      = {39,39,39,78,312,782};
u32    g_au32DpchTfiByte[]      = {48,48,246,746,746,746};
u32    g_au32TestDpchTfiByte[]      = {50,50,250,750,750,750};

 
u16    g_u16ColumnSlotNum = 3;    /*指示按列时属于几时隙组,DPCH和PREDPCH使用,PTTDPCH不使用*/
u16    g_u16RowSlotNum = 4;       /*指示按行时属于几时隙组,DPCH和PREDPCH使用,PTTDPCH不使用*/
u8     g_u8Is3SlotGroup = 1;

u32    g_au32NtrRcvResRequestTTL[C_HL_MAX_NODE_NUM+1] = {0};

u8     g_u8TsNumPerDpch = C_WNC_NORMAL_MAX_SLOTNUM_PER_DPCH;      //每个时频块的时隙数
u16    g_u16CommonNodeTxResSlot = 68;//暂定发送资源请求的时隙是68
u16    g_u16NtrTxResSlot = 0;
u16    g_au16CommonNodeTxResSlot[6]={68,69,118,119,168,169};
u16    g_u16OnlineNum = 6;
u16    g_au16OnlineNodeId[6]={100,101,102,103,104,105};
u8     g_u8SlotEnd = 140;



STRU_RES_ALLOC_STAT_INFO g_struStatInfo = {0};//暂不使用
//STRU_RES_ALLOC_STAT_INFO g_astruStatInfoPri[C_RRM_BO_PRI_MAX_NUM] = {0};

u8 g_au8OnlineNode[C_HL_MAX_NODE_NUM+1] = {0};
u8 g_au8SlotDataType[C_HL_MAX_SLOT_NUM] = {0};


STRU_RRM_DPCH_LIST    g_struRrmDpchList;
STRU_RRM_PREDPCH_LIST g_struRrmPreDpchList;
STRU_RRM_DPCH_LIST    g_struRrmDpchListBak;

STRU_RRM_NTR_DATA_INFO g_astruRrmNtrSndDataInfo[C_RRM_MAX_NTR_SIG_NUM] = {0};
STRU_RRM_NTR_DATA_INFO g_astruRrmNtrRcvDataInfo[C_RRM_MAX_RCV_NTR_SIG_NUM] = {0};
//STRU_RRM_NTR_DATA_INFO g_astruRrmDpchSndDataInfo[C_RRM_MAX_DPCH_SIG_NUM] = {0};
//STRU_RRM_NTR_DATA_INFO g_astruRrmDpchRcvDataInfo[C_RRM_MAX_RCV_DPCH_SIG_NUM] = {0};

STRU_RRM_DPCH_INFO_LIST g_struRrmDpchInfoList[C_RRM_SUBNET_LEVEL_NUM];
STRU_RRM_DPCH_INFO_LIST g_struRrmDpchInfoListBak[C_RRM_SUBNET_LEVEL_NUM];
//STRU_RRM_WNCMAC_DYN_RESOURCE_CFG g_struWncMacDynResCfg;
STRU_RRM_DELAY_CFG_MAC g_astruRrmDelayCfgMac[C_RRM_PCH_DYN_CFG_NUM][C_RRM_SUBNET_LEVEL_NUM];



/*该值一帧修改一次,收到BO默认置成TRUE。当发送一次申请信令后,或者当前帧无信令发送了,置成FALSE,否则TRUE.
TRUE时,MAC需要指示业务发时隙和竞争信令发时隙,FALSE时无需指示。如果遇到本节点的预占时隙,希望MAC一直指示不受该变量影响*/
u8     g_u8RrmNeedSendSignal = FALSE;
u8     g_u8RrmRcvRequestSignalFlag = FALSE;
u8     g_u8SendRequestSuccess = FALSE;

u8     g_au8RESReqSeq[C_HL_MAX_NODE_NUM+1] = {0};
u32    g_u32ResReqSigSeq = 0;


STRU_WNC_RRM_EXT_PROC_GLOBAL_PARA   g_struWncRrmExtProcGlobalPara = {0};
STRU_RRM_NTR_DATA_PARA              g_struWncRrmNtrDataGlobalPara = {0};


//STRU_RRM_WNCMAC_DYN_RESOURCE_CFG g_struDyn_CpchFirstAllocProc = {0};//本地记录
//STRU_RRM_WNCMAC_DYN_RESOURCE_CFG g_struWncMacDynResCfg = {0};
//STRU_RRM_WNCMAC_DYN_RESOURCE_CFG g_stWncMacDynResourceCfg = {0};
//STRU_RRM_WNCMAC_DYN_RESOURCE_CFG g_struWncMacDynResCfgTemp = {0};

STRU_RRM_ALLOC_INFO_LIST   g_struRrmReqInfo = {0};
STRU_RRM_ALLOC_INFO_LIST   g_struRrmReqInfoConfirm = {0};
STRU_WNC_BO_WAIT_DEL_INFO   g_aastruResReqWaitingDelNode[C_HL_MAX_NODE_NUM+1][C_RRM_BO_PRI_MAX_NUM];

STRU_RRM_RES_AVABLE_INFO_LIST g_struRrmResAvableList = {0};
STRU_RRM_RES_AVABLE_LIST_ALL g_struRrmResAvableListAll = {0};


STRU_RRM_DELAY_CFG_BLK_RSP_INFO   g_astruRrmDelayCfgDpchRspInfo[1] = {0};

STRU_RRM_PREEMP_SELF_BLK_RECORD g_stPreempSelfBlkRecord;

u8 g_u8WaitConfirmFlag = 0;
u32 g_u32RrmTxProc1 = 0;
u32 g_u32RrmTxProc2 = 0;
u32 g_u32TxSlotNum = 0;
u32 g_u32NtrNodeId = 0;
u32 g_u32EnterNtrSlot = 0;





/************************** 局部函数原型声明 *************************/

extern SYS_STATUS SP_CreateBurstTimer(u32 u32DstModuleId, u16 u16MsgType);//2ms burst中断注册函数
extern SYS_STATUS SP_GetBurstIdx(u16 *pu16BurstIdx);//获取当前burst索引（0~19）函数
extern u32 WNU_GetBufferNum();

extern void RRM_TxProcResReqestSig(u8 u8PchType);
extern void RRM_TxProcResRsponseSig(u8 u8PchType);

extern void RRM_NTRMaintainSelfDelayDelTTL(u32 u32Cnt);
extern void RRM_MaintainRcvNodeSignalTTL(void);
extern void WNC_GetNtrNodeInfo(u8 *pu8NtrNodeId);

extern void RRM_InitDelayCfgMacPara(u16 u16DelayCfgIdx, u8 u8SubNetFlag);

extern SYS_STATUS RRM_DlListDelNode(DTSS_DLLIST_T *pstruDLList);
extern SYS_STATUS RRM_ResExtProcInitOffline(void);
extern SYS_STATUS RRM_ResNtrDataInitOffline(void);
extern SYS_STATUS RRM_ResExtProcInit(void);
extern SYS_STATUS RRM_ResNtrDataInit(void);

extern SYS_STATUS RRM_OnlineNodeSigOrganize(u8 u8PchType, u8 u8SubNetFlag,  u16 u16AirTsn, u16 u16BytesLeft, u8 *pu8OutData, u16 *pu16OutDataLen);
extern SYS_STATUS RRM_ResRsponseSigOrganize(u8 u8PchType, u8 u8SubNetFlag,  u16 u16AirTsn, u16 u16BytesLeft, u8 *pu8OutData, u16 *pu16OutDataLen);
extern SYS_STATUS RRM_ResReqestSigOrganize(u8 u8PchType, u8 u8SubNetFlag,  u16 u16BytesLeft, u8 *pu8OutData, u16 *pu16OutDataLen);
extern void RRM_OnlineNodeSigRcv(u16 u16NtrIdRcv, u8 u8TTLRcv, u8 u8ModeRcv, STRU_MACWNC_DATA_IND *pstruMacWncDataInd, u8 *pu8Data, u16 u16DataLen);
extern void RRM_ResRsponseSigRcv(u8 u8SrcId,u8 *pu8Data, u16 u16DataLen);
extern void RRM_ResReqestSigRcv(u8 u8SrcId,u8 *pu8Data, u16 u16DataLen);
extern void RRM_NoNtrNodeResRspSigRcv(u8 u8SrcId,u8 *pu8Data, u16 u16DataLen);
extern void RRM_Cluster_ResSignalRcv(u8 u8SrcId, u8 *pu8Data, u16 u16DataLen,s16 s16SNR);
extern void RRM_Cluster_TxResNtySignal();
extern u8 RRM_NtrCalCfgMacDataTfiOnPri(u8 u8Pri);

extern u16 RRM_GetDpchNum(void);
extern STRU_RRM_DPCH_INFO *RRM_GetDpchInfo(u16 u16ResIdx);
extern void RRM_ReqNodeTimeout(u16 u16NodeId);
extern u16 get_cluster_head();

#if 0
/*资源模块信令消息组包函数表*/
SYS_STATUS (*g_apfnRrmGetNtrSigDataFuncTable[C_RRM_MAX_NTR_SIG_NUM])(u8 u8PchType, u8 u8SubNetFlag, u16 u16AirTsn, u16 u16BytesLeft, u8 *pu8OutData, u16 *pu16OutDataLen) =
{
    RRM_OnlineNodeSigOrganize,
    RRM_ResRsponseSigOrganize
};

/*资源模块信令消息分发函数表*/
VOID (*g_apfnRrmRcvNtrSigDataFuncTable[C_RRM_MAX_NTR_SIG_NUM])(u16 u16NtrIdRcv, u8 u8TTLRcv, u8 u8ModeRcv, STRU_MACWNC_DATA_IND *pstruMacWncDataInd, u8 *pu8Data, u16 u16DataLen) =
{
    RRM_OnlineNodeSigRcv,
    RRM_ResRsponseSigRcv
};
/*资源模块信令消息组包函数表*/
SYS_STATUS (*g_apfnRrmGetDpchSigDataFuncTable[C_RRM_MAX_DPCH_SIG_NUM])(u8 u8PchType, u8 u8SubNetFlag, u16 u16BytesLeft, u8 *pu8OutData, u16 *pu16OutDataLen) =
{
    RRM_ResReqestSigOrganize
};

/*资源模块信令消息分发函数表*/
VOID (*g_apfnRrmRcvDpchSigDataFuncTable[C_RRM_MAX_DPCH_SIG_NUM])(STRU_MACWNC_DATA_IND *pstruMacWncDataInd, u8 *pu8Data, u16 u16DataLen) =
{
    RRM_ResReqestSigRcv
};
#endif
/*************************** 函数实现 ************************************/


/*******************************************************************************
* 功    能: 获取簇首（NTR）节点信息(ID+跳数)
* 修改历史：
*******************************************************************************/
void WNC_GetNtrNodeInfo(u8 *pu8NtrNodeId)
{

    *pu8NtrNodeId = get_cluster_head();
    g_u32NtrNodeId = *pu8NtrNodeId;

    return;
}

/****************************************************************************
* 功    能:  使用MAC的打印函数 打印编解码码流
* 修改历史：
*****************************************************************************/
void WNC_PrintStringData(u16 u16Len, u8 *pu8StringData, u8 *pu8DescData)
{
    u8  u8i = 0;
	u8  aDebugInfo2[200] = {'\0'};
	u16 u16pos = 0;
	u16 u16PrintLen = 0;

	u16pos += sprintf(aDebugInfo2 + u16pos, pu8DescData);
    u16PrintLen = u16Len;
    if (u16PrintLen > 60)
    {
        AOM_DebugInfo("RRM_PrintStringData(), input data too long, u16Len:%d, selfid:%d\r\n", u16Len, g_u8MyNodeId);
        u16PrintLen = 30;
    }
	for(u8i = 0;u8i < u16PrintLen;u8i++)
	{
		u16pos += sprintf(aDebugInfo2 + u16pos, "%02x,", pu8StringData[u8i]);
	}
    AOM_DebugInfo("%d(bytes):  %s\r\n", u16Len, aDebugInfo2);

    return;
}
/****************************************************************************
* 功    能:
* 修改历史：
*001  20250905         Create
*****************************************************************************/
u8 RRM_IdxConvert2DataType(u8 u8Idx, u8 u8PchType)
{
    u8 u8Type = U8_INVALID;


    switch(u8Idx)
    {
        case 0:
        {
            u8Type = ENUM_RRM_DATA_SIG_RES_REQ;
            break;
        }
        case 1:
        {
            u8Type = ENUM_RRM_DATA_SIG_RES_RSP;
            break;
        }
        default:
        {

            break;
        }
    }

    return u8Type;

}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250909       Create
*****************************************************************************/
void RRM_ResUserInfoDpchInit(STRU_RRM_RES_USER_INFO *pstResUserInfo)
{
    pstResUserInfo->u16SrcId = U16_INVALID;
    pstResUserInfo->u16DstId = U16_INVALID;
    pstResUserInfo->u8ServPri = ENUM_HL_SERVICE_PRI_INVALID;
    pstResUserInfo->u8ServType = U8_INVALID;
    //pstResUserInfo->u8PchType = U8_INVALID;
    pstResUserInfo->u8SpeedLevel = U8_INVALID;
	pstResUserInfo->u8IsDelay = 0;

    return;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250909       Create
*****************************************************************************/
void RRM_DpchInfoInit(STRU_RRM_DPCH_INFO *pstruDpchInfo)
{
	if (C_SYS_NULL == pstruDpchInfo)
	{
        return;
	}

    pstruDpchInfo->u16OccupyNodeId = U16_INVALID;
    pstruDpchInfo->enumSlotState = ENUM_SLOT_STATE_IDLE;
	pstruDpchInfo->u8IsConfirm = FALSE;
	RRM_ResUserInfoDpchInit(&pstruDpchInfo->struResUserInfo);

    return;
}
/****************************************************************************
* 功    能:
* 修改历史：20250913       Create
*****************************************************************************/
void RRM_NetOfflineProcDpch()
{
    u16 u16Index=0;
    STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;

    for (u16Index = 0; u16Index < g_struRrmDpchList.u16ResNum; u16Index++)
    {
        pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16Index];
		/*将所有的块状态恢复到IDLE状态*/
        RRM_DpchInfoInit(pstruDpchInfo);

    }

    memcpy(&g_struRrmDpchListBak, &g_struRrmDpchList, sizeof(g_struRrmDpchList));

    return;
}
/****************************************************************************
* 功    能:
* 修改历史：20250913            Create
*****************************************************************************/
void RRM_DlListInit(void)
{
    SYS_STATUS s32Ret = C_SYS_OK;

    s32Ret = dtss_dllist_init(&g_struRrmResAvableListAll.pstDirctOccupBlk);
    if(C_SYS_OK != s32Ret)
    {
        AOM_DebugInfo("RRM_DlListInit, pstDirctOccupBlk init err!\n");
    }

    s32Ret = dtss_dllist_init(&g_struRrmResAvableListAll.pstPreempBlk);
    if(C_SYS_OK != s32Ret)
    {
        AOM_DebugInfo("RRM_DlListInit, pstPreempBlk init err!\n");
    }

    s32Ret = dtss_dllist_init(&g_struRrmResAvableListAll.pstPreempBlkTemp);
    if(C_SYS_OK != s32Ret)
    {
        AOM_DebugInfo("RRM_DlListInit, pstPreempBlkTemp init err!\n");
    }

    return;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001    20250910       Create
*****************************************************************************/
void RRM_InitDpchTableInfo(void)
{
    u8 u8DpchCounter=0;
	u16 u16Offset=0;
	u8 u8FreqIndex = 0;
	u16 u16Loop = 0;

    /*初始化业务块信息*/
    memset(&g_struRrmDpchList, 0, sizeof(g_struRrmDpchList));
    #if 0
    u8DpchCounter=0;
    for(u16Offset=18; u16Offset<45; u16Offset+=4)
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;

        if (0 == u8DpchCounter)
        {
		    u8DpchCounter = u8DpchCounter+5;
        }
		else
		{
            u8DpchCounter = u8DpchCounter+4;
		}
    }

    u8DpchCounter=1;
    for(u16Offset=52; u16Offset<79; u16Offset+=4)
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;
        if (1 == u8DpchCounter)
        {
		    u8DpchCounter = u8DpchCounter+5;
        }
		else
		{
            u8DpchCounter = u8DpchCounter+4;
		}
    }

    u8DpchCounter=2;
    for(u16Offset=86; u16Offset<113; u16Offset+=4)
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;
        if (2 == u8DpchCounter)
        {
		    u8DpchCounter = u8DpchCounter+5;
        }
		else
		{
            u8DpchCounter = u8DpchCounter+4;
		}
    }
    u8DpchCounter=3;
    for(u16Offset=120; u16Offset<143; u16Offset+=4)
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;
        if (3 == u8DpchCounter)
        {
		    u8DpchCounter = u8DpchCounter+5;
        }
		else
		{
            u8DpchCounter = u8DpchCounter+4;
		}
    }

    u8DpchCounter=4;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
	g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = 196;
	g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;

    u8DpchCounter=28;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
	g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = 46;
	g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;

    u8DpchCounter=29;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
	g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = 80;
	g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;

    u8DpchCounter=30;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
	g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = 114;
	g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
    g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;
    #endif
	#if 0
    u8DpchCounter=0;
    for(u16Offset=18; u16Offset<47; u16Offset+=4) 
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter; 
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;          
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE; 
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;
         
        u8DpchCounter = u8DpchCounter+4;
	
    }	
    u8DpchCounter=1;
    for(u16Offset=68; u16Offset<97; u16Offset+=4) 
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter; 
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;          
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE; 
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;
         
        u8DpchCounter = u8DpchCounter+4;
	
    }	
    u8DpchCounter=2;
    for(u16Offset=118; u16Offset<147; u16Offset+=4) 
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter; 
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;          
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE; 
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;
         
        u8DpchCounter = u8DpchCounter+4;
	
    }	
    u8DpchCounter=3;
    for(u16Offset=168; u16Offset<193; u16Offset+=4) 
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter; 
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;          
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE; 
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;
         
        u8DpchCounter = u8DpchCounter+4;
	
    }
	#endif
	#if 0
    u8DpchCounter=0;
    for(u16Offset=20; u16Offset<49; u16Offset+=4)
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;

        u8DpchCounter = u8DpchCounter+1;

    }
    //u8DpchCounter=1;
    for(u16Offset=70; u16Offset<99; u16Offset+=4)
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;

        u8DpchCounter = u8DpchCounter+1;

    }
    //u8DpchCounter=2;
    for(u16Offset=120; u16Offset<149; u16Offset+=4)
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;

        u8DpchCounter = u8DpchCounter+1;

    }
    //u8DpchCounter=3;
    for(u16Offset=170; u16Offset<195; u16Offset+=4)
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;

        u8DpchCounter = u8DpchCounter+1;

    }
	#endif  

	#if 1
    u8DpchCounter=0;
    for(u16Offset=20; u16Offset<63; u16Offset+=C_RRM_JILIAN_SLOT_NUM)
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;

        u8DpchCounter = u8DpchCounter+1;

    }

    for(u16Offset=70; u16Offset<113; u16Offset+=C_RRM_JILIAN_SLOT_NUM)
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;

        u8DpchCounter = u8DpchCounter+1;

    }

    for(u16Offset=120; u16Offset<163; u16Offset+=C_RRM_JILIAN_SLOT_NUM)
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;

        u8DpchCounter = u8DpchCounter+1;

    }

    for(u16Offset=170; u16Offset<195; u16Offset+=C_RRM_JILIAN_SLOT_NUM)
    {
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8ResIdx = u8DpchCounter;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsOffset = u16Offset;
		g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsPeriod = C_RRM_TS_PERIOD;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u8jilian_slotnum = C_RRM_JILIAN_SLOT_NUM;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16TsNum = g_u8TsNumPerDpch;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].enumSlotState = ENUM_SLOT_STATE_IDLE;
        g_struRrmDpchList.astruDpchInfo[u8DpchCounter].u16OccupyNodeId = U16_INVALID;

        u8DpchCounter = u8DpchCounter+1;

    }
	#endif  	
    g_struRrmDpchList.u16ResNum = C_HL_RRM_DPCH_BLK_NUM;

    memcpy(&g_struRrmDpchListBak, &g_struRrmDpchList, sizeof(g_struRrmDpchList));
    #if 0
    for(u16Loop=0; u16Loop<g_struRrmDpchList.u16ResNum; u16Loop++)
    {
		    AOM_DebugInfo("RRM_InitDpchTableInfo, ResIdx:%d,u16TsOffset:%d\n"\
				 , u16Loop, g_struRrmDpchList.astruDpchInfo[u16Loop].u16TsOffset);


    }
	#endif
    return;
}

/****************************************************************************
* 功    能:
* 修改历史：
*****************************************************************************/
s32 RRM_Init()
{
    u16 u16Loop = 0;
	u8  u8Loop = 0;

	g_u16RrmNodeId = g_u8MyNodeId;

    memset(g_au8SlotDataType, 0, (C_HL_MAX_SLOT_NUM)*sizeof(u8));
	memset(g_au32NtrRcvResRequestTTL, 0, (C_HL_MAX_NODE_NUM+1)*sizeof(u32));
    /*资源分配时用到的内存和指针*/
    memset(&g_struRrmResAvableList, 0, sizeof(g_struRrmResAvableList));
    memset(&g_struRrmResAvableListAll, 0, sizeof(g_struRrmResAvableListAll));
    RRM_DlListInit();

    memset(&g_struRrmDpchList, 0, sizeof(g_struRrmDpchList));
    memset(&g_struRrmDpchListBak, 0, sizeof(g_struRrmDpchListBak));

    memset(g_astruRrmNtrSndDataInfo, 0, C_RRM_MAX_NTR_SIG_NUM*sizeof(STRU_RRM_NTR_DATA_INFO));
    memset(g_astruRrmNtrRcvDataInfo, 0, C_RRM_MAX_RCV_NTR_SIG_NUM*sizeof(STRU_RRM_NTR_DATA_INFO));
    //memset(g_astruRrmDpchSndDataInfo, 0, C_RRM_MAX_DPCH_SIG_NUM*sizeof(STRU_RRM_NTR_DATA_INFO));
    //memset(g_astruRrmDpchRcvDataInfo, 0, C_RRM_MAX_RCV_DPCH_SIG_NUM*sizeof(STRU_RRM_NTR_DATA_INFO));


    g_u8RrmNeedSendSignal = FALSE;
    g_u32ResReqSigSeq = 0;
    memset(g_au8RESReqSeq, 0, (C_HL_MAX_NODE_NUM+1)*sizeof(u8));

    memset(&g_struRrmReqInfo, 0, sizeof(g_struRrmReqInfo));
    memset(&g_struRrmReqInfoConfirm, 0, sizeof(g_struRrmReqInfoConfirm));
    memset(&g_aastruResReqWaitingDelNode[0][0], 0, (C_HL_MAX_NODE_NUM+1)*(C_RRM_BO_PRI_MAX_NUM)*sizeof(STRU_WNC_BO_WAIT_DEL_INFO));

    /*初始化资源的外部模块*/
    if(C_SYS_OK != RRM_ResExtProcInit())
    {

        return C_SYS_ERR;
    }

    if(C_SYS_OK != RRM_ResNtrDataInit())
    {

        return C_SYS_ERR;
    }
	/*初始化业务资源规划*/
    RRM_InitDpchTableInfo();

    return C_SYS_OK;
}

/****************************************************************************
* 功    能:
* 修改历史：20250913        Create
*****************************************************************************/
void RRM_ParaInitOffline(void)
{
    u16 u16Loop = 0;
	u8  u8Loop = 0;

	memset(g_au32NtrRcvResRequestTTL, 0, (C_HL_MAX_NODE_NUM+1)*sizeof(u32));
    /*资源分配时用到的内存和指针*/
    memset(&g_struRrmResAvableList, 0, sizeof(g_struRrmResAvableList));
    /*释放掉链表的连接关系*/
    RRM_DlListDelNode(g_struRrmResAvableListAll.pstDirctOccupBlk);
    RRM_DlListDelNode(g_struRrmResAvableListAll.pstPreempBlk);
    RRM_DlListDelNode(g_struRrmResAvableListAll.pstPreempBlkTemp);

    memset(g_astruRrmNtrSndDataInfo, 0, C_RRM_MAX_NTR_SIG_NUM*sizeof(STRU_RRM_NTR_DATA_INFO));
    memset(g_astruRrmNtrRcvDataInfo, 0, C_RRM_MAX_RCV_NTR_SIG_NUM*sizeof(STRU_RRM_NTR_DATA_INFO));
    //memset(g_astruRrmDpchSndDataInfo, 0, C_RRM_MAX_DPCH_SIG_NUM*sizeof(STRU_RRM_NTR_DATA_INFO));
    //memset(g_astruRrmDpchRcvDataInfo, 0, C_RRM_MAX_RCV_DPCH_SIG_NUM*sizeof(STRU_RRM_NTR_DATA_INFO));

    g_u8RrmNeedSendSignal = FALSE;
    g_u32ResReqSigSeq = 0;
    memset(g_au8RESReqSeq, 0, (C_HL_MAX_NODE_NUM+1)*sizeof(u8));

    memset(&g_struRrmReqInfo, 0, sizeof(g_struRrmReqInfo));
    memset(&g_struRrmReqInfoConfirm, 0, sizeof(g_struRrmReqInfoConfirm));
    memset(&g_aastruResReqWaitingDelNode[0][0], 0, (C_HL_MAX_NODE_NUM+1)*(C_RRM_BO_PRI_MAX_NUM)*sizeof(STRU_WNC_BO_WAIT_DEL_INFO));

    /*延迟配置等响应参数*/
	#if 0
    for(u16Loop=0; u16Loop<C_WNC_DPCH_BLK_NUM; u16Loop++)
    {
        memset(&g_astruRrmDelayCfgDpchRspInfo[u16Loop], 0, sizeof(g_astruRrmDelayCfgDpchRspInfo[u16Loop]));

        g_astruRrmDelayCfgDpchRspInfo[u16Loop].u8SubNetFlag= 0;
        g_astruRrmDelayCfgDpchRspInfo[u16Loop].u16Index = u16Loop;
    }
    #endif
    /*资源的外部模块参数重置 */
    if(C_SYS_OK != RRM_ResExtProcInitOffline())
    {
        AOM_DebugInfo("RRM_ResExtProcInitOffline() Ret Err\n");
        return;
    }
    if(C_SYS_OK != RRM_ResNtrDataInitOffline())
    {
        AOM_DebugInfo("RRM_ResNtrDataInitOffline() Ret Err\n");
        return;
    }


    return;
}
/****************************************************************************
* 功    能: 每次脱网后都进来
* 修改历史：
* 20250911       Create
*****************************************************************************/
void RRM_NetOfflineProc()
{
    u8 u8Loop = 0;
    SYS_STATUS s32Ret = C_SYS_ERR;

    AOM_DebugInfo("RRM_NetOfflineProc(),RRM_GetSelfId():%d\n", g_u8MyNodeId);

    /*脱网后,清除本地的业务时隙表中的信息*/
    RRM_NetOfflineProcDpch();

    /*其它参数初始化*/
    RRM_ParaInitOffline();


    return;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 20250913       Create
*****************************************************************************/
void RRM_UpdateDpchOfflineNode(u16 u16OfflineNodeId)
{
    //u16 u16OfflineNodeId = 0;
    u16 u16ResNum = 0;
    u16 u16Loop = 0, u16ResLoop = 0, u16TsLocLoop = 0;
    STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;

    //g_au8OnlineNode[1] = TRUE;
	//g_au8OnlineNode[2] = TRUE;
	//g_au8OnlineNode[3] = TRUE;
	/*将u16OfflineNodeId节点占用的资源删除*/
	RRM_ReqNodeTimeout(u16OfflineNodeId);

    u16ResNum = g_struRrmDpchList.u16ResNum;

    for(u16Loop = 0; u16Loop < u16ResNum; u16Loop++)
    {
        pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16Loop];

        if(ENUM_SLOT_STATE_IDLE != pstruDpchInfo->enumSlotState)
        {
            #if 0
            u16OfflineNodeId = pstruDpchInfo->struResUserInfo.u16SrcId;
			
            if (TRUE == g_au8OnlineNode[u16OfflineNodeId])
            {
                continue;
			}
            #endif

            if(u16OfflineNodeId == pstruDpchInfo->struResUserInfo.u16SrcId)
            {
                AOM_DebugInfo("RRM_NTRidMaintainDpchBasedOnlineNode(), Node offline, u16ResIdx:%d, offlineOccupyNode:%d, selfid:%d\n", u16Loop, pstruDpchInfo->struResUserInfo.u16SrcId, g_u8MyNodeId);

                /*删除该资源块,需要信令通告*/

                RRM_DpchInfoInit(pstruDpchInfo);

            }


        }

    }


	/*备份资源表*/
    memcpy(&g_struRrmDpchListBak, &g_struRrmDpchList, sizeof(g_struRrmDpchListBak));

    return;
}
/****************************************************************************
* 功    能:
* 修改历史：20250909            Create
*****************************************************************************/
void RRM_SlotIntrptProcMain(void)
{
    static  u32  u32Count = 0;
//    u8 u8PttOnlineIdx = U8_INVALID;      
    static u32 u32Cnt = 0;
    
    u16 u8SubNetFlag = 0;
    u16 u16FrameNum = 0;
    u16 u16TimeSlotNum = 0;
	u16 u16SuperSfn = 0;
	u16 u16MicroTsn = 0;

	u16 u16NodeId = g_u8MyNodeId;

	//SP_GetSfnTsn(&u16SuperSfn,&u16FrameNum, &u16TimeSlotNum);

    if(u16TimeSlotNum == 13)
	{
	    //RRM_UpdateDpchOfflineNode();
	}
    /*更新接收其它节点发送信令的生存期*/
	if (u16TimeSlotNum == 5)
	{
        //RRM_MaintainRcvNodeSignalTTL();
	}
#if 1
    u32Cnt++;
    
    if(u32Cnt >= 10)
    {
        /*更新簇首节点维护的延迟删除节点*/
        RRM_NTRMaintainSelfDelayDelTTL(u32Cnt);
        u32Cnt = 0;
    }
#endif
   
    return;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250904       mod      保留
*****************************************************************************/
void RRM_ProcBoIndFromWnu(u8 *pu8Msg)
{
    u16  u16Loop = 0;
    u8   u8SubNetFlag = 0;
    u16  u16FrameNum = U16_INVALID, u16TimeSlotNum = U16_INVALID;
	static u16 u8EnterCount = 0;
	u8 u8NtrId = 0;


    STRU_WNUWNC_BO_IND *pstruBoInd = (STRU_WNUWNC_BO_IND *)pu8Msg;

	//打桩测试20250916
    u8EnterCount++;
    #if 0
	if (u8EnterCount < 4)
	{
		pstruBoInd->struWnuBoStat.u32TrafficNum = 0;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u16DstId = 1;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u8Pri = 3;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u32BufferLeft = 1500;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u32BufferTotal = 0;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[1].u16DstId = 3;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[1].u32BufferLeft = 1500;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[1].u32BufferTotal = 0;
	}
	else if (u8EnterCount < 1800)
	{
		pstruBoInd->struWnuBoStat.u32TrafficNum = 0;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u16DstId = 1;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u8Pri = 3;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u32BufferLeft = 600;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u32BufferTotal = 0;

	}
	else if (u8EnterCount < 2600)
	{
		pstruBoInd->struWnuBoStat.u32TrafficNum = 0;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u16DstId = 1;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u8Pri = 3;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u32BufferLeft = 2400;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u32BufferTotal = 0;

	}
	else
	{
		pstruBoInd->struWnuBoStat.u32TrafficNum = 0;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u16DstId = 1;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u8Pri = 3;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u32BufferLeft = 0;
		pstruBoInd->struWnuBoStat.astDstTrafficStat[0].u32BufferTotal = 0;

	}	
    #endif
	
    WNU_CountLeftTraffic(1);
    {
        AOM_DebugInfo("Rcv BO, u32TrafficNum:%d\n", g_WNU_BoStat.u32TrafficNum);      
    } 
	for (u16Loop=0; u16Loop<g_WNU_BoStat.u32TrafficNum; u16Loop++)
	{
        AOM_DebugInfo("Rcv BO,dst:%d-pri:%d, buffertotal:%d,bufferleft:%d, selfid:%d\n"\
            , g_WNU_BoStat.astDstTrafficStat[u16Loop].u16DstId, g_WNU_BoStat.astDstTrafficStat[u16Loop].u8Pri\
            , g_WNU_BoStat.astDstTrafficStat[u16Loop].u32BufferTotal, g_WNU_BoStat.astDstTrafficStat[u16Loop].u32BufferLeft, g_u8MyNodeId);      

	}
	if (0 == g_WNU_BoStat.u32TrafficNum)
	{
	    WNC_GetNtrNodeInfo(&u8NtrId);
	    if(u8NtrId == g_u8MyNodeId)//簇首节点单独处理
	    {
            RRM_NtrUpdateReqInfoDelAllSelfRes();
	    }
	    else
	    {
		    if (0 != g_struRrmReqInfoConfirm.u16Counter)
		    {
		        AOM_DebugInfo( "ReqInfo counter is 0,ReqInfoConfirm.u16Counter=%d\n",g_struRrmReqInfoConfirm.u16Counter);

		        g_struRrmReqInfo.u16Counter = g_struRrmReqInfoConfirm.u16Counter;

				for(u16Loop=0; u16Loop<g_struRrmReqInfo.u16Counter; u16Loop++)
				{
		            g_struRrmReqInfo.astruAllocInfo[u16Loop].u16TsNum = 0;
					g_struRrmReqInfo.astruAllocInfo[u16Loop].u16DpchNum = 0;
					g_struRrmReqInfo.astruAllocInfo[u16Loop].u16DstId = g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop].u16DstId;
					g_struRrmReqInfo.astruAllocInfo[u16Loop].u8Pri = g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop].u8Pri;
					g_struRrmReqInfo.astruAllocInfo[u16Loop].u8SpeedLevel = g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop].u8SpeedLevel;

				}
				g_u8RrmNeedSendSignal = TRUE;
		    }
			else
			{
                g_struRrmReqInfo.u16Counter = 0;
			}
	    }	

        return;
	}
    else if(g_WNU_BoStat.u32TrafficNum > C_WNUWNC_BO_STAT_NODE_NUM)
    {
        g_WNU_BoStat.u32TrafficNum = C_WNUWNC_BO_STAT_NODE_NUM; 
    }	

    /*收到BO后，先原封不动的保存，如果原来已经有bo则直接覆盖*/
    memcpy(&(g_struWncRrmExtProcGlobalPara.struBoInfo.struBoInd), &g_WNU_BoStat, sizeof(STRU_WNU_BO_STAT));
    g_struWncRrmExtProcGlobalPara.struBoInfo.bBoValid = TRUE;/*没有用到*/

    /*收到BO后,需要判断是否要新发送一次申请信令*/
    RRM_ResExtUpdateSendSignalFlagBo(g_struWncRrmExtProcGlobalPara.struBoInfo.struBoInd, 0);

    return;
}
/****************************************************************************
* 功    能:
* 修改历史：
*001  20250829     ljsh     Create
*****************************************************************************/
s32 RRM_TxResSignalProc(u8 u8PchType)
{
    if (ENUM_PCH_TYPE_PREDPCH == u8PchType)
    {
	    /*资源请求消息组包*/
	    RRM_TxProcResReqestSig(u8PchType);
    }
	else if (ENUM_PCH_TYPE_NTRPCH == u8PchType)
	{
		/*资源确认消息组包*/
		RRM_TxProcResRsponseSig(u8PchType);

	}
	else if (ENUM_PCH_TYPE_CLUSTER_CTRL_2 == u8PchType)
	{
		/*簇间资源通告消息发送*/
		RRM_Cluster_TxResNtySignal();

	}

    return C_SYS_OK;

}


/****************************************************************************
* 功    能:
* 修改历史：
*001  20250829          Create
*****************************************************************************/
void RRM_RxResSignalPro(u8 *pu8Data)
{
    u8 u8Idx = 0;
    u16 u16DecodeBitNum = 0;
    u32 u32BitStringValue = 0;
    u16 u16Temp = 0;
    u8 u8ProcIdx = 0;
    u8 u8SubNetFlag;
    u8 u8SrcId;
    u16 u16Len;
	u16 u16DataLen = 0;
    u8 u8NetId;
    u8 u8Type = 0;
    SYS_BOOL bProcSig = FALSE;
    u8  u8NtrId = U8_INVALID, u8NtrMaxHops = U8_INVALID;
	s16 s16SNR = -100;

	if (C_SYS_NULL == pu8Data)
	{
        return;
	}

    //memset(&g_astruRrmDpchRcvDataInfo[0], 0, C_RRM_MAX_RCV_DPCH_SIG_NUM*sizeof(STRU_RRM_NTR_DATA_INFO));

	u8SrcId = pu8Data[0];
	u8Type = (pu8Data[1]>>6);

	if (0 == u8Type)     //资源请求消息处理
	{
        RRM_ResReqestSigRcv(u8SrcId,&pu8Data[1], u16DataLen);
	}
	else if (1 == u8Type)    //资源确认消息处理
	{
        RRM_ResRsponseSigRcv(u8SrcId,&pu8Data[1], u16DataLen);
	}
	else if (2 == u8Type)    //普通节点资源响应消息处理
	{
        RRM_NoNtrNodeResRspSigRcv(u8SrcId,&pu8Data[1], u16DataLen);
	}
	else if (3 == u8Type)    //簇间资源通告消息处理
	{
        RRM_Cluster_ResSignalRcv(u8SrcId,pu8Data, u16DataLen,s16SNR);
	}


    return;
}

/****************************************************************************
* 功    能: 无线资源管理模块的消息入口函数
* 修改历史：
* 001   20250829    ljsh    Create
*****************************************************************************/
s32 RRM_MsgProcMain(u16 u16MsgType,u8 u8PchType,void *pvInMsg)
{

    switch (u16MsgType)
    {
        //时隙脉冲
        case O_PLWNC_SLOT_IND:
        {
            RRM_SlotIntrptProcMain();
            break;
        }
		//网络层用户面上报业务量统计的处理，目前是PL上报业务量信息
        case O_WNUWNC_BO_IND:
        {
            /*数据业务量统计信息*/
            RRM_ProcBoIndFromWnu((u8 *)pvInMsg);
            break;
        }
        //普通节点在预占时隙发送资源请求消息，簇首节点在簇首专用时隙发送资源确认消息
        case O_RRMMAC_RES_SIGNAL_IND:
        {
            RRM_TxResSignalProc(u8PchType);
            break;
        }
		//处理收到的资源请求消息或资源确认消息
        case O_MACRRM_RES_SIGNAL_IND:
        {
            RRM_RxResSignalPro((u8 *)pvInMsg);
            break;
        }

        default:
        {

            break;
        }
    }

    return C_SYS_OK;
}


/****************************************************************************
* 功    能: 无线资源管理模块的主函数
* 修改历史：
* 001   20250829    ljsh    Create
*****************************************************************************/
void RRM_TxMain(u16 u16tsn)
{
    u16 u16MsgType = U16_INVALID;
	void *pvInMsg = NULL;
	u8 u8PchType = U8_INVALID;


	if (g_u16NtrTxResSlot == u16tsn)
	{
        u16MsgType = O_RRMMAC_RES_SIGNAL_IND;
		u8PchType = ENUM_PCH_TYPE_NTRPCH;
		g_u32RrmTxProc1++;
	}
	else if (g_u16CommonNodeTxResSlot == u16tsn)
	{
        u16MsgType = O_RRMMAC_RES_SIGNAL_IND;
		u8PchType = ENUM_PCH_TYPE_PREDPCH;
		g_u32RrmTxProc2++;
	}

	RRM_MsgProcMain(u16MsgType,u8PchType,pvInMsg);
	u16MsgType = U16_INVALID;//消息处理完后消息类型置为无效
    memset(&g_SendMsg.data[0],0,80);
    memcpy(&g_SendMsg.data[0],&g_struWncMacData.au8Data[0],g_struWncMacData.u16Datalen);
    return;
}
void RRM_PeriodProc(u16 u16tsn)
{
    u16 u16MsgType = U16_INVALID;
	void *pvInMsg = NULL;
	u8 au8msg[100] = {0};
	u8 u8PchType = U8_INVALID;
	u8 u8NtrId = 0;
	u16 u16BoProcSlot = 0;	

	
	u16MsgType = O_PLWNC_SLOT_IND;
	RRM_MsgProcMain(u16MsgType,u8PchType,pvInMsg);
	u16MsgType = U16_INVALID;
	
	WNC_GetNtrNodeInfo(&u8NtrId);
	if(u8NtrId == g_u8MyNodeId)
	{
		u16BoProcSlot = (g_u16NtrTxResSlot+200-4)%200;
	}	
	else
	{
		u16BoProcSlot = (g_u16CommonNodeTxResSlot+200-4)%200;
	}
	if (u16BoProcSlot == u16tsn)
	{
		u16MsgType = O_WNUWNC_BO_IND;
		pvInMsg = au8msg;
	}
						
	
	RRM_MsgProcMain(u16MsgType,u8PchType,pvInMsg);
	u16MsgType = U16_INVALID;//消息处理完后消息类型置为无效

	
    if (118 == u16tsn)
    {
        WNU_ProcSlotInd();
    }
    return;
}

void RRM_ReturnPara(u32 u16tsn,u8 *pu8Frametype,u8 *pu8RxTxFlag,u8 *pu8speedlev,u8 *pu8OccupyId)
{
    u8 u8NtrId = 0;
	STRU_MAC_TS_INFO *pstruMacTsInfo = NULL;
	u8 u8index = 0;
	u8 u8CommonResFlag = 0;

#if 1
	if ((165 == u16tsn)||(166 == u16tsn)||(167 == u16tsn))
	{
        *pu8Frametype = 99;
		*pu8RxTxFlag = 3;
		*pu8speedlev = RATE_300K;
		*pu8OccupyId = U8_INVALID;		
		return;
	}
    WNC_GetNtrNodeInfo(&u8NtrId);
    for (u8index=0;u8index<6;u8index++)
    {
        if ((u16tsn == g_au16CommonNodeTxResSlot[u8index])&&((g_u8MyNodeId == g_au16OnlineNodeId[u8index])||(u8NtrId == g_u8MyNodeId)))
        {
            u8CommonResFlag = 1;
			break;
		}
	}

	if (g_u16NtrTxResSlot == u16tsn) //簇首节点发确认消息
	{
	    g_u32EnterNtrSlot++;
		//WNC_GetNtrNodeInfo(&u8NtrId);
		if(u8NtrId == g_u8MyNodeId)
		{
		    *pu8Frametype = 50;
			*pu8RxTxFlag = 1;
            *pu8speedlev = RATE_300K;
			*pu8OccupyId = u8NtrId; 
		}
		else
		{
			*pu8Frametype = 99;
			*pu8RxTxFlag = 2;
			*pu8speedlev = RATE_300K;
			*pu8OccupyId = u8NtrId;
		}
		g_au8SlotDataType[u16tsn]=0;
		return;
	}
	//else if (g_u16CommonNodeTxResSlot == u16tsn)
	else if (1 == u8CommonResFlag)
	{
	    *pu8Frametype = 50;
		*pu8RxTxFlag = 1;
		*pu8speedlev = RATE_300K;
		*pu8OccupyId = g_au16OnlineNodeId[u8index];
		
		//WNC_GetNtrNodeInfo(&u8NtrId);
		if(u8NtrId == g_u8MyNodeId)//簇首节点不发资源请求
		{
			*pu8Frametype = 99;
			*pu8RxTxFlag = 2;
            *pu8speedlev = RATE_300K;
			*pu8OccupyId = g_au16OnlineNodeId[u8index];

		}
		else
		{
		    g_u16CommonNodeTxResSlot = u16tsn;
			if ((FALSE == g_u8RrmNeedSendSignal)&&(FALSE == g_u8RrmNeedSendRspSignal))
			{
	            *pu8Frametype = 99;
				*pu8RxTxFlag = 0;
				*pu8speedlev = RATE_300K;
				*pu8OccupyId = U8_INVALID;
			}
		}
		g_au8SlotDataType[u16tsn]=0;//控制帧
        return;
	}

#endif
	g_au8SlotDataType[u16tsn]=1;//数据帧
	
	pstruMacTsInfo = Mac_SlotManage_GetSlotInfo((u16)u16tsn);
	if (NULL == pstruMacTsInfo)
	{
		*pu8Frametype = 99;
		*pu8RxTxFlag = 0;        
		return;
	}
	//*pu8speedlev = g_u8SpeedLevel;
	*pu8speedlev = pstruMacTsInfo->u8Speedlevel;
	*pu8OccupyId = pstruMacTsInfo->u8OccupyId;
    
	{
		switch (pstruMacTsInfo->u8ServiceDirection)
		{
			case 2:
			    *pu8Frametype = 99;
                *pu8RxTxFlag = 2;
			    if (1 == g_u8TestFlag)
			    {
                    if ((u16tsn<=120)&&(u16tsn<=g_u8SlotEnd))
                    {

					}
					else
					{
			            //*pu8Frametype = 99;
                        //*pu8RxTxFlag = 0;                        
					}
				}
				break;
			case 1:
				//数据帧组帧
                #if 0
			    if (0 == WNU_GetBufferNum())
			    {
					*pu8Frametype = 99;
					*pu8RxTxFlag = 0;
				}
				else
				{

                    if ((0 != g_u8slotdelay) || (0 != g_u8slotdelay1))
                    {
 					    *pu8Frametype = 99;
					    *pu8RxTxFlag = 0;
                    }
                    else
                    {
 					    *pu8Frametype = 51;
					    *pu8RxTxFlag = 1;
                        g_u32TxSlotNum++;
                    }

				}
				#endif
                if ((1 == pstruMacTsInfo->u8PttFlag)&&(0 != g_u8slotdelay1))
                {
					*pu8Frametype = 99;
					*pu8RxTxFlag = 0;

				}
				else
				{
					*pu8Frametype = 51;
					*pu8RxTxFlag = 1;
					g_u32TxSlotNum++;

				}
			    if (1 == g_u8TestFlag)
			    {
                    if ((u16tsn<=120)&&(u16tsn<=g_u8SlotEnd))
                    {

					}
					else
					{
			            //*pu8Frametype = 99;
                        //*pu8RxTxFlag = 0;                        
					}
				}				
				break;
	        default:
			    *pu8Frametype = 99;
                *pu8RxTxFlag = 0;
	            break;
		}

	}


    return;
}

/**************************** 源文件结束 *******************************/
