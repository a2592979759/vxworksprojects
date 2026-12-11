/*******************************************************************************
                    
********************************************************************************
* 文件名称: wnc_rrm_data_proc.c   
********************************************************************************
* 功    能: 实现分组数据业务的申请/删除、配置和维护等过程
* 说    明:      
*******************************************************************************/

/*************************** 包含文件声明 ******************************/
#include "wnc_rrm.h"


/*********************** 全局变量定义/初始化 ************************/
#define _FILE_ ("wnc_rrm_data_proc.c")

/***************************************************************************************/
u16 g_u16RrmNodeId = 0;
u8 g_u8ResRequestDstIdIsSelfFlag = 0;
STRU_WNCMAC_DATA g_struWncMacData = {0};
s16 g_s16MinSINR = 0;
u8 g_au8NoNtrNodeRspInfo[C_WNC_DPCH_BLK_NUM] = {0};
u8 g_u8RrmNeedSendRspSignal = FALSE;
u8 g_u8PttWayNum = 0;
u16 g_u16RrmPttSrcId = 0;
u16 g_u16RrmPttDstId = 0;
u8 g_u8UseSpeedLev = RATE_300K;
u8 g_u8RRM_WaitNodeProcDpch = 0;
u8 g_u8RRM_BoProc = 0;
//u16 g_au16PttFixResArray1[C_RRM_PTT_SLOT_BLK_NUM_1] = {0,1,2,8,9,10,16,17,18,24,25,26};
//u16 g_au16PttFixResArray2[C_RRM_PTT_SLOT_BLK_NUM_2] = {0,1,8,9,16,17,24,25};
u16 g_au16PttFixResArray1[C_RRM_PTT_SLOT_BLK_NUM_1] = {0,1,8,9,16,17,24,25};
u16 g_au16PttFixResArray2[C_RRM_PTT_SLOT_BLK_NUM_2] = {0,8,16,24};


u16 g_u16FlyTsn = U16_INVALID;
u32 g_u32RrmTxReqestInNum = 0;
u32 g_u32RrmTxReqestOutNum = 0;
u32 g_u32RrmTxCommonRspNum = 0;
u32 g_u32RrmTxNtrRspInNum = 0;
u32 g_u32RrmTxNtrRspOutNum = 0;
u32 g_u32RrmReqestRcvNum = 0;
u32 g_u32RrmNtrRspRcvNum = 0;
u32 g_u32RrmCommonRspRcvNum = 0;
u32 g_u32ResRspLenTooLong = 0;

extern STRU_RRM_DPCH_INFO_LIST g_struRrmDpchInfoListBak[C_RRM_SUBNET_LEVEL_NUM];
extern STRU_RRM_DPCH_INFO_LIST g_struRrmDpchInfoList[C_RRM_SUBNET_LEVEL_NUM];
extern STRU_RRM_DELAY_CFG_MAC g_astruRrmDelayCfgMac[C_RRM_PCH_DYN_CFG_NUM][C_RRM_SUBNET_LEVEL_NUM];
extern STRU_RRM_DELAY_CFG_BLK_RSP_INFO   g_astruRrmDelayCfgDpchRspInfo[1];
extern STRU_RRM_PREEMP_SELF_BLK_RECORD g_stPreempSelfBlkRecord;
extern u8 g_u8WaitConfirmFlag;

/************************** 局部函数原型声明 *************************/
extern u16 RRM_GetSelfId();
extern SYS_BOOL RRM_IsNtrNode(void);
extern void RRM_ResExtListChange2Zero(DTSS_DLLIST_T *pstruList);
extern void RRM_ResExtListMerge2Tail(DTSS_DLLIST_T * pstruDstList, DTSS_DLLIST_T * pstruSrcList);

extern void RRM_DpchInfoInit(STRU_RRM_DPCH_INFO *pstruDpchInfo);
extern u16 RRM_GetOnlineNodeTTL(u16 u16SkipTTL, u16 u16AirTsn, s8 s8IsNtrNode, u8 *pu8OutFlag);
extern void WNC_GetNtrNodeInfo(u8 *pu8NtrNodeId);
//extern u8 WNC_RouteMaxSkip(u16 u16DstId, u8 *pu8MaxSkipDstId);//后续路由提供
extern s32 RRM_SndMsg2MacSigPdu(u8 u8PchType, u8 u8SubNetFlag, void *pvPduChar, u16 u16Len);
extern u16  WNC_FindDstRouteSkip(u16 u16DstIdMsg, u8 u8SubNetId);
extern u16 RRM_GetDpchNum(void);
extern STRU_RRM_DPCH_INFO *RRM_GetDpchInfo(u16 u16ResIdx);
extern void RRM_NtrCreateNewListProcNode(DTSS_DLLIST_T * pstruList, DTSS_DLLIST_T * pstruTempList);
extern void RRM_NtrCreateBusyListDataResult(STRU_RRM_NTR_DATA_NODE_INFO * pstruReqInfo, s32 s32Result,
                             STRU_RRM_NTR_DATA_NODE * pstruInNode, DTSS_DLLIST_T *pstruList);
extern void RRM_NtrInfoRestore();

extern void RRM_ResExtProcResResult(WNC_RRM_PROC_RES_REQ_INFO * pstruReqInfo, s32 s32Result,
                             STRU_WNC_RRM_EXT_PROC_REQ_NODE * pstruInNode);
extern WNC_RRM_PROC_RES_REQ_INFO *RRM_ResExtSendResNtfGetResReqNode(u8 u8SubNetFlag, STRU_WNC_RRM_EXT_PROC_REQ_NODE ** pstruOutNode);



/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20220527     Create  
*****************************************************************************/
void RRM_ResRspSigDecode(u32 *pu32InBuf, u8 *pu8Msg)
{
    STRU_RRM_NTR_ALLOC_CONF   *pstruSigInfo = C_SYS_NULL;
    u16                     u16NofBit = 0;/*已经解码的bit个数*/
    u32                     u32BitStringValue;/*bit串，有效bit放在最低位，即最右位*/ 
	u16                     u16Loop = 0;
	u16                     u16DpchNum = 0;
	
    pstruSigInfo = (STRU_RRM_NTR_ALLOC_CONF *)pu8Msg;

    u16DpchNum = RRM_GetDpchNum();

    for(u16Loop=0; u16Loop<u16DpchNum; u16Loop++)
    {
        HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 1);
        pstruSigInfo->astruDpchInfo[u16Loop].u8State = (u8)u32BitStringValue;

        if(C_RRM_ENCODE_DPCH_IDLE != pstruSigInfo->astruDpchInfo[u16Loop].u8State)
        {
            HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 6);
            pstruSigInfo->astruDpchInfo[u16Loop].u16SrcId = (u16)u32BitStringValue;

            HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 2);
            u32BitStringValue++;
            pstruSigInfo->astruDpchInfo[u16Loop].u8Pri = (u8)u32BitStringValue;
            
            HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 1); 
            if(0 == u32BitStringValue)
            {
                pstruSigInfo->astruDpchInfo[u16Loop].u16DstId = C_HL_NBR_BRDCST_ADDR;
            }
            else
            {
                HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 6);
                pstruSigInfo->astruDpchInfo[u16Loop].u16DstId = (u16)u32BitStringValue;
            }
        }
    }
    
    /*取整字节*/
    u16NofBit = u16NofBit + 8 - u16NofBit % 8;

    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250909   Create   
*****************************************************************************/
void RRM_UpdateResConfirmNodeInfo(STRU_RRM_DPCH_INFO *pstruDpchInfo, STRU_RRM_ALLOC_INFO_LIST *pstruRrmReqInfoConfirm)
{
    u16 u16LoopCnt = 0;

	if (NULL == pstruDpchInfo)
	{
        return;
	}

    if((ENUM_SLOT_STATE_BUSY == pstruDpchInfo->enumSlotState) && (g_u8MyNodeId == pstruDpchInfo->u16OccupyNodeId))
    {
        for(u16LoopCnt=0; u16LoopCnt<pstruRrmReqInfoConfirm->u16Counter; u16LoopCnt++)
        {
            if((pstruRrmReqInfoConfirm->astruAllocInfo[u16LoopCnt].u16DstId == pstruDpchInfo->struResUserInfo.u16DstId) \
                && (pstruRrmReqInfoConfirm->astruAllocInfo[u16LoopCnt].u8Pri == pstruDpchInfo->struResUserInfo.u8ServPri))
            {
                pstruRrmReqInfoConfirm->astruAllocInfo[u16LoopCnt].u16DpchNum++;
                pstruRrmReqInfoConfirm->astruAllocInfo[u16LoopCnt].u16TsNum += pstruDpchInfo->u16TsNum;
                break;
            }
        }
        if(u16LoopCnt == pstruRrmReqInfoConfirm->u16Counter)
        {
            if(u16LoopCnt < 2*C_RRM_MAX_ALLOC_NUM)  
            {
                pstruRrmReqInfoConfirm->astruAllocInfo[u16LoopCnt].u16DstId = pstruDpchInfo->struResUserInfo.u16DstId;
                pstruRrmReqInfoConfirm->astruAllocInfo[u16LoopCnt].u8Pri = pstruDpchInfo->struResUserInfo.u8ServPri; 
				pstruRrmReqInfoConfirm->astruAllocInfo[u16LoopCnt].u8SpeedLevel = pstruDpchInfo->struResUserInfo.u8SpeedLevel;
                pstruRrmReqInfoConfirm->astruAllocInfo[u16LoopCnt].u16DpchNum++;
                pstruRrmReqInfoConfirm->astruAllocInfo[u16LoopCnt].u16TsNum = pstruDpchInfo->u16TsNum;
                pstruRrmReqInfoConfirm->u16Counter++;
            }
            else
            {
    
                AOM_DebugInfo("RRM_UpdateBusyBoList(), overflow\n");               
            }
        }               
    }

    
    return;
}


/****************************************************************************
* 功    能:  用于查询某一个节点持有的资源数目.节点收到资源确认消息后,会自动更新本地业务时隙表
* 修改历史：
* 001   20250905       mod      保留  
*****************************************************************************/
void RRM_GetSlotNum(void *pstReqInfo, u16 * pu16TsNum, u16 * pu16BlkNum, u8 u8IsNtrNode) 
{
    u16  u16TsNum = 0, u16BlkNum = 0;
    u16  u16Loop = 0;
    STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;

    STRU_RRM_NTR_DATA_NODE_INFO *pstruNtrReqInfo = C_SYS_NULL;
    WNC_RRM_PROC_RES_REQ_INFO   *pstruReq = C_SYS_NULL;


    if(1 == u8IsNtrNode)
    {
        pstruNtrReqInfo = (STRU_RRM_NTR_DATA_NODE_INFO *)pstReqInfo;
        
        for(u16Loop = 0; u16Loop < g_struRrmDpchList.u16ResNum; u16Loop++)
        {
            pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16Loop];
            
            if((ENUM_SLOT_STATE_BUSY == pstruDpchInfo->enumSlotState) && (pstruNtrReqInfo->u8SrcId == pstruDpchInfo->struResUserInfo.u16SrcId) \
                && (pstruNtrReqInfo->u8DstId == pstruDpchInfo->struResUserInfo.u16DstId) && (pstruNtrReqInfo->u8Pri == pstruDpchInfo->struResUserInfo.u8ServPri))
            {
                u16TsNum += pstruDpchInfo->u16TsNum;
                u16BlkNum++;
				if ((1 == g_u8RRM_WaitNodeProcDpch)&&(g_u8UseSpeedLev != pstruDpchInfo->struResUserInfo.u8SpeedLevel))
				{
				    pstruDpchInfo->struResUserInfo.u8SpeedLevel = g_u8UseSpeedLev;
					if (g_u8MyNodeId == pstruDpchInfo->struResUserInfo.u16SrcId)
					{
                        pstruDpchInfo->struResUserInfo.u8IsDelay = 1;
					}
				}
            }
        }

        *pu16TsNum = u16TsNum;
        *pu16BlkNum = u16BlkNum;   
        return;
    }
    else
    {
        pstruReq = (WNC_RRM_PROC_RES_REQ_INFO *)pstReqInfo;
        
        for(u16Loop = 0; u16Loop < g_struRrmDpchList.u16ResNum; u16Loop++)
        {
            pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16Loop];
            
            if((ENUM_SLOT_STATE_BUSY == pstruDpchInfo->enumSlotState) && (g_u8MyNodeId == pstruDpchInfo->struResUserInfo.u16SrcId) \
                && (pstruReq->u16DstId == pstruDpchInfo->struResUserInfo.u16DstId) && (pstruReq->u8Pri == (u8)pstruDpchInfo->struResUserInfo.u8ServPri))
            {
                u16TsNum += pstruDpchInfo->u16TsNum;
                u16BlkNum++;
				if ((1 == g_u8RRM_BoProc)&&(g_u8SpeedLevel != pstruDpchInfo->struResUserInfo.u8SpeedLevel))
				{				    
                    pstruDpchInfo->struResUserInfo.u8IsDelay = 1;

				}				
            }
        }
    
        *pu16TsNum = u16TsNum;
        *pu16BlkNum = u16BlkNum;   

        return;
    }
    
}

/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250912       Create  
*****************************************************************************/
void RRM_ResDelProcDpch(STRU_RRM_RES_DEL_PARA struDelPara, u16 *pu16DelTsNumAct)
{
    u8  u8ExistFlag = 0;
    u16 u16Loop = 0;
    u16 u16TsNumDelCnt = 0;
    STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;  
	STRU_RRM_DPCH_INFO *pstruDpchInfoBak = C_SYS_NULL;

    for(u16Loop = 0; u16Loop < g_struRrmDpchList.u16ResNum; u16Loop++)
    {
        pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16Loop];
		//pstruDpchInfoBak = &g_struRrmDpchListBak.astruDpchInfo[u16Loop];

        //if(3 == pstruDpchInfo->u16RowSeqNum)
        //    continue;
        
        if((ENUM_SLOT_STATE_BUSY == pstruDpchInfo->enumSlotState) && (struDelPara.u16SrcId == pstruDpchInfo->struResUserInfo.u16SrcId) \
            && (struDelPara.u16DstId == pstruDpchInfo->struResUserInfo.u16DstId) && (struDelPara.u8Pri == pstruDpchInfo->struResUserInfo.u8ServPri))
        {
            if((u16TsNumDelCnt+pstruDpchInfo->u16TsNum)>struDelPara.u16DelTsNum)
            {
                u8ExistFlag = 1;
                break;
            }
            /*主资源表需要删除资源,备份资源表暂时不删除*/
              
            /*不是簇首节点占用时，需要先把资源块状态置为待删除，等收到资源响应消息后再置为空闲*/
			if (g_u8MyNodeId != pstruDpchInfo->struResUserInfo.u16SrcId)
			{
                pstruDpchInfo->enumSlotState = ENUM_SLOT_STATE_WAITING_DEL;
			}
			else
			{
                RRM_DpchInfoInit(pstruDpchInfo);
			}
            //RRM_DpchInfoInit(pstruDpchInfoBak);

            u16TsNumDelCnt += pstruDpchInfo->u16TsNum;
                        
        }
    }
 #if 0
    if(1 == u8ExistFlag)
        return;
    
    for(u16Loop = 0; u16Loop < g_struRrmDpchList.u16ResNum; u16Loop++)
    {
        pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16Loop];
        if(3 != pstruDpchInfo->u16RowSeqNum)
            continue;      
        
        if((ENUM_SLOT_STATE_BUSY == pstruDpchInfo->enumSlotState) && (struDelPara.u16SrcId == pstruDpchInfo->struResUserInfo.u16SrcId) \
            && (struDelPara.u16DstId == pstruDpchInfo->struResUserInfo.u16DstId) && (struDelPara.u8Pri == pstruDpchInfo->struResUserInfo.u8ServPri))
        {
            if((u16TsNumDelCnt+pstruDpchInfo->u16TsNum)>struDelPara.u16DelTsNum)
            {
                break;
            }
            /*删除该资源块,需要信令通告,并配置到MAC*/
            /*该资源块处于延迟删除状态*/
            memcpy(&pstruDpchInfo->struResUserInfoBak, &pstruDpchInfo->struResUserInfo, sizeof(pstruDpchInfo->struResUserInfo));
            RRM_DpchInfoInit(pstruDpchInfo);
            pstruDpchInfo->enumSlotState = ENUM_SLOT_STATE_IDLE;              
            pstruDpchInfo->u8IsWaitingIdle = TRUE;

            u16TsNumDelCnt += pstruDpchInfo->u16TsNum;            
            
        }
    }
#endif
    return;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250911      Create
