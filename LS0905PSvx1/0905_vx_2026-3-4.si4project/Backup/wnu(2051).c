/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: wnu.c
*
* 功能说明: (源文件的描述)
*
* 修改历史: 
* 编号    日期          修改人              内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/
#include "wnu.h"
#include "wnc_route.h"
#include "mac_com.h"
#include "wnc_rrm.h"


#define _FILE_        ("wnu.c")

//SEM_ID g_WNU_MutexSemTxSdu = 0;

u32 g_u32WNU_MicroSlotCnt = 0;/*2560个微时隙为1s，每隔1sSDU数据生存期减一*/
u32 g_u32WnuBufferNum = 0;
u8 g_u8slotdelay = 0;
u32 g_u32enterWnu = 0;
u8 g_u8WnuDataIndPre = 0;
u8 g_u8WnuDataInd = 0;
u8 g_u8splitnum = U8_INVALID;
u8 *g_pu8wnudata = NULL;
u16 g_u16WNU_DeleteSduFailNum = 0;
u32 g_u32WnuDeleteNum = 0;
u8 g_u8bufferindex = 0;
u8 g_u8SduPriindex = 0;
u8 g_u8SduDataindex = 0;

STRU_WNU_TX_SDU_LIST  g_WNU_SDU_List;                                         /*WNU收到来自上层的数据存入的缓存，或者中继的数据*/

STRU_WNU_SDU_DST   g_WNU_SingleBrdDstEntity[C_HL_MAX_NODE_NUM + 1];        /*根据目的地址的不同,优先级不同，建立SDU索引和单播实体，用于快速寻找数据SDU*/
STRU_WNU_SDU_PRI    g_WNU_WholeBrdPri[C_HL_PRI_MAX];                      /*根据优先级来存储全网广播数据SDU,建立链表*/


//extern u8 systype;
void WNU_SingleBrdEntityInitial(STRU_WNU_SDU_PRI *pstruWnuSduPri)
{
    pstruWnuSduPri->pstruNextDLNode = NULL;
    pstruWnuSduPri->struDLList.pstHead = NULL;
    pstruWnuSduPri->struDLList.pstTail = NULL;
    pstruWnuSduPri->struDLList.u32Count = 0;
    pstruWnuSduPri->u32ReleaseCounter = U32_INVALID;
    pstruWnuSduPri->u8Flag = WNU_DATA_INVALID;
    pstruWnuSduPri->u16DListNum = 0;
    pstruWnuSduPri->u16SequnceNo = 0;
    pstruWnuSduPri->pstruNextDLNode = NULL;
    pstruWnuSduPri->u16DstId = U16_INVALID;
    pstruWnuSduPri->u8Pri = U8_INVALID;
    pstruWnuSduPri->u16SrcId = U16_INVALID;
    return;
}
void WNU_ParameterPriInit(STRU_WNU_SDU_PRI *pstruWnuSduPriHead)
{
    STRU_WNU_SDU_PRI *pstruWnuSduPri = NULL;
    u8 u8PriIndex = 0;
    for(u8PriIndex = 0; u8PriIndex<C_HL_PRI_MAX;u8PriIndex++)
    {
        pstruWnuSduPri = &(pstruWnuSduPriHead[u8PriIndex]);
        WNU_SingleBrdEntityInitial(pstruWnuSduPri);
    }
    return;	
}

#if 0
/*******************************************************************************
* 函数名称: WNU_Main
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pvoidMsg      void *      输入         xxxxx
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void WNU_Main(void *pvoidMsg)
{
    STRU_MSG_HEADER *pMsgHead = NULL; /*消息头*/
	static u32 u32count = 0;
	u32count++;
    if (NULL == pvoidMsg)
    {
        return;
	}

    pMsgHead = (STRU_MSG_HEADER *)pvoidMsg;

    switch(pMsgHead->u16MsgType)
    {
        case O_DDWNU_MICRO_SLOT_IND:  
        {
            if (0 == u32count%100)
            {
                //Wnu_test_sendData();
			}
			if (0 == u32count%200)
			{
				Wnu_print_linklist();
			}
			WNU_ProcessMicroSlotInd();
            break;
		}
        case O_MCMWNU_IP_DATA_REQ:    
        {
            //WNU_IpDataReq((u8*)pvoidMsg);
            break;
		}		
        case O_MACWNU_DATA_IND:    
        {
            Wnu_ProcMacDataInd((u8*)pvoidMsg);
            break;
		}
		
        default:
        {
            
            break;
        }
    }

    return;
}
#endif
void WNU_ProcessMicroSlotInd()
{
	g_u32WNU_MicroSlotCnt++;
	if (g_u32WNU_MicroSlotCnt >= 2560)
	{
	    g_u32WNU_MicroSlotCnt = 0;
  		
        WNU_TxSduDataTimeOut(WNU_SINGLE_ADDR, &(g_WNU_SDU_List.struSingleBrdcstList));

	}


    return;
}

/*******************************************************************************
* 函数名称: Wnc_ProcNetCtrlFrame
*
* 功能说明: wnc处理网络控制帧
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230606    liujisheng      创建基础版本
*******************************************************************************/
s32 Wnu_ProcMacDataInd(u8 *pu8Data)
{
	STRU_MACWNU_DATA_IND   *pstruMacWnuDataInd = (STRU_MACWNU_DATA_IND *)pu8Data;
	STRU_ULRWNU_DATA_REQ struWnuWnuDataReq = {0};


	if (NULL == pu8Data)
	{
        return C_SYS_ERR;
	}
	if (C_MAX_IP_DATA_LEN < pstruMacWnuDataInd->u16DataLength)
	{
	    AOM_DebugInfo("Wnu_ProcMacDataInd:len[%d] beyond max\n",pstruMacWnuDataInd->u16DataLength);
        return C_SYS_ERR;
	}
    /*如果最终的目的节点ID等于本节点，则上报给上层，不再中继*/
	if (pstruMacWnuDataInd->u16DstId == g_u8MyNodeId)
	{
        //WNU_DistributeMessage(pstruMacWnuDataInd, pstruMacWnuDataInd->u16SourceId, pstruMacWnuDataInd->u16DstId,ENUM_DST_MODULE_MCM);
		
	}
	else
	{
	    struWnuWnuDataReq.enumDstMod = ENUM_DST_MODULE_WNU;
		struWnuWnuDataReq.u16SrcId = pstruMacWnuDataInd->u16SourceId;
	    struWnuWnuDataReq.u16DstId = pstruMacWnuDataInd->u16DstId;
	    struWnuWnuDataReq.u8Pri = 0;
		struWnuWnuDataReq.bRoute = TRUE;
        struWnuWnuDataReq.u16Len = pstruMacWnuDataInd->u16DataLength;
		memcpy(struWnuWnuDataReq.au8ServiceData,pstruMacWnuDataInd->au8ServiceData,pstruMacWnuDataInd->u16DataLength);
		/*最终的目的节点ID不是本节点，则中继数据*/
        WNU_ProcDataReq(struWnuWnuDataReq.u16SrcId,WNU_PDU_RELAY,(u8 *)&struWnuWnuDataReq,struWnuWnuDataReq.au8ServiceData);	
        
	}
		
	return C_SYS_OK;
}

