/*******************************************************************************
                  
********************************************************************************
* 文件名称: wnc_rrm_res_ext_proc.c   
********************************************************************************
* 功    能: 实现分组数据业务和PTT语音业务相关的外部接口功能
* 说    明:      
*******************************************************************************/

/*************************** 包含文件声明 ******************************/

#include <math.h>
#include "wnc_rrm.h"

/*********************** 全局变量定义/初始化 ************************/
#define _FILE_ ("wnc_rrm_res_ext_proc.c")

/************************** 局部函数原型声明 *************************/
u8 g_u8SpeedLevel = RATE_1_5M;
u8 g_u8PttSpeedLevel = RATE_1_5M;
u32 g_u32RrmMallocFail = 0;

extern u16 g_u16RrmNodeId;


extern void RRM_NtrProcBoInfo(u16 u16Counter, STRU_RRM_ALLOC_INFO *pstruAllocInfo);
extern u16 RRM_GetBytesBaseTFI(u8 u8TFI);
extern u16 WNC_FindMaxRouteSkip(u8 u8SubNetId);
extern void WNC_GetNtrNodeInfo(u8 *pu8NtrNodeId);

extern uint8_t route_lookup(uint8_t data_dest_addr);
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250909        Create
*****************************************************************************/
u16 RRM_GetDpchNum(void)
{
    u16  u16DcphNum = 0;
    
    u16DcphNum = g_struRrmDpchList.u16ResNum;    

    return u16DcphNum;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250910        Create
*****************************************************************************/
u16 RRM_GetDpchIndex(u16 u16ArrayIdx)
{
    u16  u16DcphIndex = 0;
    
    u16DcphIndex = g_struRrmDpchList.astruDpchInfo[u16ArrayIdx].u8ResIdx;    

    return u16DcphIndex;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250909       Create
*****************************************************************************/
STRU_RRM_DPCH_INFO *RRM_GetDpchInfo(u16 u16ResIdx)
{
    STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL;   

    pstruDpchInfo = &g_struRrmDpchList.astruDpchInfo[u16ResIdx];    
	
    return pstruDpchInfo;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250911       mod       保留
*****************************************************************************/
void RRM_ResExtInitResReqNode(STRU_WNC_RRM_EXT_PROC_REQ_INFO * pstruReqInfo)
{
    memset(&(pstruReqInfo->struReq), 0, sizeof(pstruReqInfo->struReq));

    pstruReqInfo->struReq.u16ReqSlotNum = 0;
    pstruReqInfo->struReq.u16ProcSlotNum = 0;
    pstruReqInfo->f32TempSlotNum = 0.0;

    pstruReqInfo->bDelWait = FALSE;

    pstruReqInfo->u8NodeState = 0;

    return;
}
/****************************************************************************
* 功    能:  保留和其他模块的接口
* 修改历史：
* 001   20250911        保留   
*****************************************************************************/
void RRM_ResExtFreeNodeInfo(STRU_WNC_RRM_EXT_PROC_REQ_INFO * pstruResReqInfo)
{
    DTSS_DLLIST_NODE_T *pstruNode = C_SYS_NULL;

    pstruNode =
        (DTSS_DLLIST_NODE_T *) ((u8 *) g_struWncRrmExtProcGlobalPara.pvoidExtReqMem +
                                sizeof(STRU_WNC_RRM_EXT_PROC_REQ_NODE) * pstruResReqInfo->u32Idx);

    RRM_ResExtInitResReqNode(pstruResReqInfo);

    dtss_dllist_addtotail(g_struWncRrmExtProcGlobalPara.pstruFreeReqList, pstruNode);

    return;
}
/****************************************************************************
* 功    能:  保留和其他模块的接口
* 修改历史：
* 001   20250913        保留   
*****************************************************************************/
STRU_WNC_RRM_EXT_PROC_REQ_INFO *RRM_ResExtGetFreeResReqNode()
{
    STRU_WNC_RRM_EXT_PROC_REQ_NODE *pstruNode;

    pstruNode = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_head(g_struWncRrmExtProcGlobalPara.pstruFreeReqList);
    if (pstruNode != NULL)
    {
        dtss_dllist_delet(g_struWncRrmExtProcGlobalPara.pstruFreeReqList, (DTSS_DLLIST_NODE_T *) pstruNode);
    }
    else
    {
        //ALARM(ALARM_ID_WNC_RRM_EXT_GET_NODE_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
        return NULL;
    }

    /*返回分配的业务信息*/
    return &(pstruNode->struReqInfo);
}
/****************************************************************************
* 功    能:  
* 修改历史：
* 001   20250911        保留   
*****************************************************************************/
SYS_BOOL RRM_ResExtbPriHigher(WNC_RRM_PROC_RES_REQ_INFO struResInfoPrior, WNC_RRM_PROC_RES_REQ_INFO struResInfoAfter)
{
    if(struResInfoPrior.u8RegType != struResInfoAfter.u8RegType)
    {
        if(C_HL_RES_REG_TYPE_ALLOC_ADDITIONAL == struResInfoPrior.u8RegType)
        {
            return FALSE;
        }
        else
        {
            return TRUE;
        }
    }
    else
    {
        if (struResInfoPrior.u8Pri< struResInfoAfter.u8Pri)
        {
            return TRUE;
        }
        else if(struResInfoPrior.u8Pri > struResInfoAfter.u8Pri)
        {
            return FALSE;
        }
        else
        {
            if(struResInfoAfter.u16DstId == C_HL_NBR_BRDCST_ADDR)
            {
                if(struResInfoPrior.u16DstId == C_HL_NBR_BRDCST_ADDR)
                {
                    return TRUE;
                }
                else
                {
                    return FALSE;
                }
            }
            else
            {
                if(struResInfoPrior.u16DstId == C_HL_NBR_BRDCST_ADDR)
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
}
/****************************************************************************
* 功    能:  
* 修改历史：
* 001   20250911        保留   
*****************************************************************************/
void RRM_ResExtInsertNode2BusyList(STRU_WNC_RRM_EXT_PROC_REQ_INFO * pstruResReqInfo, DTSS_DLLIST_T * pstruList)
{
    DTSS_DLLIST_NODE_T *pstruNode = NULL;
    STRU_WNC_RRM_EXT_PROC_REQ_NODE *pstruTempNode = NULL;


    pstruNode = (DTSS_DLLIST_NODE_T *) ((u8 *) g_struWncRrmExtProcGlobalPara.pvoidExtReqMem+sizeof(STRU_WNC_RRM_EXT_PROC_REQ_NODE) * pstruResReqInfo->u32Idx);
	if (dtss_dllist_addtotail(pstruList, pstruNode) != C_SYS_OK)
	{
		//ALARM(ALARM_ID_WNC_RRM_EXT_GET_NODE_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
		return;
	}
    #if 0
    /*在放入链表前进行排序,从表首开始查找,直到找到优先级比较入参小的节点为止*/
    pstruTempNode = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_head(pstruList);
    while (pstruTempNode != NULL)
    {
        /*如果要添加的节点与链表里的子网id不一致，则不比较优先级*/
        if (pstruTempNode->struReqInfo.struReq.u8SubNetFlag != pstruResReqInfo->struReq.u8SubNetFlag)
        {
            pstruTempNode =
               (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next((DTSS_SLLIST_NODE_T *) pstruTempNode);
            continue;
        }
        else
        {
            if (pstruResReqInfo->struReq.u16DstId == C_HL_NBR_BRDCST_ADDR)
           {
               if (RRM_ResExtbPriHigher(pstruTempNode->struReqInfo.struReq, pstruResReqInfo->struReq))
               {
                   pstruTempNode =
                       (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next((DTSS_SLLIST_NODE_T *) pstruTempNode);
               }
               else
               {
                   break;
               }
           }
           else
           {
               if (RRM_ResExtbPriHigher(pstruResReqInfo->struReq, pstruTempNode->struReqInfo.struReq))
               {
                   break;
               }
               else
               {
                   pstruTempNode =
                       (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next((DTSS_SLLIST_NODE_T *) pstruTempNode);
               }
           }
        }     
    }
    if (pstruTempNode == NULL)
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
* 功    能: 
* 修改历史： 
*****************************************************************************/
SYS_STATUS RRM_DlListDelNode(DTSS_DLLIST_T *pstruDLList)
{
    SYS_STATUS s32Ret = C_SYS_ERR;
    DTSS_DLLIST_NODE_T *pstDlListNode = C_SYS_NULL;
    
	if (C_SYS_NULL == pstruDLList)
	{
        return C_SYS_ERR;
	}

    pstDlListNode = dtss_dllist_head(pstruDLList);
    while (C_SYS_NULL != pstDlListNode)
    {
        s32Ret = dtss_dllist_delet(pstruDLList, pstDlListNode);
        if (C_SYS_OK != s32Ret)
        {
            
            return C_SYS_ERR;
        }
        pstDlListNode = dtss_dllist_head(pstruDLList);
    }    

    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20220511       mod       保留
*****************************************************************************/
void *RRM_ResExtInitFreeList(DTSS_DLLIST_T **pstruFreeList)
{
    u32 u32I = 0;
    void *pvoidRet = C_SYS_NULL, *pvoidMem = C_SYS_NULL;
    STRU_WNC_RRM_EXT_PROC_REQ_NODE *pstruNode = C_SYS_NULL;

    /*初始化链表结构体*/
    if (dtss_dllist_init(pstruFreeList) != C_SYS_OK)
    {
        return C_SYS_NULL;
    }

    /*申请链路ID的内存*/
    if (C_SYS_NULL == (pvoidMem = malloc(sizeof(STRU_WNC_RRM_EXT_PROC_REQ_NODE)*C_WNC_RRM_MAX_EXT_REQ_NUM)))
    {
        g_u32RrmMallocFail++;
        return C_SYS_NULL;
    }
    else
    {
        AOM_DebugInfo("DLLIST info, %s, Addr:%0x, Size:%d\n", _FILE_, pvoidMem, sizeof(STRU_WNC_RRM_EXT_PROC_REQ_NODE) * C_WNC_RRM_MAX_EXT_REQ_NUM);         
    }

    pvoidRet = pvoidMem;

    /*赋初值为0*/
    memset(pvoidMem, 0, sizeof(STRU_WNC_RRM_EXT_PROC_REQ_NODE)*C_WNC_RRM_MAX_EXT_REQ_NUM);

    /*将所有的节点信息初始化, 并放入Free List*/
    for (u32I = 0; u32I < C_WNC_RRM_MAX_EXT_REQ_NUM; u32I++)
    {
        /*获取节点内存*/
        pstruNode = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) ((u8 *) pvoidMem + sizeof(STRU_WNC_RRM_EXT_PROC_REQ_NODE) * u32I);

        /*赋初始值*/
        RRM_ResExtInitResReqNode(&(pstruNode->struReqInfo));

        /*额外记录该信息存储的数组下标*/
        pstruNode->struReqInfo.u32Idx = u32I;

        /*放入LinkId的空闲列表*/
        dtss_dllist_addtotail(*pstruFreeList, (DTSS_DLLIST_NODE_T *) pstruNode);
    }

    return pvoidRet;
}

/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250913       mod      保留  
*****************************************************************************/
SYS_STATUS RRM_ResExtProcInit(void)
{
    u8 u8Loop = 0;
    
    /*初始化全局变量, 先赋初始值为0*/
    memset(&g_struWncRrmExtProcGlobalPara, 0, sizeof(g_struWncRrmExtProcGlobalPara));

    /*初始化*/
    /*申请内存*/
    g_struWncRrmExtProcGlobalPara.pvoidExtReqMem =
        RRM_ResExtInitFreeList(&(g_struWncRrmExtProcGlobalPara.pstruFreeReqList));
    if (g_struWncRrmExtProcGlobalPara.pvoidExtReqMem == C_SYS_NULL)
    {
        return C_SYS_ERR;
    }

    /*初始化BO业务申请的链表*/
    if (dtss_dllist_init(&(g_struWncRrmExtProcGlobalPara.pstruBusyBoReqList)) != C_SYS_OK)
    {
        return C_SYS_ERR;
    }

    /*初始化非建链业务临时的链表*/
    if (dtss_dllist_init(&(g_struWncRrmExtProcGlobalPara.pstruTempBoReqList)) != C_SYS_OK)
    {
        return C_SYS_ERR;
    }

    /*初始化BO信息*/
    g_struWncRrmExtProcGlobalPara.struBoInfo.bBoValid = FALSE;

    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250913       create  
*****************************************************************************/
SYS_STATUS RRM_ResExtProcInitOffline(void)
{
    u8 u8Loop = 0;
    u32 u32I = 0;
    STRU_WNC_RRM_EXT_PROC_REQ_NODE *pstruNode = C_SYS_NULL;


    /*释放掉原来的BO忙链表的连接关系，一级子网 */
    if (C_SYS_OK != RRM_DlListDelNode(g_struWncRrmExtProcGlobalPara.pstruBusyBoReqList))
    {

        return C_SYS_ERR;
    }


    /*释放掉原来的BO的临时忙链表的连接关系 */
    if (C_SYS_OK != RRM_DlListDelNode(g_struWncRrmExtProcGlobalPara.pstruTempBoReqList))
    {

        return C_SYS_ERR;
    }
    /*释放掉原来的记录要释放节点链表的连接关系 */
    if (C_SYS_OK != RRM_DlListDelNode(g_struWncRrmExtProcGlobalPara.pstruFreeReqList))
    {

        return C_SYS_ERR;
    }

    /*将g_struWncRrmExtProcGlobalPara.pvoidExtReqMem指向的空间初始化,并加入空闲链表pstruFreeReqList */

    for(u32I = 0; u32I < C_WNC_RRM_MAX_EXT_REQ_NUM; u32I++)
    {
        /*获取节点内存*/
        pstruNode = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) ((u8 *) g_struWncRrmExtProcGlobalPara.pvoidExtReqMem + sizeof(STRU_WNC_RRM_EXT_PROC_REQ_NODE) * u32I);

        /*赋初始值*/
        RRM_ResExtInitResReqNode(&(pstruNode->struReqInfo));

        /*放入空闲列表*/
        dtss_dllist_addtotail(g_struWncRrmExtProcGlobalPara.pstruFreeReqList, (DTSS_DLLIST_NODE_T *) pstruNode);
    }

    AOM_DebugInfo("RRM_ResExtProcInitOffline(),SelfId():%d, pstruFreeReqList.u32Count:%d\n"\
        , g_u8MyNodeId, g_struWncRrmExtProcGlobalPara.pstruFreeReqList->u32Count);     

    /* 初始化BO信息 */
    memset(&g_struWncRrmExtProcGlobalPara.struBoInfo, 0, sizeof(g_struWncRrmExtProcGlobalPara.struBoInfo));
    g_struWncRrmExtProcGlobalPara.struBoInfo.bBoValid = FALSE;


    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250904       mod      保留  
*****************************************************************************/
STRU_WNC_RRM_EXT_PROC_REQ_NODE *RRM_ResExtResReqIfMatchNextHop(u16 u16NextHop, u8 u8Pri, DTSS_DLLIST_T * pstruList)
{
    STRU_WNC_RRM_EXT_PROC_REQ_NODE *pstruNode = NULL;

    /* 如果下一跳、优先级和子网ID都相同则返回链路信息 */
    pstruNode = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_head(pstruList);
    while (pstruNode != NULL)
    {
        if ((pstruNode->struReqInfo.struReq.u16DstId == u16NextHop) && (pstruNode->struReqInfo.struReq.u8Pri == u8Pri))              
        {
            /* 找到重复的业务，返回业务信息 */
            return pstruNode;  
        }
        else
        {
            pstruNode = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next(pstruNode);
        }
    }
    /* 没找到匹配的节点信息 */
    return NULL;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250913       mod      保留  
*****************************************************************************/
SYS_STATUS RRM_ResExtGetNode2BoBusyList(u8 u8CfgType, u16 u16DstId, u8 u8Pri,
                                        f32 f32SlotNum, u8 u8TFI, DTSS_DLLIST_T * pstruList)
{
    STRU_WNC_RRM_EXT_PROC_REQ_INFO *pstruResReqInfo = NULL;

    /* 如果没有找到，则从空闲里面找1个 */
    if ((pstruResReqInfo = RRM_ResExtGetFreeResReqNode()) == NULL)
    {
        //ALARM(ALARM_ID_WNC_RRM_EXT_GET_NODE_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
        return C_SYS_ERR;
    }

    /* 记录信息 */
    pstruResReqInfo->struReq.u8CfgType = u8CfgType;
    pstruResReqInfo->struReq.u16DstId = u16DstId;
    pstruResReqInfo->struReq.u8Pri = u8Pri;
    pstruResReqInfo->struReq.u8speedlevel = u8TFI;
    /* 记录时隙 */
    pstruResReqInfo->f32TempSlotNum = f32SlotNum;
    /* 将资源申请记录放入BO资源申请的链表 */
    RRM_ResExtInsertNode2BusyList(pstruResReqInfo, pstruList);

    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 根据BO 上报信息计算本次资源申请时隙数目
* 修改历史：
* 001   20250905       mod      保留  
*****************************************************************************/
f32 RRM_StatTransByteByBo(f32 f32BoInterval, u32 u32RecvNum, u32 u32BuffNum, u8 u8Tfi)
{
    /*上层接收的业务量为0时,完全按照buffer，保证不托尾;上层业务量不为0时,按照上层业务量+buffer(暂定1/2)*/
    f32 f32TransByte = 0.0;
     
    if(u32RecvNum == 0)
    {
        f32TransByte = (f32)u32BuffNum;        
    }
    else
    {
	    //f32TransByte = (f32)u32RecvNum / f32BoInterval * g_f32BoTransBuffMaxTime + (f32)u32BuffNum / 2;
		f32TransByte = (f32)u32RecvNum + (f32)u32BuffNum / 2;

    }
 
    return f32TransByte;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250905       mod      保留  
*****************************************************************************/
f32 RRM_ResExtGetBoReqf32SlotNum(u16 u16Interval, u32 u32RecvNum, u32 u32BuffNum, u8 u8TFI)
{
    WNC_RRM_PROC_RES_REQ_INFO stReqInfo;
    u16 u16TsNum = 0, u16BlkNum = 0;
    f32 f32TransByte = 0.0;
    f32 f32SlotNum = 0.0;
    f32 f32Threshold = 0.0;
    u32 u32RtResNum = 0;
    u8 u8ClusterStatus = 0;
    f32 f32BoInterval = 0.0;/*记录BO上报周期*/
    u16 u16Bytes = 0;

    f32BoInterval = 0.5;

    /* 获取每s需要承载的字节数 */
    // f32TransByte = (f32)u32RecvNum /f32BoInterval + (f32)u32BuffNum / g_f32BoTransBuffMaxTime; 

	f32TransByte = RRM_StatTransByteByBo(f32BoInterval, u32RecvNum, u32BuffNum, u8TFI); 

    /* 根据速率档确定每个时隙传输的字节数 */
    u16Bytes = (g_au32DpchTfiByte[u8TFI]-g_u8L2HeaderByteSize);


    /* 根据TFI配置，计算1帧需要多少时隙 */
    f32SlotNum = (f32) ((f32TransByte + 0.0) / u16Bytes);     
    if (f32SlotNum <= C_WNC_F32_SLOT_NUM_MIN_VALUE)
    {
        f32SlotNum = 0.0;
    }     
    
    return f32SlotNum;            
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250904       mod      保留  
*****************************************************************************/
SYS_STATUS RRM_ResExtTurnBo2ResReq(u16 u16Interval, u32 u32DstId, STRU_TRAFFIC_STAT_DST * pstruStatInfo, u16 u16NextHopId, u8 u8TFI, DTSS_DLLIST_T * pstruList)
{
    f32 f32SlotNum = 0.0;
    STRU_WNC_RRM_EXT_PROC_REQ_NODE *pstruResReqNode = NULL;
    /* 根据业务统计量计算所需的时隙数量 */
    f32SlotNum =
        RRM_ResExtGetBoReqf32SlotNum(u16Interval, pstruStatInfo->u32BufferTotal,pstruStatInfo->u32BufferLeft, u8TFI);

   
    /* 将时隙数累加到现在已经记录同一个下一跳和优先级的信息中 */
    if (f32SlotNum > C_WNC_F32_SLOT_NUM_MIN_VALUE)
    {
         /* 查找对应的记录 */
        if ((pstruResReqNode =
             RRM_ResExtResReqIfMatchNextHop(u16NextHopId, pstruStatInfo->u8Pri, pstruList)) == NULL)
        {
            if (RRM_ResExtGetNode2BoBusyList((u8) ENUM_HL_CFG_TYPE_ADD,u16NextHopId, pstruStatInfo->u8Pri,f32SlotNum, u8TFI, pstruList) != C_SYS_OK)
            {
               // ALARM(ALARM_ID_WNC_RRM_EXT_GET_NODE_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                return C_SYS_ERR;
            }
            
            {
                AOM_DebugInfo("Rcv BO,NO record,u16DstId:%d, u16NextHopId:%d, u32BufferTotal:%d, u32BufferLeft:%d,u8speedlev:%d, selfid:%d\n"\
                    ,u32DstId, u16NextHopId, pstruStatInfo->u32BufferTotal, pstruStatInfo->u32BufferLeft, u8TFI, g_u8MyNodeId);  
            } 
            
        }
        else /*查找到对应的记录，则将时隙累加*/
        {
            /* 将时隙累加 */
            pstruResReqNode->struReqInfo.f32TempSlotNum += f32SlotNum;  

            pstruResReqNode->struReqInfo.struReq.u8speedlevel = u8TFI;
            
            {
                AOM_DebugInfo("Rcv BO,exist record,u16DstId:%d, pri:%d, u32BufferTotal:%d, u32BufferLeft:%d,u8speedlev:%d, f32TempSlotNum:%d, selfid:%d\n"\
                    ,u32DstId, pstruStatInfo->u8Pri, pstruStatInfo->u32BufferTotal, pstruStatInfo->u32BufferLeft,u8TFI, pstruResReqNode->struReqInfo.f32TempSlotNum, g_u8MyNodeId);  
            } 
            
        }
 
    }

    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250911       mod      保留  
*****************************************************************************/
void RRM_ResExtQuerySlotNum(DTSS_DLLIST_T * pstruList, SYS_BOOL bDelByf32SlotNum)
{
    SYS_BOOL bDelResReq = FALSE;
    STRU_WNC_RRM_EXT_PROC_REQ_NODE *pstruResReq = C_SYS_NULL, *pstruTempResReq = C_SYS_NULL;
    u16 u16BlkNum = 0;

    pstruResReq = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_head(pstruList);
    while (pstruResReq != C_SYS_NULL)
    {
        /* 查询现有资源 */
	    g_u8RRM_BoProc = 1;
        RRM_GetSlotNum(&(pstruResReq->struReqInfo.struReq), &(pstruResReq->struReqInfo.struReq.u16ProcSlotNum), &u16BlkNum, 0);            
        g_u8RRM_BoProc = 0;
        /* 如果是删除，则判断按照哪个变量判断删除 */
        if ((pstruResReq->struReqInfo.struReq.u16ProcSlotNum == 0))
        {              
            if (bDelByf32SlotNum)
            {
                if (pstruResReq->struReqInfo.f32TempSlotNum > C_WNC_F32_SLOT_NUM_MIN_VALUE)
                {
                    bDelResReq = FALSE;
                }
                else
                {
                    /*不应当发生*/
                    AOM_DebugInfo("RRM_ResExtQuerySlotNum(), busylink Check ERR, srcdstpri:%d-%d-%d\n"\
                        , g_u8MyNodeId, pstruResReq->struReqInfo.struReq.u16DstId, pstruResReq->struReqInfo.struReq.u8Pri);                
                    bDelResReq = TRUE;
                }
            }
            else
            {
                if (pstruResReq->struReqInfo.struReq.u16ReqSlotNum > 0)
                {
                    bDelResReq = FALSE;
                }
                else
                {
                    bDelResReq = TRUE;
                }
            }

            if (bDelResReq)
            {               
                /* 表示需要删除资源的请求信息，放入Free链表 */
                pstruTempResReq = pstruResReq;

                pstruResReq = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next(pstruResReq);

                dtss_dllist_delet(pstruList, (DTSS_DLLIST_NODE_T *) pstruTempResReq);

                /* 放入Free链表 */
                RRM_ResExtFreeNodeInfo(&(pstruTempResReq->struReqInfo));
            }
            else
            {
                pstruResReq = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next(pstruResReq);
            }
        }
        else
        {
            pstruResReq = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next(pstruResReq);
        }
    }

    return;
}
/*******************************************************************************
* 函数名称:  
* 功    能: 
* 说    明:    
* 20250911          
*******************************************************************************/
u16 RRM_ResExtf32Slot2u16Slot(f32 f32SlotNum)
{
    u16 u16SlotNum = 0;

    if (f32SlotNum > C_WNC_F32_SLOT_NUM_MIN_VALUE)
    {
        if ((f32SlotNum - floor(f32SlotNum)) >= 0.5)
        {
            return ((u16) ceil(f32SlotNum));
        }
        else
        {
            u16SlotNum = (u16) floor(f32SlotNum);
            if (u16SlotNum == 0)
            {
                return 1;
            }
            else
            {
                return u16SlotNum;
            }
        }
    }
    else
    {
        return 0;
    }
}
/*******************************************************************************
* 函数名称:  RRM_ResExtGetSlotBulkByf32SlotNum
* 功    能: 根据f32SlotNum判断申请的资源块数 
* 说    明:                                          
*******************************************************************************/
u16 RRM_ResExtGetSlotBulkByf32SlotNum(f32 f32SlotNum)
{
    u16 u16SlotNum = 0;

    u16SlotNum = RRM_ResExtf32Slot2u16Slot(f32SlotNum);

    if (u16SlotNum % g_u8TsNumPerDpch == 0)
    {
        return u16SlotNum / g_u8TsNumPerDpch;
    }
    else
    {
        return (u16SlotNum / g_u8TsNumPerDpch + 1);
    }
}
/*******************************************************************************
* 函数名称:  RRM_ResExtDelNodeInList
* 功    能: 在链表中删除1个节点，放入Free链表，并指向下一个节点                                           
*******************************************************************************/
STRU_WNC_RRM_EXT_PROC_REQ_NODE *RRM_ResExtDelNodeInList(DTSS_DLLIST_T * pstruList,
                                                        STRU_WNC_RRM_EXT_PROC_REQ_NODE * pstruResReq)
{
    STRU_WNC_RRM_EXT_PROC_REQ_NODE *pstruTempResReq;

    pstruTempResReq = pstruResReq;

    pstruResReq = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next(pstruResReq);

    dtss_dllist_delet(pstruList, (DTSS_DLLIST_NODE_T *) pstruTempResReq);

    /* 放入Free链表 */
    RRM_ResExtFreeNodeInfo(&(pstruTempResReq->struReqInfo));

    return pstruResReq;
}
/*******************************************************************************
* 函数名称:  RRM_ResExtTurnf32Slot2u16Slot
* 功    能: 链表中的f32时隙转换为u16的时隙，并删除没有资源申请请求且目前没有时隙的资源请求
            前提:调用该函数前，已经查询过目前的时隙数 
* 说    明: 
* 20250911          保留                                            
*******************************************************************************/
void RRM_ResExtTurnf32Slot2u16Slot(DTSS_DLLIST_T * pstruList)
{
    STRU_WNC_RRM_EXT_PROC_REQ_NODE *pstruResReq = C_SYS_NULL, *pstruTempResReq = C_SYS_NULL;

    pstruResReq = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_head(pstruList);
    while (pstruResReq != C_SYS_NULL)
    {
        /* 将f32转换为u16的时隙数，如果原来已经处理过，此处不应再处理，因为处理后通常会将f32TempSlotNum初始化 */
        pstruResReq->struReqInfo.struReq.u16ReqSlotNum =
            RRM_ResExtf32Slot2u16Slot(pstruResReq->struReqInfo.f32TempSlotNum);

        //if(pstruResReq->struReqInfo.struReq.u16ReqSlotNum >= g_u8TsNumPerDpch*g_struRrmDpchList.u16ResNum)
        if(pstruResReq->struReqInfo.struReq.u16ReqSlotNum >= C_WNC_NORMAL_REQ_SLOT_MAX_NUM)
        {
            pstruResReq->struReqInfo.struReq.u16ReqSlotNum = C_WNC_NORMAL_REQ_SLOT_MAX_NUM;  
        }   
		
        pstruResReq->struReqInfo.f32TempSlotNum = 0.0;
       

        if ((pstruResReq->struReqInfo.struReq.u16ReqSlotNum == 0) &&
            (pstruResReq->struReqInfo.struReq.u16ProcSlotNum == 0))
        {
            pstruTempResReq = pstruResReq;

            pstruResReq = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next(pstruResReq);

            dtss_dllist_delet(pstruList, (DTSS_DLLIST_NODE_T *) pstruTempResReq);

            /* 放入Free链表 */
            RRM_ResExtFreeNodeInfo(&(pstruTempResReq->struReqInfo));
        }
        else
        {
            pstruResReq = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next(pstruResReq);
        }
    }

    return;
}
/*******************************************************************************
* 函数名称:  RRM_ResExtListMerge2Tail
* 功    能: 将src list的所有节点按序放入dst list的尾部 
* 说    明: 
* 20250911     保留                                           
*******************************************************************************/
void RRM_ResExtListMerge2Tail(DTSS_DLLIST_T * pstruDstList, DTSS_DLLIST_T * pstruSrcList)
{
    if (dtss_dllist_head(pstruSrcList) == C_SYS_NULL)
    {
        /* 源链表是空，直接返回 */
        return;
    }
    else if (dtss_dllist_head(pstruDstList) == C_SYS_NULL)
    {
        /* 目的链表是空 */
        /* 将源链表的信息拷贝到目的链表中 */
        memcpy(pstruDstList, pstruSrcList, sizeof(DTSS_DLLIST_T));

        /* 初始化源链表 */
        dtss_dllist_head(pstruSrcList) = dtss_dllist_tail(pstruSrcList) = C_SYS_NULL;
        pstruSrcList->u32Count = 0;

        return;
    }
    else
    {
        /* 均不是空的 */
        /* 先更新首尾2个节点的链表指针 */
        pstruDstList->pstTail->pstNext = pstruSrcList->pstHead;
        pstruSrcList->pstHead->pstPrev = pstruDstList->pstTail;

        /* 更新dst链表的尾指针 */
        pstruDstList->pstTail = pstruSrcList->pstTail;
        /* 增加数量 */
        pstruDstList->u32Count += pstruSrcList->u32Count;

        /* 初始化源链表 */
        dtss_dllist_head(pstruSrcList) = dtss_dllist_tail(pstruSrcList) = C_SYS_NULL;
        pstruSrcList->u32Count = 0;

        return;
    }
}
/*******************************************************************************
* 函数名称:  RRM_ResExtProcBoIndMsg2ResReq
* 功    能: 将所有的BO转换为资源申请信息，按先后顺序依次申请
* 说    明:    保留
* 依次按照策略将BO转换为资源申请请求，单播，先查找路由 
*******************************************************************************/
void RRM_ResExtProcBoIndMsg2ResReq(STRU_WNU_BO_STAT * pstruBoStat, u8 u8SubnetFlag, DTSS_DLLIST_T * pstruList)
{
    SYS_BOOL bProcBo;
    u8 u8Tfi = 0;
    u16 u16NextHop = U16_INVALID;
    u32 u32I = 0;
    u16 u16DstId = 0;    
    STRU_WNC_LKMNG_RECORD_RT_INFO struRtInfo;
	
    memset(&struRtInfo, 0, sizeof(struRtInfo));

	if (C_SYS_NULL == pstruList)
	{
        return;
	}

    /*单播:1.下一跳填写单播目的地址*/
    for(u32I = 0; u32I < pstruBoStat->u32TrafficNum; u32I++)
    { 
        u16DstId = pstruBoStat->astDstTrafficStat[u32I].u16DstId;
        bProcBo = TRUE;

        /*如果是单播,先查找路由*/
        if(IS_UNICAST_ADDR(u16DstId))
        {
            struRtInfo.u8SubNetId = u8SubnetFlag;//默认0
            if (0 == pstruBoStat->astDstTrafficStat[u32I].u8Pri)
            {
                u8Tfi = g_u8PttSpeedLevel;
			}
			else
			{
                u8Tfi = g_u8SpeedLevel;
			}
			//struRtInfo.u16NextHopId = route_lookup((u8)u16DstId);
            //打桩模拟测试
            #if 1
            if (1 == u16DstId)
            {
                struRtInfo.u16NextHopId = 1;
				struRtInfo.u8Hops = 1;
				
			}
			else if (3 == u16DstId)
			{
                struRtInfo.u16NextHopId = 3;
				struRtInfo.u8Hops = 1;

			}
			else
			#endif
			
			//if (0xFF == struRtInfo.u16NextHopId)
			{
				/*没路由,不处理*/
				bProcBo = FALSE;
				continue;

			}
			u16NextHop = struRtInfo.u16NextHopId;


//            if (WNC_FindUniDstRoute(pstruBoStat->astDstTrafficStat[u32I].u16DstId, &struRtInfo))  //需要路由提供查询到目的节点的下一跳节点的函数
//            {
//                u16NextHop = struRtInfo.u16NextHopId;                                           
//                pstruBoStat->astDstTrafficStat[u32I].u16DstId = 0; /* 将dstid置为无效,避免再次处理 */
//
//            }
//            else
//            {
//                /*没路由,不处理*/
//                bProcBo = FALSE;
//				continue;
//            }
        }
        else if ((u16DstId == C_HL_NBR_BRDCST_ADDR)|| (u16DstId == C_HL_ALL_BRDCST_ADDR))
        {
            u16NextHop = C_HL_ALL_BRDCST_ADDR; /*邻居广播和全网广播,不用查路由*/
            if (0 == pstruBoStat->astDstTrafficStat[u32I].u8Pri)
            {
                u8Tfi = g_u8PttSpeedLevel;
			}
			else
			{
                u8Tfi = g_u8SpeedLevel;
			}

        }

        if(bProcBo)
        {
            /* 统一按照NextHop进行处理，将BO转换为资源请求，并放入队列 */
            if (RRM_ResExtTurnBo2ResReq(pstruBoStat->u16Interval, u16DstId, &(pstruBoStat->astDstTrafficStat[u32I]), u16NextHop, u8Tfi,pstruList) != C_SYS_OK)
            {
                /* 出错通常表示没有空闲节点 */
                //ALARM(ALARM_ID_WNC_RRM_EXT_PROC_BO_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                break;
            }
        }
    }
    
    
    /* 先查询现有时隙数，并删除目前没有时隙且f32SlotNum非常少的资源请求 */
    RRM_ResExtQuerySlotNum(pstruList, TRUE);

    /* 合并处理请求 */
    //RRM_ResExtMergeBoResReq(pstruList);

    /*在f32时隙数转换成u16时隙数前,对于业务量极小的NBR来讲,可以不用申请资源*/
    //RRM_ResExtExcludeNbrReq(pstruList);   

    /* 将f32的时隙数转换为u16的时隙数，并删除不申请资源，且目前没有时隙的资源请求 */
    RRM_ResExtTurnf32Slot2u16Slot(pstruList);


    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250905       Create 
*****************************************************************************/
void RRM_ResExtGetLocalAllocInfo(u16           *pu16Counter, STRU_RRM_ALLOC_INFO *pstruAllocInfo, DTSS_DLLIST_T *pstruList)
{
    u8 u8TempTsNumPerDpch = 4;
    STRU_WNC_RRM_EXT_PROC_REQ_NODE *pstruNode = C_SYS_NULL;

	if (C_SYS_NULL == pstruList)
	{
        return;
	}	

    *pu16Counter = 0;

    pstruNode = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_head(pstruList);
    while (pstruNode != C_SYS_NULL)
    {
        if(*pu16Counter < C_RRM_MAX_ALLOC_NUM)
        {
            pstruAllocInfo[*pu16Counter].u16DstId = pstruNode->struReqInfo.struReq.u16DstId;
            pstruAllocInfo[*pu16Counter].u8Pri = pstruNode->struReqInfo.struReq.u8Pri;
            pstruAllocInfo[*pu16Counter].u16TsNum = pstruNode->struReqInfo.struReq.u16ReqSlotNum;  
			pstruAllocInfo[*pu16Counter].u8SpeedLevel = pstruNode->struReqInfo.struReq.u8speedlevel;

            u8TempTsNumPerDpch = g_u8TsNumPerDpch;

            //pstruAllocInfo[*pu16Counter].u16DpchNum = ((pstruNode->struReqInfo.struReq.u16ReqSlotNum%u8TempTsNumPerDpch == 0)?(pstruNode->struReqInfo.struReq.u16ReqSlotNum/u8TempTsNumPerDpch):((pstruNode->struReqInfo.struReq.u16ReqSlotNum/u8TempTsNumPerDpch)+1));             
            pstruAllocInfo[*pu16Counter].u16DpchNum = 0; 
            *pu16Counter = (*pu16Counter)+1;        
        }
        else
        {     
            AOM_DebugInfo("RRM_ResExtGetLocalAllocInfo:Bo report node overflow selfid:%d,bonum:%d\n", g_u8MyNodeId, pstruList->u32Count);             
        }
        pstruNode = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next(pstruNode);
    }

    return;
}

/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250912        Create
*****************************************************************************/
void RRM_ResExtNeedSendResRequest(u16 u16Counter, STRU_RRM_ALLOC_INFO *pstruAllocInfo)
{
    u16 u16Loop = 0;
	
    if (0 == u16Counter)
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

	}
	else
    {
        g_struRrmReqInfo.u16Counter = u16Counter;
        memcpy(g_struRrmReqInfo.astruAllocInfo, pstruAllocInfo, u16Counter*sizeof(STRU_RRM_ALLOC_INFO));
    }
    g_u8RrmNeedSendSignal = TRUE;

    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250905        Create
*****************************************************************************/
void RRM_ResExtSortAllocInfoInc(u16 u16Counter, STRU_RRM_ALLOC_INFO *pstruAllocInfo)
{
    u16 u16CfgNum=0;
    u16 u16Index=0, u16SubIndex=0, u16Cnt=0;
    STRU_RRM_ALLOC_INFO struAllocInfo = {0};
    
    memset(&struAllocInfo, 0, sizeof(struAllocInfo));

    u16CfgNum = u16Counter;
	if (0 == u16Counter)
	{
        return;
	}

    for(u16Index=0; u16Index<u16CfgNum; u16Index++)
    {
        AOM_DebugInfo( "AllocInfo sort before:[%d]dstid:%d,tsnum:%d,pri:%d,speedlev:%d\n"\
            , u16Index, pstruAllocInfo[u16Index].u16DstId, pstruAllocInfo[u16Index].u16TsNum, pstruAllocInfo[u16Index].u8Pri, pstruAllocInfo[u16Index].u8SpeedLevel);        
    }
    
    for(u16Index = 0; u16Index < u16CfgNum - 1; u16Index++)
    {
        u16Cnt = u16Index;
        for (u16SubIndex = u16Index + 1; u16SubIndex < u16CfgNum; u16SubIndex++)
        {
            if (pstruAllocInfo[u16SubIndex].u16DstId < pstruAllocInfo[u16Index].u16DstId)
            {
                u16Cnt = u16SubIndex;
            }
			else if (pstruAllocInfo[u16SubIndex].u16DstId == pstruAllocInfo[u16Index].u16DstId)
			{
                if (pstruAllocInfo[u16SubIndex].u8Pri < pstruAllocInfo[u16Index].u8Pri)
                {
                    u16Cnt = u16SubIndex;
				}
			}
            if (u16Cnt != u16Index)
            {
                memcpy(&struAllocInfo, &pstruAllocInfo[u16Index], sizeof(struAllocInfo));
                memcpy(&pstruAllocInfo[u16Index], &pstruAllocInfo[u16Cnt], sizeof(struAllocInfo));
                memcpy(&pstruAllocInfo[u16Cnt], &struAllocInfo, sizeof(struAllocInfo));
            }
        }
    }

    for(u16Index=0; u16Index<u16CfgNum; u16Index++)
    {
        AOM_DebugInfo("AllocInfo sort after:[%d]dstid:%d,tsnum:%d,pri:%d,speedlev:%d\n"\
            , u16Index, pstruAllocInfo[u16Index].u16DstId, pstruAllocInfo[u16Index].u16TsNum, pstruAllocInfo[u16Index].u8Pri, pstruAllocInfo[u16Index].u8SpeedLevel);        
    }     
    
    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250910      Create  
*****************************************************************************/
void RRM_ResExtListChange2Zero(DTSS_DLLIST_T *pstruList)
{

	if (NULL == pstruList)
	{
        return;
	}
    
    dtss_dllist_head(pstruList) = NULL;
    dtss_dllist_tail(pstruList) = NULL;
    pstruList->u32Count = 0;

    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250909      Create  
*****************************************************************************/
void RRM_ResExtUpdateWaitingDelNode(u16 u16Counter, STRU_RRM_ALLOC_INFO *pstruAllocInfo)
{
    u16 u16Loop = 0, u16BlkNum = 0;
    u8  u8Pri = 0;
    u16 u16DstId = 0;
    WNC_RRM_PROC_RES_REQ_INFO struResReqInfo = {0};

    memset(&struResReqInfo, 0, sizeof(struResReqInfo));

    for(u16Loop = 0; u16Loop<u16Counter; u16Loop++)
    {
        struResReqInfo.u16DstId = pstruAllocInfo[u16Loop].u16DstId;
        struResReqInfo.u8Pri = pstruAllocInfo[u16Loop].u8Pri;

        RRM_GetSlotNum(&struResReqInfo, &(struResReqInfo.u16ProcSlotNum), &u16BlkNum, 0);         
 
        if((pstruAllocInfo[u16Loop].u16TsNum < struResReqInfo.u16ProcSlotNum) && ((struResReqInfo.u16ProcSlotNum-pstruAllocInfo[u16Loop].u16TsNum)>=C_WNC_NORMAL_MAX_SLOTNUM_PER_DPCH))
        {
            /*本次BO上报相对于已有资源来说,需要删除*/
            u8Pri = pstruAllocInfo[u16Loop].u8Pri;
            u16DstId = pstruAllocInfo[u16Loop].u16DstId;
            if(TRUE == g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u8bWaitingDel)
            {
                g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum++;
                if(g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum < g_u32BoDelayDelContinueNum)
                {

                    pstruAllocInfo[u16Loop].u16TsNum = struResReqInfo.u16ProcSlotNum;
                }
                else
                {
                    /*删除*/
                   AOM_DebugInfo("RRM_ResExtUpdateWaitingDelNode(0), delay del(now del), u16ContinueDelNum:%d, u16DstId:%d, u8Pri:%d, u16TsNum:%d, u16ProcSlotNum:%d, u16MyId:%d\n"\
                        , g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum, u16DstId, u8Pri, pstruAllocInfo[u16Loop].u16TsNum, struResReqInfo.u16ProcSlotNum, g_u8MyNodeId);                     
                    g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u8bWaitingDel = FALSE;
					g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum = 0;
                }
            }
            else
            {
                if(0 != g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum)
                {
                    AOM_DebugInfo("RRM_ResExtUpdateWaitingDelNode(1), delay del(now del), u16ContinueDelNum:%d, u16DstId:%d, u8Pri:%d, u16TsNum:%d, u16ProcSlotNum:%d, u16MyId:%d\n"\
                        , g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum, u16DstId, u8Pri, pstruAllocInfo[u16Loop].u16TsNum, struResReqInfo.u16ProcSlotNum, g_u8MyNodeId);                  
                }
                else
                {
                    g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u8bWaitingDel = TRUE;
                    g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum = 0;

                    AOM_DebugInfo("RRM_ResExtUpdateWaitingDelNode(2), delay del(start del), u16ContinueDelNum:%d, u16DstId:%d, u8Pri:%d, u16TsNum:%d, u16ProcSlotNum:%d, u16MyId:%d\n"\
                        , g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum, u16DstId, u8Pri, pstruAllocInfo[u16Loop].u16TsNum, struResReqInfo.u16ProcSlotNum, g_u8MyNodeId); 
	                
                    /*暂时先不删除*/

                    pstruAllocInfo[u16Loop].u16TsNum = struResReqInfo.u16ProcSlotNum;               
                } 
            }
        }
        else 
        {
            if(TRUE == g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u8bWaitingDel)
            {
                AOM_DebugInfo("RRM_ResExtUpdateWaitingDelNode(3), delay del(stop del), u16ContinueDelNum:%d, u16DstId:%d, u8Pri:%d, u16TsNum:%d, u16ProcSlotNum:%d, u16MyId:%d\n"\
                    , g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum, u16DstId, u8Pri, pstruAllocInfo[u16Loop].u16TsNum, struResReqInfo.u16ProcSlotNum, g_u8MyNodeId);             
            }
            g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u8bWaitingDel = FALSE;
            g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum = 0;  
        }
    }

    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250905      Create  
*****************************************************************************/
void RRM_ResExtCheckIfDelReqInfo(u16 *pu16Counter, STRU_RRM_ALLOC_INFO *pstruAllocInfo)
{
    /*查看g_struRrmReqInfoConfirm中已确定资源信息*/
    u16  u16Counter = 0;
    u16  u16Loop = 0, u16Loop1 = 0;
    u16  u16DstId = 0;
    u8   u8Pri = 0;
    STRU_RRM_ALLOC_INFO *pstruConfirmInfo = C_SYS_NULL;

    u16Counter = *pu16Counter;

    for(u16Loop=0; u16Loop<g_struRrmReqInfoConfirm.u16Counter; u16Loop++)
    {
        pstruConfirmInfo = &g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop];
        u16DstId = pstruConfirmInfo->u16DstId;
        u8Pri = pstruConfirmInfo->u8Pri;

        /*对本地确认信息查找不到本次申请记录的信息进行更新*/
        for(u16Loop1 = 0; u16Loop1<*pu16Counter; u16Loop1++)
        {
            if((pstruAllocInfo[u16Loop1].u16DstId == u16DstId) && (pstruAllocInfo[u16Loop1].u8Pri== u8Pri))
            {
                break;
            }
        }

        if(u16Loop1 < *pu16Counter)
        {
            continue;
        }
        
        if(u16DstId > C_HL_ALL_BRDCST_ADDR)
        {
            AOM_DebugInfo("RRM_ResExtCheckIfDelReqInfo(), delay del(waiting del) para err, u16SrcId:%d, u16DstId:%d, u8Pri:%d,u16ProcDpchNum:%d, u16ProcTsNum:%d, u16MyId:%d\n"\
                , g_u8MyNodeId, u16DstId, u8Pri, pstruConfirmInfo->u16DpchNum, pstruConfirmInfo->u16TsNum, g_u8MyNodeId);  
            continue;      
        }
		/*优先级0为PTT话音业务，不延时删除，立即请求删除*/
		if (0 == u8Pri)
		{
			pstruAllocInfo[u16Counter].u16TsNum = 0;
			pstruAllocInfo[u16Counter].u8Pri = pstruConfirmInfo->u8Pri;
			pstruAllocInfo[u16Counter].u16DstId = pstruConfirmInfo->u16DstId;  
			pstruAllocInfo[u16Counter].u8SpeedLevel = pstruConfirmInfo->u8SpeedLevel;
			u16Counter++;	
			continue;

		}

        if(TRUE == g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u8bWaitingDel)
        {
            g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum++;
            if(g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum < g_u32BoDelayDelContinueNum)
            {
                pstruAllocInfo[u16Counter].u16TsNum = pstruConfirmInfo->u16TsNum;
                pstruAllocInfo[u16Counter].u8Pri = pstruConfirmInfo->u8Pri;
                pstruAllocInfo[u16Counter].u16DstId = pstruConfirmInfo->u16DstId;  
				pstruAllocInfo[u16Counter].u8SpeedLevel = pstruConfirmInfo->u8SpeedLevel;
                u16Counter++;
            }
            else
            {
                /*删除*/
                AOM_DebugInfo("RRM_ResExtCheckIfDelReqInfo(0), delay del(now del, send req signal), u16ContinueDelNum:%d, u16DstId:%d, u8Pri:%d,u16ProcDpchNum:%d, u16ProcTsNum:%d,u16MyId:%d\n"\
                    , g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum, u16DstId, u8Pri, pstruConfirmInfo->u16DpchNum, pstruConfirmInfo->u16TsNum, g_u8MyNodeId);                     

                g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u8bWaitingDel = FALSE;
				g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum = 0;
                pstruAllocInfo[u16Counter].u16TsNum = 0;
                pstruAllocInfo[u16Counter].u8Pri = pstruConfirmInfo->u8Pri;
                pstruAllocInfo[u16Counter].u16DstId = pstruConfirmInfo->u16DstId;  
				pstruAllocInfo[u16Counter].u8SpeedLevel = pstruConfirmInfo->u8SpeedLevel;
                u16Counter++;				
            }
        }
        else
        {
            if(0 != g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum)
            {
                AOM_DebugInfo("RRM_ResExtCheckIfDelReqInfo(1), delay del(now del, send req signal), u16ContinueDelNum:%d, u16DstId:%d, u8Pri:%d,u16ProcDpchNum:%d, u16ProcTsNum:%d, u16MyId:%d\n"\
                    , g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum, u16DstId, u8Pri, pstruConfirmInfo->u16DpchNum, pstruConfirmInfo->u16TsNum, g_u8MyNodeId);                  
            }
            else
            {
                g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u8bWaitingDel = TRUE;
                g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum = 0;

                AOM_DebugInfo("RRM_ResExtCheckIfDelReqInfo(2), delay del(start del), u16ContinueDelNum:%d, u16DstId:%d, u8Pri:%d, u16ProcDpchNum:%d, u16ProcTsNum:%d, u16MyId:%d\n"\
                    , g_aastruResReqWaitingDelNode[u16DstId][u8Pri].u16ContinueDelNum, u16DstId, u8Pri, pstruConfirmInfo->u16DpchNum, pstruConfirmInfo->u16TsNum, g_u8MyNodeId); 
                
                /*暂时先不删除*/
                pstruAllocInfo[u16Counter].u16TsNum = pstruConfirmInfo->u16TsNum;
                pstruAllocInfo[u16Counter].u8Pri = pstruConfirmInfo->u8Pri;
                pstruAllocInfo[u16Counter].u16DstId = pstruConfirmInfo->u16DstId;    
				pstruAllocInfo[u16Counter].u8SpeedLevel = pstruConfirmInfo->u8SpeedLevel; 
                u16Counter++;                 
            }           
 
        }
    }

    *pu16Counter = u16Counter;

    return;
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250905     Create  
*****************************************************************************/
void RRM_ResExtAddListNode2FreeList(DTSS_DLLIST_T *pstruList)
{
    STRU_WNC_RRM_EXT_PROC_REQ_NODE *pstruResReq = C_SYS_NULL, *pstruResReqTemp = C_SYS_NULL;
    
    pstruResReq = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_head(pstruList);
    while (pstruResReq != C_SYS_NULL)
    {
        pstruResReqTemp = pstruResReq;

        /* 取下一个节点继续处理 */
        pstruResReq = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next(pstruResReq);

        /*将pstruResReqTemp回收*/
        dtss_dllist_delet(pstruList, (DTSS_DLLIST_NODE_T *) pstruResReqTemp);
        RRM_ResExtFreeNodeInfo(&(pstruResReqTemp->struReqInfo));          
    }    

    return;   
}
/****************************************************************************
* 功    能: 
* 修改历史：
* 001   20250905      Create  
*****************************************************************************/
void RRM_ResExtUpdateSendSignalFlagBo(STRU_WNU_BO_STAT struBoInd, u8 u8SubNetFlag)
{
    u16  u16Loop = 0;
    u16  u16Counter = 0;
    u16  u16DstId=0, u16TsNum=0, u16DpchNum=0;
    u8   u8Pri=0;
	u8   u8speedlev = 0;
	u8   u8NtrId = U8_INVALID;
    STRU_RRM_ALLOC_INFO astruAllocInfo[C_RRM_MAX_ALLOC_NUM] = {0}; //需要按目的ID从小到大排序   
    DTSS_DLLIST_T *pstruList = NULL;  
     
    /*预先计算BO中业务对应的资源数量,是否和已发送请求信令中一致.不一致需要新发送一次申请信令*/
    pstruList = g_struWncRrmExtProcGlobalPara.pstruTempBoReqList;
    /*初始化链表*/
    if(pstruList->u32Count > 0)
    {
        AOM_DebugInfo("RRM_ResExtUpdateSendSignalFlagBo() check err, pstruList->u32Count:%d, selfid:%d\n", pstruList->u32Count, g_u8MyNodeId);         
    }
	
    RRM_ResExtListChange2Zero(pstruList);
	
    RRM_ResExtProcBoIndMsg2ResReq(&(g_struWncRrmExtProcGlobalPara.struBoInfo.struBoInd), u8SubNetFlag, pstruList); 

    /*tempbusybo链表中是待删除节点+待申请节点,busybo链表中是不申请不删除节点*/
    /*mod:tempbusybo链表中是本次BO转换来的所有资源申请信息,如果bo没有上报,tempbusybo中没有相应节点信息(ntr决定是否删除)
     busybo中存储确认过的当前资源表中的有效节点信息->直接存到g_struRrmReqInfoConfirm中吧,ext的busybo此处未用到*/
   
    /*将tempbusybo中所有节点转换成本地结构,确定是否需要发送申请信令*/
    RRM_ResExtGetLocalAllocInfo(&u16Counter, astruAllocInfo, pstruList);

    {
        for(u16Loop=0; u16Loop<u16Counter; u16Loop++)
        {
            AOM_DebugInfo("Rcv BO, cal result, u16Loop:%d, u16DstId:%d, pri:%d, speedlev:%d, dpchnum:%d, tsnum:%d, selfid:%d\n"\
                , u16Loop, astruAllocInfo[u16Loop].u16DstId, astruAllocInfo[u16Loop].u8Pri,astruAllocInfo[u16Loop].u8SpeedLevel, astruAllocInfo[u16Loop].u16DpchNum, astruAllocInfo[u16Loop].u16TsNum, g_u8MyNodeId);     
        }
    }    

    /*pstruTempBoReqList使用后需要立即将节点放入空闲链表中*/
    RRM_ResExtAddListNode2FreeList(pstruList);
    
    /*将astruAllocInfo[]中的信息按照目的ID从小到大排序*/
    AOM_DebugInfo( "request resinfo sort\n");        
    RRM_ResExtSortAllocInfoInc(u16Counter, astruAllocInfo);
#if 1
    WNC_GetNtrNodeInfo(&u8NtrId);
    if(u8NtrId == g_u8MyNodeId)//簇首节点单独处理
    {
        RRM_NtrProcBoInfo(u16Counter, astruAllocInfo);
        return;
    }     
#endif
    /*根据BO信息,更新g_aastruResReqWaitingDelNode*/
    RRM_ResExtUpdateWaitingDelNode(u16Counter, astruAllocInfo); 
    /*对本地资源确认信息在本次申请信息里是否可以查找到，如果查找不到，则需要删除资源*/
    RRM_ResExtCheckIfDelReqInfo(&u16Counter, astruAllocInfo);  
	
    AOM_DebugInfo( "Confirm resinfo sort\n"); 
    RRM_ResExtSortAllocInfoInc(g_struRrmReqInfoConfirm.u16Counter, g_struRrmReqInfoConfirm.astruAllocInfo);
  
   
    if(u16Counter != g_struRrmReqInfoConfirm.u16Counter)//本次请求的BO和已当前资源表中信息比较,一致无需发送请求信令；不一致需发送一次请求信令
    {
        RRM_ResExtNeedSendResRequest(u16Counter, astruAllocInfo);
        return;     
    }

    for(u16Loop=0; u16Loop<u16Counter; u16Loop++)
    {
        u8Pri = g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop].u8Pri;
        u16DstId = g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop].u16DstId;
        u16DpchNum = g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop].u16DpchNum;
        u16TsNum = g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop].u16TsNum;
		u8speedlev = g_struRrmReqInfoConfirm.astruAllocInfo[u16Loop].u8SpeedLevel;

        if((u16DstId != astruAllocInfo[u16Loop].u16DstId) ||(u8Pri != astruAllocInfo[u16Loop].u8Pri)||(u8speedlev != astruAllocInfo[u16Loop].u8SpeedLevel)|| (u16TsNum < astruAllocInfo[u16Loop].u16TsNum) \
            || ((u16TsNum > astruAllocInfo[u16Loop].u16TsNum) && ((u16TsNum-astruAllocInfo[u16Loop].u16TsNum)>=C_WNC_NORMAL_MAX_SLOTNUM_PER_DPCH)))           
        {
            RRM_ResExtNeedSendResRequest(u16Counter, astruAllocInfo);
            break;
        }
    }

    if(u16Loop == u16Counter)
    {
        g_struRrmReqInfo.u16Counter = u16Counter;
        memcpy(g_struRrmReqInfo.astruAllocInfo, astruAllocInfo, u16Counter*sizeof(STRU_RRM_ALLOC_INFO));    
    }
        
    return;
}

/*******************分布式资源分配函数*********************/
/****************************************************************************
* 功    能:     判断本节点是否是网关节点 
* 修改历史： 
*****************************************************************************/
SYS_BOOL RRM_bIsGatewayNode(void)
{

    return TRUE;


}

/*******************************************************************************
* 函数名称:  RRM_ResExtSendResNtfGetResReqNode
* 功    能: 获取资源请求节点，包括BO、ptt业务等
* 函数类型: WNC_RRM_PROC_RES_REQ_INFO *  
* 参    数: 
* 参数名称                类型              输入/输出              描述
* 函数返回: 
* 说    明:                                           
*******************************************************************************/
WNC_RRM_PROC_RES_REQ_INFO *RRM_ResExtSendResNtfGetResReqNode(u8 u8SubNetFlag, STRU_WNC_RRM_EXT_PROC_REQ_NODE ** pstruOutNode)
{
    STRU_WNC_RRM_EXT_PROC_REQ_NODE *pstruResPttReq = C_SYS_NULL, *pstruResLinkReq = C_SYS_NULL, *pstruResBoReq = \
                                    C_SYS_NULL, *pstruTempResReq = C_SYS_NULL;
    DTSS_DLLIST_T *pstruResLinkList = C_SYS_NULL, *pstruResPttList = C_SYS_NULL;
    static SYS_BOOL bProcBoNode = FALSE;/*该节点是否处理过*/
    DTSS_DLLIST_T * pstruList = C_SYS_NULL;
    SYS_BOOL bProcBoMessage = FALSE; //add for message
    u8 u8SubNetFlagTemp=0;
    u16 u16ReqDpchNum=0, u16ProcDpchNum=0;

    
    /*-------------------------------处理非建链业务-------------------------------------------*/
    /* 第一次调用时处理BO指示 */
    if(RRM_bIsGatewayNode())
    {
        pstruList = g_struWncRrmExtProcGlobalPara.pstruBusyBoReqList;
    }

    if(u8SubNetFlag == 0)
    {
        bProcBoMessage = FALSE;
        /* 处理上一次一级子网上的bo指示 */
        if(g_struWncRrmExtProcGlobalPara.struBoInfo.bBoValid)
        {           
            RRM_ResExtProcBoIndMsg2ResReq(&(g_struWncRrmExtProcGlobalPara.struBoInfo.struBoInd), u8SubNetFlag, pstruList);
                                 
            g_struWncRrmExtProcGlobalPara.struBoInfo.bBoValid = FALSE;

            bProcBoNode = TRUE;   

            bProcBoMessage = TRUE; 
        } 
    }
   
    
    if (TRUE == bProcBoNode)
    {
        /* 再选择BO的临时链表的资源请求 */
        pstruResBoReq =
            (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_head(g_struWncRrmExtProcGlobalPara.pstruTempBoReqList);
    }
    else
    {
        pstruResBoReq = C_SYS_NULL;
    }

    while (pstruResBoReq != C_SYS_NULL)
    {
        u8SubNetFlagTemp = pstruResBoReq->struReqInfo.struReq.u8SubNetFlag;
        if(pstruResBoReq->struReqInfo.struReq.u16ReqSlotNum%g_u8TsNumPerDpch==0)
        {
            u16ReqDpchNum = pstruResBoReq->struReqInfo.struReq.u16ReqSlotNum/g_u8TsNumPerDpch;
        }
        else
        {
            u16ReqDpchNum = ((pstruResBoReq->struReqInfo.struReq.u16ReqSlotNum/g_u8TsNumPerDpch)+1);
        }
        if(pstruResBoReq->struReqInfo.struReq.u16ProcSlotNum%g_u8TsNumPerDpch==0)
        {
            u16ProcDpchNum = pstruResBoReq->struReqInfo.struReq.u16ProcSlotNum/g_u8TsNumPerDpch;
        }
        else
        {
            u16ProcDpchNum = ((pstruResBoReq->struReqInfo.struReq.u16ProcSlotNum/g_u8TsNumPerDpch)+1);
        }


        AOM_DebugInfo("dstid:%d,Test Delay del, u16ReqSlotNum:%d, u16ReqDpchNum:%d, u16ProcSlotNum:%d, u16ProcDpchNum:%d\n"\
            , pstruResBoReq->struReqInfo.struReq.u16DstId, pstruResBoReq->struReqInfo.struReq.u16ReqSlotNum, u16ReqDpchNum, pstruResBoReq->struReqInfo.struReq.u16ProcSlotNum, u16ProcDpchNum); 

        
        /* 如果小于，说明该请求不可能申请资源，优先处理 */
        if (pstruResBoReq->struReqInfo.struReq.u16ReqSlotNum < pstruResBoReq->struReqInfo.struReq.u16ProcSlotNum)
        {
            if(u16ReqDpchNum < u16ProcDpchNum)//真正需要删除一个资源块
            {
     	        if (TRUE != pstruResBoReq->struReqInfo.bDelWait)
                {

                   /*第一次出现需要删除 */
                   pstruResBoReq->struReqInfo.bDelWait = TRUE;
                   pstruResBoReq->struReqInfo.u32DelWaitTimer = C_RRM_EXT_DELAY_DEL_TIMER_301 * C_HL_MAX_SLOT_NUM;
 
                }
                else
                {
                    if (0 == pstruResBoReq->struReqInfo.u32DelWaitTimer)  /*连续C_RRM_EXT_DELAY_DEL_TIMER_301帧都是需要删除指示 */
                    {
                        /* 优先处理BO 将建链业务不处理*/
                        pstruResBoReq->struReqInfo.bDelWait = FALSE;
                        pstruResLinkReq = C_SYS_NULL;

                        break;
                    }
                    else
                    {
 
                        AOM_DebugInfo("Preparing del, dstid:%d,DelWaitTimer301=%d, ReqSlotNum(%d)<u16ProcSlotNum(%d)\n"\
                                , pstruResBoReq->struReqInfo.struReq.u16DstId, pstruResBoReq->struReqInfo.u32DelWaitTimer, pstruResBoReq->struReqInfo.struReq.u16ReqSlotNum, pstruResBoReq->struReqInfo.struReq.u16ProcSlotNum);                  
                    }
                }               
            }
            else//不是真正删除资源块,如果有延迟删除变量，要清掉重新来的
            {
                if (TRUE == pstruResBoReq->struReqInfo.bDelWait)
                {
                    pstruResBoReq->struReqInfo.bDelWait = FALSE;
                    pstruResBoReq->struReqInfo.u32DelWaitTimer = 0;

                }          
            }

            /*暂时不交RRM处理 */
            pstruTempResReq = pstruResBoReq;

            pstruResBoReq = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next(pstruResBoReq);

            dtss_dllist_delet(g_struWncRrmExtProcGlobalPara.pstruTempBoReqList, (DTSS_DLLIST_NODE_T *) pstruTempResReq);

            /* 将资源相同的节点放入busy bo链表 */
            RRM_ResExtInsertNode2BusyList(&(pstruTempResReq->struReqInfo), pstruList);

        }
        /* 资源相同，不交由RRM处理 . 按目前的处理 该分支应该走不到,在RRM_ResExtProcBoIndMsg2ResReq()中已经处理过 */
        else if (pstruResBoReq->struReqInfo.struReq.u16ReqSlotNum == pstruResBoReq->struReqInfo.struReq.u16ProcSlotNum)
        {
            if (TRUE == pstruResBoReq->struReqInfo.bDelWait)
            {
                pstruResBoReq->struReqInfo.bDelWait = FALSE;
                pstruResBoReq->struReqInfo.u32DelWaitTimer = 0;
  
                AOM_DebugInfo("dstid:%d, NOT del, Check info-1, u16ReqSlotNum(%d)==u16ProcSlotNum(%d)\n"\
                    ,pstruResBoReq->struReqInfo.struReq.u16DstId, pstruResBoReq->struReqInfo.struReq.u16ReqSlotNum, pstruResBoReq->struReqInfo.struReq.u16ProcSlotNum);                  
            }
            else
            {
  
                AOM_DebugInfo("dstid:%d, NOT del, Check info-2, u16ReqSlotNum(%d)==u16ProcSlotNum(%d)\n"\
                    ,pstruResBoReq->struReqInfo.struReq.u16DstId, pstruResBoReq->struReqInfo.struReq.u16ReqSlotNum, pstruResBoReq->struReqInfo.struReq.u16ProcSlotNum);                
            }

            pstruTempResReq = pstruResBoReq;

            pstruResBoReq = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) dtss_dllist_next(pstruResBoReq);

            dtss_dllist_delet(g_struWncRrmExtProcGlobalPara.pstruTempBoReqList, (DTSS_DLLIST_NODE_T *) pstruTempResReq);

            /* 将资源相同的节点放入busy bo链表 */
            RRM_ResExtInsertNode2BusyList(&(pstruTempResReq->struReqInfo),pstruList);
        }
        else
        {
            if (TRUE == pstruResBoReq->struReqInfo.bDelWait)
            {
                pstruResBoReq->struReqInfo.bDelWait = FALSE;
                pstruResBoReq->struReqInfo.u32DelWaitTimer = 0;
  
                AOM_DebugInfo("dstid:%d, NOT del-1, u16ReqSlotNum(%d)>u16ProcSlotNum(%d)\n"\
                    ,pstruResBoReq->struReqInfo.struReq.u16DstId, pstruResBoReq->struReqInfo.struReq.u16ReqSlotNum, pstruResBoReq->struReqInfo.struReq.u16ProcSlotNum);                   
                
            }
            else
            {
  
                AOM_DebugInfo("dstid:%d, NOT del-2, u16ReqSlotNum(%d)>u16ProcSlotNum(%d)\n"\
                    ,pstruResBoReq->struReqInfo.struReq.u16DstId, pstruResBoReq->struReqInfo.struReq.u16ReqSlotNum, pstruResBoReq->struReqInfo.struReq.u16ProcSlotNum);              
            }

            /* 该bo可能会申请资源，与建链业务的节点比较优先级 */
            if (pstruResLinkReq == C_SYS_NULL)
            {
                /* 只有bo可以处理 */
                break;
            }
            

        }
    }


    /* 处理非建链业务 :处理过之后,相当于把预申请或删除的节点从本地的忙BO链表中删除了,
     * 目前忙BO链表中只有请求个数和已有时隙相同的节点、已经等待删除的节点
    */
    if (pstruResBoReq != C_SYS_NULL)
    {
        /* 删除该节点，返回资源请求 */
        dtss_dllist_delet(g_struWncRrmExtProcGlobalPara.pstruTempBoReqList, (DTSS_DLLIST_NODE_T *) pstruResBoReq);

        *pstruOutNode = (STRU_WNC_RRM_EXT_PROC_REQ_NODE *) pstruResBoReq;
        #if 0
        /* 屏蔽死循环:参数异常*/
        if(TRUE != RRM_ResExtProcReqParaCheck(pstruResBoReq->struReqInfo.struReq))
        {
            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d.RRM_ResExtProcReqParaCheck()==False, u8SubNetFlag:%d, BO\n",_FILE_, __LINE__, u8SubNetFlag);         
            
            pstruResBoReq->struReqInfo.struReq.u8ServType = ENUM_HL_RRM_SERV_TYPE_DATA;                    
          
            pstruResBoReq->struReqInfo.struReq.u8SubNetFlag = u8SubNetFlag;
            pstruResBoReq->struReqInfo.struReq.bLink = FALSE;            

            RRM_ResExtProcResResult(&pstruResBoReq->struReqInfo.struReq, C_SYS_ERR, *pstruOutNode);
        }
        else
		#endif
        {
            return &(pstruResBoReq->struReqInfo.struReq);
        }
        
    }

    /* 没有资源请求，返回空 */
    bProcBoNode = FALSE;
    return C_SYS_NULL;
}
/*******************************************************************************
* 函数名称:  RRM_ResExtProcResResult
* 功    能: 处理资源请求结果，与RRM_ResExtSendResNtfGetResReqNode对应，
             包括BO、PTT业务请求等
* 函数类型: void  
* 参    数: 
* 参数名称                类型              输入/输出              描述
* 函数返回:                                             
*******************************************************************************/
void RRM_ResExtProcResResult(WNC_RRM_PROC_RES_REQ_INFO * pstruReqInfo, s32 s32Result,
                             STRU_WNC_RRM_EXT_PROC_REQ_NODE * pstruInNode)
{
    u16 u16BlkNum = 0;
    SYS_BOOL bNeedFreeNode = FALSE; /*处理对应节点的处理结果 默认该节点不回收*/
    DTSS_DLLIST_T * pstruList = C_SYS_NULL, *pstruLinkList = C_SYS_NULL, *pstruPttList = C_SYS_NULL;

       
    /*处理非建链业务 */
    if (pstruReqInfo->u8ServType == (u8) ENUM_HL_RRM_SERV_TYPE_DATA)
    {
        if (pstruInNode == C_SYS_NULL)
        {
            
            return;
        }

        pstruList = g_struWncRrmExtProcGlobalPara.pstruBusyBoReqList;
       
        /* 如果是BO业务 */
        /* 不管成功或失败，均查询目前剩余的时隙 */
        RRM_GetSlotNum(pstruReqInfo, &(pstruReqInfo->u16ProcSlotNum), &u16BlkNum,0);
        if (pstruReqInfo->u16ProcSlotNum == 0)
        {
            /* 说明处理后没有资源，删除该类节点 */
            /* 回收该节点信息 */
            RRM_ResExtFreeNodeInfo(&(pstruInNode->struReqInfo));
        }
        else
        {
            /* 目前还有资源，放入busy bo队列 */
            pstruReqInfo->u16ReqSlotNum = 0;

            /* 应该不需要做重复检查 */
            RRM_ResExtInsertNode2BusyList(&(pstruInNode->struReqInfo),
                                          pstruList);
        }
    }
    #if 0
    /*处理ptt业务*/
    else if (pstruReqInfo->u8ServType == (u8) ENUM_HL_RRM_SERV_TYPE_PTT)
    {
        /*参数检查 */
        if (pstruInNode == C_SYS_NULL)
        {
            return;
        }
        /*是否回收 */
        if (s32Result == C_SYS_OK)
        {
            bNeedFreeNode = TRUE;   /*成功则立即回收 */
        }
        else
        {
            bNeedFreeNode = TRUE;   /*不成功但超时也回收 */
        }

        /*回响应 */
        if (TRUE == bNeedFreeNode)  /*需要节点回收时回响应 */
        {
            pstruPttList = g_struWncRrmExtProcGlobalPara.pstruBusyPttReqList;

            if (pstruInNode->struReqInfo.pFuncPtr != C_SYS_NULL)
            {
                pstruInNode->struReqInfo.pFuncPtr(pstruReqInfo, s32Result);
            }

            /* 在ptt业务的链表中删除该节点 */
            dtss_dllist_delet(pstruPttList, (DTSS_DLLIST_NODE_T *) pstruInNode);
            RRM_ResExtFreeNodeInfo(&(pstruInNode->struReqInfo));

        }
        else
        {
            /*不回响应 */
            /*不回收节点,节点仍处理busyptt链表中,等待下次ptt处理 */
        }
    }
    #endif
    return;
}
/*******************************************************************************
* 函数名称:  RRM_NtrUpdateReqInfoDelAllSelfRes
* 功    能: NTR节点的BO的业务数量为0时需要删除所有自己的资源
* 函数类型: void  
* 参    数: 
* 参数名称                类型              输入/输出              描述
* 函数返回:                                             
*******************************************************************************/							 
void RRM_NtrUpdateReqInfoDelAllSelfRes()
{
	 STRU_RRM_NTR_DATA_NODE *pstruNode = C_SYS_NULL;
	 STRU_RRM_NTR_DATA_NODE_INFO *pstruNtrDataInfo = C_SYS_NULL;
	 u16 u16Loop = 0;
	 DTSS_DLLIST_T *pstruList = C_SYS_NULL;
	 
	 pstruList = g_struWncRrmNtrDataGlobalPara.pstruBusyNtrDataList;

	 pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_head(pstruList);
	 while(pstruNode != C_SYS_NULL)
	 {	
		 pstruNtrDataInfo = &pstruNode->struNtrDataInfo;	
		 if(pstruNtrDataInfo->u8SrcId == g_u16RrmNodeId)
		 {
			 		
			 pstruNtrDataInfo->u16ReqDpchNum = 0;
			 pstruNtrDataInfo->u16ReqSlotNum = 0;
		 }
	 
		 pstruNode = (STRU_RRM_NTR_DATA_NODE *) dtss_dllist_next(pstruNode);	   
	 }


     

	 return;
}

/**************************** 源文件结束 *******************************/