*****************************************************************************/
void RRM_TempAllocDlListInit(void)
{
    DTSS_DLLIST_T *pstDlList = C_SYS_NULL;
    u8 u8Loop = 0;    
    
    pstDlList = g_struRrmResAvableListAll.pstDirctOccupBlk;
    pstDlList->pstHead = C_SYS_NULL;
    pstDlList->pstTail = C_SYS_NULL;
    pstDlList->u32Count = 0;
    
    pstDlList = g_struRrmResAvableListAll.pstPreempBlk;
    pstDlList->pstHead = C_SYS_NULL;
    pstDlList->pstTail = C_SYS_NULL;
    pstDlList->u32Count = 0;
    pstDlList = g_struRrmResAvableListAll.pstPreempBlkTemp;
    pstDlList->pstHead = C_SYS_NULL;
    pstDlList->pstTail = C_SYS_NULL;
    pstDlList->u32Count = 0;    
    

        
    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250915      Create   
*****************************************************************************/
void RRM_ReqNodeTimeout(u16 u16NodeId)
{
    u16 u16Loop = 0; 
    DTSS_DLLIST_T *pstruBusyList = C_SYS_NULL;
    STRU_RRM_NTR_DATA_NODE_INFO *pstruNtrDataInfo = C_SYS_NULL;
    u16 u16TsNum = 0, u16BlkNum = 0;
    STRU_RRM_NTR_DATA_NODE *pstruNode,*pstruNodeTemp = C_SYS_NULL;

    pstruBusyList = g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList;
    pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_head(pstruBusyList);
    while(pstruNode != C_SYS_NULL)
    {  
        pstruNtrDataInfo = &pstruNode->struNtrDataInfo;    
        if(pstruNtrDataInfo->u8SrcId == u16NodeId)
        {
            AOM_DebugInfo("RRM_ReqNodeTimeout(),rcv reqsinal timerout, clear reqnode, timeroutNode:%d, selfid:%d\n", u16NodeId, g_u8MyNodeId);         
            pstruNtrDataInfo->u16ReqDpchNum = 0;
            pstruNtrDataInfo->u16ReqSlotNum = 0;

			pstruNodeTemp = pstruNode;

            dtss_dllist_delet(pstruBusyList, (DTSS_DLLIST_NODE_T *) pstruNode);   
			RRM_NtrFreeNodeInfo(&(pstruNodeTemp->struNtrDataInfo));
        }

        pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruNode);

    }

    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250915     Create
*****************************************************************************/
void RRM_MaintainRcvNodeSignalTTL(void)
{
    u16  u16Loop = 0;

    for(u16Loop=1; u16Loop<(C_HL_MAX_NODE_NUM+1); u16Loop++)
    {
        if(g_au32NtrRcvResRequestTTL[u16Loop]>0)
        {
           g_au32NtrRcvResRequestTTL[u16Loop]--; 

           if(0 == g_au32NtrRcvResRequestTTL[u16Loop])
           {
               if(g_u8MyNodeId == u16Loop)
               {
                   AOM_DebugInfo("RRM_MaintainRcvNodeSignalTTL(), Check ERR, ProcId:%d, SelfId:%d\n", u16Loop, g_u8MyNodeId);                
                   continue;
               }
               AOM_DebugInfo("RRM_MaintainRcvNodeSignalTTL(),rcv reqsinal timerout, timeroutNode:%d, selfid:%d\n", u16Loop, g_u8MyNodeId);                
               /*将u16Loop节点占用的资源删除*/
               RRM_ReqNodeTimeout(u16Loop);
           }
        }
    }
    
    return;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250915      Create
*****************************************************************************/
SYS_BOOL RRM_IsSelfToOccupOther(STRU_RRM_NTR_DATA_NODE_INFO *pstWaitServNd, STRU_RRM_RES_USER_INFO *pstResUserInfo)
{
    STRU_RRM_DPCH_INFO *pstDpchInfo = C_SYS_NULL;
    SYS_BOOL bOccupySelf = FALSE;
    ENUM_HL_SERVICE_PRI enumPriLocal = ENUM_HL_SERVICE_PRI_INVALID;
    u8 u8PriPttNodeLocal = 0;     

    enumPriLocal =  pstResUserInfo->u8ServPri;   
     
    if(pstWaitServNd->u8Pri < (u8)enumPriLocal)
    {
        bOccupySelf = TRUE;  
    }
    else if(pstWaitServNd->u8Pri == (u8)enumPriLocal)
    {
        if(pstWaitServNd->u8SrcId < pstResUserInfo->u16SrcId)
            bOccupySelf = TRUE;
    }

    return bOccupySelf;
}
/****************************************************************************
* 功    能: 找到并存储可直接占用资源块和可抢占占用资源块
* 修改历史：
* 001   20250912      Create
*****************************************************************************/
s32 RRM_InsertNode2ResAvableList(u16 u16ResIdx, u8 u8OccupFlag, u8 u8SubNetFlag)
{
    DTSS_DLLIST_NODE_T *pstNewNode = C_SYS_NULL;
    SYS_STATUS s32Ret = C_SYS_OK;
    u32 u32I = 0;
    u32 u32J = 0, u32K = 0;
    STRU_RRM_RES_AVABLE_INFO_NODE *pstResAvableInfoNode = C_SYS_NULL;
    STRU_RRM_RES_AVABLE_INFO_NODE *pstNewNodeInfo = C_SYS_NULL;
    DTSS_DLLIST_T *pstDlList = C_SYS_NULL;

    if(u8OccupFlag == 0)/* 顺序加入直接占用链表*/
    {
        pstNewNode = &g_struRrmResAvableList.astDirctOccupBlk[u16ResIdx].struDlNode; /*要添加的节点*/

        if(C_SYS_OK != dtss_dllist_addtotail(g_struRrmResAvableListAll.pstDirctOccupBlk, pstNewNode))
        {
            //ALARM(ALARM_ID_WNC_RRM_LIST_CALL_FAIL, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
            return C_SYS_ERR;
        }
        
        return C_SYS_OK;
    }
#if 0	
    else if (u8OccupFlag == 1)/*优先级高低- 建链非建链- 顺序加入可抢占占用链表*/
    {
        pstNewNode = &g_struRrmResAvableList.astPreempBlk[u16ResIdx].struDlNode;      /*要添加的节点*/
        pstNewNodeInfo = (STRU_RRM_RES_AVABLE_INFO_NODE *)pstNewNode;                 /*要添加的节点信息*/
        pstDlList = g_struRrmResAvableListAll.pstPreempBlk;                           /*链表*/
    }
    else
    {
        pstNewNode = &g_struRrmResAvableList.astPreempBlk[u16ResIdx].struDlNode;       /*要添加的节点*/
        pstNewNodeInfo = (STRU_RRM_RES_AVABLE_INFO_NODE *)pstNewNode;                  /*要添加的节点信息*/
        pstDlList = g_struRrmResAvableListAll.pstSelfSendPreempBlk;                    /*链表*/    	
    }

    /*链表不能是空*/
    if(C_SYS_NULL == pstDlList)
    {
        ALARM(ALARM_ID_WNC_RRM_DLLIST_IS_NULL, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
        return C_SYS_ERR;
    }
    if(pstNewNodeInfo == C_SYS_NULL)
    {
        ALARM(ALARM_ID_WNC_RRM_DLLIST_IS_NULL, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
        return C_SYS_ERR;
    }
	
    /*根据优先级和建链非建链排序添加新节点*/
    /*从已有链表中找到要插入的位置*/
    pstResAvableInfoNode = (STRU_RRM_RES_AVABLE_INFO_NODE *)dtss_dllist_head(pstDlList);
    
    for(u32I = 0; u32I < pstDlList->u32Count; u32I++)
    {
        if (pstNewNodeInfo->stBlkInfo.ePri <= pstResAvableInfoNode->stBlkInfo.ePri)
        {
            break;
        }
        else
        {
            pstResAvableInfoNode = (STRU_RRM_RES_AVABLE_INFO_NODE *)dtss_dllist_next(pstResAvableInfoNode);
        }
    }

    if(u32I == pstDlList->u32Count)
    {
        if (C_SYS_OK != dtss_dllist_addtotail(pstDlList, pstNewNode))
        {
            ALARM(ALARM_ID_WNC_RRM_LIST_CALL_FAIL, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
            return C_SYS_ERR;
        }
        return C_SYS_OK;
    }

    /*pstResAvableInfoNode是第一个低于新节点优先级的位置*/
    if(pstNewNodeInfo->stBlkInfo.ePri < pstResAvableInfoNode->stBlkInfo.ePri)
    {
        s32Ret = dtss_dllist_addtoprev(pstDlList, (DTSS_DLLIST_NODE_T *)pstResAvableInfoNode, (DTSS_DLLIST_NODE_T *)pstNewNodeInfo);
        if (C_SYS_OK != s32Ret)
        {
            ALARM(ALARM_ID_WNC_RRM_LIST_CALL_FAIL, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
            return C_SYS_ERR;
        }
        
        return C_SYS_OK;
    }

    /*pstResAvableInfoNode是第一个等于新节点优先级的位置*/
    if(pstNewNodeInfo->stBlkInfo.ePri == pstResAvableInfoNode->stBlkInfo.ePri)
    {
        if((pstNewNodeInfo->stBlkInfo.bLink != TRUE) && (pstNewNodeInfo->stBlkInfo.u8PchType != 1)) /*非建链的放在该优先级的尾部 */
        {
            for(u32J = u32I; u32J < pstDlList->u32Count; u32J++)
            {
                if(pstNewNodeInfo->stBlkInfo.ePri == pstResAvableInfoNode->stBlkInfo.ePri)
                {
                    pstResAvableInfoNode = (STRU_RRM_RES_AVABLE_INFO_NODE *)dtss_dllist_next(pstResAvableInfoNode);
                    continue;
                }
                else
                {
                    break;
                }

            }

            if(u32J == pstDlList->u32Count)/*放到链表尾部 */
            {
                if (C_SYS_OK != dtss_dllist_addtotail(pstDlList, pstNewNode))
                {
                    ALARM(ALARM_ID_WNC_RRM_LIST_CALL_FAIL, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                    return C_SYS_ERR;
                }
            }
            else /*放到pstResAvableInfoNode的前面 */
            {
                s32Ret = dtss_dllist_addtoprev(pstDlList, (DTSS_DLLIST_NODE_T *)pstResAvableInfoNode, (DTSS_DLLIST_NODE_T *)pstNewNodeInfo);
                if (C_SYS_OK != s32Ret)
                {
                    ALARM(ALARM_ID_WNC_RRM_LIST_CALL_FAIL, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                    return C_SYS_ERR;
                }
            }
            
            return C_SYS_OK;
        }
                          
    }
#endif
    return C_SYS_OK;

}
/****************************************************************************
* 功    能: 找到并存储可直接占用资源块和可抢占占用资源块
* 修改历史：
* 001   20250925      Create
* 002   20250925      空闲链表->头尾顺序;抢占链表->优先级高低,可参数控制是否优先占用offset=3
*****************************************************************************/
s32 RRM_InsertNode2ResAvableListUpperPriOffset3(u16 u16ResIdx, u8 u8OccupFlag, u8 u8SubNetFlag, u8 u8OffsetFlag)
{
    DTSS_DLLIST_NODE_T *pstNewNode = C_SYS_NULL;
    SYS_STATUS s32Ret = C_SYS_OK;
    u32 u32I = 0;
    u32 u32J = 0, u32K = 0;
    STRU_RRM_RES_AVABLE_INFO_NODE *pstResAvableInfoNode = C_SYS_NULL;
    STRU_RRM_RES_AVABLE_INFO_NODE *pstNewNodeInfo = C_SYS_NULL;
    DTSS_DLLIST_T *pstDlList = C_SYS_NULL;  

    if(u8OccupFlag == 0)/* 顺序加入直接占用链表*/
    {
        pstNewNode = &g_struRrmResAvableList.astDirctOccupBlk[u16ResIdx].struDlNode; /*要添加的节点*/

        if(C_SYS_OK != dtss_dllist_addtotail(g_struRrmResAvableListAll.pstDirctOccupBlk, pstNewNode))
        {
            //ALARM(ALARM_ID_WNC_RRM_LIST_CALL_FAIL, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
            return C_SYS_ERR;
        }
        
        return C_SYS_OK;
    }
    else if (u8OccupFlag == 1)/*优先级高低-建链非建链-顺序加入可抢占占用链表,offset=3作为提升优先级的资源块*/
    {  
        if(0 == u8OffsetFlag)//对应offset=3
        {
            pstNewNode = &g_struRrmResAvableList.astPreempBlk[u16ResIdx].struDlNode;      /*要添加的节点*/
            pstNewNodeInfo = (STRU_RRM_RES_AVABLE_INFO_NODE *)pstNewNode;                 /*要添加的节点信息*/
            pstDlList = g_struRrmResAvableListAll.pstPreempBlkTemp;                       /*链表*/        
        }
        else
        {
            pstNewNode = &g_struRrmResAvableList.astPreempBlk[u16ResIdx].struDlNode;      /*要添加的节点*/
            pstNewNodeInfo = (STRU_RRM_RES_AVABLE_INFO_NODE *)pstNewNode;                 /*要添加的节点信息*/
            pstDlList = g_struRrmResAvableListAll.pstPreempBlk;                           /*链表*/          
        }

    }
    else
    {
        //pstNewNode = &g_struRrmResAvableList.astPreempBlk[u16ResIdx].struDlNode;       /*要添加的节点*/
        //pstNewNodeInfo = (STRU_RRM_RES_AVABLE_INFO_NODE *)pstNewNode;                  /*要添加的节点信息*/
        //pstDlList = g_struRrmResAvableListAll.pstSelfSendPreempBlk;                    /*链表*/    	
    }

    /*链表不能是空*/
    if(C_SYS_NULL == pstDlList)
    {
        
        return C_SYS_ERR;
    }
    if(pstNewNodeInfo == C_SYS_NULL)
    {
        
        return C_SYS_ERR;
    }
	
    /*根据优先级和建链非建链排序添加新节点*/
    /*从已有链表中找到要插入的位置*/
    pstResAvableInfoNode = (STRU_RRM_RES_AVABLE_INFO_NODE *)dtss_dllist_head(pstDlList);
    
    for(u32I = 0; u32I < pstDlList->u32Count; u32I++)
    {
        if (pstNewNodeInfo->stBlkInfo.ePri <= pstResAvableInfoNode->stBlkInfo.ePri)
        { 
            break;
        }
        else
        {
            pstResAvableInfoNode = (STRU_RRM_RES_AVABLE_INFO_NODE *)dtss_dllist_next(pstResAvableInfoNode);
        }
    }

    if(u32I == pstDlList->u32Count)
    {
        if (C_SYS_OK != dtss_dllist_addtotail(pstDlList, pstNewNode))
        {
           
            return C_SYS_ERR;
        }
        return C_SYS_OK;
    }

    /*pstResAvableInfoNode是第一个低于新节点优先级的位置*/
    if(pstNewNodeInfo->stBlkInfo.ePri < pstResAvableInfoNode->stBlkInfo.ePri)
    {
        s32Ret = dtss_dllist_addtoprev(pstDlList, (DTSS_DLLIST_NODE_T *)pstResAvableInfoNode, (DTSS_DLLIST_NODE_T *)pstNewNodeInfo);
        if (C_SYS_OK != s32Ret)
        {
            
            return C_SYS_ERR;
        }
        
        return C_SYS_OK;
    }

    /*pstResAvableInfoNode是第一个等于新节点优先级的位置*/
    if(pstNewNodeInfo->stBlkInfo.ePri == pstResAvableInfoNode->stBlkInfo.ePri)
    {
        if((pstNewNodeInfo->stBlkInfo.bLink != TRUE) && (pstNewNodeInfo->stBlkInfo.u8PchType != 1)) /*非建链的放在该优先级的尾部 */
        {
            for(u32J = u32I; u32J < pstDlList->u32Count; u32J++)
            {
                if(pstNewNodeInfo->stBlkInfo.ePri == pstResAvableInfoNode->stBlkInfo.ePri)
                {
                    pstResAvableInfoNode = (STRU_RRM_RES_AVABLE_INFO_NODE *)dtss_dllist_next(pstResAvableInfoNode);
                    continue;
                }
                else
                {
                    break;
                }

            }

            if(u32J == pstDlList->u32Count)/*放到链表尾部 */
            {
                if (C_SYS_OK != dtss_dllist_addtotail(pstDlList, pstNewNode))
                {
                    
                    return C_SYS_ERR;
                }
            }
            else /*放到pstResAvableInfoNode的前面 */
            {
                s32Ret = dtss_dllist_addtoprev(pstDlList, (DTSS_DLLIST_NODE_T *)pstResAvableInfoNode, (DTSS_DLLIST_NODE_T *)pstNewNodeInfo);
                if (C_SYS_OK != s32Ret)
                {
                    
                    return C_SYS_ERR;
                }
            }
            
            return C_SYS_OK;
        }
        else if(pstNewNodeInfo->stBlkInfo.bLink == TRUE)/*建链的放到建链尾部*/
        {
            for(u32J = u32I; u32J < pstDlList->u32Count; u32J++)
            {
                if((pstNewNodeInfo->stBlkInfo.ePri == pstResAvableInfoNode->stBlkInfo.ePri)
                    && (pstNewNodeInfo->stBlkInfo.bLink == pstResAvableInfoNode->stBlkInfo.bLink))
                {
                    pstResAvableInfoNode = (STRU_RRM_RES_AVABLE_INFO_NODE *) dtss_dllist_next(pstResAvableInfoNode);
                    continue;
                }
                else
                {
                    break;
                }
            }

            if(u32J == pstDlList->u32Count)
            {
                if(C_SYS_OK != dtss_dllist_addtotail(pstDlList, pstNewNode))
                {
                    
                    return C_SYS_ERR;
                }
            }
            else
            {
                s32Ret = dtss_dllist_addtoprev(pstDlList, (DTSS_DLLIST_NODE_T *)pstResAvableInfoNode, (DTSS_DLLIST_NODE_T *)pstNewNodeInfo);
                if(C_SYS_OK != s32Ret)
                {
                    
                    return C_SYS_ERR;
                }
            }
            
            return C_SYS_OK;
        }
        
        
    }

    return C_SYS_OK;

}
/****************************************************************************
* 功    能: 找到并存储可直接占用资源块和可抢占占用资源块
* 修改历史：
* 001   20250912      Create
*****************************************************************************/
void RRM_FindAvableRes(STRU_RRM_NTR_DATA_NODE_INFO *pstWaitServNd, u16 u16ResIdx, STRU_RRM_DPCH_INFO *pstruDpchInfo, u8 u8OffsetFlag,u16 *pu16DirctOccupyTsNum)
{
    SYS_STATUS s32Ret = C_SYS_OK;
    SYS_BOOL bLink = FALSE;
    u8 u8PchType = 0;
    u8 u8PriPttNode = 0;
    SYS_BOOL bDirctOccup = TRUE;  /*TRUE: 可直接占用 FALSE: 不可直接占用*/
    u16 u16Loop = 0;
    u16 u16PreempPairCnt = 0;        /*该资源申请需要抢占占用的用户对的个数,只记录本子网上用户对*/
    STRU_RRM_BLK_PREEMP_INFO astBlkPreemp[2] = {0};  
    u8 u8SubNetFlag = 0;
    STRU_RRM_RES_USER_INFO struResUserInfo = {0};
    SYS_BOOL bSelfOccupy = FALSE;

    memset(&astBlkPreemp[0], 0, sizeof(astBlkPreemp[0])*2);

    if(pstruDpchInfo->enumSlotState == ENUM_SLOT_STATE_IDLE)//直接占用    
    {
        bDirctOccup = TRUE;  
    }
    else  
    {    
        /*判断是否可抢占占用*/
        bDirctOccup = FALSE;
		return;//暂时不考虑资源抢占
#if 0
        if((pstruDpchInfo->enumSlotState == ENUM_SLOT_STATE_IDLE) && (TRUE == pstruDpchInfo->u8IsWaitingIdle))
        {
            memcpy(&struResUserInfo, &pstruDpchInfo->struResUserInfo, sizeof(struResUserInfo));
        }
        else
        {
            memcpy(&struResUserInfo, &pstruDpchInfo->struResUserInfo, sizeof(struResUserInfo));   
        }
        
        if(TRUE == RRM_IsSelfToOccupOther(pstWaitServNd, &struResUserInfo))
        {
            if(u16PreempPairCnt >= 2)
            {
                SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,"%s, Line:%d. u8SubNetFlag:%d, u16PreempPairCnt:%d, u16ResBlk:%d\n", _FILE_, __LINE__, u8SubNetFlag, u16PreempPairCnt, u16ResIdx);
                return;
            }
            astBlkPreemp[u16PreempPairCnt].u8SubNetFlag= 0;
            astBlkPreemp[u16PreempPairCnt].u16UserPairIdx = u16Loop;
            astBlkPreemp[u16PreempPairCnt].enumServPri = struResUserInfo.enumServPri;
            astBlkPreemp[u16PreempPairCnt].bLink = FALSE;
            astBlkPreemp[u16PreempPairCnt].u8PchType = struResUserInfo.u8PchType;    
            astBlkPreemp[u16PreempPairCnt].u8PriPttNode = struResUserInfo.u16PttPri;   
            astBlkPreemp[u16PreempPairCnt].u16PttSrcId = struResUserInfo.u16PttSrcId;   
            astBlkPreemp[u16PreempPairCnt].u16PttGroupId = struResUserInfo.u16PttGroupId;   
            
            u16PreempPairCnt++;
        }
        else
        {
            return;
        }
#endif
    }
             
    if(bDirctOccup == TRUE)
    {
        g_struRrmResAvableList.astDirctOccupBlk[u16ResIdx].stBlkInfo.u16ResIdx = u16ResIdx;
        g_struRrmResAvableList.astDirctOccupBlk[u16ResIdx].stBlkInfo.bPreemp = FALSE;
        g_struRrmResAvableList.astDirctOccupBlk[u16ResIdx].stBlkInfo.u16TsNum = pstruDpchInfo->u16TsNum;
		*pu16DirctOccupyTsNum += pstruDpchInfo->u16TsNum;

        if(C_SYS_OK != RRM_InsertNode2ResAvableList(u16ResIdx, 0, u8SubNetFlag))
        {
            //ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
            return;
        }
        
        return;
    }
    else
    {
        if((ENUM_SLOT_STATE_BUSY == pstruDpchInfo->enumSlotState) && (pstWaitServNd->u8DstId == struResUserInfo.u16DstId) \
            && (pstWaitServNd->u8SrcId == struResUserInfo.u16SrcId) && (pstWaitServNd->u8Pri == struResUserInfo.u8ServPri))
        {
            return;
        }

        g_struRrmResAvableList.astPreempBlk[u16ResIdx].stBlkInfo.u16ResIdx = u16ResIdx;
        g_struRrmResAvableList.astPreempBlk[u16ResIdx].stBlkInfo.bPreemp = TRUE;
        g_struRrmResAvableList.astPreempBlk[u16ResIdx].stBlkInfo.u16TsNum = pstruDpchInfo->u16TsNum;


        g_struRrmResAvableList.astPreempBlk[u16ResIdx].stBlkInfo.ePri = astBlkPreemp[0].enumServPri;


        g_struRrmResAvableList.astPreempBlk[u16ResIdx].stBlkInfo.bLink = bLink;
        g_struRrmResAvableList.astPreempBlk[u16ResIdx].stBlkInfo.u8PchType = u8PchType;           
        g_struRrmResAvableList.astPreempBlk[u16ResIdx].stBlkInfo.u8PriPttNode = u8PriPttNode;                      

        g_struRrmResAvableList.astPreempBlk[u16ResIdx].stBlkInfo.u16PairNum = u16PreempPairCnt;
        //memcpy(&g_struRrmResAvableList.astPreempBlk[u16ResIdx].stBlkInfo.astBlkPreemp[0], &astBlkPreemp[0], sizeof(astBlkPreemp[0]) * u16PreempPairCnt);

        g_struRrmResAvableList.astPreempBlk[u16ResIdx].stBlkInfo.u8SpeedLevel = struResUserInfo.u8SpeedLevel;

        if(1 == g_u8UpperPriOffset3)
        {
            s32Ret = RRM_InsertNode2ResAvableListUpperPriOffset3(u16ResIdx, 1, u8SubNetFlag, u8OffsetFlag);             
         
        }
        else
        {
            s32Ret = RRM_InsertNode2ResAvableList(u16ResIdx, 1, u8SubNetFlag);        
        }
        if(C_SYS_OK != s32Ret)
        {
            //ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResIdx, 0, 0);
            return;
        }
     
        return;
    }

   
}

/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250912      Create
*****************************************************************************/
s32 RRM_SetAvableResListInfo(STRU_RRM_NTR_DATA_NODE_INFO *pstWaitServNd, u16 u16ReqTsNum,u16 *pu16DirctOccupyTsNum)
{
    u8  u8OffsetFlag = 0;
    u16 u16Loop = 0;
	STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;

	for(u16Loop = 0; u16Loop < g_struRrmDpchList.u16ResNum; u16Loop++)//优先使用offset=3
    {
        u8OffsetFlag = 0;
        pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16Loop];

        //if((2 == pstruDpchInfo->u16RowSeqNum) || (4 == pstruDpchInfo->u16RowSeqNum))
        //    continue;

        RRM_FindAvableRes(pstWaitServNd, u16Loop, pstruDpchInfo, u8OffsetFlag,pu16DirctOccupyTsNum);
    }
#if 0
	for(u16Loop = 0; u16Loop < g_struRrmDpchList.u16ResNum; u16Loop++)//其次使用offset=2和offset=4
    {
        u8OffsetFlag = 1;
        pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16Loop];

        if(3 == pstruDpchInfo->u16RowSeqNum)
            continue;

        RRM_FindAvableRes(pstWaitServNd, u16Loop, pstruDpchInfo, u8OffsetFlag);
    }	
#endif    
    if(g_struRrmResAvableListAll.pstPreempBlkTemp->u32Count != 0)
    {
        AOM_DebugInfo("RRM_SetAvableResListInfo() u16SrcId:%d, u8Pri:%d, u16DstId:%d, u16ReqDpchNum:%d, u16ProcDpchNum:%d, pstPreempBlk->u32Count:%d, pstPreempBlkTemp->u32Count:%d, g_u8UpperPriOffset3:%d\n"\
            , pstWaitServNd->u8SrcId, pstWaitServNd->u8Pri, pstWaitServNd->u8DstId, pstWaitServNd->u16ReqDpchNum, pstWaitServNd->u16ProcDpchNum, g_struRrmResAvableListAll.pstPreempBlk->u32Count, g_struRrmResAvableListAll.pstPreempBlkTemp->u32Count, g_u8UpperPriOffset3);
     
        if(1 == g_u8UpperPriOffset3)
        {
            RRM_ResExtListMerge2Tail(g_struRrmResAvableListAll.pstPreempBlk, g_struRrmResAvableListAll.pstPreempBlkTemp);        
        }
    }    

    return C_SYS_OK;	

	
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250912      Create
*****************************************************************************/
u16 RRM_DirctOccupyTsNum(void)
{
    u16 u16TsCnt = 0;
    STRU_RRM_RES_AVABLE_INFO_NODE *pstruDlListNodeInfo = C_SYS_NULL;

    pstruDlListNodeInfo = (STRU_RRM_RES_AVABLE_INFO_NODE *) dtss_dllist_head(g_struRrmResAvableListAll.pstDirctOccupBlk);
    while (C_SYS_NULL != pstruDlListNodeInfo)
    {
        u16TsCnt += pstruDlListNodeInfo->stBlkInfo.u16TsNum;
        pstruDlListNodeInfo = (STRU_RRM_RES_AVABLE_INFO_NODE *) dtss_dllist_next(pstruDlListNodeInfo);
    }

    return u16TsCnt;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250912      Create
*****************************************************************************/
s32 RRM_DircOccupResAlgor(STRU_RRM_NTR_DATA_NODE_INFO *pstWaitServNd, u16 u16ReqTsNum, u16 *pu16ProcTsNum, ENUM_WNC_RRM_ALLOC_ALG_TYPE enumUseAlogr, STRU_RRM_DIRCT_PREEMP_RES_INFO *pstruDirctPreempResInfo)
{
    SYS_STATUS s32Ret = C_SYS_OK;
    u16 u16ProcTsNum = 0;
    u16 u16ResIdx = U16_INVALID;
    DTSS_DLLIST_T *pstDlList = C_SYS_NULL;
    STRU_RRM_RES_AVABLE_INFO_NODE *pstResAvableInfoNode = C_SYS_NULL;
    u32 u32RndNum = U32_INVALID;
    u16 u16Count = 0;

    pstDlList = g_struRrmResAvableListAll.pstDirctOccupBlk;

    if(pstDlList->u32Count == 0)
    {
        *pu16ProcTsNum = 0;
        return C_SYS_OK;
    }

    if(ENUM_WNC_RRM_ALLOC_ALG_TYPE_BLK == enumUseAlogr)
    {
        pstResAvableInfoNode = (STRU_RRM_RES_AVABLE_INFO_NODE *)dtss_dllist_head(pstDlList);
        while(C_SYS_NULL != pstResAvableInfoNode)
        {
            u16ResIdx = pstResAvableInfoNode->stBlkInfo.u16ResIdx;

            u16Count = pstruDirctPreempResInfo->u16DirctCnt;

            pstruDirctPreempResInfo->au16DirctResIdx[u16Count] = u16ResIdx;
            pstruDirctPreempResInfo->u16DirctCnt++;
            u16ProcTsNum += pstResAvableInfoNode->stBlkInfo.u16TsNum;
            if(u16ProcTsNum >= u16ReqTsNum)
            {
                break;
            }
            pstResAvableInfoNode = (STRU_RRM_RES_AVABLE_INFO_NODE *)dtss_dllist_next(pstResAvableInfoNode);
        }

        *pu16ProcTsNum = u16ProcTsNum;

    }
    else if (ENUM_WNC_RRM_ALLOC_ALG_TYPE_BLK_RAND == enumUseAlogr)
    {
        while (1)
        {
            u32RndNum = ((u32) (rand() % (s32) pstDlList->u32Count)) + 1;
            pstResAvableInfoNode = (STRU_RRM_RES_AVABLE_INFO_NODE *) dtss_dllist_head(pstDlList);
            while (1)
            {
                u32RndNum--;
                if (u32RndNum == 0)
                {
                    break;
                }
                pstResAvableInfoNode = (STRU_RRM_RES_AVABLE_INFO_NODE *)dtss_dllist_next(pstResAvableInfoNode);
            }

            u16ResIdx = pstResAvableInfoNode->stBlkInfo.u16ResIdx;

            u16Count = pstruDirctPreempResInfo->u16DirctCnt;
		 
            pstruDirctPreempResInfo->au16DirctResIdx[u16Count] = u16ResIdx;
            pstruDirctPreempResInfo->u16DirctCnt++;

            u16ProcTsNum += pstResAvableInfoNode->stBlkInfo.u16TsNum;

            s32Ret = dtss_dllist_delet(pstDlList, (DTSS_DLLIST_NODE_T *)pstResAvableInfoNode);
            if(C_SYS_OK != s32Ret)
            {
                //ALARM(ALARM_ID_WNC_RRM_LIST_CALL_FAIL, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                return C_SYS_ERR;
            }

            if((u16ProcTsNum >= u16ReqTsNum) || (0 == pstDlList->u32Count))
            {
                break;
            }

        }
        
        *pu16ProcTsNum = u16ProcTsNum;
        
    }
    else
    {
        //ALARM(ALARM_ID_WNC_RRM_LIST_CALL_FAIL, ALARM_LEVEL_MINOR, 0, pstWaitServNd->u8SubNetFlag, enumUseAlogr, 0);
        return C_SYS_ERR;       
    }

    return C_SYS_OK;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250912      Create
*****************************************************************************/
s32 RRM_PreempResAlgor(STRU_RRM_NTR_DATA_NODE_INFO *pstWaitServNd, u16 u16ReqTsNum, u16 *pu16ProcTsNum, ENUM_WNC_RRM_ALLOC_ALG_TYPE enumUseAlogr, STRU_RRM_DIRCT_PREEMP_RES_INFO *pstruDirctPreempResInfo)
{
    u16 u16ResIdx = U16_INVALID;
    u16 u16Freq = U16_INVALID;
    u16 u16ProcTsCnt = 0;
    DTSS_DLLIST_T *pstDlList = C_SYS_NULL;
    STRU_RRM_RES_AVABLE_INFO_NODE *pstResAvableInfoNode = C_SYS_NULL;
    u16 u16Count = 0;
    u16 u16SamePriCnt = 0;
    u16 u16SamePriPreempTsNum = 0;
    STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;

    *pu16ProcTsNum = 0;

    pstDlList = g_struRrmResAvableListAll.pstPreempBlk;
    pstResAvableInfoNode = (STRU_RRM_RES_AVABLE_INFO_NODE *) dtss_dllist_tail(pstDlList);

    if(ENUM_WNC_RRM_ALLOC_ALG_TYPE_BLK == enumUseAlogr)
    {
        while(C_SYS_NULL != pstResAvableInfoNode)
        {
            u16ResIdx = pstResAvableInfoNode->stBlkInfo.u16ResIdx;

            u16Count = pstruDirctPreempResInfo->u16PreemCnt;
			
            pstruDirctPreempResInfo->au16PreemResIdx[u16Count] = u16ResIdx;
            pstruDirctPreempResInfo->u16PreemCnt++;

            u16ProcTsCnt += pstResAvableInfoNode->stBlkInfo.u16TsNum;
            *pu16ProcTsNum = u16ProcTsCnt;

            if (u16ProcTsCnt >= u16ReqTsNum)
            {
                break;
            }
            pstResAvableInfoNode = (STRU_RRM_RES_AVABLE_INFO_NODE *) dtss_dllist_prev(pstResAvableInfoNode);
            
        }
    }
    else
    {
        //ALARM(ALRAM_ID_WNC_RRM_OTHER_ERR, ALARM_LEVEL_MINOR, pstWaitServNd->u16SrcId, pstWaitServNd->u16DstId, pstWaitServNd->u8Pri, enumUseAlogr);
        return C_SYS_ERR;
    }


    return C_SYS_OK;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250911      Create
*****************************************************************************/
void RRM_CalcActuralAvableSlotNum(u8 u8SubNetFlag, STRU_RRM_DIRCT_PREEMP_RES_INFO *pstruDirctPreempResInfo, u16 *pu16AvableTsNum, u16 *pu16AvableBlkNum)
{
    u16 u16Loop = 0;
    STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;
    u16 u16BlkIdx = U16_INVALID;

    /*计数可直接占用时隙数*/
    for (u16Loop = 0; u16Loop < pstruDirctPreempResInfo->u16DirctCnt; u16Loop++)
    {
        u16BlkIdx = pstruDirctPreempResInfo->au16DirctResIdx[u16Loop];

        pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16Loop];       

        *pu16AvableTsNum += pstruDpchInfo->u16TsNum;
        *pu16AvableBlkNum += 1;
    }

    /*计数可抢占占用时隙数*/
    for (u16Loop = 0; u16Loop < pstruDirctPreempResInfo->u16PreemCnt; u16Loop++)
    {
        u16BlkIdx = pstruDirctPreempResInfo->au16PreemResIdx[u16Loop];
        pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16Loop];        

        *pu16AvableTsNum += pstruDpchInfo->u16TsNum;
        *pu16AvableBlkNum += 1;
    }

    return;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250909      Create
*****************************************************************************/
void RRM_ModifyUser2ResDpch(ENUM_HL_CFG_TYPE enumCfgType, ENUM_SLOT_OCCUPY_STATE enumOcupyState, STRU_RRM_RES_USER_INFO struUserPara, STRU_RRM_DPCH_INFO *pstruDpchInfo)
{
    u8 u8NtrId = 0;
	
	if (C_SYS_NULL == pstruDpchInfo)
	{
        return;
	}

	WNC_GetNtrNodeInfo(&u8NtrId);

    if(enumCfgType == ENUM_HL_CFG_TYPE_ADD)
    {
        //memcpy(&pstruDpchInfo->struResUserInfo, &struUserPara, sizeof(struUserPara));
		pstruDpchInfo->struResUserInfo.u16SrcId = struUserPara.u16SrcId;
		pstruDpchInfo->struResUserInfo.u16DstId = struUserPara.u16DstId;
		pstruDpchInfo->struResUserInfo.u8SpeedLevel = struUserPara.u8SpeedLevel;
		pstruDpchInfo->struResUserInfo.u8ServPri = struUserPara.u8ServPri;
		if (0 == struUserPara.u8ServPri)
		{
            pstruDpchInfo->struResUserInfo.u8PchType = ENUM_PCH_TYPE_PTTDPCH;
		}
		else
		{
            pstruDpchInfo->struResUserInfo.u8PchType = ENUM_PCH_TYPE_DPCH;
		}
        pstruDpchInfo->u16OccupyNodeId = struUserPara.u16SrcId;        
        pstruDpchInfo->enumSlotState = enumOcupyState;
		pstruDpchInfo->struResUserInfo.u8IsDelay = 0;
		if ((g_u8MyNodeId == pstruDpchInfo->struResUserInfo.u16SrcId)&&(g_u8MyNodeId == u8NtrId))
		{
            pstruDpchInfo->struResUserInfo.u8IsDelay = 1;
		}
		
    }
    else if(enumCfgType == ENUM_HL_CFG_TYPE_DEL)
    {
        RRM_DpchInfoInit(pstruDpchInfo);
    }
    else
    {
        //memcpy(&pstruDpchInfo->struResUserInfo, &struUserPara, sizeof(struUserPara));
		pstruDpchInfo->struResUserInfo.u16SrcId = struUserPara.u16SrcId;
		pstruDpchInfo->struResUserInfo.u16DstId = struUserPara.u16DstId;
		pstruDpchInfo->struResUserInfo.u8SpeedLevel = struUserPara.u8SpeedLevel;
		pstruDpchInfo->struResUserInfo.u8ServPri = struUserPara.u8ServPri;
		if (0 == struUserPara.u8ServPri)
		{
            pstruDpchInfo->struResUserInfo.u8PchType = ENUM_PCH_TYPE_PTTDPCH;
		}
		else
		{
            pstruDpchInfo->struResUserInfo.u8PchType = ENUM_PCH_TYPE_DPCH;
		}		
        pstruDpchInfo->u16OccupyNodeId = struUserPara.u16SrcId;        
        pstruDpchInfo->enumSlotState = enumOcupyState; 
		pstruDpchInfo->struResUserInfo.u8IsDelay = 0;
		if ((g_u8MyNodeId == pstruDpchInfo->struResUserInfo.u16SrcId)&&(g_u8MyNodeId == u8NtrId))
		{
            pstruDpchInfo->struResUserInfo.u8IsDelay = 1;
		}		
    }

    return;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250909      Create
*****************************************************************************/
void RRM_SetUserPara(STRU_RRM_RES_USER_INFO *pstruUserPara, u16 u16SrcId, u16 u16DstId, u8 u8Pri, u8 u8speedlevel)
{
    pstruUserPara->u8ServPri = u8Pri;
    pstruUserPara->u16SrcId = u16SrcId; 
    pstruUserPara->u16DstId = u16DstId;
	pstruUserPara->u8SpeedLevel = u8speedlevel;

    return;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250912      Create
*****************************************************************************/
void RRM_ServiceOccupyDpchRes(STRU_RRM_NTR_DATA_NODE_INFO *pstWaitServNd, STRU_RRM_DIRCT_PREEMP_RES_INFO * pstruDirctPreempResInfo)
{
    u16 u16Loop = 0, u16ResBlkIdx = 0, u16ProcSlotNum = 0;
    STRU_RRM_RES_USER_INFO struUserPara= {0};    
    STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;      
    STRU_RRM_RES_AVABLE_INFO *pstruResAvableInfo = C_SYS_NULL;   

    /**********************************************************************
                                直接占用备份资源表的资源块
    **********************************************************************/
    for (u16Loop = 0; u16Loop < pstruDirctPreempResInfo->u16DirctCnt; u16Loop++)
    {
        u16ResBlkIdx = pstruDirctPreempResInfo->au16DirctResIdx[u16Loop];
        pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16ResBlkIdx];        
        u16ProcSlotNum += pstruDpchInfo->u16TsNum;

        memset(&struUserPara, 0, sizeof(struUserPara));
        RRM_SetUserPara(&struUserPara, pstWaitServNd->u8SrcId ,pstWaitServNd->u8DstId, pstWaitServNd->u8Pri,pstWaitServNd->u8Speedlev);   

        RRM_ModifyUser2ResDpch(ENUM_HL_CFG_TYPE_ADD, ENUM_SLOT_STATE_BUSY, struUserPara, pstruDpchInfo);

    }

    /**********************************************************************
                                抢占占用资源块
    **********************************************************************/
    for (u16Loop = 0; u16Loop < pstruDirctPreempResInfo->u16PreemCnt; u16Loop++)
    {
        u16ResBlkIdx = pstruDirctPreempResInfo->au16PreemResIdx[u16Loop];
        pstruResAvableInfo = &g_struRrmResAvableList.astPreempBlk[u16ResBlkIdx].stBlkInfo;
        pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16ResBlkIdx];        

        u16ProcSlotNum += pstruDpchInfo->u16TsNum;       
        
        memset(&struUserPara, 0, sizeof(struUserPara));
        RRM_SetUserPara(&struUserPara, pstWaitServNd->u8SrcId ,pstWaitServNd->u8DstId, pstWaitServNd->u8Pri,pstWaitServNd->u8Speedlev);  
        
        RRM_ModifyUser2ResDpch(ENUM_HL_CFG_TYPE_RECFG, ENUM_SLOT_STATE_BUSY, struUserPara, pstruDpchInfo);
    }

    pstWaitServNd->u16ProcSlotNum = u16ProcSlotNum;


    return;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250911      Create
*****************************************************************************/
void RRM_WaitNodeProcDpch(STRU_RRM_NTR_DATA_NODE_INFO *pstWaitServNd)
{
    u8  u8SubNetFlag = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    u16  u16TsNum = 0, u16BlkNum = 0;
    u16  u16ReqTsNum = 0, u16ReqBlkNum = 0;
    STRU_RRM_RES_DEL_PARA struDelPara = {0};
    u16  u16DelTsNumAct = 0;
    u16  u16DirctOccupyTsNum = 0, u16ReqTsNumOnce = 0, u16ProcTsNumOnce = 0;
    STRU_RRM_DIRCT_PREEMP_RES_INFO struDirctPreempResInfo = {0};  
    u16 u16ProcTsNum = 0;
    u16 u16AllActuralAvableResTsNum = 0, u16AllActuralAvableResBlkNum = 0; 
	u16 u16loop = 0;

	if (C_SYS_NULL == pstWaitServNd)
	{
        return;
	}
	/*已经有1路PTT，就不再处理其他PTT的资源申请了,只需在该PTT释放时进行删除处理20260316*/
    if ((1 == g_u8PttWayNum)&&(0 == pstWaitServNd->u8Pri))
    {
        if ((g_u16RrmPttSrcId != pstWaitServNd->u8SrcId)||(g_u16RrmPttDstId != pstWaitServNd->u8DstId))
        {
            return;
		}
		else
		{
            if (0 != pstWaitServNd->u16ReqSlotNum)
            {
				AOM_DebugInfo("RRM_WaitNodeProcDpch,PTT same return SrcId:%d,dstid:%d-pri:%d-reqTsnum:%d, selfid:%d\n"\
					, pstWaitServNd->u8SrcId, pstWaitServNd->u8DstId, pstWaitServNd->u8Pri, pstWaitServNd->u16ReqSlotNum, g_u8MyNodeId);	   
            
                return;
			}
		}
        
	}
    memset(&struDelPara, 0, sizeof(struDelPara));
    memset(&struDirctPreempResInfo, 0, sizeof(struDirctPreempResInfo)); 

    /*重置申请相关的变量- 初始化变量空间、释放链表的链接关系*/
    memset(&g_struRrmResAvableList, 0, sizeof(g_struRrmResAvableList));
	
    RRM_TempAllocDlListInit();

    if(pstWaitServNd->u8SrcId == g_u8MyNodeId)
    {
        AOM_DebugInfo("RRM_WaitNodeProcDpch, SrcId:%d,dstid:%d-pri:%d-reqTsnum:%d, selfid:%d\n"\
            , pstWaitServNd->u8SrcId, pstWaitServNd->u8DstId, pstWaitServNd->u8Pri, pstWaitServNd->u16ReqSlotNum, g_u8MyNodeId);       
    }
	else
	{
		AOM_DebugInfo("RRM_WaitNodeProcDpch, SrcId:%d,dstid:%d-pri:%d,u16TsNum:%d,u16ReqSlotNum:%d\n",pstWaitServNd->u8SrcId, pstWaitServNd->u8DstId, pstWaitServNd->u8Pri, u16TsNum, pstWaitServNd->u16ReqSlotNum); 

	}
	g_u8RRM_WaitNodeProcDpch = 1;
	g_u8UseSpeedLev = pstWaitServNd->u8Speedlev;
    /*查询已有资源数目*/
    RRM_GetSlotNum(pstWaitServNd, &u16TsNum, &u16BlkNum, 1);  
	g_u8RRM_WaitNodeProcDpch = 0;

    if(pstWaitServNd->u16ReqSlotNum == u16TsNum)
    {
        return;
    }
	
	
    /*请求的时频资源数量少于已有的，按顺序删除一定数量的业务块*/
    if(pstWaitServNd->u16ReqSlotNum < u16TsNum)
    {
        u16ReqTsNum = u16TsNum - pstWaitServNd->u16ReqSlotNum;

        struDelPara.u8SubNetFlag = 0;
        struDelPara.u8ServType = ENUM_HL_RRM_SERV_TYPE_DATA; 
        struDelPara.u16DelTsNum = u16ReqTsNum;  
        struDelPara.u16SrcId = pstWaitServNd->u8SrcId;
        struDelPara.u16DstId = pstWaitServNd->u8DstId;
        struDelPara.u8Pri = pstWaitServNd->u8Pri;  
		if (0 == pstWaitServNd->u8Pri)
		{
            g_u8PttWayNum = 0;
		}

        RRM_ResDelProcDpch(struDelPara, &u16DelTsNumAct);/*NTR节点需要延迟配置MAC删除,资源表直接更新*/        

        return;
    }
    /*当没有PTT业务时，新的PTT业务申请直接占用固定的时隙资源块*/
	if (0 == pstWaitServNd->u8Pri)
	{
	    if (RATE_1_5M == pstWaitServNd->u8Speedlev)
	    {
	        struDirctPreempResInfo.u16DirctCnt = C_RRM_PTT_SLOT_BLK_NUM_1;
			for (u16loop=0;u16loop < C_RRM_PTT_SLOT_BLK_NUM_1;u16loop++)
			{
                struDirctPreempResInfo.au16DirctResIdx[u16loop] = g_au16PttFixResArray1[u16loop];
			}
	    }
		else if (RATE_4_5M == pstWaitServNd->u8Speedlev)
	    {
	        struDirctPreempResInfo.u16DirctCnt = C_RRM_PTT_SLOT_BLK_NUM_2;
			for (u16loop=0;u16loop < C_RRM_PTT_SLOT_BLK_NUM_2;u16loop++)
			{
                struDirctPreempResInfo.au16DirctResIdx[u16loop] = g_au16PttFixResArray2[u16loop];
			}

	    }			
		/*占用资源块*/
		RRM_ServiceOccupyDpchRes(pstWaitServNd, &struDirctPreempResInfo);

		g_u8PttWayNum = 1;
		g_u16RrmPttSrcId = pstWaitServNd->u8SrcId;
		g_u16RrmPttDstId = pstWaitServNd->u8DstId;
		
		return;
	}

    /*申请一定数量的业务块*/
    u16ReqTsNum = pstWaitServNd->u16ReqSlotNum-u16TsNum;
    
    s32Ret = RRM_SetAvableResListInfo(pstWaitServNd,u16ReqTsNum,&u16DirctOccupyTsNum);
    if (C_SYS_OK != s32Ret)
    {
        return;
    }   
    //u16DirctOccupyTsNum = RRM_DirctOccupyTsNum();
    
    if (u16DirctOccupyTsNum >= u16ReqTsNum)
    {
        u16ReqTsNumOnce = u16ReqTsNum;
        s32Ret = RRM_DircOccupResAlgor(pstWaitServNd, u16ReqTsNumOnce, &u16ProcTsNumOnce, ENUM_WNC_RRM_ALLOC_ALG_TYPE_BLK, &struDirctPreempResInfo);
        if(C_SYS_OK != s32Ret)
        {
            //ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, pstWaitServNd->u16SrcId, pstWaitServNd->u16DstId, pstWaitServNd->u16ReqDpchNum, pstWaitServNd->u16ProcDpchNum);
            return;
        }
        u16ProcTsNum = u16ProcTsNumOnce;
    }
    else
    {
        u16ReqTsNumOnce = u16ReqTsNum;
        s32Ret = RRM_DircOccupResAlgor(pstWaitServNd, u16ReqTsNumOnce, &u16ProcTsNumOnce, ENUM_WNC_RRM_ALLOC_ALG_TYPE_BLK, &struDirctPreempResInfo);
        if(C_SYS_OK != s32Ret)
        {
            //ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, pstWaitServNd->u16SrcId, pstWaitServNd->u16DstId, pstWaitServNd->u16ReqDpchNum, pstWaitServNd->u16ProcDpchNum);
            return;
        }
		#if 0
        u16ProcTsNum = u16ProcTsNumOnce;

        u16ReqTsNumOnce = u16ReqTsNum - u16ProcTsNum;

        s32Ret = RRM_PreempResAlgor(pstWaitServNd, u16ReqTsNumOnce, &u16ProcTsNumOnce, ENUM_WNC_RRM_ALLOC_ALG_TYPE_BLK, &struDirctPreempResInfo);
        if (C_SYS_OK != s32Ret)
        {
            //ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, pstWaitServNd->u16SrcId, pstWaitServNd->u16DstId, pstWaitServNd->u16ReqDpchNum, pstWaitServNd->u16ProcDpchNum);
            return;
        }
        u16ProcTsNum += u16ProcTsNumOnce;
		#endif
    }  

    /*计算真正可用资源块的时隙个数 */
    RRM_CalcActuralAvableSlotNum(u8SubNetFlag, &struDirctPreempResInfo, &u16AllActuralAvableResTsNum, &u16AllActuralAvableResBlkNum);

    if(u16AllActuralAvableResTsNum == 0)
    {
        AOM_DebugInfo("RRM_WaitNodeProcDpch() can use res is 0   u16SrcId:%d, u8Pri:%d, u16DstId:%d, u16ReqDpchNum:%d, u16ProcDpchNum:%d, u16AllActuralAvableResTsNum:%d\n"\
            , pstWaitServNd->u8SrcId, pstWaitServNd->u8Pri, pstWaitServNd->u8DstId, pstWaitServNd->u16ReqDpchNum, pstWaitServNd->u16ProcDpchNum, u16AllActuralAvableResTsNum);
        return;  
    } 

    /*占用资源块*/
    RRM_ServiceOccupyDpchRes(pstWaitServNd, &struDirctPreempResInfo);

  
    return;
}
/****************************************************************************
* 功    能:
* 修改历史：
* 001   20250911      Create
*****************************************************************************/
s32 RRM_ProcWaitServList()
{
    u32 u32LpCnt = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    DTSS_DLLIST_T *pstruNtrBusyList = C_SYS_NULL, *pstruTempNtrBusyList = C_SYS_NULL;
    STRU_RRM_NTR_DATA_NODE *pstruResReqNode = C_SYS_NULL, *pstruTempResReqNode = C_SYS_NULL;
  
    /*从适配模块获取等待节点信息直到获取完所有节点*/
    /*先删除资源,再按优先级高低申请资源-有用*/
    pstruNtrBusyList = g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList;
    RRM_NtrCreateNewListProcNode(pstruNtrBusyList, g_struWncRrmNtrDataGlobalPara.pstruTempBusyNtrDataList);

    u32LpCnt = 0;
    if(pstruNtrBusyList->u32Count != 0)
    {
        AOM_DebugInfo("RRM_ProcWaitServList() Check err ntr list u32Count:%d\n", pstruNtrBusyList->u32Count); 
    }
    RRM_ResExtListChange2Zero(pstruNtrBusyList); 
	
    pstruTempNtrBusyList = g_struWncRrmNtrDataGlobalPara.pstruTempBusyNtrDataList;
    pstruTempResReqNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_head(pstruTempNtrBusyList);    
    while(C_SYS_NULL != pstruTempResReqNode)
    {
        u32LpCnt++;
        if(u32LpCnt > 700)
        {
            AOM_DebugInfo("RRM_ProcWaitServList()  Check Abnormal\n");        
            break;
        }

	    if((TRUE == pstruTempResReqNode->struNtrDataInfo.u8bWaitingDel) && (0 != pstruTempResReqNode->struNtrDataInfo.u16WaitingSlot))
	    {
	        /*延迟删除过程中,暂时不处理*/
            /*循环处理所有pstruResReqNode的请求信息*/   
            AOM_DebugInfo("RRM_ProcWaitServList(), delay del(not proc), u16WaitingSlot:%d, u16SrcId:%d, u16DstId:%d, u8Pri:%d, u16ReqSlotNum:%d, u16ProcSlotNum:%d, u16MyId:%d\n"\
                , pstruTempResReqNode->struNtrDataInfo.u16WaitingSlot, pstruTempResReqNode->struNtrDataInfo.u8SrcId, pstruTempResReqNode->struNtrDataInfo.u8DstId, pstruTempResReqNode->struNtrDataInfo.u8Pri\
                , pstruTempResReqNode->struNtrDataInfo.u16ReqSlotNum, pstruTempResReqNode->struNtrDataInfo.u16ProcSlotNum, g_u8MyNodeId);             
	    }
	    else
	    {
            /*循环处理所有pstruResReqNode的请求信息*/   
            RRM_WaitNodeProcDpch(&pstruTempResReqNode->struNtrDataInfo);	
			
	    }

        pstruResReqNode = pstruTempResReqNode;

        pstruTempResReqNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next((DTSS_DLLIST_NODE_T *) pstruTempResReqNode);        
    }


    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250909    Create  
*****************************************************************************/
SYS_BOOL RRM_SetFlagIsDpchCompress(STRU_RRM_DPCH_COMPRESS_INDEX  * pstruCompressDpchSort)
{
    SYS_BOOL bIsDpchCompress = FALSE;
    
    if(TRUE == pstruCompressDpchSort->u8IsNbr)
    {
        if(pstruCompressDpchSort->u8IndexNumCounter >= C_DPCH_NBR_DST_COMPRESS_RESNUM_THR)  
        {
            bIsDpchCompress = TRUE;    
        }
        else
        {
            bIsDpchCompress = FALSE;                 
        }
    }
    else
    {

        if(pstruCompressDpchSort->u8IndexNumCounter >= C_DPCH_UNICAST_COMPRESS_RESNUM_THR)  
        {
            bIsDpchCompress = TRUE;    
        }
        else
        {
            bIsDpchCompress = FALSE;	                
        }	        
    }	    


    return bIsDpchCompress;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250912        Create   
*****************************************************************************/
void RRM_SetRESNtyPduInfoDpch(STRU_RRM_NTR_DPCH_INFO *pstruDpchInfoNty,u8 u8DpchListIndex)
{
    u16 u16Loop = 0;
    STRU_RRM_DPCH_INFO *pstDpchInfo = C_SYS_NULL;
    STRU_RRM_DPCH_LIST *pstruDpchList = C_SYS_NULL;

    if (0 == u8DpchListIndex)
    {
        pstruDpchList = &g_struRrmDpchList;
	}
	else
	{
        pstruDpchList = &g_struRrmDpchListBak;
	}
    for(u16Loop = 0; u16Loop < pstruDpchList->u16ResNum; u16Loop++)
    {
        pstDpchInfo = &pstruDpchList->astruDpchInfo[u16Loop];

        if(ENUM_SLOT_STATE_IDLE == pstDpchInfo->enumSlotState)
        {
            pstruDpchInfoNty[u16Loop].u8State = ENUM_SLOT_STATE_IDLE;
        }
		else if (ENUM_SLOT_STATE_WAITING_DEL == pstDpchInfo->enumSlotState)
		{
            pstruDpchInfoNty[u16Loop].u8State = ENUM_SLOT_STATE_WAITING_DEL;
		}
        else if(ENUM_SLOT_STATE_BUSY == pstDpchInfo->enumSlotState)
        {
            pstruDpchInfoNty[u16Loop].u8State = ENUM_SLOT_STATE_BUSY;
            pstruDpchInfoNty[u16Loop].u16SrcId = pstDpchInfo->struResUserInfo.u16SrcId;
            pstruDpchInfoNty[u16Loop].u16DstId = pstDpchInfo->struResUserInfo.u16DstId;   
            pstruDpchInfoNty[u16Loop].u8Pri = pstDpchInfo->struResUserInfo.u8ServPri;
            pstruDpchInfoNty[u16Loop].u8SpeedLevel = pstDpchInfo->struResUserInfo.u8SpeedLevel;
			pstruDpchInfoNty[u16Loop].u8IsDelay = pstDpchInfo->struResUserInfo.u8IsDelay;
        }
        else
        {
            //ALARM(ALRAM_ID_WNC_RRM_OTHER_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, pstDpchInfo->enumSlotState, 0, 0);
        }
    }
    
    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
*****************************************************************************/
SYS_BOOL RRM_JudgeIsSameAsLastMacCfg(STRU_RRM_SELF_OCCUPY_RES_INFO *pstruResUserInfoPre,STRU_RRM_DPCH_INFO *pstruDpchInfoCurr)
{
    if(pstruResUserInfoPre->struResUserInfo.u16SrcId != pstruDpchInfoCurr->struResUserInfo.u16SrcId)
    {
        return FALSE;
    }
    if(pstruResUserInfoPre->struResUserInfo.u16DstId != pstruDpchInfoCurr->struResUserInfo.u16DstId)
    {
        return FALSE;
    }
    if(pstruResUserInfoPre->struResUserInfo.u8ServPri != pstruDpchInfoCurr->struResUserInfo.u8ServPri)
    {
        return FALSE;
    }
    
    return TRUE; 
}
/****************************************************************************
* 功    能: 
* 修改历史：
*****************************************************************************/
void RRM_RecordSelfResStateInfo (u8 u8SubNetFlag, STRU_SELF_RES_STATE_NODE_DPCH * pstruSelfResStateNodeDpch, STRU_RRM_DPCH_INFO * pstruCurrDpchInfo)
{
    ENUM_HL_SERVICE_DIRECTION enumServDirctPre = {0};    
    enumServDirctPre = pstruSelfResStateNodeDpch->struSelfOccupyInfoPre.enumServDirct;

    switch (enumServDirctPre)
    {
        case ENUM_SERVICE_DIRECTION_INVALID://前一次空闲
        {
            if(pstruCurrDpchInfo->enumSlotState == ENUM_SLOT_STATE_IDLE)//本次空闲
            {
                pstruSelfResStateNodeDpch->struSelfOccupyInfoTemp.enumSlotConfigType = ENUM_WNCMAC_SLOT_CFG_INVALID;
            }
            else//本次非空闲
            {
                pstruSelfResStateNodeDpch->struSelfOccupyInfoTemp.enumSlotConfigType = ENUM_WNCMAC_SLOT_CFG_ADD;
                pstruSelfResStateNodeDpch->struSelfOccupyInfoTemp.u8FreqUse = 0;
                memcpy(&pstruSelfResStateNodeDpch->struSelfOccupyInfoTemp.struResUserInfo, &pstruCurrDpchInfo->struResUserInfo, sizeof(STRU_RRM_RES_USER_INFO));
            }
            break;
        }
        case ENUM_SERVICE_DIRECTION_TX://前一次非空闲
        {
            if(pstruCurrDpchInfo->enumSlotState == ENUM_SLOT_STATE_IDLE)//本次空闲
            {
                pstruSelfResStateNodeDpch->struSelfOccupyInfoTemp.enumSlotConfigType = ENUM_WNCMAC_SLOT_CFG_DEL;
                pstruSelfResStateNodeDpch->struSelfOccupyInfoTemp.u8FreqUse = pstruSelfResStateNodeDpch->struSelfOccupyInfoPre.u8FreqUse;
                memcpy(&pstruSelfResStateNodeDpch->struSelfOccupyInfoTemp.struResUserInfo
                    , &pstruSelfResStateNodeDpch->struSelfOccupyInfoPre.struResUserInfo, sizeof(STRU_RRM_RES_USER_INFO));
            }
            else//本次非空闲
            {
                /*本次和上次配置是否一致*/
                if(TRUE != RRM_JudgeIsSameAsLastMacCfg(&pstruSelfResStateNodeDpch->struSelfOccupyInfoPre,pstruCurrDpchInfo))
                {
                    pstruSelfResStateNodeDpch->struSelfOccupyInfoTemp.enumSlotConfigType = ENUM_WNCMAC_SLOT_CFG_UPDATE;
                    pstruSelfResStateNodeDpch->struSelfOccupyInfoTemp.u8FreqUse = u8SubNetFlag;
                    memcpy(&pstruSelfResStateNodeDpch->struSelfOccupyInfoTemp.struResUserInfo, &pstruCurrDpchInfo->struResUserInfo, sizeof(STRU_RRM_RES_USER_INFO));                
                }
                else
                {
                    pstruSelfResStateNodeDpch->struSelfOccupyInfoTemp.enumSlotConfigType = ENUM_WNCMAC_SLOT_CFG_INVALID;
                }
            }
            break;
        }
        default:
        {
            
            break;
        }
    }

    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
*****************************************************************************/
void RRM_CompareResListForSelfOccupyResInfo(u8 u8SubNetFlag, u16 u16ResIdx, STRU_SELF_RES_STATE_NODE_DPCH * pstruSelfResStateNodeDpch)
{
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_DPCH_INFO *pstruDpchInfoPre = C_SYS_NULL, *pstruDpchInfo = C_SYS_NULL; 
    u16 u16BlkIndex = 0;

    pstruDpchInfoPre = &g_struRrmDpchListBak.astruDpchInfo[u16ResIdx];
    pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16ResIdx];    

    /*填写上一次配置MAC的信息*/
    if(ENUM_SLOT_STATE_IDLE == pstruDpchInfoPre->enumSlotState)
    {
        /*不收不发*/
        pstruSelfResStateNodeDpch->struSelfOccupyInfoPre.enumServDirct = ENUM_SERVICE_DIRECTION_INVALID;    
    }
    else if(ENUM_SLOT_STATE_BUSY == pstruDpchInfoPre->enumSlotState)
    {
        /*自己发*/
        pstruSelfResStateNodeDpch->struSelfOccupyInfoPre.enumServDirct = ENUM_SERVICE_DIRECTION_TX; 
        pstruSelfResStateNodeDpch->struSelfOccupyInfoPre.u8FreqUse = u8SubNetFlag;
        memcpy(&pstruSelfResStateNodeDpch->struSelfOccupyInfoPre.struResUserInfo,
                  &pstruDpchInfoPre->struResUserInfo, sizeof(pstruDpchInfoPre->struResUserInfo));
    }
    else
    {
        return;
    }

    /*根据当前的pstruDpchInfo填写pstruSelfResStateNodeDpch 中的struSelfOccupyInfoTemp*/
    RRM_RecordSelfResStateInfo(u8SubNetFlag, pstruSelfResStateNodeDpch, pstruDpchInfo);


    return;
}

/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250905      Create   
*****************************************************************************/
void RRM_NtrDataListUpdateReqInfo(STRU_RRM_RES_REQ_SIG *pstruReqSigInfo, u8 u8IsNtrBoProc)
{
    u16 u16Loop = 0; 
    DTSS_DLLIST_T *pstruBusyList = C_SYS_NULL;
    STRU_RRM_NTR_DATA_NODE_INFO *pstruNtrDataInfo = C_SYS_NULL;
    u16 u16TsNum = 0, u16BlkNum = 0;
     
    pstruBusyList = g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList;
    for(u16Loop=0; u16Loop<pstruReqSigInfo->u16InfoNum; u16Loop++)
    {
        if ((pstruNtrDataInfo =
             RRM_NtrDataIfMatchSrcDstPri(pstruReqSigInfo->u8SrcId, pstruReqSigInfo->astruResReqDpchInfo[u16Loop], pstruBusyList)) != C_SYS_NULL)
        {  
            if(1 == u8IsNtrBoProc)
            {
                RRM_GetSlotNum(pstruNtrDataInfo, &(pstruNtrDataInfo->u16ProcSlotNum), &(pstruNtrDataInfo->u16ProcDpchNum), 1);                

                //if(pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u16DpchNum < pstruNtrDataInfo->u16ProcDpchNum)
                if((pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u16SlotNum < pstruNtrDataInfo->u16ProcSlotNum) \
                    && ((pstruNtrDataInfo->u16ProcSlotNum-pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u16SlotNum) >= C_WNC_NORMAL_MAX_SLOTNUM_PER_DPCH))                
                {
                    if(TRUE != pstruNtrDataInfo->u8bWaitingDel)
                    {
                        pstruNtrDataInfo->u8bWaitingDel = TRUE;
                        pstruNtrDataInfo->u16WaitingSlot = g_u32BoDelayDelContinueSlots;
                        
                        AOM_DebugInfo("RRM_NtrDataListUpdateReqInfo(), delay del(ntr,start del), delaytime:%d, u16SrcId:%d, u16Loop:%d, u16DstId:%d, u8Pri:%d, u16SlotNum:%d, u16ProcSlotNum:%d, u16MyId:%d\n"\
                            , pstruNtrDataInfo->u16WaitingSlot, pstruReqSigInfo->u8SrcId, u16Loop, pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u8DstId, pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u8Pri, pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u16SlotNum, pstruNtrDataInfo->u16ProcSlotNum, g_u8MyNodeId); 
                        
                    }
                }
                else
                {
                    if(TRUE == pstruNtrDataInfo->u8bWaitingDel)
                    {
                        pstruNtrDataInfo->u8bWaitingDel = FALSE;  
                        pstruNtrDataInfo->u16WaitingSlot = 0;

                        AOM_DebugInfo("RRM_NtrDataListUpdateReqInfo(), delay del(ntr,stop del), delaytime:%d, u16SrcId:%d, u16Loop:%d, u16DstId:%d, u8Pri:%d, u16SlotNum:%d, u16ProcSlotNum:%d, u16MyId:%d\n"\
                            , pstruNtrDataInfo->u16WaitingSlot, pstruReqSigInfo->u8SrcId, u16Loop, pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u8DstId, pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u8Pri, pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u16SlotNum, pstruNtrDataInfo->u16ProcSlotNum, g_u8MyNodeId);                         
                    }
                }
                
            }
            
            /*本地有当前记录*/
            pstruNtrDataInfo->u16ReqSlotNum = pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u16SlotNum; 
			pstruNtrDataInfo->u8Speedlev = pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u8SpeedLevel;
            
            if((0 == pstruNtrDataInfo->u16ReqSlotNum) && (pstruReqSigInfo->u8SrcId != g_u8MyNodeId))
            {
                AOM_DebugInfo("RRM_NtrCheckDelReqNode() Delay del(not ntr,now del), waitingslot:%d, src:%d, dstid:%d,reqdpch:%d, procdepch:%d, selfid:%d\n"\
                    , pstruNtrDataInfo->u16WaitingSlot, pstruNtrDataInfo->u8SrcId, pstruNtrDataInfo->u8DstId, pstruNtrDataInfo->u16ReqDpchNum, pstruNtrDataInfo->u16ProcDpchNum, g_u8MyNodeId);              
            }
        }   
        else//本地没有记录,需要拿个空闲节点添加到busy链表
        {
            if(0 == pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u16SlotNum)
            {
                AOM_DebugInfo("RRM_NtrDataListUpdateReqInfo(), Check new add node u16Loop:%d, u16DstId:%d, u8Pri:%d, u16SlotNum:%d, u16MyId:%d\n"\
                    , u16Loop, pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u8DstId, pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u8Pri, pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u16SlotNum, g_u8MyNodeId);             
            }
            AOM_DebugInfo("RRM_NtrDataListUpdateReqInfo(), new add node u16Loop:%d, u16DstId:%d, u8Pri:%d, u16SlotNum:%d, u16MyId:%d\n"\
                , u16Loop, pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u8DstId, pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u8Pri, pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u16SlotNum, g_u8MyNodeId); 

            /* 如果没有找到，则从空闲里面找1个 */
            if ((pstruNtrDataInfo = RRM_NtrDataGetFreeResReqNode()) == C_SYS_NULL)
            {
                //ALARM(ALARM_ID_WNC_RRM_EXT_GET_NODE_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                return;
            }

            RRM_NtrDataAddNewReqNodeInfo(pstruNtrDataInfo, pstruReqSigInfo->astruResReqDpchInfo[u16Loop], pstruReqSigInfo->u8SrcId);

            /*将该请求节点放入busy链表*/
            RRM_NtrDataInsertNode2BusyList(pstruNtrDataInfo, pstruBusyList); 
        }
    }

    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250908      Create   
*****************************************************************************/
void RRM_NtrCheckDelReqNode(STRU_RRM_RES_REQ_SIG *pstruReqSigInfo, u8 u8IsNtrBoProc)
{
    u16 u16Loop = 0; 
    DTSS_DLLIST_T *pstruBusyList = C_SYS_NULL;
    STRU_RRM_NTR_DATA_NODE_INFO *pstruNtrDataInfo = C_SYS_NULL;
    u16 u16TsNum = 0, u16BlkNum = 0;
    STRU_RRM_NTR_DATA_NODE *pstruNode = C_SYS_NULL;

    pstruBusyList = g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList;
    pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_head(pstruBusyList);
    while(pstruNode != C_SYS_NULL)
    {
        pstruNtrDataInfo = &pstruNode->struNtrDataInfo;  
        if(pstruNtrDataInfo->u8SrcId != pstruReqSigInfo->u8SrcId)
        {
            pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruNode);
            continue;
        }
        
        for(u16Loop=0; u16Loop<pstruReqSigInfo->u16InfoNum; u16Loop++)
        {
            if((pstruNtrDataInfo->u8DstId == pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u8DstId)
				&& (pstruNtrDataInfo->u8Pri == pstruReqSigInfo->astruResReqDpchInfo[u16Loop].u8Pri))
            {
                break;         
            }
        }

        if(u16Loop<pstruReqSigInfo->u16InfoNum)
        {
            pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruNode);
            continue;           
        }
        else
        {
            if(1 == u8IsNtrBoProc)
            {
                /*优先级为0的PTT业务不延时删除，需要立即删除*/
                if(0 == pstruNtrDataInfo->u8Pri)
                {
					pstruNtrDataInfo->u8bWaitingDel = FALSE;//删除计时器已到，且已删除资源，需要置为false
					/*认为需要删除*/
					pstruNtrDataInfo->u16ReqDpchNum = 0;
					pstruNtrDataInfo->u16ReqSlotNum = 0; 
					pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruNode);   
					
					AOM_DebugInfo("RRM_NtrCheckDelReqNode no Delay del(ntr now del), waitingslot:%d, src:%d, dstid:%d, pri:%d, reqBlknum:%d, procBlknum:%d, selfid:%d\n"\
						, pstruNtrDataInfo->u16WaitingSlot, pstruNtrDataInfo->u8SrcId, pstruNtrDataInfo->u8DstId, pstruNtrDataInfo->u8Pri, pstruNtrDataInfo->u16ReqDpchNum, pstruNtrDataInfo->u16ProcDpchNum, g_u8MyNodeId);						  
                    continue;
				}
				
                if(TRUE != pstruNtrDataInfo->u8bWaitingDel)
                {
                    pstruNtrDataInfo->u8bWaitingDel = TRUE;
                    pstruNtrDataInfo->u16WaitingSlot = g_u32BoDelayDelContinueSlots;
                    pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruNode);  
                    
                    AOM_DebugInfo("RRM_NtrCheckDelReqNode Delay del(ntr start del) waitingslot:%d, src:%d, dstid:%d, pri:%d, reqBlknum:%d, procBlknum:%d, selfid:%d\n"\
                        , pstruNtrDataInfo->u16WaitingSlot, pstruNtrDataInfo->u8SrcId, pstruNtrDataInfo->u8DstId, pstruNtrDataInfo->u8Pri, pstruNtrDataInfo->u16ReqDpchNum, pstruNtrDataInfo->u16ProcDpchNum, g_u8MyNodeId);                       
                }              
                else
                {
                    if(0 == pstruNtrDataInfo->u16WaitingSlot)
                    {
                        pstruNtrDataInfo->u8bWaitingDel = FALSE;//删除计时器已到，且已删除资源，需要置为false
                        /*认为需要删除*/
                        pstruNtrDataInfo->u16ReqDpchNum = 0;
                        pstruNtrDataInfo->u16ReqSlotNum = 0; 
                        pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruNode);   

                        AOM_DebugInfo("RRM_NtrCheckDelReqNode Delay del(ntr now del), waitingslot:%d, src:%d, dstid:%d, pri:%d, reqBlknum:%d, procBlknum:%d, selfid:%d\n"\
                            , pstruNtrDataInfo->u16WaitingSlot, pstruNtrDataInfo->u8SrcId, pstruNtrDataInfo->u8DstId, pstruNtrDataInfo->u8Pri, pstruNtrDataInfo->u16ReqDpchNum, pstruNtrDataInfo->u16ProcDpchNum, g_u8MyNodeId);                          
                    }
                    else
                    {
                        AOM_DebugInfo("RRM_NtrCheckDelReqNode Delay del(ntr waiting del), waitingslot:%d, src:%d, dstid:%d, pri:%d, reqBlknum:%d, procBlknum:%d, selfid:%d\n"\
                            , pstruNtrDataInfo->u16WaitingSlot, pstruNtrDataInfo->u8SrcId, pstruNtrDataInfo->u8DstId, pstruNtrDataInfo->u8Pri, pstruNtrDataInfo->u16ReqDpchNum,pstruNtrDataInfo->u16ProcDpchNum, g_u8MyNodeId);                      

                        pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruNode);                      
                    }
                }
            }
            else
            {
                /*认为需要删除*/
                pstruNtrDataInfo->u16ReqDpchNum = 0;
                pstruNtrDataInfo->u16ReqSlotNum = 0; 
                pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruNode); 

                AOM_DebugInfo("RRM_NtrCheckDelReqNode() Delay del(not ntr, now del)--TEST, waitingslot:%d, src:%d, dstid:%d, pri:%d, reqBlknum:%d, procBlknum:%d, selfid:%d\n"\
                    , pstruNtrDataInfo->u16WaitingSlot, pstruNtrDataInfo->u8SrcId, pstruNtrDataInfo->u8DstId, pstruNtrDataInfo->u8Pri, pstruNtrDataInfo->u16ReqDpchNum, pstruNtrDataInfo->u16ProcDpchNum, g_u8MyNodeId);                 
            }        
        }
    }

    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250915   create   
*****************************************************************************/
void RRM_NTRMaintainSelfDelayDelTTL(u32 u32Cnt)
{
    DTSS_DLLIST_T *pstruDlList = C_SYS_NULL;
    STRU_RRM_NTR_DATA_NODE *pstruNtrDataNode = C_SYS_NULL;
    
    pstruDlList = g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList;
    /*先将待删除资源的节点放入到pstruNewList中*/
    pstruNtrDataNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_head(pstruDlList);
    while (C_SYS_NULL != pstruNtrDataNode)
    {
        if(TRUE == pstruNtrDataNode->struNtrDataInfo.u8bWaitingDel)
        {
            if(pstruNtrDataNode->struNtrDataInfo.u16WaitingSlot > u32Cnt)
            {
                pstruNtrDataNode->struNtrDataInfo.u16WaitingSlot -= u32Cnt;
            }
            else
            {
                pstruNtrDataNode->struNtrDataInfo.u16WaitingSlot = 0;
            }
        }

        pstruNtrDataNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruNtrDataNode); 
    }
    
    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20251105      Create   
*****************************************************************************/
void RRM_NtrProcBoInfo(u16 u16Counter, STRU_RRM_ALLOC_INFO *pstruAllocInfo)
{
    u16 u16Loop = 0;
    STRU_RRM_RES_REQ_SIG struReqSigInfo = {0};

    struReqSigInfo.u8SrcId = g_u8MyNodeId;
    struReqSigInfo.u16InfoNum = u16Counter;

    for(u16Loop=0; u16Loop<struReqSigInfo.u16InfoNum; u16Loop++)
    {
        struReqSigInfo.astruResReqDpchInfo[u16Loop].u8DstId = pstruAllocInfo[u16Loop].u16DstId;
        struReqSigInfo.astruResReqDpchInfo[u16Loop].u8Pri = pstruAllocInfo[u16Loop].u8Pri;
        struReqSigInfo.astruResReqDpchInfo[u16Loop].u16SlotNum = pstruAllocInfo[u16Loop].u16TsNum;
		struReqSigInfo.astruResReqDpchInfo[u16Loop].u8SpeedLevel = pstruAllocInfo[u16Loop].u8SpeedLevel;
    }

    RRM_NtrDataListUpdateReqInfo(&struReqSigInfo, 1);

    /*如果本地资源表中有struReqSigInfo.u16SrcId的节点信息但是当前信令中没有,可能需要删除*/
    RRM_NtrCheckDelReqNode(&struReqSigInfo, 1);    

    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250912        Create   
*****************************************************************************/
void RRM_NtrUpdateNtrBusyListAllocResult()
{
    DTSS_DLLIST_T *pstruNtrBusyList = C_SYS_NULL, *pstruTempNtrBusyList = C_SYS_NULL;
    STRU_RRM_NTR_DATA_NODE *pstruResReq = C_SYS_NULL, *pstruResReqTemp = C_SYS_NULL;

    pstruTempNtrBusyList = g_struWncRrmNtrDataGlobalPara.pstruTempBusyNtrDataList;
    pstruNtrBusyList = g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList;  

	if (C_SYS_NULL == g_struWncRrmNtrDataGlobalPara.pstruTempBusyNtrDataList || C_SYS_NULL == g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList)
	{
        return;
	}
    
    if(0 != pstruNtrBusyList->u32Count)//可能导致内存异常
    {
        AOM_DebugInfo("RRM_NtrInfoRestore() Check err, pstruNtrBusyList->u32Count(%d)!=0, selfid:%d\n", pstruNtrBusyList->u32Count, g_u8MyNodeId);     
        RRM_ResExtListChange2Zero(pstruNtrBusyList);    
    }
    
    pstruResReqTemp = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_head(pstruTempNtrBusyList);
    while (pstruResReqTemp != C_SYS_NULL)
    {
        pstruResReq = pstruResReqTemp;
 
        dtss_dllist_delet(pstruTempNtrBusyList, (DTSS_DLLIST_NODE_T *) pstruResReqTemp);           

        RRM_NtrCreateBusyListDataResult(&pstruResReq->struNtrDataInfo, C_SYS_OK, pstruResReq, pstruNtrBusyList);
        
        pstruResReqTemp = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_head(pstruTempNtrBusyList);
    }

    RRM_ResExtListChange2Zero(g_struWncRrmNtrDataGlobalPara.pstruTempBusyNtrDataList);     

    return;
}
/****************************************************************************
* 功    能: 非簇首节点发送资源响应消息，只有收到簇首的资源确认消息才会发送该消息
* 修改历史：
* 001   20251202    Create  
*****************************************************************************/
void RRM_NoNtrNodeResRsponseSigEncode(u8 *pu8OutData, u16 *pu16OutDataLen)
{
    STRU_RRM_NTR_ALLOC_CONF *pstruInputSigInfo = C_SYS_NULL;
    u16                     u16NofBit = 0;     /*已经编码的bit个数*/
    u32                     u32BitStringValue = 0; /*bit串，有效bit放在最低位，即最右位*/
	u8                      u8LeftBit = 0;
	u16                     u16Loop = 0;
	u16                     u16DpchNum = 0;
	u8                      u8NtrId = 0;

	g_u32RrmTxCommonRspNum++;
	WNC_GetNtrNodeInfo(&u8NtrId);
	if ((0 == u8NtrId)||(u8NtrId > C_HL_MAX_NODE_NUM))
	{
        return;
	}

    /*本节点ID*/
    u32BitStringValue = g_u8MyNodeId;
    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 8);
    /*信令类型*/
    u32BitStringValue = ENUM_RRM_DATA_SIG_NTR_RES_RSP;
    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 2);

    /*簇首节点ID*/
    u32BitStringValue = u8NtrId;
    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 8); 

    u16DpchNum = g_struRrmDpchList.u16ResNum;
 
    for(u16Loop=0; u16Loop<u16DpchNum; u16Loop++)
    {
        if ((C_RRM_ENCODE_DPCH_BUSY == g_struRrmDpchList.astruDpchInfo[u16Loop].enumSlotState)
			&&(u8NtrId == g_struRrmDpchList.astruDpchInfo[u16Loop].struResUserInfo.u16SrcId))
        {
            u32BitStringValue = C_RRM_ENCODE_DPCH_BUSY;
            HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 1);            
		}
		else
		{
            u32BitStringValue = C_RRM_ENCODE_DPCH_IDLE;
            HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 1); 

		}
   
    }

    /*取整字节*/
    *pu16OutDataLen = (u16NofBit % 8 == 0) ? (u16)(u16NofBit / 8) : (u16)(u16NofBit / 8 + 1);     
    

    return;
}

/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20251203     Create  
*****************************************************************************/
s32 RRM_NoNtrNodeResRsponseSigDecode(u32 *pu32InBuf)
{
    u16                     u16NofBit = 0;/*已经解码的bit个数*/
    u32                     u32BitStringValue;/*bit串，有效bit放在最低位，即最右位*/ 
	u16                     u16Loop = 0;
	u8                      u8NtrId = 0;


    u16NofBit = 2;//前2bit已解析信令类型
    /*簇首节点ID*/
    HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 8);
    u8NtrId = (u8)u32BitStringValue;
	if (u8NtrId != g_u8MyNodeId)
	{
        
	    AOM_DebugInfo("RRM_NoNtrNodeResRsponseSigDecode() ntrid err, recv ntrid=%d, selfid:%d\n", u8NtrId, g_u8MyNodeId);	   
        return C_SYS_ERR;
	}

    for(u16Loop = 0; u16Loop < g_struRrmDpchList.u16ResNum; u16Loop++)
    {
        HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 1);
		g_au8NoNtrNodeRspInfo[u16Loop] = (u8)u32BitStringValue;


    }
	


    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 
* 修改历史： 
* 001   20250912    压缩编码       Create
*****************************************************************************/
s32 RRM_ResRsponseSigEncodeCompress(u8 *pu8InputSig, u8 *pu8OutData, u16 *pu16OutDataLen, u16 u16BytesLeft)
{
    STRU_RRM_NTR_ALLOC_CONF *pstruInputSigInfo = C_SYS_NULL;
    u16                     u16NofBit = 0, u16TempBit = 0, u16DataLenTemp = 0;     /*已经编码的bit个数*/
    u32                     u32BitStringValue = 0; /*bit串，有效bit放在最低位，即最右位*/
	u16                     u16DpchNum = 0;
	u8                      u8CompressIndexBits = 6;                // 编码块索引号使用6bit标识

	u8                      u8ComPressDpchOrPttIndex = 0;
	u8                      u8NtyCompessIndex = 0;
	u8                      u8CompressIndex = 0;
	u8 	                    u8DpchNumSort = 0;
    u32                     u32Index = 0; 
    u32                     u32IndexLoop = 0;	
    SYS_BOOL                      abRrmColumnStatus[C_WNC_DPCH_BLK_NUM]={0};	
    STRU_RRM_DPCH_COMPRESS_INDEX  astruCompressDpchSort[C_WNC_DPCH_BLK_NUM]={0};    
	
	memset(abRrmColumnStatus, FALSE, sizeof(abRrmColumnStatus[0])*C_WNC_DPCH_BLK_NUM);
    //memset(astruCompressDpchSort, 0, C_WNC_DPCH_BLK_NUM*sizeof(astruCompressDpchSort[0]));

    /*参数类型转换*/
    pstruInputSigInfo = (STRU_RRM_NTR_ALLOC_CONF *)pu8InputSig;
    u16DpchNum = g_struRrmDpchList.u16ResNum;
    u16NofBit = 2;//前两个bit表示资源信令类型

    /*业务资源信息*/ 
    for(u32Index=0; u32Index < u16DpchNum; u32Index++)
    {
        if(abRrmColumnStatus[u32Index])
        {
            continue;
        }
        abRrmColumnStatus[u32Index] = TRUE;
        if((pstruInputSigInfo->astruDpchInfo[u32Index].u8State == C_RRM_ENCODE_DPCH_IDLE)||(pstruInputSigInfo->astruDpchInfo[u32Index].u8State == C_RRM_ENCODE_DPCH_WAIT_DEL))
        {
            continue;
        }
        else
        {
            astruCompressDpchSort[u8DpchNumSort].u8IndexNumCounter = 1;
            astruCompressDpchSort[u8DpchNumSort].au8IndexRecord[0] = g_struRrmDpchList.astruDpchInfo[u32Index].u8ResIdx;
            memcpy(&astruCompressDpchSort[u8DpchNumSort].struDpchSort, &pstruInputSigInfo->astruDpchInfo[u32Index], sizeof(pstruInputSigInfo->astruDpchInfo[u32Index]));
            if(C_HL_NBR_BRDCST_ADDR == pstruInputSigInfo->astruDpchInfo[u32Index].u16DstId)
            {
                astruCompressDpchSort[u8DpchNumSort].u8IsNbr = TRUE;
            }
            else
            {
                astruCompressDpchSort[u8DpchNumSort].u8IsNbr = FALSE;
            }

        }   
        
        for(u32IndexLoop = u32Index+1; u32IndexLoop < u16DpchNum; u32IndexLoop++)
        {
            if(abRrmColumnStatus[u32IndexLoop])
            {
                continue;
            }

			if((pstruInputSigInfo->astruDpchInfo[u32Index].u16DstId == pstruInputSigInfo->astruDpchInfo[u32IndexLoop].u16DstId) \
			    && (pstruInputSigInfo->astruDpchInfo[u32Index].u16SrcId == pstruInputSigInfo->astruDpchInfo[u32IndexLoop].u16SrcId) \
			            && (pstruInputSigInfo->astruDpchInfo[u32Index].u8Pri == pstruInputSigInfo->astruDpchInfo[u32IndexLoop].u8Pri)
			            && (pstruInputSigInfo->astruDpchInfo[u32Index].u8IsDelay == pstruInputSigInfo->astruDpchInfo[u32IndexLoop].u8IsDelay))
			{
			    abRrmColumnStatus[u32IndexLoop] = TRUE;
	            astruCompressDpchSort[u8DpchNumSort].au8IndexRecord[astruCompressDpchSort[u8DpchNumSort].u8IndexNumCounter] \
	                = g_struRrmDpchList.astruDpchInfo[u32IndexLoop].u8ResIdx;
	            astruCompressDpchSort[u8DpchNumSort].u8IndexNumCounter++;
			}
			else
			{
			    continue;
			}                 
        }
         u8DpchNumSort += 1;
    }

	for(u32Index = 0; u32Index < u8DpchNumSort; u32Index++)
	{
	    astruCompressDpchSort[u32Index].u8IsDpchCompress = RRM_SetFlagIsDpchCompress(&astruCompressDpchSort[u32Index]);
	    if(TRUE != astruCompressDpchSort[u32Index].u8IsDpchCompress)
	    {
	        for(u32IndexLoop = 0; u32IndexLoop < astruCompressDpchSort[u32Index].u8IndexNumCounter; u32IndexLoop++)
			{
		        pstruInputSigInfo->astruDpchInfo[astruCompressDpchSort[u32Index].au8IndexRecord[u32IndexLoop]].bIsNoCompress = TRUE;
			}	    
	    }

	}
	  
	/*可压缩的资源块编码*/ 
	for(u32Index = 0; u32Index < u8DpchNumSort; u32Index++)
	{
        if(astruCompressDpchSort[u32Index].u8IsDpchCompress == TRUE)
		{
		    for(u8ComPressDpchOrPttIndex = 0; u8ComPressDpchOrPttIndex < astruCompressDpchSort[u32Index].u8IndexNumCounter; u8ComPressDpchOrPttIndex++)
			{  
			    if(0 == u8ComPressDpchOrPttIndex)
			    {
			        pstruInputSigInfo->au8ComPressIdx[u8NtyCompessIndex] = astruCompressDpchSort[u32Index].u8IndexNumCounter;
					u32BitStringValue = pstruInputSigInfo->au8ComPressIdx[u8NtyCompessIndex];
					HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, C_WNC_CODE_COMPRESS_MAX_DPCHNUM_LEN);
					u8NtyCompessIndex++; 
					
					u8CompressIndex = astruCompressDpchSort[u32Index].au8IndexRecord[u8ComPressDpchOrPttIndex];

			        /*时隙占用状态*/
				    u32BitStringValue = pstruInputSigInfo->astruDpchInfo[u8CompressIndex].u8State;
				    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 2);		
                    /*源节点*/
                    u32BitStringValue = pstruInputSigInfo->astruDpchInfo[u8CompressIndex].u16SrcId;
                    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 8); 				    
                    /*目的节点*/ 		        
                    u32BitStringValue = pstruInputSigInfo->astruDpchInfo[u8CompressIndex].u16DstId;
                    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 8);  
                    /*优先级*/ 		        
                    u32BitStringValue = pstruInputSigInfo->astruDpchInfo[u8CompressIndex].u8Pri;
                    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 2);					
                    /*速率档*/ 		        
                    u32BitStringValue = pstruInputSigInfo->astruDpchInfo[u8CompressIndex].u8SpeedLevel;
                    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 4);
                    /*生效标识*/ 		        
                    u32BitStringValue = pstruInputSigInfo->astruDpchInfo[u8CompressIndex].u8IsDelay;
                    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 1);					
			    }
			    pstruInputSigInfo->au8ComPressIdx[u8NtyCompessIndex] = astruCompressDpchSort[u32Index].au8IndexRecord[u8ComPressDpchOrPttIndex];

			    u32BitStringValue = pstruInputSigInfo->au8ComPressIdx[u8NtyCompessIndex]; 
                HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, C_WNC_CODE_COMPRESS_MAX_DPCHNUM_LEN); 			
					 
			    u8NtyCompessIndex++; 
	        }
	        
		}
     }

	pstruInputSigInfo->au8ComPressIdx[u8NtyCompessIndex] = 0;//本类编码完成后需要加上结束符
	u32BitStringValue = pstruInputSigInfo->au8ComPressIdx[u8NtyCompessIndex];
    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, C_WNC_CODE_COMPRESS_MAX_DPCHNUM_LEN); 		

	/*剩余块编码*/
    for(u32Index=0; u32Index < u16DpchNum; u32Index++)
    {  
        if((pstruInputSigInfo->astruDpchInfo[u32Index].u8State == C_RRM_ENCODE_DPCH_IDLE)||(pstruInputSigInfo->astruDpchInfo[u32Index].u8State == C_RRM_ENCODE_DPCH_WAIT_DEL))
        {
            u32BitStringValue = pstruInputSigInfo->astruDpchInfo[u32Index].u8State;
            HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 2); 	        
			continue;
        }
        else if(pstruInputSigInfo->astruDpchInfo[u32Index].bIsNoCompress)
        {
            u32BitStringValue = pstruInputSigInfo->astruDpchInfo[u32Index].u8State;
            HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 2); 
            
            u32BitStringValue = pstruInputSigInfo->astruDpchInfo[u32Index].u16SrcId;
            HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 8); 

            u32BitStringValue = pstruInputSigInfo->astruDpchInfo[u32Index].u16DstId;
            HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 8); 
			
            u32BitStringValue = pstruInputSigInfo->astruDpchInfo[u32Index].u8Pri;
            HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 2);
			
            u32BitStringValue = pstruInputSigInfo->astruDpchInfo[u32Index].u8SpeedLevel;
            HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 4);
			
            u32BitStringValue = pstruInputSigInfo->astruDpchInfo[u32Index].u8IsDelay;
            HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 1);			
        }
    }
                    
    /*取整字节*/
    *pu16OutDataLen = (u16NofBit % 8 == 0) ? (u16)(u16NofBit / 8) : (u16)(u16NofBit / 8 + 1); 
	*pu16OutDataLen += 1; //需要加上源节点ID的1个字节
    if(*pu16OutDataLen > u16BytesLeft)
    {
        AOM_DebugInfo("RRM_ResRsponseSigEncodeCompress() Err, encode overflow, u16NofBit:%d, *pu16OutDataLen:%d, u16BytesLeft:%d, selfid:%d\n"\
            , u16NofBit, *pu16OutDataLen, u16BytesLeft, g_u8MyNodeId); 
        return C_SYS_ERR;
    }
    
    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250910        Create   