#if 0
/*******************************************************************************
* 函数名称: WNU_DistributeMessage
*
* 功能说明: WNU根据u8DstMod分发消息
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230606    liujisheng      创建基础版本
*******************************************************************************/
SYS_STATUS WNU_DistributeMessage(STRU_MACWNU_DATA_IND         *pstruMacWnuDataInd,u16 u16SrcId,u16 u16DstId,u8 u8DstMod)
{
    u16 u16OpCode = U16_INVALID;
	u16 u16MsgLen = 0;
	s32 s32Ret = 0;
	STRU_WNUMCM_IP_DATA_IND  struWnuMcmIpDataInd; 
	
    switch (u8DstMod)
    {
        case ENUM_DST_MODULE_MCM:
        {
			struWnuMcmIpDataInd.struMsgHeader.u16MsgType = O_WNUMCM_IP_DATA_IND;
			struWnuMcmIpDataInd.struMsgHeader.u16MsgLength = pstruMacWnuDataInd->u16DataLength;
			SP_GetSfnTsn(&struWnuMcmIpDataInd.struMsgHeader.u16SuperFrameNum, &struWnuMcmIpDataInd.struMsgHeader.u16FrameNum, 
			    &struWnuMcmIpDataInd.struMsgHeader.u16TimeSlotNum);
			u16MsgLen = struWnuMcmIpDataInd.struMsgHeader.u16MsgLength + sizeof(STRU_MSG_HEADER);
			#if 0
            s32Ret = SP_Tx(C_MODULE_ID_WNL_WNU, C_MODULE_ID_AP_DATA, O_WNUMCM_IP_DATA_IND, &struWnuMcmIpDataInd, u16MsgLen, 0);
            if (C_SYS_OK != s32Ret)
			{
			    AOM_DebugInfo("WNU_DistributeMessage:sp_tx[C_MODULE_ID_AP_DATA] fail!\n");
                return C_SYS_ERR;
			}
			#endif
			AOM_DebugInfo("WNU_DistributeMessage:sp_tx[C_MODULE_ID_AP_DATA]\n");
            break;
        }
        default:
        {
            break;
        }
            
    }

          
    return C_SYS_OK;
}
#endif
/*******************************************************************************
* 函数名称: WNU_GetBufferNumAndDeleteOverFlowData
*
* 功能说明: WNU根据u8DstMod分发消息
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230606    liujisheng      创建基础版本
*******************************************************************************/
SYS_STATUS WNU_GetBufferNumAndDeleteOverFlowData(u8 u8addrType,u16 u16SrcId,STRU_ULRWNU_DATA_REQ *pstruUlWnudataReq, STRU_WNU_TX_SDU *pstruWnuTxSdu)
{
    u16 u16BufferNum = 0;
	u8 u8TempAddrType = U8_INVALID;
	u16 u16BufferMaxNoLink = 0;
   
    u16BufferNum = g_WNU_SDU_List.u16MaxBuffNum;

    u16BufferMaxNoLink = WNU_RCV_SDU_BUFFER_MAX_NUM;
    
    if(u16BufferNum > u16BufferMaxNoLink)
    {
        return C_SYS_ERR;
    }   

    return C_SYS_OK;
}

/*******************************************************************************
* 函数名称: WNU_AddSduDataAtribute
*
* 功能说明: WNU添加SDU数据包的属性信息
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230606    liujisheng      创建基础版本
*******************************************************************************/
void WNU_AddSduDataAtribute(u16 u16SrcId,u8 u8SduOrPdu,STRU_WNU_SDU_ATTRIBUTE *pstruSduAttribute,STRU_ULRWNU_DATA_REQ *pstruUlWnudataReq)
{
    u8 u8DstMod = (u8)(pstruUlWnudataReq->enumDstMod);
    u16 u16DstID = pstruUlWnudataReq->u16DstId;
    u8 u8TrafficType;   
    u8 u8Type;
	u8 u8SubNetFlag = U8_INVALID;


    pstruSduAttribute->bRoute = pstruUlWnudataReq->bRoute;
    pstruSduAttribute->u16SrcId = u16SrcId;	
    pstruSduAttribute->u16DstId = u16DstID;
    pstruSduAttribute->u16SduDataLength = pstruUlWnudataReq->u16Len;
    pstruSduAttribute->u8SduOrPdu = u8SduOrPdu;

    pstruSduAttribute->u8DstMod = u8DstMod;
    pstruSduAttribute->u8Pri = 0;
    pstruSduAttribute->u8DataFlag = 1;

    pstruSduAttribute->u8Ttl = 0;


	
    return;
}

/*******************************************************************************
* 函数名称: WNU_GetSduDelaytime
*
* 功能说明: WNU获取SDU数据包的最大延时丢弃的时间
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230606    liujisheng      创建基础版本
*******************************************************************************/
u32 WNU_GetSduDelaytime(STRU_WNU_SDU_ATTRIBUTE *pstruSduAttribute)
{
    u32 u32SduDataRelease = C_SDU_DATA_RELEASE_TIMER_LGTH;

    return u32SduDataRelease;
}

/*******************************************************************************
* 函数名称: WNU_AddList
* 功    能: 将结点加入到链表
* 修改历史：
* 20230606             liujisheng          创建基本函数   
*******************************************************************************/
void WNU_AddList(u16 *u16DListNum, DTSS_DLLIST_T * pstruDlList, DTSS_DLLIST_NODE_T* pstruNewNode)
{
    if(0 == *u16DListNum)
    {
        dtss_dllist_addtohead((DTSS_DLLIST_T *)pstruDlList, (DTSS_DLLIST_NODE_T*)pstruNewNode);
    }
    else
    {
        dtss_dllist_addtotail((DTSS_DLLIST_T *)pstruDlList, (DTSS_DLLIST_NODE_T*)pstruNewNode);
    }
    *u16DListNum = (u16)pstruDlList->u32Count;
    return;
}

/*******************************************************************************
* 函数名称: WNU_InsertListAccodingDstAndPri
*
* 功能说明: WNU根据目的地址和优先级插入链表中
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230606    liujisheng      创建基础版本
*******************************************************************************/
SYS_STATUS WNU_InsertListAccodingDstAndPri(u8 u8addrType,u16 u16SrcId,u16 u16DstID,u8 u8Pri,STRU_WNU_SDU_DATA *pstruWnuSdudata)
{
    u16 u16DstIdIndex;
    STRU_WNU_SDU_DST *pstruWnuSduDst = NULL;
    STRU_WNU_SDU_PRI  *pstruWnuSduPri = NULL;
    STRU_WNU_SDU_PRI_NODE *pstruWnuSduPriNode;
    u8 u8TempPri;

    u8TempPri = u8Pri;

    if(C_HL_PRI_MAX <= u8TempPri)
    {
        return C_SYS_ERR;
    }
    
    /*根据寻址类型，找到相应的实体链表*/
    switch(u8addrType)
    {           
        case WNU_ALL_ADDR:        /*全网广播按组播发送*/
        {
            /*数据根据优先级存储*/
            if(u16DstID != C_HL_ALL_BRDCST_ADDR)
            {                    
                return C_SYS_ERR;
            }   
			

                    
            pstruWnuSduPri = &(g_WNU_WholeBrdPri[u8TempPri]);
            //WNU_CreatGroupBrdEntity(u16SrcId,u16DstID, u8Pri,&( g_WNU_GroupEntity[u16DstIdIndex].struGroupEntity[u8TempPri]));        
            break;
        }
        case WNU_SINGLE_ADDR:         /*单播*/
        {
            if(u16DstID > C_HL_MAX_NODE_NUM)
            {
                AOM_DebugInfo("WNU_InsertListAccodingDstAndPri:destid[%d] beyond max!\n",u16DstID);
                return C_SYS_ERR;
            }
            pstruWnuSduDst = &(g_WNU_SingleBrdDstEntity[u16DstID]);
            pstruWnuSduPri = &(pstruWnuSduDst->struSameDstAndPri[u8TempPri]);
            pstruWnuSduDst->u8DstFlag = WNU_DATA_VALID;
            break;
        }
        case WNU_NBR_ADDR:        /*邻居广播,没有实体*/
        {
            break;
        }		
        case WNU_SINGLE_PRI_ADDR:         /*单播优先级*/
        {
            break;
        }       
  		
        default:
        {       
            return C_SYS_ERR;
        }
           
    }
    if(NULL == pstruWnuSduPri)
    {
        /*告警数据是空指针*/
        return C_SYS_ERR;
    }

	if (WNU_DATA_VALID != pstruWnuSduPri->u8Flag)
	{
	    /*更新数据sdu链表里的数据*/
	    pstruWnuSduPri->u8Flag = WNU_DATA_VALID;
	    pstruWnuSduPri->u16DstId = u16DstID;
	    pstruWnuSduPri->u16SrcId = u16SrcId;
	    pstruWnuSduPri->u32ReleaseCounter = C_SDU_DATA_RELEASE_TIMER_LGTH;
	    pstruWnuSduPri->u8Pri = u8Pri;
	    pstruWnuSduPri->u16SequnceNo = 0;
	}

    pstruWnuSduPriNode = (STRU_WNU_SDU_PRI_NODE *)malloc(sizeof(STRU_WNU_SDU_PRI_NODE));
    if(NULL == pstruWnuSduPriNode)
    {
        AOM_DebugInfo("WNU_InsertListAccodingDstAndPri:malloc[pstruWnuSduPriNode] fail\n");        
        return C_SYS_ERR;
    }

    /*本节点加入链表*/
    WNU_AddList(&(pstruWnuSduPri->u16DListNum),(DTSS_DLLIST_T *)&(pstruWnuSduPri->struDLList),(DTSS_DLLIST_NODE_T *)pstruWnuSduPriNode);
    pstruWnuSduPriNode->pstruWnuSduData = pstruWnuSdudata;

    return C_SYS_OK;
}



