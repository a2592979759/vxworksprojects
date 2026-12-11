/*******************************************************************************
                     
********************************************************************************
* 文件名称: wnc_rrm_data_save.c   
********************************************************************************
* 功    能: 实现分组数据业务的申请/删除、配置和维护等过程
* 说    明:      
*******************************************************************************/

/*************************** 包含文件声明 ******************************/
#include "wnc_rrm.h"

/*********************** 全局变量定义/初始化 ************************/
#define _FILE_ ("wnc_rrm_data_save.c")


u32 g_u32RrmMallocFail2 = 0;

/************************** 局部函数原型声明 *************************/
extern SYS_STATUS RRM_DlListDelNode(DTSS_DLLIST_T *pstruDLList);
extern void RRM_ResExtListMerge2Tail(DTSS_DLLIST_T * pstruDstList, DTSS_DLLIST_T * pstruSrcList);
extern u16 RRM_CalcTsNumBaseBlkNum(u16 u16BlkNum);
/*************************** 函数实现 ************************************/

/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250911        Create
*****************************************************************************/
void RRM_NtrInitResReqNode(STRU_RRM_NTR_DATA_NODE_INFO *pstruReqInfo)
{
    u32 u32IdxTemp = 0;

    u32IdxTemp = pstruReqInfo->u32Idx;

    memset(pstruReqInfo, 0, sizeof(STRU_RRM_NTR_DATA_NODE_INFO));

    pstruReqInfo->u32Idx = u32IdxTemp;

    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250912        Create
*****************************************************************************/
void RRM_NtrFreeNodeInfo(STRU_RRM_NTR_DATA_NODE_INFO *pstruResReqInfo)
{
    DTSS_DLLIST_NODE_T *pstruNode = C_SYS_NULL;

    pstruNode =
        (DTSS_DLLIST_NODE_T *) ((u8 *) g_struWncRrmNtrDataGlobalPara.pvoidNtrDataMem +
                                sizeof(STRU_RRM_NTR_DATA_NODE) * pstruResReqInfo->u32Idx);

    RRM_NtrInitResReqNode(pstruResReqInfo);

    dtss_dllist_addtotail(g_struWncRrmNtrDataGlobalPara.pstruFreeNtrDataList, pstruNode);

    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250910     Create  
*****************************************************************************/
void RRM_NtrsAddListNode2FreeList(DTSS_DLLIST_T *pstruList)
{
    STRU_RRM_NTR_DATA_NODE *pstruResReq = C_SYS_NULL, *pstruResReqTemp = C_SYS_NULL;
    
    pstruResReq = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_head(pstruList);
    while (pstruResReq != C_SYS_NULL)
    {
        pstruResReqTemp = pstruResReq;

        /* 取下一个节点继续处理 */
        pstruResReq = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruResReq);

        /*将pstruResReqTemp回收*/
        dtss_dllist_delet(pstruList, (DTSS_DLLIST_NODE_T *) pstruResReqTemp);
        RRM_NtrFreeNodeInfo(&(pstruResReqTemp->struNtrDataInfo));          
    }    

    return;   
}
/****************************************************************************
* 功    能:  
* 修改历史：
* 001   20220523        Create  
*****************************************************************************/
SYS_BOOL RRM_NtrDatabPriHigher(STRU_RRM_NTR_DATA_NODE_INFO *pstruResInfoPrior, STRU_RRM_NTR_DATA_NODE_INFO *pstruResInfoAfter)
{

    if (pstruResInfoPrior->u8Pri< pstruResInfoAfter->u8Pri)
    {
        return TRUE;
    }
    else if(pstruResInfoPrior->u8Pri > pstruResInfoAfter->u8Pri)
    {
        return FALSE;
    }
    else
    {
        if(pstruResInfoAfter->u8DstId == C_HL_NBR_BRDCST_ADDR)
        {
            if(pstruResInfoPrior->u8DstId == C_HL_NBR_BRDCST_ADDR)
            {
                return FALSE;
            }
            else
            {
                return FALSE;
            }
        }
        else
        {
            if(pstruResInfoPrior->u8DstId == C_HL_NBR_BRDCST_ADDR)
            {
                return TRUE;
            }
            else
            {
                return FALSE;
            }
        }
    }        

}

/****************************************************************************
* 功    能:  
* 修改历史：
* 001   20250906        Create  
*****************************************************************************/
void RRM_NtrDataInsertNode2BusyList(STRU_RRM_NTR_DATA_NODE_INFO * pstruResReqInfo, DTSS_DLLIST_T * pstruList)
{
    DTSS_DLLIST_NODE_T *pstruNode = C_SYS_NULL;
    STRU_RRM_NTR_DATA_NODE *pstruTempNode = C_SYS_NULL;

    if ((C_SYS_NULL == pstruResReqInfo)||(C_SYS_NULL == pstruList))
    {
        return;
	}

    pstruNode =
        (DTSS_DLLIST_NODE_T *) ((u8 *) g_struWncRrmNtrDataGlobalPara.pvoidNtrDataMem +
                                sizeof(STRU_RRM_NTR_DATA_NODE) * pstruResReqInfo->u32Idx);
	if (dtss_dllist_addtotail(pstruList, pstruNode) != C_SYS_OK)
	{
		//ALARM(ALARM_ID_WNC_RRM_EXT_GET_NODE_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
		return;
	}

								
#if 0
    /*在放入链表前进行排序，从表首开始查找，直到找到优先级比较入参小的节点为止*/
    pstruTempNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_head(pstruList);
    while (pstruTempNode != C_SYS_NULL)
    {
        if(RRM_NtrDatabPriHigher(pstruResReqInfo, &pstruTempNode->struNtrDataInfo))
        {
            break;
        }
        else
        {
            pstruTempNode =
                (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next((DTSS_DLLIST_NODE_T *) pstruTempNode);
        }   
    }
    if (pstruTempNode == C_SYS_NULL)
    {
        if (dtss_dllist_addtotail(pstruList, pstruNode) != C_SYS_OK)
        {
            //ALARM(ALARM_ID_WNC_RRM_EXT_GET_NODE_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
            return;
        }
    }
    else
    {
        if (dtss_dllist_addtoprev(pstruList, (DTSS_DLLIST_NODE_T *) pstruTempNode, pstruNode) != C_SYS_OK)
        {
            //ALARM(ALARM_ID_WNC_RRM_EXT_GET_NODE_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
            return;
        }
    }
#endif

    return;
}
/****************************************************************************
* 功    能:  NTR资源申请结果处理
* 修改历史：
* 001   20250912       Create
*****************************************************************************/
void RRM_NtrCreateBusyListDataResult(STRU_RRM_NTR_DATA_NODE_INFO * pstruReqInfo, s32 s32Result,
                             STRU_RRM_NTR_DATA_NODE * pstruInNode, DTSS_DLLIST_T *pstruList)
{
    u16 u16BlkNum = 0;
    SYS_BOOL bNeedFreeNode = FALSE; /*处理对应节点的处理结果 默认该节点不回收*/
  
    if (pstruInNode == C_SYS_NULL)
    {
        
        return;
    }

    /*如果是BO业务*/
    /*不管成功或失败，均查询目前剩余的时隙*/
    //RRM_GetSlotNum(pstruReqInfo, &(pstruReqInfo->u16ProcSlotNum), &pstruReqInfo->u16ProcDpchNum, 1);    

    if (pstruReqInfo->u16ReqSlotNum == 0)
    {
        /* 说明处理后没有资源，删除该类节点 */
        /* 回收该节点信息 */
        RRM_NtrFreeNodeInfo(&(pstruInNode->struNtrDataInfo));
    }
    else
    {
        /*目前还有资源 将该请求节点放入busy链表*/
        RRM_NtrDataInsertNode2BusyList(&(pstruInNode->struNtrDataInfo), pstruList);       
    }


    return;
}
/****************************************************************************
* 功    能:  
* 修改历史：
* 001   20250906        Create  
*****************************************************************************/
void RRM_NtrDataAddNewReqNodeInfo(STRU_RRM_NTR_DATA_NODE_INFO *pstruNtrDataInfo, STRU_RRM_RESREQ_DPCH_INFO  struResReqDpchInfo, u8 u8SrcId)
{
	if (C_SYS_NULL == pstruNtrDataInfo)
	{
        return;
	}

    pstruNtrDataInfo->u16ReqSlotNum = struResReqDpchInfo.u16SlotNum;
    pstruNtrDataInfo->u8DstId = struResReqDpchInfo.u8DstId;
    pstruNtrDataInfo->u8Pri = struResReqDpchInfo.u8Pri;
	pstruNtrDataInfo->u8Speedlev = struResReqDpchInfo.u8SpeedLevel;
    pstruNtrDataInfo->u16ProcDpchNum = 0;
    pstruNtrDataInfo->u16ProcSlotNum = 0;    
    pstruNtrDataInfo->u8SubNetFlag = 0;
    pstruNtrDataInfo->u8bWaitingDel = FALSE;
    pstruNtrDataInfo->u16WaitingSlot = 0;
    pstruNtrDataInfo->u8SrcId = u8SrcId;

    return;
}

/****************************************************************************
* 功    能:  
* 修改历史：
* 001   20250913        Create  
*****************************************************************************/
STRU_RRM_NTR_DATA_NODE_INFO *RRM_NtrDataGetFreeResReqNode()
{
    STRU_RRM_NTR_DATA_NODE *pstruNode;

    pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_head(g_struWncRrmNtrDataGlobalPara.pstruFreeNtrDataList);
    if (pstruNode != C_SYS_NULL)
    {
        dtss_dllist_delet(g_struWncRrmNtrDataGlobalPara.pstruFreeNtrDataList, (DTSS_DLLIST_NODE_T *) pstruNode);
    }
    else
    {
        //ALARM(ALARM_ID_WNC_RRM_EXT_GET_NODE_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
        return C_SYS_NULL;
    }

    /*返回分配的业务信息*/
    return &(pstruNode->struNtrDataInfo);
}

/****************************************************************************
* 功    能:  
* 修改历史：
* 001   20250906        Create 
*****************************************************************************/
STRU_RRM_NTR_DATA_NODE_INFO *RRM_NtrDataIfMatchSrcDstPri(u8 u8SrcId, STRU_RRM_RESREQ_DPCH_INFO struReqDpchInfo, DTSS_DLLIST_T *pstruList)
{
    STRU_RRM_NTR_DATA_NODE *pstruNode = C_SYS_NULL;

    pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_head(pstruList);
    while(pstruNode != C_SYS_NULL)
    {
        /*如果dstid、优先级都相同，则认为是1个业务，否则找一下业务*/
        if((pstruNode->struNtrDataInfo.u8DstId == struReqDpchInfo.u8DstId) \
            && (pstruNode->struNtrDataInfo.u8SrcId == u8SrcId)
            && (pstruNode->struNtrDataInfo.u8Pri == struReqDpchInfo.u8Pri))
        {
            return &(pstruNode->struNtrDataInfo);  
        }
        else
        {
            pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruNode);
        }

    }

    /*没找到匹配的节点信息*/
    return C_SYS_NULL;
}

/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250915       Create      
*****************************************************************************/
void RRM_InitNtrDataNode(STRU_RRM_NTR_DATA_NODE_INFO *pstruNtrDataInfo)
{
    
	if (C_SYS_NULL == pstruNtrDataInfo)
	{
        return;
	}
    pstruNtrDataInfo->u8SubNetFlag = 0;    
    pstruNtrDataInfo->u8Pri = U8_INVALID;
    pstruNtrDataInfo->u8SrcId = 0;
    pstruNtrDataInfo->u8DstId = 0;
    pstruNtrDataInfo->u16ReqDpchNum = 0;
    pstruNtrDataInfo->u16ProcDpchNum = 0;
    pstruNtrDataInfo->u16ReqSlotNum = 0;    
    pstruNtrDataInfo->u16ProcSlotNum = 0;
    pstruNtrDataInfo->u8bWaitingDel = FALSE;  
    pstruNtrDataInfo->u16WaitingSlot = 0;
    
    return;
}

/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250915       Create
*****************************************************************************/
void *RRM_NtrDataInitFreeList(DTSS_DLLIST_T **pstruFreeList)
{
    u32 u32I = 0;
    void *pvoidRet = C_SYS_NULL, *pvoidMem = C_SYS_NULL;
    STRU_RRM_NTR_DATA_NODE *pstruNode = C_SYS_NULL;

    /*初始化链表结构体*/
    if (dtss_dllist_init(pstruFreeList) != C_SYS_OK)
    {
        
        return C_SYS_NULL;
    }

    /*申请链路ID的内存*/
    if (C_SYS_NULL == (pvoidMem = malloc(sizeof(STRU_RRM_NTR_DATA_NODE)*C_WNC_RRM_MAX_EXT_REQ_NUM)))
    {
        AOM_DebugInfo("RRM_NtrDataInitFreeList malloc fail!");
		g_u32RrmMallocFail2++;
        return C_SYS_NULL;
    }


    pvoidRet = pvoidMem;

    /*赋初值为0*/
    memset(pvoidMem, 0, sizeof(STRU_RRM_NTR_DATA_NODE)*C_WNC_RRM_MAX_EXT_REQ_NUM);

    /*将所有的节点信息初始化, 并放入Free List*/
    for (u32I = 0; u32I < C_WNC_RRM_MAX_EXT_REQ_NUM; u32I++)
    {
        /*获取节点内存*/
        pstruNode = (STRU_RRM_NTR_DATA_NODE *) ((u8 *) pvoidMem + sizeof(STRU_RRM_NTR_DATA_NODE) * u32I);

        /*赋初始值*/
        RRM_InitNtrDataNode(&(pstruNode->struNtrDataInfo));

        /*额外记录该信息存储的数组下标*/
        pstruNode->struNtrDataInfo.u32Idx = u32I;

        /*放入LinkId的空闲列表*/
        dtss_dllist_addtotail(*pstruFreeList, (DTSS_DLLIST_NODE_T *) pstruNode);
    }

    return pvoidRet;
}

/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250912      Create 
*****************************************************************************/
SYS_STATUS RRM_ResNtrDataInit(void)
{
    u8 u8Loop = 0;

    
    /*初始化全局变量, 先赋初始值为0*/
    memset(&g_struWncRrmNtrDataGlobalPara, 0, sizeof(g_struWncRrmNtrDataGlobalPara));

    /*申请内存*/
    g_struWncRrmNtrDataGlobalPara.pvoidNtrDataMem = RRM_NtrDataInitFreeList(&(g_struWncRrmNtrDataGlobalPara.pstruFreeNtrDataList));
    if (g_struWncRrmNtrDataGlobalPara.pvoidNtrDataMem == C_SYS_NULL)
    {
        return C_SYS_ERR;
    }

    /*初始化BUSY链表*/
    if (dtss_dllist_init(&(g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList)) != C_SYS_OK)
    {
        
        return C_SYS_ERR;
    }

    
    /*初始化TEMPBUSY链表*/
    if (dtss_dllist_init(&(g_struWncRrmNtrDataGlobalPara.pstruTempBusyNtrDataList)) != C_SYS_OK)
    {

        return C_SYS_ERR;
    }    


    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250913       create  
*****************************************************************************/
SYS_STATUS RRM_ResNtrDataInitOffline(void)
{
    u8 u8Loop = 0;
    u32 u32I = 0;
    STRU_RRM_NTR_DATA_NODE *pstruNode = C_SYS_NULL;


    if (C_SYS_OK != RRM_DlListDelNode(g_struWncRrmNtrDataGlobalPara.pstruFreeNtrDataList))
    {

        return C_SYS_ERR;
    }
    
    if (C_SYS_OK != RRM_DlListDelNode(g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList))
    {

        return C_SYS_ERR;
    }
    
    if (C_SYS_OK != RRM_DlListDelNode(g_struWncRrmNtrDataGlobalPara.pstruTempBusyNtrDataList))
    {
        return C_SYS_ERR;
    }


    /*将g_struWncRrmNtrDataGlobalPara.pvoidNtrDataMem指向的空间初始化,并加入空闲链表pstruFreeNtrDataList */
    for(u32I = 0; u32I < C_WNC_RRM_MAX_EXT_REQ_NUM; u32I++)
    {
        /*获取节点内存*/
        pstruNode = (STRU_RRM_NTR_DATA_NODE *) ((u8 *) g_struWncRrmNtrDataGlobalPara.pvoidNtrDataMem + sizeof(STRU_RRM_NTR_DATA_NODE) * u32I);

        /*赋初始值*/
        RRM_InitNtrDataNode(&(pstruNode->struNtrDataInfo));

        /*放入空闲列表*/
        dtss_dllist_addtotail(g_struWncRrmNtrDataGlobalPara.pstruFreeNtrDataList, (DTSS_DLLIST_NODE_T *) pstruNode);
    }
	
    AOM_DebugInfo("RRM_ResNtrDataInitOffline(),SelfId():%d, pstruFreeNtrDataList.u32Count:%d\n"\
        , g_u8MyNodeId, g_struWncRrmNtrDataGlobalPara.pstruFreeNtrDataList->u32Count);     


    return C_SYS_OK;
}

/****************************************************************************
* 功    能:  
* 修改历史：
* 001   20250911        Create  
*****************************************************************************/
void RRM_NtrCreateNewListProcNode(DTSS_DLLIST_T * pstruList, DTSS_DLLIST_T * pstruTempList)
{
    STRU_RRM_NTR_DATA_NODE *pstruResReq = C_SYS_NULL, *pstruTempResReq = C_SYS_NULL;
    
    if(0 != pstruTempList->u32Count)
    {
        /*告警,将temp链表中的节点都删掉*/
        AOM_DebugInfo("RRM_NtrCreateNewListProcNode() Check temp list, u32Count(%d)\n", pstruTempList->u32Count);  
        RRM_ResExtListChange2Zero(pstruTempList);
    }


    /*先将待删除资源的节点放入到pstruTempList中*/
    pstruResReq = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_head(pstruList);
    while (pstruResReq != C_SYS_NULL)
    {
        RRM_GetSlotNum(&pstruResReq->struNtrDataInfo, &(pstruResReq->struNtrDataInfo.u16ProcSlotNum), &(pstruResReq->struNtrDataInfo.u16ProcDpchNum), 1); 

        //if (pstruResReq->struNtrDataInfo.u16ProcDpchNum > pstruResReq->struNtrDataInfo.u16ReqDpchNum)//需要删除资源
        if ((pstruResReq->struNtrDataInfo.u16ProcSlotNum > pstruResReq->struNtrDataInfo.u16ReqSlotNum)&&
			(pstruResReq->struNtrDataInfo.u16ProcSlotNum-pstruResReq->struNtrDataInfo.u16ReqSlotNum >= C_WNC_NORMAL_MAX_SLOTNUM_PER_DPCH))//需要删除资源
        {
            /* 表示需要删除资源的请求信息，放入New链表 */
            pstruTempResReq = pstruResReq;
            pstruResReq = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruResReq);

            dtss_dllist_delet(pstruList, (DTSS_DLLIST_NODE_T *) pstruTempResReq);
            /* 放入pstruTempList链表 */
            dtss_dllist_addtotail(pstruTempList, (DTSS_DLLIST_NODE_T *) pstruTempResReq);
        }
        else
        {
            /* 剩余的需要申请资源的请求信息 */
            pstruResReq = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruResReq);
        }
    }


    RRM_ResExtListMerge2Tail(pstruTempList, pstruList);    

   
    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：  
*****************************************************************************/
void RRM_NtrInfoRestore()
{
    memcpy(&g_struRrmDpchList, &g_struRrmDpchListBak, sizeof(g_struRrmDpchListBak));         

    if ((NULL == g_struWncRrmNtrDataGlobalPara.pstruTempBusyNtrDataList)||(NULL == g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList))
    {
        return;
	}   
    
    if(0 == g_struWncRrmNtrDataGlobalPara.pstruTempBusyNtrDataList->u32Count)
    {
        AOM_DebugInfo("RRM_NtrInfoRestore() Check info, pstruTempBusyNtrDataList->u32Count=0, selfid:%d\n", g_u8MyNodeId);     
    }
    if(0 != g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList->u32Count)//可能导致内存异常
    {
        AOM_DebugInfo("RRM_NtrInfoRestore() Check err, pstruBusyNtrDataList->u32Count(%d)!=0, selfid:%d\n", g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList->u32Count, g_u8MyNodeId);     
        RRM_ResExtListChange2Zero(g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList); 
    }
    RRM_ResExtListChange2Zero(g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList); 
    memcpy(g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList, g_struWncRrmNtrDataGlobalPara.pstruTempBusyNtrDataList, sizeof(DTSS_DLLIST_T));

    /*g_struWncRrmNtrDataGlobalPara.pstruTempBusyNtrDataList需要清除*/
    RRM_ResExtListChange2Zero(g_struWncRrmNtrDataGlobalPara.pstruTempBusyNtrDataList); 
    
    return;
}

/**************************** 源文件结束 *******************************/