*****************************************************************************/
SYS_STATUS RRM_ResRsponseSigOrganize(u8 u8PchType, u16 u16BytesLeft, u8 *pu8OutData, u16 *pu16OutDataLen)
{
    SYS_STATUS s32Ret = C_SYS_ERR;  
    u16  u16Fn = 0, u16Tsn = 0;
    u16  u16ResLoop = 0, u16Loop = 0, u16DpchNum = 0;
    u8   u8MaxNetSkip = 1, u8MaxSkipDstId = 1;
    STRU_RRM_NTR_ALLOC_CONF  struResRspSend = {0};
    ENUM_RRM_SIGNAL_TYPE enumSigType = ENUM_RRM_SIGNAL_RES_RSP;    
    STRU_SELF_RES_STATE_NODE_DPCH struSelfResStateNodeDpch = {0};
    STRU_RRM_ALLOC_INFO_LIST   struReqInfoConfirm = {0};
    u8  au8DescString[100] = {0};       

    u16DpchNum = g_struRrmDpchList.u16ResNum;

    memset(&struResRspSend, 0, sizeof(struResRspSend));
    
    /*确定如何分配现有dpch资源,并组装信令发送*/
    struResRspSend.u8Type = ENUM_RRM_DATA_SIG_RES_RSP;
    struResRspSend.u8NodeId = g_u8MyNodeId;

    /*处理节点的业务资源申请信息*/
    RRM_ProcWaitServList();

    /*填写空口信令字段*/
    RRM_SetRESNtyPduInfoDpch(&struResRspSend.astruDpchInfo[0],0); 

    {
        for(u16Loop=0; u16Loop<u16DpchNum; u16Loop++)
        {
            //if (ENUM_SLOT_STATE_IDLE != struResRspSend.astruDpchInfo[u16Loop].u8State)
            {
			    AOM_DebugInfo("DpchResProc() Send Rsp, ResIdx:%d,state:%d,Srcid:%d,DstId:%d,pri:%d,speedlev:%d,delay:%d\n"\
					 , u16Loop, struResRspSend.astruDpchInfo[u16Loop].u8State, struResRspSend.astruDpchInfo[u16Loop].u16SrcId, struResRspSend.astruDpchInfo[u16Loop].u16DstId,
					 struResRspSend.astruDpchInfo[u16Loop].u8Pri,struResRspSend.astruDpchInfo[u16Loop].u8SpeedLevel,struResRspSend.astruDpchInfo[u16Loop].u8IsDelay);		 

			}
        }
    } 

    /*资源信息压缩编码*/
	pu8OutData[0] = g_u8MyNodeId;
	pu8OutData[1] = (u8)ENUM_RRM_DATA_SIG_RES_RSP << 6;
    //RRM_ResRsponseSigEncode((u8 *)&struNtrConf, pu8OutData, pu16OutDataLen);
    s32Ret = RRM_ResRsponseSigEncodeCompress((u8 *)&struResRspSend, pu8OutData+1, pu16OutDataLen, u16BytesLeft);
    if(C_SYS_OK != s32Ret)
    {
        AOM_DebugInfo("RRM_ResRsponseSigEncodeCompress() overflow Err,DataLen:%d, u16BytesLeft:%d,selfid:%d\n", *pu16OutDataLen, u16BytesLeft, g_u8MyNodeId); 
        RRM_NtrInfoRestore();
		return C_SYS_ERR;
    }  
	
    RRM_NtrUpdateNtrBusyListAllocResult();

    AOM_DebugInfo("RRM_ResRsponseSigOrganize() send response u16EncodeBytes:%d, selfid:%d\n", *pu16OutDataLen, g_u8MyNodeId);     

      

    /*备份资源表*/
    memcpy(&g_struRrmDpchListBak, &g_struRrmDpchList, sizeof(g_struRrmDpchListBak));      

    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250909     Create  
*****************************************************************************/
void RRM_ResRspSigDecodeCompress(u32 *pu32InBuf, u8 *pu8Msg)
{
    STRU_RRM_NTR_ALLOC_CONF   *pstruSigInfo = C_SYS_NULL;
    u16                     u16NofBit = 0;/*已经解码的bit个数*/
    u32                     u32BitStringValue;/*bit串，有效bit放在最低位，即最右位*/ 
	u16                     u16DpchNum = 0;
	u8                      u8CompressIndexBits = 6;
	u16                     u16MaxResNum = C_WNC_NORMAL_MAX_DPCH_NUM;
	STRU_RRM_NTR_DPCH_INFO  struDpchUseNty;	
    SYS_BOOL                abRrmColumnStatus[C_HL_RRM_DPCH_BLK_NUM];
    
    u32                     u32Index = 0;
    u8                      u8CompressNum = 0; 
	u8                      u8ComPressNumAll = 0;
    u8                      u8CompressIndex = 0;
    u8                      u8DpchNumPerOne = 0;
    SYS_BOOL                bStart = FALSE;

    memset(&struDpchUseNty, 0, sizeof(struDpchUseNty));
    memset(abRrmColumnStatus, FALSE, sizeof(abRrmColumnStatus[0])*C_HL_RRM_DPCH_BLK_NUM);
    pstruSigInfo = (STRU_RRM_NTR_ALLOC_CONF *)pu8Msg;

    u16DpchNum = g_struRrmDpchList.u16ResNum;

	u16NofBit = 2;//前2bit是信令类型
  
	/*第一个如果是有压缩，则表示第一类压缩的资源块数，无压缩时，则表示结束符*/
    HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_COMPRESS_MAX_DPCHNUM_LEN);
    pstruSigInfo->au8ComPressIdx[u8ComPressNumAll] = (u8)u32BitStringValue;
	
	while(0 != pstruSigInfo->au8ComPressIdx[u8ComPressNumAll])
    {
        for (u8CompressNum = u8ComPressNumAll+1; u8CompressNum < pstruSigInfo->au8ComPressIdx[u8ComPressNumAll] + u8DpchNumPerOne + 1; u8CompressNum++)
		{
		    if (u8CompressNum == u8ComPressNumAll+1)
		    {
		        bStart = TRUE;
		    }
		    if(bStart)
		    {
		        bStart = FALSE;
		        /*时隙状态*/
		        HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)2);
		        struDpchUseNty.u8State = u32BitStringValue;

			    if(C_RRM_ENCODE_DPCH_BUSY == struDpchUseNty.u8State)
        	    {
        	        /*源节点*/
                    HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 8);
                    struDpchUseNty.u16SrcId = (u16)u32BitStringValue;
				    /*参数有效性校验*/
				    if(!IS_UNICAST_ADDR(struDpchUseNty.u16SrcId))
				    {
				        AOM_DebugInfo("ResRspSigDecode(),rcv para err, u16SrcId:%d\n", struDpchUseNty.u16SrcId);    
				        //return;
				    }					
                    /*目的节点*/
                    HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 8);
                    struDpchUseNty.u16DstId = (u16)u32BitStringValue;
				    /*参数有效性校验*/
				    if((0 == struDpchUseNty.u16DstId)||(struDpchUseNty.u16DstId > C_HL_ALL_BRDCST_ADDR))
				    {
				        AOM_DebugInfo("RequestSigDecode(),rcv para err, u16DstId:%d\n", struDpchUseNty.u16DstId);    
				        //return;
				    }  
					/*优先级*/
                    HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 2);
                    struDpchUseNty.u8Pri = (u8)u32BitStringValue;					
					/*速率档*/
                    HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 4);
                    struDpchUseNty.u8SpeedLevel = (u8)u32BitStringValue;	
					/*生效标识*/
                    HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 1);
                    struDpchUseNty.u8IsDelay = (u8)u32BitStringValue;					
        		 }
        		 HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,C_WNC_CODE_COMPRESS_MAX_DPCHNUM_LEN);
    		     pstruSigInfo->au8ComPressIdx[u8CompressNum] = (u8)u32BitStringValue;
    		     
    		     u8CompressIndex =  pstruSigInfo->au8ComPressIdx[u8CompressNum];
    		     if (u8CompressIndex >= C_HL_RRM_DPCH_BLK_NUM)
    		     {
                     AOM_DebugInfo("%s, DpchIndex ERR u8CompressIndex:%d, u16MaxResNum:%d, selfid:%d\n"\
                         , _FILE_, u8CompressIndex, u16MaxResNum, g_u8MyNodeId);       		                      
    		     }
    		     else
    		     {
    		         abRrmColumnStatus[u8CompressIndex] = TRUE;
    		     } 

    		     memcpy(&pstruSigInfo->astruDpchInfo[u8CompressIndex], &struDpchUseNty, sizeof(struDpchUseNty));  

		     }
		     else
		     {
		         HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, C_WNC_CODE_COMPRESS_MAX_DPCHNUM_LEN);
    		     pstruSigInfo->au8ComPressIdx[u8CompressNum] = (u8)u32BitStringValue; 		    

    		     u8CompressIndex =  pstruSigInfo->au8ComPressIdx[u8CompressNum];

		         if(u8CompressIndex < C_HL_RRM_DPCH_BLK_NUM)
		         {
		             abRrmColumnStatus[u8CompressIndex] = TRUE;                
		         }
		         else
		         {
                     AOM_DebugInfo("%s, DpchIndex ERR u8CompressIndex:%d, u16MaxResNum:%d, selfid:%d\n"\
                         , _FILE_, u8CompressIndex, u16MaxResNum,g_u8MyNodeId); 		                              
		         }

		         memcpy(&pstruSigInfo->astruDpchInfo[u8CompressIndex], &struDpchUseNty, sizeof(struDpchUseNty));
		     }
		 }
		
         memset(&struDpchUseNty, 0, sizeof(struDpchUseNty));
         u8DpchNumPerOne += (pstruSigInfo->au8ComPressIdx[u8ComPressNumAll] + 1);
         u8ComPressNumAll = u8CompressNum;
		 HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, C_WNC_CODE_COMPRESS_MAX_DPCHNUM_LEN);
		 pstruSigInfo->au8ComPressIdx[u8ComPressNumAll] = (u8)u32BitStringValue;
		
     }  
		 
    for(u32Index=0; u32Index<u16DpchNum; u32Index++)
    {
        /*如果该业务块已经压缩解码过,跳过,继续下一个块*/
        if (abRrmColumnStatus[u32Index])
    	{
            continue;
    	}
    	
        HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 2);
        pstruSigInfo->astruDpchInfo[u32Index].u8State = (u8)u32BitStringValue;

        if(C_RRM_ENCODE_DPCH_BUSY == pstruSigInfo->astruDpchInfo[u32Index].u8State)
        {
            HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 8);
            pstruSigInfo->astruDpchInfo[u32Index].u16SrcId = (u16)u32BitStringValue;

            HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 8);
            pstruSigInfo->astruDpchInfo[u32Index].u16DstId = (u16)u32BitStringValue;

            HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 2);
            pstruSigInfo->astruDpchInfo[u32Index].u8Pri = (u8)u32BitStringValue;

            HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 4);
            pstruSigInfo->astruDpchInfo[u32Index].u8SpeedLevel = (u8)u32BitStringValue;
			
            HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 1);
            pstruSigInfo->astruDpchInfo[u32Index].u8IsDelay = (u8)u32BitStringValue;

        }
	       
   }
	
    /*取整字节*/
    u16NofBit = u16NofBit + 8 - u16NofBit % 8;

    return;
}