/*******************************************************************************
* 函数名称: WNU_ApplyBufferAndAddList
*
* 功能说明: WNU申请内存存储数据包并添加到链表中
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230606    liujisheng      创建基础版本
*******************************************************************************/
void WNU_ApplyBufferAndAddList(u16 u16SrcId,u8 u8SduOrPdu,u8 u8addrType, STRU_WNU_TX_SDU *pstruWnuTxSdu,STRU_ULRWNU_DATA_REQ *pstruUlWnudataReq,u8 *pu8buffer)
{
    u16 *pu16DlistNum = &pstruWnuTxSdu->u16DListNum;
    u8 *pu8data = NULL;
    u8  u8pri = pstruUlWnudataReq->u8Pri;
    STRU_WNU_SDU_DATA   *pstruWnuSdudata = NULL;
    u16 u16Len = pstruUlWnudataReq->u16Len;

    if ((0 == g_u8WnuDataIndPre)&&(1 == g_u8WnuDataInd))
    {
     g_u8slotdelay = 4;
    }
    //修改缓存区满后，按照部分业务删除旧数据，放入新数据
    if(C_SYS_ERR == WNU_GetBufferNumAndDeleteOverFlowData(u8addrType,u16SrcId,pstruUlWnudataReq,pstruWnuTxSdu))
    {
        return;
    }

    /*申请数据SDU的缓存*/
    pstruWnuSdudata = (STRU_WNU_SDU_DATA *)malloc(sizeof(STRU_WNU_SDU_DATA));
    if(NULL == pstruWnuSdudata)
    {
        AOM_DebugInfo("WNU_ApplyBufferAndAddList:malloc[pstruWnuSdudata] fail\n");       
        return;
    }
	memset((u8 *)pstruWnuSdudata,0,sizeof(STRU_WNU_SDU_DATA));
#if 0
    if (u16Len == C_HL_PTT_DATA_LEN)
    {
        g_u8bufferindex %= 3;
        pu8data = g_astruWnuPttBuffer[g_u8bufferindex].au8Data;
        g_u8bufferindex++;
    }
    else
#endif
    {
        /*申请数据域DATA的缓存*/
        pu8data = (u8 *)malloc(u16Len);
        if(NULL == pu8data)
        {
            if (NULL != pstruWnuSdudata)
            {
                free(pstruWnuSdudata);
                pstruWnuSdudata = NULL;
            }
            AOM_DebugInfo("WNU_ApplyBufferAndAddList:malloc[pu8data] fail\n");
            return;
        }
    }
    /*添加数据SDU属性信息*/    
    WNU_AddSduDataAtribute(u16SrcId,u8SduOrPdu,&(pstruWnuSdudata->struWnuSduAttribute), pstruUlWnudataReq);
    //memcpy(pu8data, &(pstruUlWnudataReq->au8ServiceData[0]),u16Len);
    if (0 == pstruUlWnudataReq->u8Pri)
    {
        //memcpy(pu8data, pu8buffer,800);
        g_u8splitnum = 0;
        g_pu8wnudata = pu8data;
    }
    else
    {
	    memcpy(pu8data, pu8buffer,u16Len);
    }
    pstruWnuSdudata->pu8SduData = pu8data;

	g_u32WnuBufferNum++;
    #if 0
	/*修改单播接收业务顺序*/
	if(WNU_SINGLE_ADDR == u8addrType)
	{
		pstruWnuSdudata->u32Sequnce = g_wnu_u32SingleBrdSequence;
		g_wnu_u32SingleBrdSequence++;
	}
	else
	{
	    pstruWnuSdudata->u32Sequnce = pstruWnuTxSdu->struDLList.u32Count;
	}
    #endif

    /*申请信号量*/
    //if(C_SYS_OK == semTake(g_WNU_MutexSemTxSdu,WAIT_FOREVER))
    {   
	    /*修改sdu释放时间*/
        pstruWnuSdudata->u32SduDataReleaseTime = WNU_GetSduDelaytime(&(pstruWnuSdudata->struWnuSduAttribute));

        /*根据目的地址和优先级将数据插入到链表中*/
        if(C_SYS_ERR == WNU_InsertListAccodingDstAndPri(u8addrType,u16SrcId,pstruUlWnudataReq->u16DstId,u8pri,pstruWnuSdudata))
        {
            free(pstruWnuSdudata);
            pstruWnuSdudata = NULL;
            free(pu8data);
            pu8data = NULL;   
			/*释放信号量*/ 	 
			//semGive(g_WNU_MutexSemTxSdu);

            return;
        }
		#if 0
        if((u8)WNU_SINGLE_ADDR == u8addrType)
        {
            if(C_SYS_ERR == WNU_InsertQueryListAccodingDstAndPri((u8)WNU_SINGLE_PRI_ADDR,u16SrcId,pstruUlWnudataReq->u16DstId, u16LinkId,u8pri,pstruWnuSdudata))
            {
                SP_Free(pstruWnuSdudata);
                pstruWnuSdudata = NULL;
                SP_Free(pdata);
                pdata = NULL;   
                osa_release_mutex(g_WNU_MutexSemTxSdu);
                return;
            }
        }
	    #endif
        /*加入到链表*/
        WNU_AddList(pu16DlistNum,(DTSS_DLLIST_T *)&(pstruWnuTxSdu->struDLList), (DTSS_DLLIST_NODE_T*)pstruWnuSdudata);
		
        /*释放信号量*/      
        //semGive(g_WNU_MutexSemTxSdu);

        /*缓存的数据进行累加*/
        g_WNU_SDU_List.u16MaxBuffNum++;
		AOM_DebugInfo("WNU_ApplyBufferAndAddList:u16MaxBuffNum=%d\n",g_WNU_SDU_List.u16MaxBuffNum); 
    }

    return;   
}


/*******************************************************************************
* 函数名称: WNU_SortDstID
*
* 功能说明: 根据目的地址来分配SDU缓存
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230606	liujisheng		创建基础版本
*******************************************************************************/
void WNU_SortDstID(u16 u16SrcId,u8 u8SduOrPdu,STRU_ULRWNU_DATA_REQ *pstruUlWnudataReq,u8 *pu8buffer)
{
    u16 u16DstID;
    u16DstID = pstruUlWnudataReq->u16DstId;

    if(IS_SINGLE_BRD(u16DstID))  /*单播*/
    {
        #if 0
    	if(0 == g_WNU_SDU_List.struSingleBrdcstList.u16DListNum)
    	{
			g_wnu_u32SingleBrdSequence = 0;             /*当没有数据时，序列号更新为0*/
		}
        #endif
        
        WNU_ApplyBufferAndAddList(u16SrcId,u8SduOrPdu,(u8)WNU_SINGLE_ADDR,&(g_WNU_SDU_List.struSingleBrdcstList),pstruUlWnudataReq,pu8buffer); 
        
    }
    else
    {

        AOM_DebugInfo("WNU_SortDstID:dstid[%d] err\n",u16DstID);       
        return;
    }

	//Wnu_print_linklist();
    return;
}