/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250909     Create  
*****************************************************************************/
void RRM_ResReqSigDecode(u32 *pu32InBuf, u8 *pu8Msg)
{
    STRU_RRM_RES_REQ_SIG   *pstruSigInfo = C_SYS_NULL;
    u16                     u16NofBit = 0;/*已经解码的bit个数*/
    u32                     u32BitStringValue;/*bit串，有效bit放在最低位，即最右位*/ 
	u16                     u16Loop = 0;
	u8                      u8NtrId = 0;
	u8                      u8SignalType = U8_INVALID;
	STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;

    pstruSigInfo = (STRU_RRM_RES_REQ_SIG *)pu8Msg;

    u16NofBit = 2;//前2bit已解析信令类型
    /*资源申请条目个数*/
    HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 3);
    pstruSigInfo->u16InfoNum = (u16)u32BitStringValue;

    for(u16Loop = 0; u16Loop < pstruSigInfo->u16InfoNum; u16Loop++)
    {
        /*dstid*/
        HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 8);
        pstruSigInfo->astruResReqDpchInfo[u16Loop].u8DstId = (u8)u32BitStringValue;     
        /*pri*/
        HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 2);
        pstruSigInfo->astruResReqDpchInfo[u16Loop].u8Pri = (u8)u32BitStringValue; 
        /*speedlevel*/
        HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 4);
        pstruSigInfo->astruResReqDpchInfo[u16Loop].u8SpeedLevel = (u8)u32BitStringValue;  
        /*slotnum*/
        HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 8);
        pstruSigInfo->astruResReqDpchInfo[u16Loop].u16SlotNum = (u16)u32BitStringValue; 


    }

	/*解析信令类型，是否有普通节点资源响应消息*/
    /*信令类型*/
    HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 2);	
	u8SignalType = (u8)u32BitStringValue;
	if (ENUM_RRM_DATA_SIG_NTR_RES_RSP != u8SignalType)
	{	    
        return;

	}
	g_u32RrmCommonRspRcvNum++;
    /*簇首节点ID*/
    HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 8);
    u8NtrId = (u8)u32BitStringValue;
	if (u8NtrId != g_u8MyNodeId)
	{
	    AOM_DebugInfo("RRM_ResReqSigDecode() ntrid err, recv ntrid=%d, selfid:%d\n", u8NtrId, g_u8MyNodeId);	   
        return;
	}

    for(u16Loop = 0; u16Loop < g_struRrmDpchList.u16ResNum; u16Loop++)
    {
        HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue, 1);
		g_au8NoNtrNodeRspInfo[u16Loop] = (u8)u32BitStringValue;

        pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16Loop];
		if (ENUM_SLOT_STATE_IDLE == pstruDpchInfo->enumSlotState)
		{
            continue;
		}
		if (ENUM_SLOT_STATE_WAITING_DEL == pstruDpchInfo->enumSlotState)
		{
            if ((pstruSigInfo->u8SrcId == pstruDpchInfo->struResUserInfo.u16SrcId)&&(0 == g_au8NoNtrNodeRspInfo[u16Loop]))
            {
                RRM_DpchInfoInit(pstruDpchInfo);
			}
		}
        else if ((ENUM_SLOT_STATE_BUSY == pstruDpchInfo->enumSlotState)
			&&(g_u8MyNodeId == pstruDpchInfo->struResUserInfo.u16SrcId)
			&&((pstruSigInfo->u8SrcId == pstruDpchInfo->struResUserInfo.u16DstId)||(C_HL_ALL_BRDCST_ADDR == pstruDpchInfo->struResUserInfo.u16DstId)))
        {
            if (1 == g_au8NoNtrNodeRspInfo[u16Loop])
            {
                pstruDpchInfo->struResUserInfo.u8IsDelay = 0;
			}
		}

    }	



    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250905           Create  