/*******************************************************************************
* 函数名称: WNU_ProcDataReq
*
* 功能说明: 处理接收到MCM和中继的数据
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230606	liujisheng		创建基础版本
*******************************************************************************/
void WNU_ProcDataReq(u16 u16SrcId,u8 u8SduOrPdu,u8 *pu8data,u8 *pu8buffer)
{
    u8 u8DstMod;
    u8 u8ServiceType;
    u16 u16DstId;
	u8 u8MultiDstBoFlag = 0;
    STRU_ULRWNU_DATA_REQ  *pstruUlWnudataReq = (STRU_ULRWNU_DATA_REQ *)pu8data;

    u16DstId = pstruUlWnudataReq->u16DstId;
    if((0 == pstruUlWnudataReq->u16DstId)||(pstruUlWnudataReq->u16DstId > C_HL_ALL_BRDCST_ADDR))
    {    
        AOM_DebugInfo("WNU_ProcDataReq:dstid=%d err\n",pstruUlWnudataReq->u16DstId);
        return;
    }
    
    if((0 == u16SrcId)||(u16SrcId > C_HL_MAX_NODE_NUM))
    {      
        AOM_DebugInfo("WNU_ProcDataReq:SrcId=%d err\n",u16SrcId);
        return;
    }

    if(0 == pstruUlWnudataReq->u16Len)
    {
        AOM_DebugInfo("WNU_ProcDataReq:len is 0\n");
        return;
    }
		
    u8DstMod = (u8)pstruUlWnudataReq->enumDstMod;
    
    if((u8)ENUM_DST_MODULE_MCM == u8DstMod)  /*来源是上层应用的消息*/
    {
		if ((u16)C_HL_ALL_BRDCST_ADDR == u16DstId)  /*全网广播*/
		{
            WNU_ApplyBufferAndAddList(u16SrcId,u8SduOrPdu,(u8)WNU_ALL_ADDR,&(g_WNU_SDU_List.struWholeBrdcstList),pstruUlWnudataReq,pu8buffer);

		}
#if 0
		else if(IS_SINGLE_BRD(u16DstId))  /*单播*/
        {
            WNU_ApplyBufferAndAddList(u16SrcId,u8SduOrPdu,(u8)WNU_SINGLE_ADDR,&(g_WNU_SDU_List.struSingleBrdcstList),pstruUlWnudataReq,pu8buffer);
        }
#endif
    }
	else if((u8)ENUM_DST_MODULE_WNU == u8DstMod) /*来源是中继的数据*/
	{
		//WNU_SortDstID(u16SrcId, u8SduOrPdu,pstruUlWnudataReq,pu8buffer);
	}
    else
    {
        return;
    }
    return;
}
/*******************************************************************************
* 函数名称: WNU_IpDataReq
*
* 功能说明: 处理来自上层的数据
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230607	liujisheng		创建基础版本
*******************************************************************************/
void WNU_IpDataReq(u8      *pu8Buffer,u16 u16Len)
{
    //STRU_MCMWNU_IP_DATA_REQ *pstruIpDataReq = (STRU_MCMWNU_IP_DATA_REQ *)pu8Buffer;

	STRU_ULRWNU_DATA_REQ struDataReq = {0};
	STRU_IP_HEADER  *pstruIpHeader;
    STRU_UDP_HEADER *pstruUdpHeader;
	u16 u16Destport = 0;

	struDataReq.u16DstId = C_HL_ALL_BRDCST_ADDR;
	struDataReq.u16SrcId = g_u8MyNodeId;
    if (g_u8MyNodeId != struDataReq.u16SrcId)
    {
	    AOM_DebugInfo("WNU_IpDataReq:srcid is not self\n");
        return;
	}
	if (g_u8MyNodeId == struDataReq.u16DstId)
	{
	    AOM_DebugInfo("WNU_IpDataReq:dstid is self\n");
        return;
	}

    struDataReq.u8Pri = 0;
    struDataReq.enumDstMod = ENUM_DST_MODULE_MCM;

    struDataReq.bRoute = FALSE;

    struDataReq.u16Len = u16Len;
	AOM_DebugInfo("ip srcid=%d,dstid=%d,totallen=%d\n",struDataReq.u16SrcId,struDataReq.u16DstId,struDataReq.u16Len);
	if (struDataReq.u16Len > C_MAX_IP_DATA_LEN)
	{
	    AOM_DebugInfo("ip totallen beyond!\n");
        return;
	}
    //memcpy(&(struDataReq.au8ServiceData[0]),pu8Buffer,u16Len);

    g_u32enterWnu = 200;
    g_u8WnuDataInd = 1;	
	/*来自上层数据包的下发的处理*/
    WNU_ProcDataReq(struDataReq.u16SrcId,WNU_SDU,(u8 *)&struDataReq,pu8Buffer);

	return;
}


/*******************************************************************************
* 函数名称: WNU_Delete_SDU_PRI_NODE
*
* 功能说明: 删除对应的在目的地址和优先级寻址的链表里的节点信息
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230607	liujisheng		创建基础版本
*******************************************************************************/
SYS_STATUS WNU_Delete_SDU_PRI_NODE(u8 u8addrType, STRU_WNU_SDU_PRI_NODE *pstruWnuSduPriNode, u16 u16DstID, u8 u8Pri)
{
    STRU_WNU_SDU_PRI *pstruWnuSduPri = NULL;
    u8 u8TempPri = u8Pri % C_HL_PRI_MAX;
	u16 u16DstIdIndex = U16_INVALID;
    if(C_HL_PRI_MAX <= u8TempPri)
    {
        return C_SYS_ERR;
    }
    
    switch(u8addrType)
    {
        case WNU_NBR_ADDR:        /*邻居广播,没有实体*/
        {
            break;
        }           
        case WNU_ALL_ADDR:        /*全网广播按组播发送*/
        {
            break;
        }
        case WNU_SINGLE_ADDR: 
        {
            if(C_HL_MAX_NODE_NUM < u16DstID)
            {
                AOM_DebugInfo("WNU_Delete_SDU_PRI_NODE:u16DstID[%d] err\n",u16DstID);
                return C_SYS_ERR;
            }		
            pstruWnuSduPri = &(g_WNU_SingleBrdDstEntity[u16DstID].struSameDstAndPri[u8TempPri]);
            break;
        }
        case WNU_SINGLE_PRI_ADDR: 
        {
            break;
        }
		
        default:
        {
            AOM_DebugInfo("WNU_Delete_SDU_PRI_NODE:u8addrType err\n");
            return C_SYS_ERR;
        }
    }
    	
    if(C_SYS_OK == dtss_dllist_delet(&(pstruWnuSduPri->struDLList), (DTSS_DLLIST_NODE_T *)pstruWnuSduPriNode))
    {
        pstruWnuSduPri->u16DListNum--;
        return C_SYS_OK;
    }
    else
    {
        AOM_DebugInfo("WNU_Delete_SDU_PRI_NODE:delete list err\n");
        return C_SYS_ERR;
    }
    
}