*****************************************************************************/
void RRM_ResReqSigEncode(u8 *pu8InputSig, u8 *pu8OutData, u16 *pu16OutDataLen)
{
    STRU_RRM_RES_REQ_SIG    *pstruInputSigInfo = C_SYS_NULL;
    u16                     u16NofBit = 0;     /*已经编码的bit个数*/
    u32                     u32BitStringValue = 0; /*bit串，有效bit放在最低位，即最右位*/
	u8                      u8LeftBit = 0;
	u16                     u16Loop = 0;
	u8                      u8NtrId = 0;

    /*参数类型转换*/
    pstruInputSigInfo = (STRU_RRM_RES_REQ_SIG *)pu8InputSig;
 
    /*本节点ID*/
    u32BitStringValue = pstruInputSigInfo->u8SrcId;
    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 8);
    /*信令类型*/
    u32BitStringValue = pstruInputSigInfo->u8Type;
    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 2);

    /*申请资源条目个数*/
    u32BitStringValue = pstruInputSigInfo->u16InfoNum;
    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 3);   

    for(u16Loop=0; u16Loop<pstruInputSigInfo->u16InfoNum; u16Loop++)
    {
        /*dstid*/
        u32BitStringValue = pstruInputSigInfo->astruResReqDpchInfo[u16Loop].u8DstId;
        HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 8);     
        /*pri*/
        u32BitStringValue = pstruInputSigInfo->astruResReqDpchInfo[u16Loop].u8Pri;
        HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 2);
        /*speedlevel*/
        u32BitStringValue = pstruInputSigInfo->astruResReqDpchInfo[u16Loop].u8SpeedLevel;
        HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 4); 
        /*num*/
        u32BitStringValue = pstruInputSigInfo->astruResReqDpchInfo[u16Loop].u16SlotNum;
        HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 8);
      
    }
    /*判断是否需要发送资源响应消息给簇首，簇首节点获取有效才发送，否则不发送*/
	if (TRUE == g_u8RrmNeedSendRspSignal)
	{
		g_u32RrmTxCommonRspNum++;
		WNC_GetNtrNodeInfo(&u8NtrId);
		if ((0 < u8NtrId)||(u8NtrId <= C_HL_MAX_NODE_NUM))
		{	
		    /*信令类型*/
		    u32BitStringValue = ENUM_RRM_DATA_SIG_NTR_RES_RSP;
		    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 2);

		    /*簇首节点ID*/
		    u32BitStringValue = u8NtrId;
		    HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 8); 

		    for(u16Loop=0; u16Loop<g_struRrmDpchList.u16ResNum; u16Loop++)
		    {
		        if ((C_RRM_ENCODE_DPCH_BUSY == g_struRrmDpchList.astruDpchInfo[u16Loop].enumSlotState)
					&&(u8NtrId == g_struRrmDpchList.astruDpchInfo[u16Loop].struResUserInfo.u16SrcId))
		        {
		            u32BitStringValue = C_RRM_ENCODE_DPCH_BUSY;
		            HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 1);            
				}
				else
				{
		            u32BitStringValue = C_RRM_ENCODE_DPCH_IDLE;
		            HL_u32ByteConvertbitFlow((u8*)pu8OutData, &u16NofBit, u32BitStringValue, 1); 

				}
		   
		    }  
		}
        g_u8RrmNeedSendRspSignal = FALSE;
	}

    /*取整字节*/
    *pu16OutDataLen = (u16NofBit % 8 == 0) ? (u16)(u16NofBit / 8) : (u16)(u16NofBit / 8 + 1);      
    

    return;
}

/****************************************************************************
* 功    能: 处理收到的资源请求消息
* 修改历史：
* 001   20250905       Create   
*****************************************************************************/
void RRM_ResReqestSigRcv(u8 u8SrcId,u8 *pu8Data, u16 u16DataLen)
{
    u16 u16Loop = 0;
    SYS_STATUS s32Ret = C_SYS_OK; 
    u16 u16SrcId = 0;
    s16 s16NodeAvgSinr = 0; 
    u8 u8SubNetFlag = 0, u8Loop = 0; 
    u16 u16Fn = 0;
    u16 u16Tsn = 0;
    u8  u8NtrId = U8_INVALID;
    u8  u8NtrMaxHops = U8_INVALID;
	ENUM_HL_CFG_TYPE enumCfgType = ENUM_HL_CFG_TYPE_ADD;
    STRU_RRM_RES_REQ_SIG struReqSigInfo = {0};
	STRU_RRM_NTR_ALLOC_CONF struReqInfoRcv = {0};
	STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;
	STRU_RRM_RES_USER_INFO struUserPara = {0};
	
	g_u32RrmReqestRcvNum++;
    AOM_DebugInfo("RRM_ResReqestSigRcv,u16SrcId:%d,datalen:%d\n",u8SrcId,u16DataLen);  
    /*资源申请信令,MAC收到后都上报给RRM。非主台节点可以不处理*/
    WNC_GetNtrNodeInfo(&u8NtrId);
    if(U8_INVALID == u8NtrId)
    {
        /*没有形成有效的NTR节点,丢弃收到的资源申请信令*/
        AOM_DebugInfo("RRM_ResReqestSigRcv(), Discard rcvmsg, No exist u8NtrId:%d, u16SrcId:%d, u16MyId:%d\n", u8NtrId, struReqSigInfo.u8SrcId, g_u8MyNodeId);  
        return;
    }

    /*自己不是主台节点,丢弃收到的信令*/
    if(u8NtrId != g_u8MyNodeId)
    {
        /*本节点不是NTR节点,丢弃收到的资源申请信令*/
        AOM_DebugInfo("RRM_ResReqestSigRcv(), Discard rcvmsg, Not u8NtrId:%d, u16SrcId:%d, u16MyId:%d\n", u8NtrId, struReqSigInfo.u8SrcId, g_u8MyNodeId);  
        return;    
    }

	struReqSigInfo.u8SrcId = u8SrcId;
    /*解析消息内容*/
    RRM_ResReqSigDecode((u32 *)pu8Data, (u8 *)&struReqSigInfo);

    AOM_DebugInfo("Recv Requst, u16SrcId:%d, u16InfoNum:%d, selfid:%d\n", struReqSigInfo.u8SrcId, struReqSigInfo.u16InfoNum, g_u8MyNodeId);      

    {
        for(u16Loop=0; u16Loop<struReqSigInfo.u16InfoNum; u16Loop++)
        {
           AOM_DebugInfo("Recv Requst, No:%d, reqDpch:%d-%d-%d-%d(dstid,pri,speedlev,TSnum)\n"\
                ,u16Loop, struReqSigInfo.astruResReqDpchInfo[u16Loop].u8DstId, struReqSigInfo.astruResReqDpchInfo[u16Loop].u8Pri, struReqSigInfo.astruResReqDpchInfo[u16Loop].u8SpeedLevel,struReqSigInfo.astruResReqDpchInfo[u16Loop].u16SlotNum);         
        }
    }     
    

    /*参数有效性校验*/
    if(!IS_UNICAST_ADDR(struReqSigInfo.u8SrcId))
    {
        AOM_DebugInfo("RRM_ResReqestSigRcv(), Discard rcvmsg, rcv para err u8NtrId:%d, u16SrcId:%d, u16MyId:%d\n", u8NtrId, struReqSigInfo.u8SrcId, g_u8MyNodeId);    
        return;
    }
  
	g_au32NtrRcvResRequestTTL[u8SrcId] =  g_u32ResReqNodeTTL;
    g_u8RrmRcvRequestSignalFlag = TRUE;

    /*查找是否已有节点记录,更新ntrbusy链表*/
    RRM_NtrDataListUpdateReqInfo(&struReqSigInfo, 0);
    /*如果本地资源表中有struReqSigInfo.u16SrcId的节点信息但是当前信令中没有,可能需要删除*/
    RRM_NtrCheckDelReqNode(&struReqSigInfo, 0);

//    for(u16Loop=0; u16Loop<6; u16Loop++)
//    {	 
//
//		 AOM_DebugInfo("RRM_DpchTableInfo, ResIdx:%d,state:%d,Srcid:%d,DstId:%d,pri:%d,speedlevel:%d\n"\
//			  , u16Loop, g_struRrmDpchList.astruDpchInfo[u16Loop].enumSlotState, g_struRrmDpchList.astruDpchInfo[u16Loop].struResUserInfo.u16SrcId, g_struRrmDpchList.astruDpchInfo[u16Loop].struResUserInfo.u16DstId,
//			  g_struRrmDpchList.astruDpchInfo[u16Loop].struResUserInfo.u8ServPri,g_struRrmDpchList.astruDpchInfo[u16Loop].struResUserInfo.u8SpeedLevel);		  
//		 
//
//    }     
    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250908       Create   
*****************************************************************************/
void RRM_ResRsponseSigRcv(u8 u8SrcId,u8 *pu8Data, u16 u16DataLen)
{
    u16  u16Loop = 0;
    u16  u16Fn = 0, u16Tsn = 0;
    u8   u8SubNetFlag = 0;    
    STRU_RRM_NTR_ALLOC_CONF struResConf = {0};
    STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;
	STRU_RRM_DPCH_INFO *pstruDpchInfoBak = C_SYS_NULL;
    STRU_RRM_RES_USER_INFO struUserPara = {0};
    ENUM_HL_CFG_TYPE enumCfgType = ENUM_HL_CFG_TYPE_ADD;
    STRU_SELF_RES_STATE_NODE_DPCH struSelfResStateNodeDpch = {0};   
    u16 u16FrameNum = U16_INVALID, u16TimeSlotNum = U16_INVALID;
    u16 u16DpchNum = 0;
	u8  u8NtrId = 0;

	g_u32RrmNtrRspRcvNum++;
    u16DpchNum = RRM_GetDpchNum();
	
	WNC_GetNtrNodeInfo(&u8NtrId);
	if ((0 == u8NtrId)||(u8NtrId > C_HL_MAX_NODE_NUM))
	{
	    AOM_DebugInfo("RRM_ResRsponseSigRcv,ntr err,u8NtrId:%d,selfid:%d\n", u8NtrId,g_u8MyNodeId);
        return;
	}

    memset(&struResConf, 0, sizeof(struResConf));  

	struResConf.u8NodeId = u8SrcId;

    RRM_ResRspSigDecodeCompress((u32 *)pu8Data, (u8 *)&struResConf);

	AOM_DebugInfo("RRM_ResRsponseSigRcv,u8SrcId:%d,u16DataLen:%d,selfid:%d\n", struResConf.u8NodeId,u16DataLen,g_u8MyNodeId);		 
    #if 0
    {
        for(u16Loop=0; u16Loop<u16DpchNum; u16Loop++)
        {
            AOM_DebugInfo("RRM_ResRsponseSigRcv,ResIdx:%d,state:%d,SrcId:%d,DstId:%d,pri:%d,speedlev:%d,delay:%d\n"\
                , u16Loop, struResConf.astruDpchInfo[u16Loop].u8State, struResConf.astruDpchInfo[u16Loop].u16SrcId, struResConf.astruDpchInfo[u16Loop].u16DstId, 
                struResConf.astruDpchInfo[u16Loop].u8Pri,struResConf.astruDpchInfo[u16Loop].u8SpeedLevel,struResConf.astruDpchInfo[u16Loop].u8IsDelay);         
        }
    }    
    #endif
    /*根据收到的资源确认信息,更新本地dpch资源表*/
    memset(&g_struRrmReqInfoConfirm, 0, sizeof(g_struRrmReqInfoConfirm));
    for(u16Loop=0; u16Loop<u16DpchNum; u16Loop++)
    {
        enumCfgType = ENUM_HL_CFG_TYPE_ADD;
        
        pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16Loop];
        
        if((C_RRM_ENCODE_DPCH_IDLE == struResConf.astruDpchInfo[u16Loop].u8State))
        {
            RRM_DpchInfoInit(pstruDpchInfo);
            
        }
		else if (C_RRM_ENCODE_DPCH_WAIT_DEL == struResConf.astruDpchInfo[u16Loop].u8State)
		{
		    pstruDpchInfo->enumSlotState = ENUM_SLOT_STATE_WAITING_DEL;
			if (g_u8MyNodeId == pstruDpchInfo->struResUserInfo.u16SrcId)
			{
                g_u8RrmNeedSendRspSignal = TRUE;
			}

		}
        else
        {
            /*收到簇首节点的资源确认消息，可以更新本地的主资源表*/
            RRM_SetUserPara(&struUserPara, struResConf.astruDpchInfo[u16Loop].u16SrcId,struResConf.astruDpchInfo[u16Loop].u16DstId, struResConf.astruDpchInfo[u16Loop].u8Pri, struResConf.astruDpchInfo[u16Loop].u8SpeedLevel);   
            if(ENUM_SLOT_STATE_IDLE != pstruDpchInfo->enumSlotState)
            {
                enumCfgType = ENUM_HL_CFG_TYPE_RECFG;     
            }
            RRM_ModifyUser2ResDpch(enumCfgType, ENUM_SLOT_STATE_BUSY, struUserPara, pstruDpchInfo);
			pstruDpchInfo->u8IsConfirm = TRUE;
			/*判断是簇首占用资源且生效标识为1，目的节点是本节点，则需要发送资源响应消息*/
            if ((u8NtrId == struResConf.astruDpchInfo[u16Loop].u16SrcId)&&((g_u8MyNodeId == struResConf.astruDpchInfo[u16Loop].u16DstId)||
				(C_HL_ALL_BRDCST_ADDR == struResConf.astruDpchInfo[u16Loop].u16DstId))&&(1 == struResConf.astruDpchInfo[u16Loop].u8IsDelay))
            {
                g_u8RrmNeedSendRspSignal = TRUE;
			}

        }

        RRM_UpdateResConfirmNodeInfo(pstruDpchInfo, &g_struRrmReqInfoConfirm);
		AOM_DebugInfo("RRM_ResRsponseSigRcv,ResIdx:%d,state:%d,SrcId:%d,DstId:%d,pri:%d,speedlev:%d,delay:%d\n"\
			, u16Loop, pstruDpchInfo->enumSlotState, pstruDpchInfo->struResUserInfo.u16SrcId, pstruDpchInfo->struResUserInfo.u16DstId, 
			pstruDpchInfo->struResUserInfo.u8ServPri,pstruDpchInfo->struResUserInfo.u8SpeedLevel,pstruDpchInfo->struResUserInfo.u8IsDelay); 		
		
    }

    for(u16Loop=0; u16Loop<g_struRrmReqInfoConfirm.u16Counter; u16Loop++)
    {
        AOM_DebugInfo("DpchResProc() Recv RequstRsp, ConfirmInfo, allnum:%d, no:%d, slotnum:%d,dpchnum:%d,dstid:%d,pri:%d,speedlev:%d,selfid:%d\n"\
            , g_struRrmReqInfoConfirm.u16Counter, u16Loop, g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop].u16TsNum, g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop].u16DpchNum, g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop].u16DstId, 
            g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop].u8Pri,g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop].u8SpeedLevel, g_u8MyNodeId);         
    }
         
    /*备份资源表*/
    memcpy(&g_struRrmDpchListBak, &g_struRrmDpchList, sizeof(g_struRrmDpchListBak));        
    
    return;
}