/*******************************************************************************
* 函数名称: WNU_GetSduAccordingDstAndPri
*
* 功能说明: 根据MAC传入的下一跳地址寻找数据报
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230607	liujisheng		创建基础版本
*******************************************************************************/
STRU_WNU_SDU_DATA *WNU_GetSduAccordingDstAndPri(u16 u16Dpid,u8 u8Pri,u16 *pu16Dpidnext)
{
    u16 u16DstIndex = 0;
    u8 u8PriIndex = u8Pri % C_HL_PRI_MAX;
    u16 u16DpIdNext = U16_INVALID;
    u16 u16NodeNum = 0;
    u16 u16DstId = U16_INVALID;
	u8 u8SkipNum = 0;
    s32 s32Ret = 0;
    STRU_WNU_SDU_DST *pstruWnuSduDst = NULL;
    STRU_WNU_SDU_DATA   *pstruTempWnuSduData = NULL;            
    STRU_WNU_SDU_DATA   *pstruWnuSduData = NULL;          
    STRU_WNU_SDU_PRI_NODE *pstruWnuSduPriNode = NULL;
    STRU_WNU_SDU_PRI_NODE *pstruTempWnuSduPriNode = NULL;
    STRU_WNU_SDU_PRI *pstruWnuSduPri = NULL;
	u8 flag = 1;
	
    /*单播数据*/
    for(u16DstIndex = 1;u16DstIndex <= C_HL_MAX_NODE_NUM;u16DstIndex++)
    {
        pstruWnuSduDst =&( g_WNU_SingleBrdDstEntity[u16DstIndex]);
        if(WNU_DATA_INVALID == pstruWnuSduDst->u8DstFlag)
        {
            continue;
        }
        else
        {
            #if 0
            if (1 == flag) 
            {
	            /*根据目的地址查找路由，是否存在路由*/
				if (NULL != WNC_GetDstIdRouteInfo(u16DstIndex))
	            {
	                s32Ret = WNC_GetNextSkipIdAndSkipNum(u16DstIndex,&u16DpIdNext,&u8SkipNum);
					if (C_SYS_ERR == s32Ret)
					{
	                    continue;
					}
	                /*是单播且下一跳相同*/
	                if((IS_SINGLE_BRD(u16Dpid))&&(u16Dpid == u16DpIdNext))
	                {
	                    pstruWnuSduPri = (STRU_WNU_SDU_PRI *)&(pstruWnuSduDst->struSameDstAndPri[u8PriIndex]);
	                    u16NodeNum = pstruWnuSduPri->u16DListNum;
	                    if (0 == u16NodeNum)
	                    {
	                        continue;
	                    }
	                    else
	                    {
	                        if(WNU_DATA_INVALID == pstruWnuSduPri->u8Flag)
	                        {
								AOM_DebugInfo("wnu get singlebroadcast err\n");
								return NULL;
	                        }
	                        else
	                        {
	                            *pu16Dpidnext = u16DpIdNext;
	                            pstruTempWnuSduPriNode = (STRU_WNU_SDU_PRI_NODE *)(pstruWnuSduPri->struDLList.pstHead);
	                            if(NULL == pstruTempWnuSduPriNode)
	                            {
	                                AOM_DebugInfo("wnu get singlebroadcast err1\n");
	                                return NULL;
	                            }
	                            pstruTempWnuSduData = pstruTempWnuSduPriNode->pstruWnuSduData;
	                            if(NULL == pstruTempWnuSduData)
	                            {
	                                AOM_DebugInfo("wnu get singlebroadcast err2\n");
	                                return NULL;
	                            }

	                             /*取数据*/
	                            if(NULL == pstruWnuSduData) 
	                            {
	                                pstruWnuSduData = pstruTempWnuSduData;
	                                pstruWnuSduPriNode = pstruTempWnuSduPriNode;
	                                u16DstId = u16DstIndex;
									break;
	                            }

	                        }
	                    }
	                }
	            }
	            else
	            {
	                /*没有找到路由，重新再找数据*/
	                continue;
	            }
            }
			else
			{
			    pstruWnuSduPri = (STRU_WNU_SDU_PRI *)&(pstruWnuSduDst->struSameDstAndPri[u8PriIndex]);
                if((IS_SINGLE_BRD(u16Dpid))&&(u16Dpid == pstruWnuSduPri->u16DstId))
                {
					if(WNU_DATA_INVALID == pstruWnuSduPri->u8Flag)
					{
						AOM_DebugInfo("[p2p]wnu get singlebroadcast err\n");
						return NULL;
					}
					else
					{
						*pu16Dpidnext = pstruWnuSduPri->u16DstId;
						u16DpIdNext = *pu16Dpidnext;
						pstruTempWnuSduPriNode = (STRU_WNU_SDU_PRI_NODE *)(pstruWnuSduPri->struDLList.pstHead);
						if(NULL == pstruTempWnuSduPriNode)
						{
							AOM_DebugInfo("wnu get singlebroadcast err1\n");
							return NULL;
						}
						pstruTempWnuSduData = pstruTempWnuSduPriNode->pstruWnuSduData;
						if(NULL == pstruTempWnuSduData)
						{
							AOM_DebugInfo("wnu get singlebroadcast err2\n");
							return NULL;
						}
					
						 /*取数据*/
						if(NULL == pstruWnuSduData) 
						{
							pstruWnuSduData = pstruTempWnuSduData;
							pstruWnuSduPriNode = pstruTempWnuSduPriNode;
							u16DstId = u16DstIndex;
							break;
						}
					
					}

				}
			}
			#endif
        
        }
    }

    if((NULL == pstruWnuSduPriNode)||(NULL == pstruWnuSduData))
    {
        return NULL;
    }
    if(U16_INVALID == u16DpIdNext)
    {
        AOM_DebugInfo("wnu get singlebroadcast u16DpIdNext err\n");
        return NULL;
    }
	return  pstruWnuSduData;
#if 0
    /*根据单播删除根据目的地址和优先级寻址的节点信息*/
    if(C_SYS_OK == WNU_Delete_SDU_PRI_NODE((u8)WNU_SINGLE_ADDR, pstruWnuSduPriNode, u16DstId,u8Pri))
    {
        if (NULL != pstruWnuSduPriNode)
        {
            free(pstruWnuSduPriNode);
			pstruWnuSduPriNode = NULL;
        }
        return  pstruWnuSduData;
    }
    else
    {
		AOM_DebugInfo("wnu delete sdu nodeinfo err\n");
        return NULL;
    }
#endif    
}



/*******************************************************************************
* 函数名称: WNU_GetSduPriNodeInGroupBrdListAccodingDpid
* 功    能: 在组播列表里，根据优先级和子网ID获取有效的SDU节点序列号
*    
* 修改历史：
*  
*******************************************************************************/

STRU_WNU_SDU_PRI_NODE *WNU_GetSduPriNodeInGroupBrdListAccodingDpid( STRU_WNU_SDU_PRI *pstruWnuSduPriArray,u8 u8SubNetFlag,u8 u8Pri,u16 u16Dpid)
{
    u8 u8Subnet;
    u8 u8TransNetCpl;
    u16 u16PriIndex = 0;
    STRU_WNU_SDU_PRI *pstruWnuSduPri = NULL;
    STRU_WNU_SDU_PRI_NODE *pstruWnuSduPriNode = NULL;
    STRU_WNU_SDU_DATA *pstruSduData =NULL;

    pstruWnuSduPri = &(pstruWnuSduPriArray[u16PriIndex]);
    if(0 == pstruWnuSduPri->u16DListNum)
    {
		return NULL;
    }
    else
    {
        if(NULL == pstruWnuSduPri)
        {
            //ALARM(ALARM_WNU_GROUP_BRD_ERROR, ALARM_LEVEL_WARN, 0, 0, 0, 0);
            return NULL;
        }
        pstruWnuSduPriNode = (STRU_WNU_SDU_PRI_NODE *)(pstruWnuSduPri->struDLList.pstHead);
        while(pstruWnuSduPriNode)
        {
            pstruSduData = pstruWnuSduPriNode->pstruWnuSduData;
            if(NULL == pstruSduData)
            {
                //ALARM(ALARM_WNU_GROUP_BRD_ERROR, ALARM_LEVEL_WARN, pstruSduData->struWnuSduAttribute.u16DstId, pstruSduData->struWnuSduAttribute.u16SrcId, pstruSduData->struWnuSduAttribute.u8pri, pstruSduData->struWnuSduAttribute.u8ServiceType);
                return NULL;
            }
			
			/*用于组播信道的匹配*/
			if(u16Dpid == pstruSduData->struWnuSduAttribute.u16DstId)
			{
	            //u8Subnet = pstruSduData->struWnuSduAttribute.u8SubNetFlag;
	            //u8TransNetCpl = pstruSduData->struWnuSduAttribute.u8TransNetCpl;
	            //if((U8_INVALID != u8Subnet) &&((u8SubNetFlag == u8Subnet)||
	            //    (((u8)ENUM_HL_SUB_NET_FIRST_SECOND == u8Subnet)&&(u8TransNetCpl != u8SubNetFlag))))
	            {
	                return pstruWnuSduPriNode;
	            }

        	}
            pstruWnuSduPriNode = (STRU_WNU_SDU_PRI_NODE *)pstruWnuSduPriNode->struNextDLNode.pstNext;
        }   
    }
    return pstruWnuSduPriNode;
}


/*******************************************************************************
* 函数名称: WNU_GetSduPriInGroupAccodingDpid
* 功    能: 根据优先级和子网ID,以及具体的DPID确定sdu数据
*    
* 修改历史：
*  
*******************************************************************************/
STRU_WNU_SDU_PRI_NODE  *WNU_GetSduPriInGroupAccodingDpid(u8 *u8AddrType,u8 u8SubNetFlag,u8 u8Pri,u16 u16dpid)
{
    STRU_WNU_SDU_PRI_NODE *pstruSduData = NULL;
	u16 u16DstIdIndex;  
	

    /*获取全网广播*/
    pstruSduData = WNU_GetSduPriNodeInGroupBrdListAccodingDpid(&(g_WNU_WholeBrdPri[0]),u8SubNetFlag,u8Pri,u16dpid);
	
    if(NULL != pstruSduData)
    {
        *u8AddrType = (u8)WNU_ALL_ADDR;
		return pstruSduData;
    }


	
    return pstruSduData;
}

/*******************************************************************************
* 函数名称: WNU_GetSduInSingleBrdInOrder
*
* 功能说明: 按序依次从单播链表里取出数据包
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230607	liujisheng		创建基础版本
*******************************************************************************/
STRU_WNU_SDU_DATA *WNU_GetSduInListInOrder(u8 u8addrType,u16 *pu16NextSkipId)
{
    u8 u8TempPri = U8_INVALID;
    u16 u16DstId = U16_INVALID;
	u8 u8SkipNum = 0;
	s32 s32Ret = 0;
    STRU_WNU_SDU_DATA *pstruWnuSduData = NULL;
	STRU_WNU_TX_SDU *pstruWnuTxSdu = NULL;
	STRU_WNU_SDU_ATTRIBUTE *pstruWnuSduAttribute = NULL;

    switch(u8addrType)
    {
        case WNU_SINGLE_ADDR: 
        {
            pstruWnuTxSdu = &(g_WNU_SDU_List.struSingleBrdcstList);
            break;
        }

        default:
        {
            AOM_DebugInfo("WNU_GetSduInListInOrder:u8addrType[%d] err\n",u8addrType);
            return NULL;   
        }

    }

	//没有数据
    if(0 == pstruWnuTxSdu->u16DListNum)
    {
        return NULL;
    }
	#if 0
	pstruWnuSduData = (STRU_WNU_SDU_DATA  *)pstruWnuTxSdu->struDLList.pstHead;
    while(pstruWnuSduData)
    {
        pstruWnuSduAttribute = &(pstruWnuSduData->struWnuSduAttribute);
		/*根据目的地址查找路由，是否存在路由*/
		if (NULL != WNC_GetDstIdRouteInfo(pstruWnuSduAttribute->u16DstId))
		{
			s32Ret = WNC_GetNextSkipIdAndSkipNum(pstruWnuSduAttribute->u16DstId,pu16NextSkipId,&u8SkipNum);
			if (C_SYS_ERR == s32Ret)
			{
			    pstruWnuSduData = (STRU_WNU_SDU_DATA  *)pstruWnuSduData->struNextDLNode.pstNext;
				continue;
			}

			break;
		}
		else
		{
            pstruWnuSduData = (STRU_WNU_SDU_DATA  *)pstruWnuSduData->struNextDLNode.pstNext;
			continue;
		}

	}
	#endif
    return pstruWnuSduData;
}

/*******************************************************************************
* 函数名称: WNU_DeleteSdu
*
* 功能说明: WNU从缓存链表中删除SDU数据包
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230608	liujisheng		创建基础版本
*******************************************************************************/
SYS_STATUS WNU_DeleteSdu(u8 u8addrType, STRU_WNU_SDU_DATA   *pstruWnuSduData)
{
    STRU_WNU_TX_SDU *pstruWnuTxSdu = NULL;
    u16 u16DListNum = 0;

    switch(u8addrType)
    {
        case WNU_SINGLE_ADDR: 
        {
            pstruWnuTxSdu = &(g_WNU_SDU_List.struSingleBrdcstList);
            break;
        }
        case WNU_ALL_ADDR: 
        {
            pstruWnuTxSdu = &(g_WNU_SDU_List.struWholeBrdcstList);
            break;
        }

        default:
        {
            AOM_DebugInfo("WNU_DeleteSdu:u8addrType[%d] err\n",u8addrType);
            return C_SYS_ERR;   
        }

    }
    if(NULL == pstruWnuTxSdu)
    {
        return C_SYS_ERR;   
    }

    u16DListNum = pstruWnuTxSdu->u16DListNum;
    
    if(0 == u16DListNum)
    {
        return C_SYS_ERR;
    }
	
    dtss_dllist_delet(&(pstruWnuTxSdu->struDLList), (DTSS_DLLIST_NODE_T *)pstruWnuSduData);

    if((NULL == pstruWnuSduData)||(NULL == pstruWnuSduData->pu8SduData))
    {
        AOM_DebugInfo("WNU_DeleteSdu:point null\n");
        g_u16WNU_DeleteSduFailNum++;
        return C_SYS_ERR;
    }
    else
    {
        g_WNU_SDU_List.u16MaxBuffNum--;
        free(pstruWnuSduData->pu8SduData);
        pstruWnuSduData->pu8SduData = NULL;
        free(pstruWnuSduData);     
        pstruWnuSduData = NULL;
        pstruWnuTxSdu->u16DListNum--;
        g_u32WnuDeleteNum++;
    }

    return C_SYS_OK;
}

/*******************************************************************************
* 函数名称: WNU_GetPdchPdu
*
* 功能说明: WNU从缓存链表中获取SDU数据包，并添加网络层的协议头（如有需要）
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20260120	liujisheng		创建基础版本
*******************************************************************************/
u8 *WNU_GetPdchPdu(u8 u8SubNetFlag,u16 u16Dpid, u16 *pu16Dpidnext,u16 *pu16SourceId,u16 *pu16DestId, u16 *pu16Datalen, u8 u8Pri,u8 **pu8PduBuff,u8 *pu8NewSduOrLeftSduFlag)
{
    u16 u16Sfn = 0;
    u16 u16Tsn = 0;
    u8 *pdata = NULL;
    STRU_WNU_SDU_DATA *pstruWnuSduData = NULL;
	STRU_WNU_SDU_ATTRIBUTE   *pstruWnuSduAttribute = NULL;
	STRU_WNU_SDU_PRI_NODE  *pstruSduPriNode = NULL;
    u8 u8addrType = 0;

	/*非速率自适应*/
	if(C_HL_NBR_BRDCST_ADDR == u16Dpid)
	{
	    if(NULL == pdata)
	    {
	        /*在单播链表里获取指定优先级的SDU数据*/
		    u8addrType = WNU_SINGLE_ADDR;
	        pstruWnuSduData = WNU_GetSduInListInOrder(u8addrType,pu16Dpidnext);
	        
	        if(NULL == pstruWnuSduData)
	        {
	            return NULL;
	        }
			pstruWnuSduAttribute = &(pstruWnuSduData->struWnuSduAttribute);
			*pu16SourceId = pstruWnuSduAttribute->u16SrcId;
			*pu16DestId = pstruWnuSduAttribute->u16DstId;
            *pu16Datalen = pstruWnuSduAttribute->u16SduDataLength;
            pdata = pstruWnuSduData->pu8SduData;
			*pu8PduBuff = (u8 *)pstruWnuSduData;
			if (0 == pstruWnuSduData->u16Sduoffset)
			{
	            *pu8NewSduOrLeftSduFlag = 0;
			}
			else
			{
	            *pu8NewSduOrLeftSduFlag = 1;
			}			
	    } 
	}
	else if((C_HL_ALL_BRDCST_ADDR == u16Dpid))
	{
		/*在邻居广播、全网广播和组播链表里找到新的SDU数据*/
		pstruSduPriNode = WNU_GetSduPriInGroupAccodingDpid(&u8addrType,u8SubNetFlag,u8Pri,u16Dpid);
		if(NULL == pstruSduPriNode)
		{		 
			 return pdata;
		}
		pstruWnuSduData = (STRU_WNU_SDU_DATA  *)pstruSduPriNode->pstruWnuSduData;
		if(NULL == pstruWnuSduData)
		{
			
			return NULL;
		}
		pstruWnuSduAttribute = &(pstruWnuSduData->struWnuSduAttribute);
		*pu16SourceId = pstruWnuSduAttribute->u16SrcId;
		*pu16DestId = pstruWnuSduAttribute->u16DstId;
		*pu16Dpidnext = C_HL_ALL_BRDCST_ADDR;
        *pu16Datalen = pstruWnuSduAttribute->u16SduDataLength;		
		pdata = pstruWnuSduData->pu8SduData+pstruWnuSduData->u16Sduoffset;
		*pu8PduBuff = (u8 *)pstruWnuSduData;
		if (0 == pstruWnuSduData->u16Sduoffset)
		{
            *pu8NewSduOrLeftSduFlag = 0;
		}
		else
		{
            *pu8NewSduOrLeftSduFlag = 1;
		}
	}	
	else if(IS_SINGLE_BRD(u16Dpid))
	{
		if(NULL == pdata)
		{
			u8addrType = (u8)WNU_SINGLE_ADDR;
			/*在单播链表里找到新的SDU数据*/
			pstruWnuSduData = WNU_GetSduAccordingDstAndPri(u16Dpid,u8Pri,pu16Dpidnext);
			if(NULL == pstruWnuSduData)
			{        
				return NULL;
			}
	
			pstruWnuSduAttribute = &(pstruWnuSduData->struWnuSduAttribute);
			*pu16SourceId = pstruWnuSduAttribute->u16SrcId;
			*pu16DestId = pstruWnuSduAttribute->u16DstId;
            *pu16Datalen = pstruWnuSduAttribute->u16SduDataLength;
		
			#if 0
			pdata = WNU_InsertPduList(u8SubNetFlag,u8addrType,(STRU_WNU_PDU_LIST *)*pu8PduBuff,&struRelayList,pstruWnuSduData,dpidnext, rbid,datalen);
			if(C_SYS_OK == WNU_DeleteSdu(u8addrType, pstruWnuSduData))
			{
				return pdata;
			}
			#endif
			pdata = pstruWnuSduData->pu8SduData;
			*pu8PduBuff = (u8 *)pstruWnuSduData;
			if (0 == pstruWnuSduData->u16Sduoffset)
			{
				*pu8NewSduOrLeftSduFlag = 0;
			}
			else
			{
				*pu8NewSduOrLeftSduFlag = 1;
			}

		}


	}

    return pdata;
}