void RRM_NoNtrNodeResRspSigRcv(u8 u8SrcId,u8 *pu8Data, u16 u16DataLen)
{
    u16 u16Loop = 0;
	s32 s32Ret = 0;
	STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;

	g_u32RrmCommonRspRcvNum++;
    AOM_DebugInfo("RRM_NoNtrNodeResRspSigRcv,u16SrcId:%d,0x%x,0x%x,0x%x,0x%x,0x%x\n",u8SrcId,
		pu8Data[0],pu8Data[1],pu8Data[2],pu8Data[3],pu8Data[4]);
	
    s32Ret = RRM_NoNtrNodeResRsponseSigDecode((u32 *)pu8Data);
	if (C_SYS_OK != s32Ret)
	{
        return;
	}

    for(u16Loop=0; u16Loop < g_struRrmDpchList.u16ResNum; u16Loop++)
    {
        pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16Loop];
		if (ENUM_SLOT_STATE_IDLE == pstruDpchInfo->enumSlotState)
		{
            continue;
		}
		if (ENUM_SLOT_STATE_WAITING_DEL == pstruDpchInfo->enumSlotState)
		{
            if ((u8SrcId == pstruDpchInfo->struResUserInfo.u16SrcId)&&(0 == g_au8NoNtrNodeRspInfo[u16Loop]))
            {
                RRM_DpchInfoInit(pstruDpchInfo);
			}
		}
        else if ((ENUM_SLOT_STATE_BUSY == pstruDpchInfo->enumSlotState)
			&&(g_u8MyNodeId == pstruDpchInfo->struResUserInfo.u16SrcId)
			&&((u8SrcId == pstruDpchInfo->struResUserInfo.u16DstId)||(C_HL_ALL_BRDCST_ADDR == pstruDpchInfo->struResUserInfo.u16DstId)))
        {
            if (1 == g_au8NoNtrNodeRspInfo[u16Loop])
            {
                pstruDpchInfo->struResUserInfo.u8IsDelay = 0;
				AOM_DebugInfo("RRM_NoNtrNodeResRspSigRcv,rcv rsp:%d\n",u16Loop);
			}
		}
	}
	

	return;

}

/****************************************************************************
* 功    能: 组织数据资源请求消息发送,更新数据资源表
* 修改历史：
* 001   20250829    ljsh    Create   
*****************************************************************************/
SYS_STATUS RRM_ResReqestSigOrganize(u8 u8PchType, u8 u8SubNetFlag,  u16 u16BytesLeft, u8 *pu8OutData, u16 *pu16OutDataLen)
{
    /*ENUM_PCH_TYPE_INVALID*/
    //static u16 u16StaticInfoNum[C_HL_MAX_NODE_NUM + 1] = {0};
    u16 u16Loop = 0;
    STRU_RRM_RES_REQ_SIG  struResReqSig = {0};
    u8  u8MaxSkipDstId = 1, u8MaxNetSkip = 1;
    ENUM_RRM_SIGNAL_TYPE enumSigType = ENUM_RRM_SIGNAL_RES_REQ;
    u8 u8IndSubnetFlag = 0;
    u16 u16Fn = 0, u16Tsn = 0;
    u8 u8MaxHops = U8_INVALID, u8RetHops = U8_INVALID;
    u8 u8NtrId = U8_INVALID, u8NtrMaxHops = U8_INVALID;
	s32 s32Ret = 0;
	STRU_RRM_NTR_ALLOC_CONF  struReqAlloc = {0};

	u16 u16NodeId = g_u8MyNodeId;
  
    {
        AOM_DebugInfo("RRM_ResReqestSigOrganize(), u8PchType:%d, u16FnTsn:%d-%d, g_u8RrmNeedSendSignal:%d, g_struRrmReqInfo.u16Counter:%d\n"\
            , u8PchType, u16Fn, u16Tsn, g_u8RrmNeedSendSignal, g_struRrmReqInfo.u16Counter); 
    }       
    memset(&struReqAlloc, 0, sizeof(struReqAlloc));
    struReqAlloc.u8Type = ENUM_RRM_DATA_SIG_RES_REQ;
    struReqAlloc.u8NodeId = u16NodeId;
	
    memset(&struResReqSig, 0, sizeof(struResReqSig));
  
    /*确认是否有申请信令待发送*/
    if(TRUE != g_u8RrmNeedSendSignal)
    {
        AOM_DebugInfo("RRM_ResReqestSigOrganize(), no need send, g_u8RrmNeedSendSignal:%d, u16Counter:%d\n"\
            , g_u8RrmNeedSendSignal, g_struRrmReqInfo.u16Counter);   
        *pu16OutDataLen = 0; 
		/*判断是否需要发送资源响应消息给簇首*/
		if (TRUE == g_u8RrmNeedSendRspSignal)
		{
            RRM_NoNtrNodeResRsponseSigEncode(pu8OutData,pu16OutDataLen);

			g_u8RrmNeedSendRspSignal = FALSE;
			
	        AOM_DebugInfo("RRM_NoNtrNodeResRsponseSigEncode(),u16datalen:%d\n", *pu16OutDataLen); 			
		}
        return C_SYS_OK;
    }
  

    /*根据g_struRrmAllocInfoList中维护信息,填写资源申请信令,并发送给MAC*/
    if(g_struRrmReqInfo.u16Counter > C_RRM_ALLOC_MAX_INFO_NUM)
    {
        AOM_DebugInfo("RRM_ResReqestSigOrganize(),u16Counter too many,u16Counter:%d\n", g_struRrmReqInfo.u16Counter);         
        //return C_SYS_OK;  
		g_struRrmReqInfo.u16Counter = C_RRM_ALLOC_MAX_INFO_NUM;
    }
   
    /*填写申请信令结构*/    
    struResReqSig.u8SrcId = g_u8MyNodeId;
    struResReqSig.u8Type = ENUM_RRM_DATA_SIG_RES_REQ;
    struResReqSig.u16InfoNum = g_struRrmReqInfo.u16Counter;
    for(u16Loop=0; u16Loop<struResReqSig.u16InfoNum; u16Loop++)
    {
        //struResReqSig.astruResReqDpchInfo[u16Loop].u16DpchNum = g_struRrmReqInfo.astruAllocInfo[u16Loop].u16DpchNum;
        struResReqSig.astruResReqDpchInfo[u16Loop].u16SlotNum = g_struRrmReqInfo.astruAllocInfo[u16Loop].u16TsNum;        
        struResReqSig.astruResReqDpchInfo[u16Loop].u8DstId = g_struRrmReqInfo.astruAllocInfo[u16Loop].u16DstId;   
        struResReqSig.astruResReqDpchInfo[u16Loop].u8Pri = g_struRrmReqInfo.astruAllocInfo[u16Loop].u8Pri;
        struResReqSig.astruResReqDpchInfo[u16Loop].u8SpeedLevel = g_struRrmReqInfo.astruAllocInfo[u16Loop].u8SpeedLevel;

        {
            AOM_DebugInfo("Send Requst, u16SrcId:%d, u16InfoNum:%d, index:%d, reqDpch:%d-%d-%d(dstid,pri,TSnum), u16Tsn:%d, selfid:%d\n"\
                , struResReqSig.u8SrcId,struResReqSig.u16InfoNum, u16Loop, struResReqSig.astruResReqDpchInfo[u16Loop].u8DstId, struResReqSig.astruResReqDpchInfo[u16Loop].u8Pri, struResReqSig.astruResReqDpchInfo[u16Loop].u16SlotNum, u16Tsn, g_u8MyNodeId); 
        }  
    }
#if 0
    /*查找是否已有节点记录,更新ntrbusy链表*/
    RRM_NtrDataListUpdateReqInfo(&struResReqSig, 0);
	
    /*如果本地资源表中有struResReqSig.u16SrcId的节点信息但是当前信令中没有,可能需要删除*/
    RRM_NtrCheckDelReqNode(&struResReqSig, 0);	
    /*同步备份资源表*/
    memcpy(&g_struRrmDpchListBak,&g_struRrmDpchList,sizeof(g_struRrmDpchList));
    /*处理节点的业务资源申请信息*/
    RRM_ProcWaitServList();	

    /*填写空口信令字段*/
    RRM_SetRESNtyPduInfoDpch(&struReqAlloc.astruDpchInfo[0],1);

	RRM_NtrUpdateNtrBusyListAllocResult();
#endif
    /*资源信息压缩编码*/
    RRM_ResReqSigEncode((u8 *)&struResReqSig, pu8OutData, pu16OutDataLen);
    //s32Ret = RRM_ResRequestSigEncodeCompress((u8 *)&struResReqSig, pu8OutData, pu16OutDataLen, u16BytesLeft);
    //if(C_SYS_OK != s32Ret)
    //{
    //    return C_SYS_ERR;
    //}  


    AOM_DebugInfo("RRM_ResReqestSigOrganize() u16EncodeBytes:%d, selfid:%d\n", *pu16OutDataLen, g_u8MyNodeId);     


    /*填写完成,编码后发送给MAC*/
    //RRM_ResReqSigEncode((u8 *)&struResReqSig, pu8OutData, pu16OutDataLen);

    /*序列号+1*/
    g_u32ResReqSigSeq = (g_u32ResReqSigSeq+1)%C_RRM_RES_REQ_SIG_MAX_SEQ;

    /*其它资源相关信息更新*/
    g_u8RrmNeedSendSignal = FALSE;    
  
    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250905   create   
*****************************************************************************/
void RRM_TxProcResReqestSig(u8 u8PchType)
{
    u8 u8IndSubnetFlag = U8_INVALID;
    u8 u8TfiIndex = 2;
    s32 s32Ret = C_SYS_OK;
    u8 u8Idx = 0;
    u16 u16DataLen = 0;
    u8 au8EncodeData[C_HL_SHARE_SIG_MAX_LEN] = {0};
    u16 u16EncodeBitNum = 0;
    u32 u32BitStringValue = 0;
    u16 u16Temp = 0;
    u16 u16BytesLeft = 0; 
    u8 u8Type = 0;
	u8 u8Flag = 0; 
    u16 u16EncodeBytes = 0;
    u8 u8SubSigNum = 0;
    u8 u8MaxSubSigNum = 1;
    u8 u8NtrTtlRsv = 2;
    u8  u8NtrId = U8_INVALID, u8NtrMaxHops = U8_INVALID;
    u16 u16Fn = 0, u16Tsn = 0;
    u8  au8DescString[50] = {0};
    
    //memset(au8DescString, 0, 50*sizeof(u8));    

    //memset(&g_astruRrmDpchSndDataInfo[0], 0, C_RRM_MAX_DPCH_SIG_NUM*sizeof(STRU_RRM_NTR_DATA_INFO));    
    g_struWncMacData.u16Datalen = 0;
    u8TfiIndex = RATE_300K;   

    u16BytesLeft = g_au32DpchTfiByte[u8TfiIndex];
    g_u32RrmTxReqestInNum++;
    
    {
        AOM_DebugInfo("RRM_TxProcResReqestSig() selfid:%d\n",g_u8MyNodeId); 
    }    
    WNC_GetNtrNodeInfo(&u8NtrId);
    if(u8NtrId == g_u8MyNodeId)//簇首节点不发资源请求
    {

        return;
    }  
	

	RRM_ResReqestSigOrganize(u8PchType, u8IndSubnetFlag, u16BytesLeft, &au8EncodeData[0], &u16DataLen);
	if (u16DataLen == 0)
	{
        return;
	}
	else if (u16DataLen > u16BytesLeft)
	{
		AOM_DebugInfo("RRM_ResReqestSigOrganize(),datalen too long,u16DataLen:%d\n",u16DataLen);

        return;
	}
	g_struWncMacData.au8Data[0] = 0x32;//第一个字节是帧类型
    memcpy(&g_struWncMacData.au8Data[1], &au8EncodeData[0], u16DataLen);
    g_struWncMacData.u16Datalen = u16DataLen+1;


	g_u32RrmTxReqestOutNum++;
    //memcpy(au8DescString, "requestsignal Send:", 20);
    //WNC_PrintStringData(u16EncodeBytes, &au8EncodeData[0], au8DescString);
    #if 0
    /*发给MAC*/ 
	/*填写相关参数*/
	SP_GetSfnTsn(&g_struWncMacData.struMsgHeader.u16SuperFrameNum, &g_struWncMacData.struMsgHeader.u16FrameNum,&g_struWncMacData.struMsgHeader.u16TimeSlotNum, &g_struWncMacData.struMsgHeader.u16MicroSlotNum);
    g_struWncMacData.struMsgHeader.u16MsgType = O_RRMMAC_RES_SIGNAL_IND;

	memcpy(g_struWncMacData.au8Data,au8EncodeData,u16EncodeBytes);			
	/*用socket发给对端节点*/
	u32 u32len = u16EncodeBytes+sizeof(STRU_MSG_HEADER);
			
	sendto(s32Socket,(u8 *)&g_struWncMacData,u32len,0,(struct sockaddr *)&addr2,sizeof(struct sockaddr)); 

	sendto(s32Socket,(u8 *)&g_struWncMacData,u32len,0,(struct sockaddr *)&addr3,sizeof(struct sockaddr));
    #endif
	g_u8SendRequestSuccess = TRUE;
  
    return; 
}

/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250910   create   
*****************************************************************************/
void RRM_TxProcResRsponseSig(u8 u8PchType)
{
    u8 u8IndSubnetFlag = U8_INVALID;
    u8 u8TfiIndex = 2;
    s32 s32Ret = C_SYS_OK;
    u8 u8Idx = 0;
    //u8 au8Data[C_HL_SHARE_SIG_MAX_LEN] = {0};
    u16 u16DataLen = 0;
    u8 au8EncodeData[C_HL_SHARE_SIG_MAX_LEN] = {0};
    u16 u16EncodeBitNum = 0;
    u32 u32BitStringValue = 0, u32BitStringValueTemp = 0;
    u16 u16Temp = 0;
    u16 u16BytesLeft = 0; 
    u8 u8InvalidIdx = 0;
    u16 u16EncodeBytes = 0;
    u8 u8SubSigNum = 0;
    u8 u8MaxSubSigNum = 1;
    u8 u8NtrTtlRsv = C_WNC_NTRSIGNAL_HEADER_BYTES;
    u8  u8NtrId = U8_INVALID, u8NtrMaxHops = U8_INVALID;
    u16 u16FrameNum = U16_INVALID, u16TimeSlotNum = U16_INVALID, u16AirTsn= U16_INVALID;
    u16 u16StartLoc = U16_INVALID;
    u16 u16DelayTsNum = 0;
    u8  u8OutFlag = 1;
    u8  u8MaxHops = U8_INVALID, u8RetHops = U8_INVALID;
    SYS_BOOL bUpdateMode = FALSE;
    u8  u8Temp = 0;
    u8  au8DescString[50] = {0};
	u8  *pu8EncodeData = NULL;
	u8 u8NextTypeFlag = 0;
	u8 u8Type = 0;

    //memset(au8DescString, 0, 50*sizeof(u8));
    
    //memset(&g_astruRrmNtrSndDataInfo[0], 0, C_RRM_MAX_NTR_SIG_NUM*sizeof(STRU_RRM_NTR_DATA_INFO));    
    g_struWncMacData.u16Datalen = 0;
    u8TfiIndex = RATE_300K;   
    u16BytesLeft = g_au32DpchTfiByte[u8TfiIndex];   

//    if (TRUE != g_u8RrmRcvRequestSignalFlag)
//    {
//        return;
//	} 
    g_u32RrmTxNtrRspInNum++;
    WNC_GetNtrNodeInfo(&u8NtrId);
    if(u8NtrId != g_u8MyNodeId)//非簇首节点不发资源确认消息
    {

        return;
    }    
    /*资源确认消息组包*/
    RRM_ResRsponseSigOrganize(u8PchType,u16BytesLeft, &au8EncodeData[0], &u16DataLen);	  
	if (u16DataLen == 0)
	{
		AOM_DebugInfo("RRM_ResRsponseSigOrganize(),datalen zero\n");
	
        return;
	}
	else if (u16DataLen > u16BytesLeft)
	{
		AOM_DebugInfo("RRM_ResRsponseSigOrganize(),datalen too long,u16DataLen:%d\n",u16DataLen);
        g_u32ResRspLenTooLong++;
        return;
	}	
	g_struWncMacData.au8Data[0] = 0x32;//第一个字节是帧类型
    memcpy(&g_struWncMacData.au8Data[1], &au8EncodeData[0], u16DataLen);
    g_struWncMacData.u16Datalen = u16DataLen+1;

	u16EncodeBytes = u16DataLen;
	g_u32RrmTxNtrRspOutNum++;
#if 0	
	u16EncodeBytes += 1;
    /*组该时隙要发送的数据*/
    for(u8Idx = 0; u8Idx < C_RRM_MAX_NTR_SIG_NUM; u8Idx++)
    {
        /*组包格式:2bit信令类型+6bit信令长度+N字节信令内容*/
        if(TRUE == g_astruRrmNtrSndDataInfo[u8Idx].u8Flag)
        {
            pu8EncodeData = au8EncodeData+u16EncodeBytes;
			pu8EncodeData[0]=(g_astruRrmNtrSndDataInfo[u8Idx].u8NextTypeFlag<<7)|(g_astruRrmNtrSndDataInfo[u8Idx].u8Type<<5)|(((u8)g_astruRrmNtrSndDataInfo[u8Idx].u16DataLen)&0x1F);	
            /*拷贝数据*/
            memcpy((u8 *)pu8EncodeData+1, &g_astruRrmNtrSndDataInfo[u8Idx].au8Data[0], g_astruRrmNtrSndDataInfo[u8Idx].u16DataLen);
                /*字节取整*/
            u16EncodeBytes += g_astruRrmNtrSndDataInfo[u8Idx].u16DataLen+1;            

        }
    }   
#endif
    //memcpy(au8DescString, "ResponseSignalSend:", 20);
    //WNC_PrintStringData(u16EncodeBytes, &au8EncodeData[0], au8DescString);

	g_u8RrmRcvRequestSignalFlag = FALSE;
    #if 0
	/*填写相关参数*/
	SP_GetSfnTsn(&g_struWncMacData.struMsgHeader.u16SuperFrameNum, &g_struWncMacData.struMsgHeader.u16FrameNum,&g_struWncMacData.struMsgHeader.u16TimeSlotNum, &g_struWncMacData.struMsgHeader.u16MicroSlotNum);
    g_struWncMacData.struMsgHeader.u16MsgType = O_RRMMAC_RES_SIGNAL_IND;

	memcpy(g_struWncMacData.au8Data,au8EncodeData,u16EncodeBytes);			
	/*用socket发给对端节点*/
	u32 u32len = u16EncodeBytes+sizeof(STRU_MSG_HEADER);
			
	sendto(s32Socket,(u8 *)&g_struWncMacData,u32len,0,(struct sockaddr *)&addr2,sizeof(struct sockaddr)); 

	sendto(s32Socket,(u8 *)&g_struWncMacData,u32len,0,(struct sockaddr *)&addr3,sizeof(struct sockaddr)); 
    #endif
    AOM_DebugInfo("RRM_TxProcResRsponseSig() Send to MAC, u16EncodeBytes:%d\n",u16EncodeBytes);  	
    return; 
}
#if 0
/****************************************************************************
* 功    能:
* 修改历史：
*****************************************************************************/
void RRM_CfgWncMacResStInit(STRU_RRM_WNCMAC_DYN_RESOURCE_CFG *pstCfgSt)
{
    u32 u32I = 0;


    memset(pstCfgSt, 0, sizeof(STRU_RRM_WNCMAC_DYN_RESOURCE_CFG));

    pstCfgSt->u32DynCfgNum = 0;

    for (u32I = 0; u32I < C_RRM_PCH_DYN_CFG_NUM; u32I++)
    {
        pstCfgSt->astruDpchCfg[u32I].enumSlotConfigType = ENUM_WNCMAC_SLOT_CFG_INVALID;
        pstCfgSt->astruDpchCfg[u32I].struSlotResChannelInfo.bLinkFlag = FALSE;
        pstCfgSt->astruDpchCfg[u32I].struSlotResChannelInfo.u16LinkId = 0;
    }

    return;
}
#endif
/****************************************************************************
* 功    能: 当前业务资源块是否用作发实时业务,即申请的业务资源不需要等待邻居肯定响应
* 修改历史：
*****************************************************************************/
SYS_BOOL RRM_IsRealTimeDpch(STRU_RRM_DPCH_INFO *pstruDpchInfo)
{
    if(1 == pstruDpchInfo->struResUserInfo.u8PchType)
    {
        return TRUE;
    }

    return FALSE;        

}

/****************************************************************************
* 功    能: 填写发资源的资源生效时间,支持信令信道和预留信道
* 修改历史：
* 约定:信令信道和预留信道都可申请发送实时业务；
       非实时业务只能在信令信道申请发送。
       预留信道上发送资源通告消息时,对于非实时业务发送使用的资源块中的TTL,不受影响
*****************************************************************************/
u8 RRM_FillResTxTtl(u8 u8SubNetFlag, u16 u16ResIndex, u8 u8IsDelay, u8 u8PchType)
{
    u8 u8RetValue = u8IsDelay;
    u16 u16FindIndex = 0;
    STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;
    STRU_RRM_DELAY_CFG_MAC *pstruDelayCfgMac = C_SYS_NULL;
    STRU_RRM_DELAY_CFG_BLK_RSP_INFO *pstruWaitRspInfo = C_SYS_NULL;

    pstruDpchInfo = &g_struRrmDpchInfoList[u8SubNetFlag].aastruResUserInfo[u16ResIndex].struDpchInfo;


    if(ENUM_SLOT_STATE_SF_Snd == pstruDpchInfo->enumSlotState)
    {
        /*非实时业务,不管当前信道是预留信道还是信令信道,也不管最早空口发送的发时隙在预留信道或者信令信道发送,ttl=0*/
        if(TRUE == RRM_IsRealTimeDpch(pstruDpchInfo))
        {
            u8RetValue = 0;
            return u8RetValue;
        }

        /*非实时业务, 判断是否收到了邻居节点的肯定响应,如果收到了邻居的肯定响应且当前信道和当前申请的信道一致,ttl填写成0,如果没有收到并且当前时隙方向
          仍然为发送,则ttl继续填写成1(正常如果收到了反对响应,时隙方向一定不会是自己发)*/

        /*根据资源索引号找到延迟配置变量*/
        u16FindIndex = u16ResIndex;  
        pstruDelayCfgMac = &g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag];
        /*找到该资源块等响应变量*/
        pstruWaitRspInfo = &g_astruRrmDelayCfgDpchRspInfo[u16ResIndex];

        /*bValid==FALSE,当前没有在延迟配置发送时隙的等待过程,应该已经配置过发送,ttl=0*/
        if(TRUE != pstruDelayCfgMac->bValid)
        {
            u8RetValue = 0;
            return u8RetValue;
        }
        /*bValid==TRUE,在延迟配置等待过程中,但是参数有误,需要核实*/
        if((TRUE != pstruDelayCfgMac->bWaitRsp) || (ENUM_RRM_WAITING_INVALID == pstruWaitRspInfo->u8WaitingState) || (ENUM_RRM_WAITING_NO == pstruWaitRspInfo->u8WaitingState))
        {
            AOM_DebugInfo("RRM_FillResTxTtl()  Check Err, u8WaitingState:%d, bValid:%d, bWaitRsp:%d, u8SubNetFlag:%d, u8ResIndex:%d\n",
                pstruWaitRspInfo->u8WaitingState, pstruDelayCfgMac->bValid, pstruDelayCfgMac->bWaitRsp, u8SubNetFlag, u16ResIndex);

            u8RetValue = 0;
            return u8RetValue;
        }
        /*非单播业务,在第一轮(1帧)等待中,没有收到任何一个等待的邻居节点的肯定响应,也没有收到反对声音,此种情况几率难得,打调试*/
        if(((pstruWaitRspInfo->u16MaxWaitSlot < 8) && (ENUM_RRM_WAITING == pstruWaitRspInfo->u8WaitingState)) && (!IS_UNICAST_ADDR(pstruDpchInfo->struResUserInfo.u16DstId)))
        {
            /*进入条件加上一跳邻居节点个数满足门限才打印*/
            AOM_DebugInfo("RRM_FillResTxTtl()  Little Chance, u8WaitingState:%d, u16MaxWaitSlot:%d, u8SubNetFlag:%d, u8ResIndex:%d, u16DstIdInUse:%d\n",
                pstruWaitRspInfo->u8WaitingState, pstruWaitRspInfo->u16MaxWaitSlot\
                , u8SubNetFlag, u16ResIndex, pstruDpchInfo->struResUserInfo.u16DstId);                 

                   
        }
        
        
        if(ENUM_RRM_WAITING == pstruWaitRspInfo->u8WaitingState)
        {
            u8RetValue = 1;
            /*信令信道上再次发送ttl=1时,需要将延迟配置变量中倒计时重新开始计时*/
            pstruWaitRspInfo->u16MaxWaitSlot = C_RRM_WAIT_NBR_RSP_TX_MAX_SLOT;
            pstruWaitRspInfo->u8SendNum++;                
        }
        else if(ENUM_RRM_WAITING_YES == pstruWaitRspInfo->u8WaitingState)
        {
            u8RetValue = 0;
        }        
        

        return u8RetValue;
    }

    return u8RetValue;
}

/*******************************************************************************
* 函数名称: RRM_ResNtyMsgEncode
* 功    能: 资源通告消息编码
*******************************************************************************/
SYS_STATUS RRM_ResNtyMsgEncode(u8 *pu8InBuf, u32 *pu32Msg, u16 *pu16MsgLen)
{
    STRU_WNC_PDU_RES_NTY    *pstruResNtyInfo = C_SYS_NULL;
    u16                 u16NofBit = 0;/*已经编码的bit个数*/
    u32                 u32BitStringValue;/*bit串，有效bit放在最低位，即最右位*/
    u32                 u32Index = 0;
    u32                 *pu32MsgUnUse = C_SYS_NULL;
    u8                  u8StateUseFlag = 0;  /*0:F1F2空闲，1:F1自己发F2邻居发，2:F1自己收F2邻居发，3:F1邻居发F2自己发,4:F1邻居发F2自己收, 5:F1F2均邻居发;6:f1空闲f2邻居发；7:f1邻居发f2空闲  3bit*/ 
    u8                  u8SubNetFlag = 0;
    u8                  u8CompressNumLoop = 0;
    u8                  u8CompressIndex = 0;
    SYS_BOOL            abRrmColumnStatus[C_HL_RRM_DPCH_BLK_NUM];
    u8                  u8IndexLoop = 0;
    u8                  u8I = 1;
    u8                  u8UseDpchNum= 0;
    u8                  u8UseDpchNumLoop = 0;
    u8                  u8CompressAllNumLoop = 0;
    SYS_BOOL            bStart = FALSE;
	u8 	                u8DpchNumSort = 0;
	u8                  u8ComPressDpchOrPttIndex = 0;
	u8                  u8IndexComPress = 0;
	u8                  u8NtyCompessIndex = 0;
	SYS_BOOL            bIsDstidorChannelEncode = FALSE;
	u8                  u8LeftBit = 0;
	u16                 u16DstId = 0;
    u8                  u8StartIdx = 0;	
    STRU_RRM_DPCH_COMPRESS_INDEX astruCompressDpchSort[C_HL_RRM_DPCH_BLK_NUM];

	memset(abRrmColumnStatus, FALSE, sizeof(abRrmColumnStatus[0])*C_HL_RRM_DPCH_BLK_NUM);
    memset(astruCompressDpchSort, 0, C_HL_RRM_DPCH_BLK_NUM*sizeof(astruCompressDpchSort[0]));

    /*参数类型转换*/
    pstruResNtyInfo = (STRU_WNC_PDU_RES_NTY *)pu8InBuf;

    u8SubNetFlag = 0;

    /*本节点ID*/
    u32BitStringValue = pstruResNtyInfo->u16NodeId;
    HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_NODEID_LEN);

    /*子网标识*/
    u32BitStringValue = pstruResNtyInfo->u8NetFlag;
    HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_SUBNET_LEN);    

    /*DPCH资源块个数 */
    //u32BitStringValue = pstruResNtyInfo->u16DpchBlkNum;
    //HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,C_WNC_CODE_MAX_DPCHNUM_LEN);

	
    /*===========================================以下业务相关====================================================*/
    /*业务资源信息*/ 
    for(u32Index=0; u32Index < g_struRrmDpchInfoList[u8SubNetFlag].u32ResNum; u32Index++)
    {
        if(abRrmColumnStatus[u32Index])
        {
            continue;
        }

        abRrmColumnStatus[u32Index] = TRUE;
        if(pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_IDLE)
        {
            continue;
        }
        else
        {
            astruCompressDpchSort[u8DpchNumSort].u8IndexNumCounter = 1;
            astruCompressDpchSort[u8DpchNumSort].au8IndexRecord[0] \
                = g_struRrmDpchInfoList[u8SubNetFlag].aastruResUserInfo[u32Index].struDpchInfo.u8ResIdx;
            memcpy(&astruCompressDpchSort[u8DpchNumSort].struDpchSort, &pstruResNtyInfo->astruDpchUseNty[u32Index], sizeof(pstruResNtyInfo->astruDpchUseNty[u32Index]));
           
        }   
        
        for(u8IndexLoop = u32Index+1; u8IndexLoop < g_struRrmDpchInfoList[u8SubNetFlag].u32ResNum; u8IndexLoop++)
        {
            if(abRrmColumnStatus[u8IndexLoop])
            {
                continue;
            }

			if ((pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1 == pstruResNtyInfo->astruDpchUseNty[u8IndexLoop].enumSlotNtyStateFreq1)\
				&& (pstruResNtyInfo->astruDpchUseNty[u32Index].u16NodeId== pstruResNtyInfo->astruDpchUseNty[u8IndexLoop].u16NodeId)\
				   &&(pstruResNtyInfo->astruDpchUseNty[u32Index].u8PchType == pstruResNtyInfo->astruDpchUseNty[u8IndexLoop].u8PchType)\
				   && (pstruResNtyInfo->astruDpchUseNty[u32Index].enumServPri== pstruResNtyInfo->astruDpchUseNty[u8IndexLoop].enumServPri)\
	             && (pstruResNtyInfo->astruDpchUseNty[u32Index].u8IsDelay == pstruResNtyInfo->astruDpchUseNty[u8IndexLoop].u8IsDelay))
			{

			     abRrmColumnStatus[u8IndexLoop] = TRUE;
		         astruCompressDpchSort[u8DpchNumSort].au8IndexRecord[astruCompressDpchSort[u8DpchNumSort].u8IndexNumCounter] \
		              = g_struRrmDpchInfoList[u8SubNetFlag].aastruResUserInfo[u8IndexLoop].struDpchInfo.u8ResIdx;
		         astruCompressDpchSort[u8DpchNumSort].u8IndexNumCounter++;

			 }
			 else
			 {
			     continue;
			 }                 
        }
         u8DpchNumSort += 1;
    }

	for(u32Index = 0; u32Index < u8DpchNumSort; u32Index++)
	{
        if(astruCompressDpchSort[u32Index].u8IndexNumCounter >= C_WNC_CODE_DPCH_COMPRESS_THR)
		{  
	        astruCompressDpchSort[u32Index].u8IsDpchCompress = TRUE;  // 标识用于单独的Dpch Compress 编码
	    } 
		else
		{
	        astruCompressDpchSort[u32Index].u8IsDpchCompress = FALSE;
			   
			for(u8IndexLoop = 0; u8IndexLoop < astruCompressDpchSort[u32Index].u8IndexNumCounter; u8IndexLoop++)
			{
		        pstruResNtyInfo->astruDpchUseNty[astruCompressDpchSort[u32Index].au8IndexRecord[u8IndexLoop]].bIsNoCompress = TRUE;
			}		
		}
	}

	  
	/*对可压缩的资源块进行压缩编码*/ 
	for(u32Index = 0; u32Index < u8DpchNumSort; u32Index++)
	{
        if(astruCompressDpchSort[u32Index].u8IsDpchCompress == TRUE)
		{
		    for(u8ComPressDpchOrPttIndex = 0; u8ComPressDpchOrPttIndex < astruCompressDpchSort[u32Index].u8IndexNumCounter; u8ComPressDpchOrPttIndex++)
			{  
			    if(0 == u8ComPressDpchOrPttIndex)
			    {
			        pstruResNtyInfo->au8ComPressIdx[u8NtyCompessIndex] = astruCompressDpchSort[u32Index].u8IndexNumCounter;
					u32BitStringValue = pstruResNtyInfo->au8ComPressIdx[u8NtyCompessIndex];
					HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_RES_NTY_COMPRESS_INDEX);
					u8NtyCompessIndex++; 
					
					u8CompressIndex = astruCompressDpchSort[u32Index].au8IndexRecord[u8ComPressDpchOrPttIndex];

			    /*频率F1上的时隙状态*/
				u32BitStringValue = pstruResNtyInfo->astruDpchUseNty[u8CompressIndex].enumSlotNtyStateFreq1;
				if(ENUM_SLOT_NTY_NO_RcvSnd == u32BitStringValue)
				{
				    u32BitStringValue = ENUM_SLOT_NTY_NBR_Snd;
				}
				HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_DPCH_STATUS);

			    /*资源使用类型 1bit*/
			    u32BitStringValue = pstruResNtyInfo->astruDpchUseNty[u8CompressIndex].u8PchType;
			    HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_SERVICE_PCH_TYPE);   

			    /*业务优先级*/
			    u32BitStringValue = pstruResNtyInfo->astruDpchUseNty[u8CompressIndex].enumServPri;
			    HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_SERVICE_PRI);                      
		        #if 0
                if(0 == pstruResNtyInfo->astruDpchUseNty[u8CompressIndex].u8PchType)
                {
                    if((ENUM_HL_SERVICE_PRI_3 == pstruResNtyInfo->astruDpchUseNty[u8CompressIndex].enumServPri)\
                    ||(ENUM_HL_SERVICE_PRI_6 == pstruResNtyInfo->astruDpchUseNty[u8CompressIndex].enumServPri)\
                    ||(ENUM_HL_SERVICE_PRI_7 == pstruResNtyInfo->astruDpchUseNty[u8CompressIndex].enumServPri))
    				{
    				    bIsDstidorChannelEncode = TRUE;  
    				}
    				else
    				{
    				    bIsDstidorChannelEncode = FALSE;
    				}
                }
                else 
                {
                    bIsDstidorChannelEncode = FALSE;
                }
				#endif
				if ((pstruResNtyInfo->astruDpchUseNty[u8CompressIndex].enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_SF_Snd) \
				   ||(pstruResNtyInfo->astruDpchUseNty[u8CompressIndex].enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_SF_Rcv))                    
				{  
                    /*速率等级*/
			        u32BitStringValue = pstruResNtyInfo->astruDpchUseNty[u8CompressIndex].u8Speedlev;
			        HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_TFI_LEN);                           
			       
					/*该资源块是否需要延迟配置mac生效*/
				    u32BitStringValue = pstruResNtyInfo->astruDpchUseNty[u8CompressIndex].u8IsDelay;
				    HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_DELAY_CFG_FLAG); 

				    u32BitStringValue = pstruResNtyInfo->astruDpchUseNty[u8CompressIndex].u16NodeId;
					HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_NODEID_LEN);	  
					
			                    
				 }
			     else if(pstruResNtyInfo->astruDpchUseNty[u8CompressIndex].enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_NO_RcvSnd)
			     {  	

                     //不用编码速率等级、延迟配置标识、目的或源节点
		         }	
			 }
	 		//u8CompressIndex = astruCompressDpchSort[u32Index].au8IndexRecord[u8ComPressDpchOrPttIndex];
			pstruResNtyInfo->au8ComPressIdx[u8NtyCompessIndex] = astruCompressDpchSort[u32Index].au8IndexRecord[u8ComPressDpchOrPttIndex];

			u32BitStringValue = pstruResNtyInfo->au8ComPressIdx[u8NtyCompessIndex];
			HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_RES_NTY_COMPRESS_INDEX); 
					 
			u8NtyCompessIndex++; 
	      }
	        
		}
	 }

	pstruResNtyInfo->au8ComPressIdx[u8NtyCompessIndex] = 0;//本类编码完成后需要加上分隔符
	u32BitStringValue	=  pstruResNtyInfo->au8ComPressIdx[u8NtyCompessIndex];
	HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_RES_NTY_COMPRESS_INDEX); 

	//对剩余块编码
    for(u32Index=0; u32Index < g_struRrmDpchInfoList[u8SubNetFlag].u32ResNum; u32Index++)
    {  
        if(pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_IDLE)
        {
	        u32BitStringValue = pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1;            
	        HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_DPCH_STATUS);    
			continue;
        }
        else if(pstruResNtyInfo->astruDpchUseNty[u32Index].bIsNoCompress)
        {
		    /*频率F1上的时隙状态*/
			u32BitStringValue = pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1;
			if(ENUM_SLOT_NTY_NO_RcvSnd == pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1)
			{
			    u32BitStringValue = ENUM_SLOT_NTY_NBR_Snd;
			}
			HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_DPCH_STATUS);

		    /*信道类型 1bit*/
		    u32BitStringValue = pstruResNtyInfo->astruDpchUseNty[u32Index].u8PchType;
		    HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_SERVICE_PCH_TYPE); 

			/*业务优先级*/
			u32BitStringValue = pstruResNtyInfo->astruDpchUseNty[u32Index].enumServPri;
			HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_SERVICE_PRI);					  


			if ((pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_SF_Snd) \
			    ||(pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_SF_Rcv))                    
			{  
                /*速率等级*/
		        u32BitStringValue = pstruResNtyInfo->astruDpchUseNty[u32Index].u8Speedlev;
		        HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_TFI_LEN);                           
		       
				/*该资源块是否需要延迟配置mac生效*/
			    u32BitStringValue = pstruResNtyInfo->astruDpchUseNty[u32Index].u8IsDelay;
			    HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_DELAY_CFG_FLAG); 

			    u32BitStringValue = pstruResNtyInfo->astruDpchUseNty[u32Index].u16NodeId;
				HL_u32ByteConvertbitFlow((u8*)pu32Msg,&u16NofBit , u32BitStringValue,(u8)C_WNC_CODE_NODEID_LEN);				

			}
		    else if(pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_NO_RcvSnd)
		    {  

			}
	    }
    }
                    
    /*取整字节*/
    *pu16MsgLen = (u16NofBit % 8 == 0) ? (u16)(u16NofBit / 8) : (u16)(u16NofBit / 8 + 1); 

    return C_SYS_OK;
}

/*******************************************************************************
* 函数名称: RRM_ResNty_EncodeMain                                                                                                                      
* 功    能: 资源通告消息编码函数                                               
*******************************************************************************/
SYS_STATUS RRM_ResNty_EncodeMain(u8 *pu8Input, u8 *pu8Output, u16 *pu16OutLength)
{
    s32 s32Return;
    u16 u16Opcode; 
	if ((C_SYS_NULL == pu8Input)||(C_SYS_NULL == pu8Output)||(C_SYS_NULL == pu16OutLength))
	{
        return C_SYS_ERR;
	}

    /*正常资源通告消息*/
    s32Return = RRM_ResNtyMsgEncode(pu8Input,(u32*)pu8Output,pu16OutLength); 
    if (C_SYS_OK != s32Return)
    {
        AOM_DebugInfo("RRM_ResNtyMsgEncode return err!datalen=%d\n",*pu16OutLength);
        return C_SYS_ERR;
    }


    return s32Return;
}

/****************************************************************************
* 功    能:
* 修改历史：
*****************************************************************************/
void RRM_InitPreempBlkPara(void)
{

    g_stPreempSelfBlkRecord.u16BlkNum = 0;            
 
    memset(g_stPreempSelfBlkRecord.astPreempSelfInfo, 0, C_HL_RRM_DPCH_BLK_NUM*sizeof(g_stPreempSelfBlkRecord.astPreempSelfInfo[0]));

    return;
}

/****************************************************************************
* 功    能: 从业务适配模块获取业务等待列表中的节点，根据节点指示操作(删除、重配、申请)
* 修改历史：

*****************************************************************************/
s32 RRM_Cluster_ProcWaitServList()
{
    u16 u16TsNum = 0;
    u16 u16BlkNum = 0;
    u8 u8Loop = 0, u8SubNet = U8_INVALID;
    SYS_STATUS s32Ret = C_SYS_OK;
    WNC_RRM_PROC_RES_REQ_INFO *pstRrmProcResReqInfo = C_SYS_NULL;
    STRU_WNC_RRM_EXT_PROC_REQ_NODE *pstWncRrmExtProcReqNode = C_SYS_NULL;
    u16 u16SegmntNumLp = 0, u16ProcSegmntNo = U16_INVALID, u16I = 0;
    u16 u16TsNumHas = 0, u16BlkNumHas = 0, u16ReqSlotNum = 0, u16ProcSlotNum = 0;
    WNC_RRM_PROC_RES_REQ_INFO struReqTemp;
    u32 u32LpCnt = 0;
    u8 u8Loop2 = 0, u8NumCfg = 0;
    SYS_BOOL bIsHasProc = FALSE;
    u8 u8SignalOrMultiFlag;
	u8 u8SubNetFlag = 0;
    /*静态tdma时不动态申请资源*/
	if(1 == g_u8StaticTdmaSwitch)
	{
     
	    return C_SYS_OK;
	}

    RRM_InitPreempBlkPara();


    /* 从适配模块获取等待节点信息直到获取完所有节点 */
    /* 先获取删除节点列表在获取重配列表再获取申请列表，顺序由适配模块保障 */
    u32LpCnt = 0;
    for (;;)
    {

        pstRrmProcResReqInfo = RRM_ResExtSendResNtfGetResReqNode(u8SubNetFlag, &pstWncRrmExtProcReqNode);
        if (C_SYS_NULL == pstRrmProcResReqInfo)
        {
            if(C_SYS_NULL == pstRrmProcResReqInfo)
            {
                break;
            }
        }

        {  

            AOM_DebugInfo("RRM_ProcWaitServList DstId:%d, pri:%d, speedlev:%d\n"\
                , pstRrmProcResReqInfo->u16DstId, pstRrmProcResReqInfo->u8Pri,pstRrmProcResReqInfo->u8speedlevel);
        } 
                        
                                 

        if ((u8) ENUM_HL_CFG_TYPE_DEL == pstRrmProcResReqInfo->u8CfgType)
        {
           
            break;
        }
        else if ((u8) ENUM_HL_CFG_TYPE_RECFG == pstRrmProcResReqInfo->u8CfgType)
        {
            //RRM_WaitNodeProcDpch(pstRrmProcResReqInfo);
            if (C_SYS_OK != s32Ret)
            {
		        AOM_DebugInfo("RRM_WaitNodeProcDpch return err  dstid:%d, reqslotnum:%d\n"\
		            , pstRrmProcResReqInfo->u16DstId, pstRrmProcResReqInfo->u16ReqSlotNum);

            }
           
        }
        else if ((u8) ENUM_HL_CFG_TYPE_ADD == pstRrmProcResReqInfo->u8CfgType)
        {        
            //RRM_WaitNodeProcDpch(pstRrmProcResReqInfo);
            if (C_SYS_OK != s32Ret)
            {
		        AOM_DebugInfo("RRM_WaitNodeProcDpch return err  dstid:%d, reqslotnum:%d\n"\
		            , pstRrmProcResReqInfo->u16DstId, pstRrmProcResReqInfo->u16ReqSlotNum);
           }

        }
        else
        {

            break;
        }


        /*该等待节点的处理结果通知外部模块 */
        RRM_ResExtProcResResult(pstRrmProcResReqInfo, s32Ret, pstWncRrmExtProcReqNode);            


        u32LpCnt++;

        if(u32LpCnt >= C_WNC_RRM_MAX_EXT_REQ_NUM)
        {
            AOM_DebugInfo("RRM_ProcWaitServList() Too Many Loop:%d\n", u32LpCnt);               
            break;
        }
        
    }
    #if 0
    /*本次申请的节点全部处理完毕,试着恢复被抢占业务 */
    for(u8Loop = 0; u8Loop < C_RRM_SUBNET_LEVEL_NUM; u8Loop++)
    {
        if(g_stPreempSelfBlkRecord.u16BlkNum > 0)
        {

            for(u16I = 0; u16I < g_stPreempSelfBlkRecord[u8Loop].u16BlkNum; u16I++)
     	    {
                SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_ProcWaitServList() -u8Loop:%d, No:%d, BlkIdx:%d\n"\
                    , _FILE_, __LINE__, u8Loop, u16I, g_stPreempSelfBlkRecord[u8Loop].astPreempSelfInfo[u16I].u16ResBlkIdx);	     	
     	    } 
            if (C_SYS_OK != RRM_PreempSelfSndProcNonPtt(u8SubNetFlag, &g_stPreempSelfBlkRecord[u8Loop]))
            {
               ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
               return C_SYS_ERR;
            }        
       } 
         
    
    }
	#endif
    
    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 
* 修改历史：
001    资源生效需等待邻居节点的肯定响应
002    每次发送资源通告消息时,如果时隙是接收且在延迟配置过程中,记录是否回复了肯定确认
*****************************************************************************/
SYS_STATUS RRM_ResNtyInfoOrganize(u8 u8PchType,  u16 u16BytesLeft, u8 *pu8OutData, u16 *pu16OutDataLen)
{
    SYS_STATUS s32Ret = C_SYS_OK;    
    u16 u16Fn = U16_INVALID, u16Tsn = U16_INVALID;
    STRU_WNC_PDU_RES_NTY struResNtyPdu;
    u16 u16I = 0, u16J = 0, u16EncodeLen = 0;
    STRU_SELF_RES_STATE_NODE_DPCH struSelfResStateNodeDpch;
    u16 u16BlkRspIndex = 0, u16ProcNum = 0;
    SYS_BOOL bFile = TRUE;
    u8 u8Loop = 0,u8NodeNumLoop = 0;
	u8 u8DpchMaxNum = 0;
    STRU_RRM_RES_DEL_PARA struDelPara;   
    u8 u8IsDelay = 0;

    
    memset(&struResNtyPdu, 0, sizeof(struResNtyPdu));
    memset(&struSelfResStateNodeDpch, 0, sizeof(struSelfResStateNodeDpch)); 

	u8DpchMaxNum = C_HL_RRM_DPCH_BLK_NUM;  
    

    struResNtyPdu.u8NetFlag = 0;
    struResNtyPdu.bPttComp = FALSE; 
    struResNtyPdu.u16DpchBlkNum = u8DpchMaxNum;     

#if 1
    /*发送资源通告消息前,先判断已有发资源块中u8IsDelay填写为1还是0*/
    if(1 == g_u8WaitConfirmFlag)
    {
        for(u8Loop = 0; u8Loop < g_struRrmDpchInfoList[0].u32ResNum; u8Loop++)
        {
            u8IsDelay = g_struRrmDpchInfoList[0].aastruResUserInfo[u8Loop].struDpchInfo.struResUserInfo.u8IsDelay;
            g_struRrmDpchInfoList[0].aastruResUserInfo[u8Loop].struDpchInfo.struResUserInfo.u8IsDelay \
                = RRM_FillResTxTtl(0, u8Loop, u8IsDelay, 0);
        }  
    }
#endif
    /*根据是否分段信息 处理业务资源*/
    s32Ret = RRM_Cluster_ProcWaitServList();
    if (C_SYS_OK != s32Ret)
    {
        
        return C_SYS_ERR;
    }
	
	//RRM_UpdateCptoDpchInfo(u8SubNetFlag);

    //RRM_UpdateWideOrNaFlagAmc(u8SubNetFlag);//20191209 mod by cjj
    //RRM_UpdateCpType(u8SubNetFlag, g_bExistNotDtDev);/*20230320Cjj,ZG测试过程,暂时全改成短CP*/
	
    /*填写资源通告中本次发送方式*/
	//SP_GetSfnTsn(&u16Fn, &u16Tsn);
	
    //struResNtyPdu.struMsgHeader.u16MsgType = O_WNC_PDU_RES_NTY;
    //struResNtyPdu.struMsgHeader.u16FrameNum = u16Fn;
    //struResNtyPdu.struMsgHeader.u16TimeSlotNum = u16Tsn;
    //struResNtyPdu.struMsgHeader.u16MsgLength = sizeof(struResNtyPdu) - C_MSG_HEADER_SIZE;   /*压缩前的长度*/
    struResNtyPdu.u16NodeId = g_u8MyNodeId;
    struResNtyPdu.bExsitPtt = FALSE;
	
    /*填写PDU中业务资源信息 */
//    RRM_ClusterSetRESNtyPduInfoDpch(&struResNtyPdu.astruDpchUseNty[0],0);


    /*调试打印*/
    //RRM_ParseResNtyMsgResOccupy(0, &struResNtyPdu);

	/*资源信息压缩编码*/
    s32Ret = RRM_ResNty_EncodeMain((u8 *)&struResNtyPdu, pu8OutData, pu16OutDataLen);
    if (C_SYS_OK != s32Ret)
    {
        return C_SYS_ERR;
    }

	if(*pu16OutDataLen > u16BytesLeft)
	{
       AOM_DebugInfo("WNC_ResNty_EncodeMain()  u16OutDataLen:%d,u16BytesLeft:%d!\n",
           *pu16OutDataLen,u16BytesLeft); 
       return C_SYS_ERR;
	}

//暂时注释，等后续需要配置MAC层再放开
#if 0
    if(g_stDynCfgIsrtPreempRcvDpch.u32DynCfgNum != 0)
    {     
        RRM_CfgWncMacResStInit(&g_stDynCfgIsrtPreempRcvDpch);
    }


    RRM_CfgWncMacResStInit(&g_stWncMacDelSndDpch);
    
    for(u16I = 0; u16I < (u16) g_struRrmDpchInfoList[0].u32ResNum; u16I++)
    {
		       
        RRM_SelfOccupyInfoInit(&struSelfResStateNodeDpch.struSelfOccupyInfoPre);
        RRM_SelfOccupyInfoInit(&struSelfResStateNodeDpch.struSelfOccupyInfoTemp);
        struSelfResStateNodeDpch.u16ResIdx = u16I;

        s32Ret = RRM_CompareResListForSelfOccupyResInfo(0, u16I, &struSelfResStateNodeDpch);
        if (C_SYS_OK != s32Ret)
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
        }
        
        RRM_SetWncMacResCfg(u8SubNetFlag, u16I, &struSelfResStateNodeDpch, &g_struWncMacDynResCfg, U16_INVALID, C_SYS_NULL);
    }

    /*20200914,节点之前的发资源被抢占后需要重新延迟配置时,先立即删除原来已经生效的发资源*/
    if (C_SYS_OK != RRM_SndMsg2MacResCfg(&g_stWncMacDelSndDpch, O_WNCMAC_DYN_RESOURCE_CFG))
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
        return C_SYS_ERR;
    }    
    /*网关节点在当前资源准备抢占另一个子网的收资源时,可提前先配置收*/
    if (C_SYS_OK != RRM_SndMsg2MacResCfg(&g_stDynCfgIsrtPreempRcvDpch, O_WNCMAC_DYN_RESOURCE_CFG))
    {
       
        return C_SYS_ERR;
    }
    /*用过之后清0*/
    //RRM_CfgWncMacResStInit(&g_stDynCfgIsrtPreempDpch);
    RRM_CfgWncMacResStInit(&g_stDynCfgIsrtPreempRcvDpch);     
          

    /*配置mac*/
    if (C_SYS_OK != RRM_SndMsg2MacResCfg(&g_struWncMacDynResCfg, O_WNCMAC_DYN_RESOURCE_CFG))
    {
		
        return C_SYS_ERR;
    }
    /*每次配置MAC，该变量初始化*/
    RRM_CfgWncMacResStInit(&g_struWncMacDynResCfg);