/*******************************************************************************
* 函数名称: WNU_GetSduRoadList
* 功    能:根据寻址链表类型找到相应的寻址链表
*    
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20260120	liujisheng		创建基础版本
*******************************************************************************/
STRU_WNU_SDU_PRI *WNU_GetSduRoadList(u8 u8addrType, STRU_WNU_SDU_ATTRIBUTE *pstruWnuSduAttribute)
{
    STRU_WNU_SDU_PRI *pstruWnuSduPri = NULL;
    u8 u8Pri = pstruWnuSduAttribute->u8Pri;
    u16 u16DstID = pstruWnuSduAttribute->u16DstId;
    u8 u8TempPri = 0;
	u16 u16DstIdIndex = U16_INVALID;

    if(C_HL_PRI_MAX <= u8TempPri)
    {
        return NULL;
    }
    
    switch(u8addrType)
    {
        case WNU_SINGLE_ADDR: 
        {
            if(C_HL_MAX_NODE_NUM < u16DstID)
            {
                AOM_DebugInfo("WNU_GetSduRoadList:u16DstID beyond max!\n");
                return NULL;
            }
            pstruWnuSduPri = &(g_WNU_SingleBrdDstEntity[u16DstID].struSameDstAndPri[u8TempPri]);
            break;
        }
        case WNU_ALL_ADDR: 
        {
            if(C_HL_ALL_BRDCST_ADDR < u16DstID)
            {
                AOM_DebugInfo("WNU_GetSduRoadList:WNU_ALL_ADDR u16DstID beyond max!\n");
                return NULL;
            }
            pstruWnuSduPri = &(g_WNU_WholeBrdPri[u8TempPri]);
            break;
        }		
        default:
        {
            return NULL;
        }
    }

    return pstruWnuSduPri;

}


/*******************************************************************************
* 函数名称: WNU_GetSduRoadNode
* 功    能:在链表里查找链表节点
*    
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230612	liujisheng		创建基础版本
*******************************************************************************/
STRU_WNU_SDU_PRI_NODE *WNU_GetSduRoadNode(STRU_WNU_SDU_DATA *pstruWnuSduData,STRU_WNU_SDU_PRI *pstruWnuSduPri)
{
    u16 u16DListNum; 
    u16 u16DListIndex; 
    STRU_WNU_SDU_PRI_NODE *pstruNextDLNode = NULL;
    
    if((NULL == pstruWnuSduData)||(NULL == pstruWnuSduPri))
    {
        AOM_DebugInfo("WNU_GetSduRoadNode:point is NULL\n");
        return NULL;
    }
    u16DListNum = pstruWnuSduPri->u16DListNum;
    for(u16DListIndex = 0; u16DListIndex < u16DListNum;u16DListIndex++)
    {
        if(0 == u16DListIndex)
        {
            pstruNextDLNode = (STRU_WNU_SDU_PRI_NODE *)pstruWnuSduPri->struDLList.pstHead;
        }
        else
        {
            if(NULL == pstruNextDLNode)
            {
                AOM_DebugInfo("WNU_GetSduRoadNode:listnode is NULL\n");
                return NULL;
            }
            pstruNextDLNode = (STRU_WNU_SDU_PRI_NODE *)pstruNextDLNode->struNextDLNode.pstNext;
        }
        if(NULL == pstruNextDLNode)
        {
            return NULL;
        }

        if(pstruWnuSduData == pstruNextDLNode->pstruWnuSduData)
        {
            return pstruNextDLNode;
        }
    }
    AOM_DebugInfo("WNU_GetSduRoadNode:no find listnode!srcid=%d,destid=%d\n",pstruWnuSduPri->u16SrcId,pstruWnuSduPri->u16DstId);
    return NULL;
}

/*******************************************************************************
* 函数名称: WNU_DeleteSduData
* 功    能:删除链表中的SDU节点
*    
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230612	liujisheng		创建基础版本
*******************************************************************************/
void WNU_DeleteSduData( u8 u8addrType,STRU_WNU_SDU_DATA *pstruWnuSduData,STRU_WNU_SDU_PRI *pstruWnuSduPri,STRU_WNU_SDU_PRI_NODE *pstruSduPriNode)
{

    if((NULL == pstruWnuSduData)||(NULL == pstruWnuSduPri)||(NULL == pstruSduPriNode))
    {
        AOM_DebugInfo("WNU_DeleteSduData:point null\n");
		//semGive(g_WNU_MutexSemTxSdu);
        return;
    }
    
    if(C_SYS_OK == dtss_dllist_delet(&(pstruWnuSduPri->struDLList), (DTSS_DLLIST_NODE_T *)pstruSduPriNode))
    {
        pstruWnuSduPri->u16DListNum--;
        free(pstruSduPriNode);    
        pstruSduPriNode = NULL;
    }
    else
    {
        AOM_DebugInfo("WNU_DeleteSduData:pstruWnuSduPri delete sdu fail!u8addrType=%d\n",u8addrType);
    }
    /*删除SDU数据*/
    WNU_DeleteSdu(u8addrType,pstruWnuSduData);

	//semGive(g_WNU_MutexSemTxSdu);

    return;    
}

/*******************************************************************************
* 函数名称: WNU_TxSduDataTimeOut
* 功    能: 检测发送队列数据是否已经超时，如果超时，则删除
*    
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230608	liujisheng		创建基础版本
*******************************************************************************/
void WNU_TxSduDataTimeOut(u8 u8addrType, STRU_WNU_TX_SDU *pstruWnuTxSdu)
{
    STRU_WNU_SDU_DATA *pstruWnuSduData;
    STRU_WNU_SDU_DATA *pstruTempWnuSduData;
    STRU_WNU_SDU_ATTRIBUTE *pstruWnuSduAttribute;
    STRU_WNU_SDU_PRI *pstruWnuSduPri;
    STRU_WNU_SDU_PRI_NODE *pstruSduPriNode;

    if(0 == pstruWnuTxSdu->u16DListNum)
    {
        return;
    }
    pstruWnuSduData = (STRU_WNU_SDU_DATA *)pstruWnuTxSdu->struDLList.pstHead;
	
    if(NULL == pstruWnuSduData)
    {
        AOM_DebugInfo("WNU_TxSduDataTimeOut:pstruWnuSduData NULL\n");  
        return;
    }
    
    while(NULL != pstruWnuSduData)
    {
        if(0 == pstruWnuSduData->u32SduDataReleaseTime)
        {
            AOM_DebugInfo("WNU_TxSduDataTimeOut:ReleaseTime=0,srcid=%d,destid=%d\n",pstruWnuSduData->struWnuSduAttribute.u16SrcId,pstruWnuSduData->struWnuSduAttribute.u16DstId);
            pstruWnuSduData = (STRU_WNU_SDU_DATA *)pstruWnuSduData->struNextDLNode.pstNext;
            continue;
        }
		
        pstruWnuSduData->u32SduDataReleaseTime--; 
        /*sdu定时器超时，删除数据*/ 
        if(0 == pstruWnuSduData->u32SduDataReleaseTime)
        {
            pstruTempWnuSduData = (STRU_WNU_SDU_DATA *)(pstruWnuSduData->struNextDLNode.pstNext);
            /*释放数据*/
            pstruWnuSduAttribute = &(pstruWnuSduData->struWnuSduAttribute);     
            pstruWnuSduPri = WNU_GetSduRoadList(u8addrType,pstruWnuSduAttribute);
            pstruSduPriNode = WNU_GetSduRoadNode(pstruWnuSduData,pstruWnuSduPri);
			WNU_DeleteSduData(u8addrType, pstruWnuSduData, pstruWnuSduPri, pstruSduPriNode);
            pstruWnuSduData = pstruTempWnuSduData;

        }
        else
        {
            pstruWnuSduData = (STRU_WNU_SDU_DATA *)pstruWnuSduData->struNextDLNode.pstNext;
        }

    }
	
    return;
}

/*******************************************************************************
* 函数名称: MAC_GetSdu
*
* 功能说明: MAC从网络层取数
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230608	liujisheng		创建基础版本
*******************************************************************************/
u8 *MAC_GetSdu(u8 u8SubNetFlag,u16 u16dpid,u32 pchtype, u16 *pu16Dpidnext,u16 *pu16SourceId,u16 *pu16DestId, u16 *pu16Datalen, u8 **pu8PduBuff,u8 *pu8NewSduOrLeftSduFlag)
{
    u8 *pdata = NULL;
	u8 u8Pri = 0;

    //*pu8NewSduOrLeftSduFlag = 0;   
    //osa_obtain_mutex(g_WNU_MutexSemTxSdu,OSA_WAIT_FOREVER);
    #if 0
    if(C_SYS_ERR == semTake(g_WNU_MutexSemTxSdu,WAIT_FOREVER))   
    {
        return NULL;
	}
    #endif
	pdata = WNU_GetPdchPdu(u8SubNetFlag,u16dpid, pu16Dpidnext,pu16SourceId,pu16DestId, pu16Datalen,u8Pri,pu8PduBuff,pu8NewSduOrLeftSduFlag);

    //osa_release_mutex(g_WNU_MutexSemTxSdu);
    
	//semGive(g_WNU_MutexSemTxSdu);

    if(NULL == pdata)
    {
        *pu16Datalen = 0;
        *pu16Dpidnext = U16_INVALID;
        *pu8PduBuff = NULL;		
    }
    
    return pdata; 
}

/*******************************************************************************
* 函数名称: MAC_PopSdu
*
* 功能说明: MAC组帧后，WNU更新或删除该数据包
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230608	liujisheng		创建基础版本
*******************************************************************************/
SYS_STATUS MAC_PopSdu(u16 u16Dpid,u16 u16Datalen,u8 *pu8PduBuff,u8 *u8Pttflag)
{
    u8 u8addrType = 0;
    STRU_WNU_SDU_PRI *pstruWnuSduPri = NULL;
    STRU_WNU_SDU_PRI_NODE *pstruSduPriNode = NULL;
	
	*u8Pttflag = 0;
    if (NULL == pu8PduBuff)
    {
        AOM_DebugInfo("MAC_PopSdu:point NULL\n");
        return C_SYS_ERR;
	}
	#if 0
    if(C_SYS_ERR == semTake(g_WNU_MutexSemTxSdu,WAIT_FOREVER))   
    {
        return C_SYS_ERR;
	}	
	#endif
    STRU_WNU_SDU_DATA *pstruWnuSduData = (STRU_WNU_SDU_DATA *)pu8PduBuff;
	STRU_WNU_SDU_ATTRIBUTE *pstruWnuSduAttribute = &(pstruWnuSduData->struWnuSduAttribute);

    AOM_DebugInfo("MAC_PopSdu:srcid=%d,dstid=%d\n",pstruWnuSduAttribute->u16SrcId,pstruWnuSduAttribute->u16DstId);
	
	if (u16Datalen > pstruWnuSduAttribute->u16SduDataLength)
	{
	    AOM_DebugInfo("MAC_PopSdu:Datalen err!Datalen=%d,u16SduDataLength=%d\n",u16Datalen,pstruWnuSduAttribute->u16SduDataLength);
		//semGive(g_WNU_MutexSemTxSdu);
        return C_SYS_ERR;
	}
    if (u16Datalen == pstruWnuSduAttribute->u16SduDataLength)
    {
		if (0 == pstruWnuSduAttribute->u8Pri)
		{
            *u8Pttflag = 1;
		}
		u8addrType = WNU_ALL_ADDR;
        pstruWnuSduPri = WNU_GetSduRoadList(u8addrType,pstruWnuSduAttribute);
        pstruSduPriNode = WNU_GetSduRoadNode(pstruWnuSduData,pstruWnuSduPri);		
		WNU_DeleteSduData(WNU_ALL_ADDR,pstruWnuSduData,pstruWnuSduPri,pstruSduPriNode);
	}
	else
	{
        pstruWnuSduAttribute->u16SduDataLength -= u16Datalen;
		pstruWnuSduData->u16Sduoffset += u16Datalen;
		//memmove(pstruWnuSduData->pu8SduData,pstruWnuSduData->pu8SduData+u16Datalen,pstruWnuSduAttribute->u16SduDataLength);

	}

    //semGive(g_WNU_MutexSemTxSdu);
    return  C_SYS_OK;

}

/*******************************************************************************
* 函数名称: WNU_GetBufferNum
*
* 功能说明: WNU获取缓存队列中的总包数
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230614	liujisheng		创建基础版本
*******************************************************************************/
u32 WNU_GetBufferNum()
{
    return (g_WNU_SDU_List.u16MaxBuffNum);
}
#if 0
/*******************************************************************************
* 函数名称: Wnu_print_linklist
*
* 功能说明: WNU打印缓存的数据链表
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230609	liujisheng		创建基础版本
*******************************************************************************/
void Wnu_print_linklist()
{
    STRU_WNU_SDU_DATA *pstruWnuSduData = NULL;
	STRU_WNU_TX_SDU *pstruWnuTxSdu = NULL;
	STRU_WNU_SDU_ATTRIBUTE *pstruWnuSduAttribute = NULL;
	u16 u16Count = 0;
    if(C_SYS_ERR == semTake(g_WNU_MutexSemTxSdu,WAIT_FOREVER))   
    {
        return;
	}     
    pstruWnuTxSdu = &(g_WNU_SDU_List.struSingleBrdcstList);

    if(0 == pstruWnuTxSdu->u16DListNum)
    {
        AOM_DebugInfo("Wnu_print_linklist:u16DListNum=0\n");
		semGive(g_WNU_MutexSemTxSdu);
        return;
    }
	
	AOM_DebugInfo("Wnu_print_linklist:u16DListNum=%d\n",pstruWnuTxSdu->u16DListNum);
	
	pstruWnuSduData = (STRU_WNU_SDU_DATA  *)pstruWnuTxSdu->struDLList.pstHead;
    while(pstruWnuSduData)
    {
        pstruWnuSduAttribute = &(pstruWnuSduData->struWnuSduAttribute);
        AOM_DebugInfo("u16Count=%d,srcid=%d,dstid=%d,datalen=%d,sduflag=%d,dataflag=%d\n",u16Count,pstruWnuSduAttribute->u16SrcId,pstruWnuSduAttribute->u16DstId,pstruWnuSduAttribute->u16SduDataLength,
			pstruWnuSduAttribute->u8SduOrPdu,pstruWnuSduAttribute->u8DataFlag);
		{
            pstruWnuSduData = pstruWnuSduData->struNextDLNode.pstNext;
			u16Count++;
		}

	}

    semGive(g_WNU_MutexSemTxSdu);
    return; 
}

/*******************************************************************************
* 函数名称: Wnu_test_sendData
*
* 功能说明: WNU测试发送数据，缓存到本地数据链表中
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230609	liujisheng		创建基础版本
*******************************************************************************/
void Wnu_test_sendData()
{
    u16 u16MsgLen = 0;
	s32 s32Ret = 0;
	u8 au8McmWnuIpData[1024] = {0x45,0x00,0x01,0x7e,0x29,0x3a,0x40,0x00,0x40,0x11,
		                        0x8b,0x4c,0xc0,0xa8,0x01,0x04,0xc0,0xa8,0x02,0x02,
		                        0x16,0x34,0x16,0x34,0x01,0x6a,0xf6,0x34,0x00};
	STRU_MCMWNU_IP_DATA_REQ  struMcmWnuIpDataReq; 

	struMcmWnuIpDataReq.struMsgHeader.u16MsgType = O_MCMWNU_IP_DATA_REQ;
	struMcmWnuIpDataReq.struMsgHeader.u16MsgLength = 1024;
	SP_GetSfnTsn(&struMcmWnuIpDataReq.struMsgHeader.u16SuperFrameNum, &struMcmWnuIpDataReq.struMsgHeader.u16FrameNum, 
		&struMcmWnuIpDataReq.struMsgHeader.u16TimeSlotNum);
	u16MsgLen = struMcmWnuIpDataReq.struMsgHeader.u16MsgLength + sizeof(STRU_MSG_HEADER);
	memcpy(struMcmWnuIpDataReq.au8IpData,au8McmWnuIpData,1024);
	s32Ret = SP_Tx(C_MODULE_ID_WNL_WNU, C_MODULE_ID_WNL_WNU, O_MCMWNU_IP_DATA_REQ, &struMcmWnuIpDataReq, u16MsgLen, 0);
	if (C_SYS_OK != s32Ret)
	{
		AOM_DebugInfo("Wnu_test_sendData:sp_tx[C_MODULE_ID_WNL_WNU] fail!\n");
		return;
	}

    return; 
}
#endif
void WNU_SplitPTT()
{
     u16 u16offset = 0;

     if (g_u8splitnum < C_HL_PTT_SPLIT_NUM)
     {

         u16offset = 800*g_u8splitnum;
         memcpy(g_pu8wnudata+u16offset,(u8 *)(0x40000000+u16offset),800);
         g_u8splitnum++;
     }
     return;
}