#endif
    /*备份资源表*/
    for(u8Loop = 0; u8Loop < C_RRM_SUBNET_LEVEL_NUM; u8Loop++)
    {
        memcpy(&g_struRrmDpchInfoListBak[u8Loop], &g_struRrmDpchInfoList[u8Loop], sizeof(g_struRrmDpchInfoListBak[u8Loop])); 
		
    }


    if(1 == g_u8WaitConfirmFlag)
    {
        /*当前资源通告消息发送出去后,u8IsDelay填写的具体值,取决于是否收到邻居节点的肯定响应*/
    }
    else
    {
        for(u8Loop = 0; u8Loop < g_struRrmDpchInfoList[0].u32ResNum; u8Loop++)
        {
             g_struRrmDpchInfoList[0].aastruResUserInfo[u8Loop].struDpchInfo.struResUserInfo.u8IsDelay = C_RRM_NO_DELAY_EFFECT;
        }
    } 

	if(1 == g_u8StaticTdmaSwitch)
	{
		/*静态tdma, 网络状态转正常后, 配置一次dyn*/
	    //RRM_CfgMacStaticTdma(); 

	}
    
    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 
* 修改历史：  
*****************************************************************************/
void RRM_Cluster_TxResNtySignal()
{
    u8 u8IndSubnetFlag = U8_INVALID;
    u8 u8TfiIndex = 2;
    s32 s32Ret = C_SYS_OK;
    u8 u8Idx = 0;
//    u8 au8Data[C_HL_SHARE_SIG_MAX_LEN] = {0};
    u16 u16DataLen = 0;
    u8 au8EncodeData[C_HL_SHARE_SIG_MAX_LEN] = {0};
    u16 u16EncodeBitNum = 0;
    u32 u32BitStringValue = 0, u32BitStringValueTemp = 0;
    u16 u16Temp = 0;
    u16 u16BytesLeft = 0; 
    u8 u8InvalidIdx = 0;
    u16 u16EncodeBytes = 0;
    u8 u8SubSigNum = 0;
    u8 u8MaxSubSigNum = 1;
    u8 u8NtrTtlRsv = C_WNC_NTRSIGNAL_HEADER_BYTES;
    u8  u8PchType = ENUM_PCH_TYPE_INVALID;
    u8  u8NtrId = U8_INVALID, u8NtrMaxHops = U8_INVALID;
    u16 u16FrameNum = U16_INVALID, u16TimeSlotNum = U16_INVALID, u16AirTsn= U16_INVALID;
    u16 u16StartLoc = U16_INVALID;
    u16 u16DelayTsNum = 0;
    u8  u8OutFlag = 1;
    u8  u8MaxHops = U8_INVALID, u8RetHops = U8_INVALID;
    SYS_BOOL bUpdateMode = FALSE;
    u8  u8Temp = 0;
//    u8  au8DescString[50] = {0};
	u8  *pu8EncodeData = NULL;
	u8 u8NextTypeFlag = 0;
	u8 u8Type = 0;

    //memset(au8DescString, 0, 50*sizeof(u8));
    
    //memset(&g_astruRrmNtrSndDataInfo[0], 0, C_RRM_MAX_NTR_SIG_NUM*sizeof(STRU_RRM_NTR_DATA_INFO));    
  
    u8TfiIndex = 1;   
    u16BytesLeft = g_au32DpchTfiByte[u8TfiIndex];   

    /*资源通告消息组包*/
	RRM_ResNtyInfoOrganize(u8PchType,u16BytesLeft, &au8EncodeData[0], &u16DataLen);  
	if (u16DataLen == 0)
	{
		AOM_DebugInfo("RRM_ResNtyInfoOrganize(),datalen zero\n");
	
        return;
	}
	else if (u16DataLen > u16BytesLeft)
	{
		AOM_DebugInfo("RRM_ResNtyInfoOrganize(),datalen too long,u16DataLen:%d\n",u16DataLen);

        return;
	}	
            
	u8NextTypeFlag = FALSE;
    /*根据信令类型填写信令类型*/
    u8Type = ENUM_RRM_DATA_SIG_RES_RSP;
    /*u8Flag:1bit,u8Type:2bit,u16DataLen:5bit*/

	u16EncodeBytes = u16DataLen;
#if 0	
	u16EncodeBytes += 1;
    /*组该时隙要发送的数据*/
    for(u8Idx = 0; u8Idx < C_RRM_MAX_NTR_SIG_NUM; u8Idx++)
    {
        /*组包格式:2bit信令类型+6bit信令长度+N字节信令内容*/
        if(TRUE == g_astruRrmNtrSndDataInfo[u8Idx].u8Flag)
        {
            pu8EncodeData = au8EncodeData+u16EncodeBytes;
			pu8EncodeData[0]=(g_astruRrmNtrSndDataInfo[u8Idx].u8NextTypeFlag<<7)|(g_astruRrmNtrSndDataInfo[u8Idx].u8Type<<5)|(((u8)g_astruRrmNtrSndDataInfo[u8Idx].u16DataLen)&0x1F);	
            /*拷贝数据*/
            memcpy((u8 *)pu8EncodeData+1, &g_astruRrmNtrSndDataInfo[u8Idx].au8Data[0], g_astruRrmNtrSndDataInfo[u8Idx].u16DataLen);
                /*字节取整*/
            u16EncodeBytes += g_astruRrmNtrSndDataInfo[u8Idx].u16DataLen+1;            

        }
    }   
#endif
    //memcpy(au8DescString, "ResponseSignalSend:", 20);
    //WNC_PrintStringData(u16EncodeBytes, &au8EncodeData[0], au8DescString);

	g_u8RrmRcvRequestSignalFlag = FALSE;
    #if 0
	/*填写相关参数*/
	SP_GetSfnTsn(&g_struWncMacData.struMsgHeader.u16SuperFrameNum, &g_struWncMacData.struMsgHeader.u16FrameNum,&g_struWncMacData.struMsgHeader.u16TimeSlotNum, &g_struWncMacData.struMsgHeader.u16MicroSlotNum);
    g_struWncMacData.struMsgHeader.u16MsgType = O_RRMMAC_RES_SIGNAL_IND;

	memcpy(g_struWncMacData.au8Data,au8EncodeData,u16EncodeBytes);			
	/*用socket发给对端节点*/
	u32 u32len = u16EncodeBytes+sizeof(STRU_MSG_HEADER);
			
	sendto(s32Socket,(u8 *)&g_struWncMacData,u32len,0,(struct sockaddr *)&addr2,sizeof(struct sockaddr)); 

	sendto(s32Socket,(u8 *)&g_struWncMacData,u32len,0,(struct sockaddr *)&addr3,sizeof(struct sockaddr)); 
    #endif
    AOM_DebugInfo("RRM_Cluster_TxResNtySignal() Send to MAC, u16EncodeBytes:%d\n"\
        , u16EncodeBytes);  	
    return; 
}


/*****************簇间资源通告处理*********************/


/*******************************************************************************
* 函数名称: WNC_RrmResNtyMsgDecode
* 功    能: 资源通告消息解码.

*******************************************************************************/
SYS_STATUS RRM_ResNtyMsgDecode(u32 *pu32InBuf, u8 *pu8Msg)
{
    STRU_WNC_PDU_RES_NTY   *pstruResNtyInfo = C_SYS_NULL;
    u16                     u16NofBit = 0;/*已经解码的bit个数*/
    u32                     u32BitStringValue;/*bit串，有效bit放在最低位，即最右位*/ 
    u32                     u32Index = 0;
    u8                      u8SubNetFlag = 0;
    u8                      u8CompressNum = 0; 
	u8                      u8ComPressNumAll = 0;
    u8                      u8CompressIndex = 0;
    u8                      u8CompressIndexHead = 0;
    SYS_BOOL                abRrmColumnStatus[C_HL_RRM_DPCH_BLK_NUM];
    SYS_BOOL                bStart = FALSE;
	u8                      u8CpchNum = 0;
	SYS_BOOL                bIsDstidorChannelEncode = FALSE;
	STRU_DPCH_USE_NTY       struDpchUseNty;
    u8                      u8DpchNumPerOne = 0;
    u8                      u8LeftBit = 0;
    u8                      u8DecodeBitLen = 0;

    memset(&struDpchUseNty, 0, sizeof(struDpchUseNty));
    memset(abRrmColumnStatus, FALSE, sizeof(abRrmColumnStatus[0])*C_HL_RRM_DPCH_BLK_NUM);
    pstruResNtyInfo = (STRU_WNC_PDU_RES_NTY *)pu8Msg;

    u8SubNetFlag = pstruResNtyInfo->u8NetFlag;

    /*本节点ID*/
    HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_NODEID_LEN);
    pstruResNtyInfo->u16NodeId = (u16)u32BitStringValue;

	/*子网标识*/
	HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_SUBNET_LEN);
	pstruResNtyInfo->u8NetFlag = (u16)u32BitStringValue;

	/*第一个如果是有压缩，则表示第一类压缩的资源块数，无压缩时，则表示结束符*/
    HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_COMPRESS_MAX_DPCHNUM_LEN);
    pstruResNtyInfo->au8ComPressIdx[u8ComPressNumAll] = (u8)u32BitStringValue;
	
	while(0 !=  pstruResNtyInfo->au8ComPressIdx[u8ComPressNumAll])
    {

        for (u8CompressNum = u8ComPressNumAll+1; u8CompressNum < pstruResNtyInfo->au8ComPressIdx[u8ComPressNumAll] + u8DpchNumPerOne + 1; u8CompressNum++)
		{
		   if (u8CompressNum == u8ComPressNumAll+1)
		   {
		       bStart = TRUE;
		   }
		   if(bStart)
		   {
		       bStart = FALSE;
		       /*频率F1上的时隙状态*/
		       HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_DPCH_STATUS);
		       struDpchUseNty.enumSlotNtyStateFreq1 = u32BitStringValue;
		       if(ENUM_SLOT_NTY_NBR_Snd == struDpchUseNty.enumSlotNtyStateFreq1)
		       {
		           struDpchUseNty.enumSlotNtyStateFreq1 = ENUM_SLOT_NTY_NO_RcvSnd;
		       }              

		       /*频率F2上的时隙状态*/
		       struDpchUseNty.enumSlotNtyStateFreq2 = ENUM_SLOT_NTY_INVALID;

			   if(ENUM_SLOT_NTY_IDLE != struDpchUseNty.enumSlotNtyStateFreq1)
        	   {
                   /*信道类型 1bit*/
        	       HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_SERVICE_PCH_TYPE);
        	       struDpchUseNty.u8PchType = (u8)u32BitStringValue;    

        		   /*业务优先级*/
        		   HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_SERVICE_PRI);
        		   struDpchUseNty.enumServPri = u32BitStringValue;

        		   if(1 == struDpchUseNty.u8PchType)
        		   {
        		       struDpchUseNty.u8PriPttNode = struDpchUseNty.enumServPri;
        			   struDpchUseNty.enumServPri = ENUM_HL_SERVICE_PRI_0;
        		   } 

        		   #if 0
                   if(0 == struDpchUseNty.u8PchType)
        		   {
        				if((ENUM_HL_SERVICE_PRI_3 == struDpchUseNty.enumServPri))
        				{   
        				    bIsDstidorChannelEncode = TRUE;	  
        				}
        			   else
        			   {
        				   bIsDstidorChannelEncode = FALSE;
        			   }

        		   }
        		   else
        		   {
                       bIsDstidorChannelEncode = FALSE;
        		   }
        		   #endif
        	       if ((struDpchUseNty.enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_SF_Snd) \
        	           || (struDpchUseNty.enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_SF_Rcv))                 
        	       {			  
    				   /*速率档等级*/
    				   HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_TFI_LEN);
    	               struDpchUseNty.u8Speedlev = u32BitStringValue; 
    	               
    	               /*业务块是否延迟配置生效标示*/
    				   HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_DELAY_CFG_FLAG);
    	               struDpchUseNty.u8IsDelay = u32BitStringValue;  
					   /*源或目的节点ID*/
					   HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_NODEID_LEN);
					   struDpchUseNty.u16NodeId = (u16)u32BitStringValue;
        	           

        	           if (struDpchUseNty.enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_SF_Snd)
        	           {
        	               struDpchUseNty.u16NodeIdInUse = struDpchUseNty.u16NodeId;
        	               struDpchUseNty.u16NodeId = C_HL_NBR_BRDCST_ADDR;
        	           }                        

        		   }
        	       else if(struDpchUseNty.enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_NO_RcvSnd)
        	 	   {
        		      //不用解码速率等级、延迟配置标识、目的或源节点       	               			  

        	       }
        	       
        		}
        		HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_RES_NTY_COMPRESS_INDEX);
    		    pstruResNtyInfo->au8ComPressIdx[u8CompressNum] = (u8)u32BitStringValue;
    		     
    		   u8CompressIndex =  pstruResNtyInfo->au8ComPressIdx[u8CompressNum];
    		   if (u8CompressIndex > C_HL_RRM_DPCH_BLK_NUM) 
    		   {
    		      AOM_DebugInfo("DpchIndex ERR u8CompressIndex:%d\n", u8CompressIndex);              
    		   }
    		   else
    		   {
    		      abRrmColumnStatus[u8CompressIndex] = TRUE;
    		   } 


                if(struDpchUseNty.enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_NO_RcvSnd)
                {
                    if(struDpchUseNty.u8PchType == 1)
        		    {
        		        struDpchUseNty.u16NodeId = C_RRM_NTY_DST_PTTDPCH_OCCUPY;
        		    }
        		    else
        		    {
        		        struDpchUseNty.u16NodeId = C_RRM_NTY_DST_DPCH_OCCUPY;
        		    }                   
                }

    		    memcpy(&pstruResNtyInfo->astruDpchUseNty[u8CompressIndex], &struDpchUseNty,sizeof(struDpchUseNty));  

		    }
		    else
		    {
		        HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_RES_NTY_COMPRESS_INDEX);
    		    pstruResNtyInfo->au8ComPressIdx[u8CompressNum] = (u8)u32BitStringValue;

    		    u8CompressIndex =  pstruResNtyInfo->au8ComPressIdx[u8CompressNum];

		       if(u8CompressIndex < C_HL_RRM_DPCH_BLK_NUM) //20181108 cjj modify
		       {
		           abRrmColumnStatus[u8CompressIndex] = TRUE;                
		       }
		       else
		       {
		           AOM_DebugInfo("u8CompressIndex ERR u8CompressIndex:%d\n",u8CompressIndex);                    
		       }

		       memcpy(&pstruResNtyInfo->astruDpchUseNty[u8CompressIndex], &struDpchUseNty,sizeof(struDpchUseNty));
		    }
		}
		
        memset(&struDpchUseNty, 0, sizeof(struDpchUseNty));
        u8DpchNumPerOne += (pstruResNtyInfo->au8ComPressIdx[u8ComPressNumAll] + 1);
        u8ComPressNumAll = u8CompressNum;
		HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_RES_NTY_COMPRESS_INDEX);
		pstruResNtyInfo->au8ComPressIdx[u8ComPressNumAll] = (u8)u32BitStringValue;
		
    }  
		 
    for(u32Index=0; u32Index<g_struRrmDpchInfoList[u8SubNetFlag].u32ResNum; u32Index++)
    {
        /*如果该业务块已经压缩解码过,跳过,继续下一个块*/
        if (abRrmColumnStatus[u32Index])
    	{
            continue;
    	}
		 
		/*频率F2上的时隙状态*/
		pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq2 = ENUM_SLOT_NTY_INVALID;

		/*频率F1上的时隙状态*/
		HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_DPCH_STATUS);
		pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1 = u32BitStringValue;

		if(ENUM_SLOT_NTY_NBR_Snd == pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1)
		{
	        pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1 = ENUM_SLOT_NTY_NO_RcvSnd;
		}
            
        if(pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_IDLE)
        {
	        pstruResNtyInfo->astruDpchUseNty[u32Index].enumServPri = 0;
	        pstruResNtyInfo->astruDpchUseNty[u32Index].u16NodeId = 0; 
			pstruResNtyInfo->astruDpchUseNty[u32Index].u8Speedlev = 0; 
			continue;

		}
		
		/*信道类型 1bit*/
		HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_SERVICE_PCH_TYPE);
		pstruResNtyInfo->astruDpchUseNty[u32Index].u8PchType = (u8)u32BitStringValue; 				
		
		/*业务优先级*/
		HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_SERVICE_PRI);
		pstruResNtyInfo->astruDpchUseNty[u32Index].enumServPri = u32BitStringValue;
		
		if(1 == pstruResNtyInfo->astruDpchUseNty[u32Index].u8PchType)
		{
			pstruResNtyInfo->astruDpchUseNty[u32Index].u8PriPttNode = pstruResNtyInfo->astruDpchUseNty[u32Index].enumServPri;
			pstruResNtyInfo->astruDpchUseNty[u32Index].enumServPri = ENUM_HL_SERVICE_PRI_0;
		}	

		
	    if ((pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_SF_Snd) \
		    || (pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_SF_Rcv))				  
		{
		   /*速率档等级*/
		   HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_TFI_LEN);
           pstruResNtyInfo->astruDpchUseNty[u32Index].u8Speedlev = u32BitStringValue; 
           
           /*业务块是否延迟配置生效标示*/
		   HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_DELAY_CFG_FLAG);
           pstruResNtyInfo->astruDpchUseNty[u32Index].u8IsDelay = u32BitStringValue;  
		   /*源或目的节点ID*/
		   HL_BitFlowConvertU32Byte((u8*)pu32InBuf, &u16NofBit , &u32BitStringValue,(u8)C_WNC_CODE_NODEID_LEN);
		   pstruResNtyInfo->astruDpchUseNty[u32Index].u16NodeId = (u16)u32BitStringValue;		
				
			/*源或目的节点ID*/
			if (pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_SF_Snd)
			{
			    pstruResNtyInfo->astruDpchUseNty[u32Index].u16NodeIdInUse \
							 = pstruResNtyInfo->astruDpchUseNty[u32Index].u16NodeId;
				pstruResNtyInfo->astruDpchUseNty[u32Index].u16NodeId = C_HL_NBR_BRDCST_ADDR;
			}						
 	
		    
	    }
		else if(pstruResNtyInfo->astruDpchUseNty[u32Index].enumSlotNtyStateFreq1 == ENUM_SLOT_NTY_NO_RcvSnd)
		{		

			if(pstruResNtyInfo->astruDpchUseNty[u32Index].u8PchType == 1)
			{
			   pstruResNtyInfo->astruDpchUseNty[u32Index].u16NodeId = C_RRM_NTY_DST_PTTDPCH_OCCUPY; 					  
			}
			else
			{
			   pstruResNtyInfo->astruDpchUseNty[u32Index].u16NodeId = C_RRM_NTY_DST_DPCH_OCCUPY;						   
			}
		  
	    }
		       
   }

	
    /* 取整字节 */
    u16NofBit = u16NofBit + C_WNC_CODE_U8_BITNUM - u16NofBit % C_WNC_CODE_U8_BITNUM;

    return C_SYS_OK;
}


/****************************************************************************
* 功    能: 收到资源通告消息的处理主函数
* 修改历史：
*****************************************************************************/
s32 RRM_NtyMsgProc(void *pvNtyMsg)
{
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_WNC_PDU_RES_NTY *pstruResNtyPdu = C_SYS_NULL;
    STRU_SELF_RES_STATE_NODE_DPCH struSelfResStateNodeDpch;
    u16 u16I = 0, u16J = 0, u16BlkRspIndex = 0, u16ProcNum = 0;  
    SYS_BOOL bFile = TRUE;
    u8 u8Loop = 0, u8SubNetFlag = 0;
    STRU_RRM_RES_DEL_PARA struDelPara;

    memset(&struSelfResStateNodeDpch, 0, sizeof(struSelfResStateNodeDpch));

    if (C_SYS_NULL == pvNtyMsg)
    {
        
        return C_SYS_ERR;
    }
    pstruResNtyPdu = (STRU_WNC_PDU_RES_NTY *) pvNtyMsg;

    pstruResNtyPdu->bPttComp = FALSE; 
    u8SubNetFlag = pstruResNtyPdu->u8NetFlag;


    /*静态tdma时不处理资源通告中业务部分*/
	if(1 == g_u8StaticTdmaSwitch)
	{
		return C_SYS_OK;
	}    
#if 0
    if(C_SYS_OK != RRM_ResNtyProcDpchMain(pstruResNtyPdu))
    {
        AOM_DebugInfo("RRM_ResNtyProcDpchMain return err!\n");        
    }   


    RRM_CfgWncMacResStInit(&g_stWncMacDelSndDpch);

    for (u16I = 0; u16I < (u16) g_struRrmDpchInfoList[u8SubNetFlag].u32ResNum; u16I++)
    {
        RRM_SelfOccupyInfoInit(&struSelfResStateNodeDpch.struSelfOccupyInfoPre);
        RRM_SelfOccupyInfoInit(&struSelfResStateNodeDpch.struSelfOccupyInfoTemp);
            
        struSelfResStateNodeDpch.u16ResIdx = u16I;
        if (C_SYS_OK != RRM_CompareResListForSelfOccupyResInfo(u8SubNetFlag, u16I, &struSelfResStateNodeDpch))
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
        }
            
        RRM_SetWncMacResCfg(u8SubNetFlag, u16I, &struSelfResStateNodeDpch, &g_struWncMacDynResCfg, pstruResNtyPdu->u16NodeId, &pstruResNtyPdu->astruDpchUseNty[u16I]);
    }

    /*节点之前的发资源被抢占后需要重新延迟配置时,先立即删除原来已经生效的发资源*/
    if (C_SYS_OK != RRM_SndMsg2MacResCfg(&g_stWncMacDelSndDpch, O_WNCMAC_DYN_RESOURCE_CFG))
    {
        
        return C_SYS_ERR;
    }     
    /*跨网节点在当前资源准备抢占另一个子网的收资源时,可提前先配置收*/
    if (C_SYS_OK != RRM_SndMsg2MacResCfg(&g_stDynCfgIsrtPreempRcvDpch, O_WNCMAC_DYN_RESOURCE_CFG))
    {
        
        return C_SYS_ERR;
    } 
    /*用过之后清0*/
    //RRM_CfgWncMacResStInit(&g_stDynCfgIsrtPreempDpch);
    RRM_CfgWncMacResStInit(&g_stDynCfgIsrtPreempRcvDpch);
#endif

    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 处理外部模块到来的资源通告PDU
* 修改历史：
*****************************************************************************/
s32 RRM_RxProcResNtyPdu(s16 s16SNR, u8 *pu8ResNtyData)
{
    SYS_STATUS s32Ret = C_SYS_OK; 
    STRU_WNC_PDU_RES_NTY struResNtyPdu;
    STRU_WNC_LKMNG_RECORD_RT_INFO struRtInfo;
    u16 u16SrcId = 0;
    s16 s16NodeAvgSinr = 0; 
    u8 u8SubNetFlag = 0, u8Loop = 0; 
    u16 u16Fn = 0;
    u16 u16Tsn = 0;
	
    memset(&struRtInfo, 0, sizeof(struRtInfo));	
    memset(&struResNtyPdu, 0, sizeof(struResNtyPdu));
    
    u16SrcId = pu8ResNtyData[0];
 
    u8SubNetFlag = 0;

    if (u16SrcId == g_u8MyNodeId)
    {     
        return C_SYS_OK;
    }


    if(s16SNR < g_s16MinSINR)
    {
        AOM_DebugInfo("RRM_RxProcResNtyPdu()u8SubNet:%d, u16SrcId:%d, g_s16MinSINR:%d, NtySinr:%d\n"\
            , u8SubNetFlag, u16SrcId, g_s16MinSINR, s16SNR);			
    }

    struResNtyPdu.u8NetFlag = u8SubNetFlag;

    s32Ret = RRM_ResNtyMsgDecode((u32 *)pu8ResNtyData, (u8 *)&struResNtyPdu);
     if (C_SYS_OK != s32Ret)
    {
        return C_SYS_OK;
    }

    
    if(!IS_UNICAST_ADDR(struResNtyPdu.u16NodeId))
    {
        
        return C_SYS_OK;	
    }
    if(struResNtyPdu.u16NodeId > C_HL_MAX_NODE_NUM)
    {
        
        return C_SYS_OK;
    }	

	  
    
    //RRM_ParseResNtyMsgResOccupy(1, &struResNtyPdu);    

    /*处理资源通告消息 */
    s32Ret = RRM_NtyMsgProc(&struResNtyPdu);
    if (C_SYS_OK != s32Ret)
    {
              
        return C_SYS_ERR;
    }
    #if 0

    /*处理完资源通告消息是否立即配置MAC-立即配 */
    s32Ret = RRM_SndMsg2MacResCfg(&g_struWncMacDynResCfg, O_WNCMAC_DYN_RESOURCE_CFG);
    if (C_SYS_OK != s32Ret)
    {
        return C_SYS_ERR;
    }
    /* 变量初始化*/
    RRM_CfgWncMacResStInit(&g_struWncMacDynResCfg);
    /* 备份资源表*/
    for(u8Loop = 0; u8Loop < C_RRM_SUBNET_LEVEL_NUM; u8Loop++)
    {
        memcpy(&g_struRrmDpchInfoListBak[u8Loop], &g_struRrmDpchInfoList[u8Loop], sizeof(g_struRrmDpchInfoListBak[u8Loop]));
    }
    #endif
    return C_SYS_OK;
}

void RRM_Cluster_ResSignalRcv(s16 s16SNR, u8 *pu8Data, u16 u16DataLen)
{
    s32 s32Ret = 0;
	
	s32Ret = RRM_RxProcResNtyPdu(s16SNR,pu8Data);
	if (C_SYS_OK != s32Ret)
	{
		AOM_DebugInfo("RRM_RxProcResNtyPdu err!\n"); 
	}

    return;
}

/**************************** 源文件结束 *******************************/
