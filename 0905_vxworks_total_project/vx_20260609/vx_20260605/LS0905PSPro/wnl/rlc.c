
/******************************* 包含文件声明 *********************************/

#include "rlc.h"
#include "wnc_rrm.h"

#undef FILEID
#define FILEID        61802
/******************************* 局部宏定义 ***********************************/
#define _FILE_        ("rlc_um.c")

/******************************* 全局变量定义/初始化 **************************/
STRU_HL_HEADER_INFO g_struRlcSubpduMsgHeader = {0};/*值*/
STRU_HL_HEADER_INFO g_struRlcSubpduMsgReduceHeader = {0};

STRU_RLC_UL_INS g_astruRlcUlIns[C_MAX_RB_NUM] = {0};
STRU_RLC_DL_INS g_astruRlcDlIns[C_MAX_RB_NUM] = {0};
u8  g_au8FI[2] = {0};//liujisheng add g_u8FI[0]表示FI的第一个比特值，g_u8FI[1]表示FI的第二个比特值
u32 g_u32RlcTxNum = 0;
u32 g_u32RlcRxNum = 0;
u32 g_u32RlcReportNum = 0;
u32 g_u32RlcTxDataLenShort = 0;
u32 g_u32RlcTxDataLenLong = 0;
u32 g_u32RlcLostNum = 0;
u32 g_au32LostSlot[64]={0};



extern u16 g_au16SubPduHeaderValue[];

extern STRU_RLC_DATA_COUNT g_struRlcDataCount[C_HL_MAX_NODE_NUM + 1];

extern u8 g_uc_write_ad_data_flag;
/******************************* 局部常数和类型定义 ***************************/


/******************************* 局部函数原型声明 *****************************/
SYS_STATUS RLC_UM_ParseSubPDUHeader(u8 *pu8Subpdu,u16 u16SubpduSize,STRU_UM_RX_PARSE_INFO *pstruUmRxParseInfo);
void RLC_UM_RxParseSubpduForData(STRU_RLC_UL_INS *pstruRxEntity, u8* pu8Subpdu,u16 u16SubpduSize,u16 u16RealSrcId,STRU_UM_RX_PARSE_INFO *pstruUmRxParseInfo);
void RLC_UM_RxParseSubpdu(STRU_RLC_UL_INS *pstruRxEntity,u8 *pu8Subpdu, u16 u16SubpduSize,u16 u16RealSrcId);
u16 RLC_UM_CalcLeftSize(u32 u32PduSize);
void RLC_UM_UpdateSubpduHeaderLI(u16 u16LI);
void RLC_UM_UpdateSubpduDataAndHeaderLI(STRU_HL_PROTOCAL_DATA_UNIT *pstruL2ProtocalDataUnit, u8 *pu8SDUData, u16 u16SDUDataLen);
void RLC_UM_PackSubpduToPDU(STRU_RLC_PACK_PARA *pstruRlcPackPara,STRU_RLC_DL_INS *pstruTxEntity);
SYS_STATUS RLC_UM_RxParseSubpduLI(u8 *pu8Subpdu, u16 u16SubpduSize, u16 *pu16LIPosIndex,u8 *pu8LINum, u16 *pu16LI);
SYS_BOOL RLC_UM_PackDataToSubpdu(u8 *pu8SDUdata,u16 u16SDUDataLen,u32 u32PduTFISize,u16 * pu16PopByteNum);
//void RLC_UM_UpdateSN(u32 u32PchType,u16 u16DstId, u8 u8RbId, u8 u8SubNetFlag, u16 u16PttGroupId,u16 u16LinkId);
void RLC_LostDataCount(STRU_UM_RX_PARSE_INFO *pstruUmRxParseInfo,u16 u16RealSrcId,u16 u16VrUs);


/******************************* 函数实现 *************************************/


/******************************************************************************
* 函数名称: RLC_TxDataToUlr
*
* 功能说明: 正常模式下RLC将收到的数据发送给高层
*
*******************************************************************************/
void RLC_TxDataToUlr(u16 u16SrcId, u16 u16DstId, u8 u8RbId, u16 u16DataLength, u8 *pu8Data,u8 u8subnetflag)
{
    u16 u16CurrentSfn = 0; /*当前帧号*/
    u16 u16CurrentTsn = 0; /*当前时隙号*/
	static u8 u8count = 0;
	
    if (C_SYS_NULL == pu8Data)
    {
        
        return;
    } 
	
    AOM_DebugInfo("RLC_TxDataToUlr:u16SrcId=%d,u16DstId=%d,u8RbId=%d,u16DataLen=%d,data:0x%x,0x%x,0x%x,0x%x,0x%x\n",
        u16SrcId,u16DstId,u8RbId,u16DataLength,pu8Data[0],pu8Data[1],pu8Data[2],pu8Data[3],pu8Data[4]);
	
    if (0 == u8RbId)
    {
        if (u16DataLength < C_HL_PTT_DATA_LEN)
        {
            memset((void*)(pu8Data+u16DataLength),0,C_HL_PTT_DATA_LEN-u16DataLength);
            memcpy((void*)0x40010000,pu8Data,C_HL_PTT_DATA_LEN);

			g_u32RlcTxDataLenShort++;
		}
		else if (u16DataLength > C_HL_PTT_DATA_LEN)
		{
	        memcpy((void*)0x40010000,pu8Data,C_HL_PTT_DATA_LEN);
			g_u32RlcTxDataLenLong++;
		}
		else
		{
            memcpy((void*)0x40010000,pu8Data,u16DataLength);
		}
	    g_uc_write_ad_data_flag = 1;
        g_u32RlcReportNum++;
    }
	else
	{
	    u8count++;
	    if (2 == u8count || 4 == u8count)
	    {
            //return;
		}
	    WnuRxRlcDataInd(pu8Data,u16DataLength,u8RbId,u8subnetflag,u16SrcId,u16DstId);

	}

    return;
}


/*******************************************************************************
* 函数名称: RLC_UM_PackDataToSubpdu
*
* 功能说明: 把数据打包成Subpdu头与数据分离的包
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pstruRlcSubpduLI      STRU_RLC_SUBPDU_HEADER_LI *      输入         xxxxx
* pstruSubpduEmbryoInfo   STRU_RLC_SUBPDU_EMBRYO_INFO *
* pu8data                         u8 *
* u16DataLen                    u16
* u32PduSize                    u32
* pstruFifoHeader              STRU_RLC_CONTROL_INFO *
* pu16PopByteNum            u16 *
*
* 函数返回: SYS_BOOL
* 说    明: 
*******************************************************************************/
SYS_BOOL RLC_UM_PackDataToSubpdu(u8 *pu8SDUdata,u16 u16SDUDataLen,u32 u32PduTFISize,u16 * pu16PopByteNum)
{
    SYS_BOOL bComplete = FALSE;

    u16 u16LeftPDUSize = 0;

 
    /*Parameter validity check*/
    if ((C_SYS_NULL == pu8SDUdata) \
        || (C_SYS_NULL == pu16PopByteNum))
    {
        //ALARM(ALARM_RLC_INVALID_PARAM,ALARM_LEVEL_MINOR,0,0,0,0);    //入参无效
        return FALSE;
    }
    
    *pu16PopByteNum = 0 ;
    
    /*LI标志位置1，表示后面还有LI*/
    //pstruRlcSubpduLI->au8SubPduHeaderLI[u16SubpduHeaderLiIndex - 1]  |= 1;    
    
    /*计算Pdu中已用空间的大小*/
    //u16UsedSizeOfSubpdu = HL_ProtocolManage_CalcUesdSize(&g_struRlcSubpduInfo);
    //u16UsedSizeOfPdu = HL_ProtocolManage_CalcUesdSize(pstruPDUInfo);
    u16LeftPDUSize = RLC_UM_CalcLeftSize(u32PduTFISize);

    if (U16_INVALID == u16LeftPDUSize)
    {
        //ALARM(ALARM_RLC_INVALID_PARAM, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
        //return FALSE;
        return TRUE;
    }

    if (u16LeftPDUSize < C_SID_AND_F_BYTE_NUM - 1)
    {
        bComplete = TRUE;
        return bComplete;
    }
    /*从缓存区取出的SDU长度*/   
    if (u16SDUDataLen > 0) 
    {            
        /*剩余的空间能够放下SDU以及一个标识此SDU结束的LI,且还有剩余空间*/
        if (u16LeftPDUSize > u16SDUDataLen + C_SID_AND_F_BYTE_NUM)
        {       
            /*把LI放到Subpdu头信息数组*/
            /*把SDU数据拷贝到Subpdu数据数组*/
            RLC_UM_UpdateSubpduDataAndHeaderLI(&g_struRlcSubpduInfo, pu8SDUdata, u16SDUDataLen);
                            
            /*记录将要从FIFO中Pop出来的数据*/
            *pu16PopByteNum = u16SDUDataLen;

            g_au8FI[1] = 0;
        }      
        /*剩余空间刚好能放下SDU，或者还有一个字节或两个字节的空闲*/
        else if ((u16LeftPDUSize >=  u16SDUDataLen)&&(u16LeftPDUSize <= C_SID_AND_F_BYTE_NUM + u16SDUDataLen))
        {                       
            /*把SDU数据拷贝到Subpdu 数据数组*/
            HL_ProtocolManage_UpdateProtocalData(&g_struRlcSubpduInfo, pu8SDUdata, u16SDUDataLen);
                        
            /*记录将要从FIFO中Pop出来的数据*/
            *pu16PopByteNum = u16SDUDataLen;
            g_au8FI[1] = 0;
            /*该PDU已经组织完毕*/
            bComplete = TRUE;
        }
        /*剩余空间只能放下部分SDU*/
        else
        {
                        
            if (u16LeftPDUSize > 0)
            {   

                /*把SDU中长u16SizeOfFreeSpace的数据拷贝到Subpdu数据数组*/
                HL_ProtocolManage_UpdateProtocalData(&g_struRlcSubpduInfo, pu8SDUdata, u16LeftPDUSize);

                /*记录将要从FIFO中Pop出来的数据*/
                *pu16PopByteNum = u16LeftPDUSize;
                g_au8FI[1] = 1;
                /*该PDU已经组织完毕*/
                bComplete = TRUE;
            }
        }
    }
    return bComplete;
}


/*******************************************************************************
* 函数名称: RLC_Um_AssembleSubpduData
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pu8data                  u8 *      输入         xxxxx
* u16datalen              u16
* u32PduSize             u32
* pu16PopByteNum    u16 *
*
* 函数返回: s32
* 说    明: 0,  成功；1，失败；
*******************************************************************************/
SYS_BOOL RLC_UM_AssembleSubpduData(u8 *pu8data,u16 u16datalen,u32 u32PduSize,u16 *pu16PopByteNum)
{
    SYS_BOOL bComplete = FALSE;

    if ((C_SYS_NULL == pu8data) || (C_SYS_NULL == pu16PopByteNum))
    {
        return bComplete;
    }

    /*组数据*/
    bComplete = RLC_UM_PackDataToSubpdu(pu8data,u16datalen,u32PduSize, pu16PopByteNum);

    return bComplete;
}

/*******************************************************************************
* 函数名称: RLC_UM_CalcLeftSize
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* u32PduSize      u32      输入         xxxxx
* pu16LeftSize    u16 *
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
u16 RLC_UM_CalcLeftSize(u32 u32PduSize)
{
    //u16 u16Index = 0;
    u16 u16PDULength = 0;
    u16 u16LeftSize = 0;
    u16 u16TempPDULength = 0;
    STRU_HL_PROTOCAL_DATA_UNIT *pstruPDUInfo = &g_struMacPduInfo;

	if (NULL == pstruPDUInfo)
	{
        return U16_INVALID;
	}

    u16TempPDULength = HL_ProtocolManage_CalcUesdSize(pstruPDUInfo);

    if (U16_INVALID == u16TempPDULength)
    {
        //ALARM(ALARM_RLC_INVALID_PARAM, ALARM_LEVEL_MINOR, u32PduSize, 0, 0, 0);
        return U16_INVALID;
    }
    
    /*已组好PDU长度*/
    u16PDULength += u16TempPDULength;

    /*正在组RLC_subpdu胚胎里的数据长度*/
    //u16PDULength += HL_ProtocolManage_CalcUesdSize(&g_struRlcSubpduInfo);

    u16TempPDULength = HL_ProtocolManage_CalcUesdSize(&g_struRlcSubpduInfo);

    if (U16_INVALID == u16TempPDULength)
    {
        //ALARM(ALARM_RLC_INVALID_PARAM, ALARM_LEVEL_MINOR, u32PduSize, 0, 0, 0);
        return U16_INVALID;
    }

    u16PDULength += u16TempPDULength;

    /*正在组RLC_subpdu的SID长度*/
    if (g_struRlcSubpduInfo.u16HeaderLength > 0)
    {
        u16PDULength += C_SID_AND_F_BYTE_NUM;
    }

    if (u16PDULength <= (u16)u32PduSize)
    {
        u16LeftSize = (u16)u32PduSize - u16PDULength;
    }
    else
    {
        /*打包PDU 时缓冲区溢出*/
        AOM_DebugInfo("RLC_PDU_BUFFER_OVERFLOW:u16PDULength=%d,u32PduSize=%d\n",u16PDULength, u32PduSize);
        u16LeftSize = U16_INVALID;
        
    }

    return u16LeftSize;
}


/*******************************************************************************
* 函数名称: RLC_Um_AssemblePDU
*
* 功能说明: 建链业务模式下,
*                         将对应buffer中的数据按照协议体制组包为相应的SUBPDU
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pu8Data          u8 *      输入         xxxxx
* u16Datalen      u16
* pstruTxEntity    STRU_HL_ENTITY *
* pvoidPara        void *
*
* 函数返回: SYS_STATUS
* 说    明: 
*******************************************************************************/
SYS_BOOL RLC_UM_AssemblePDU(STRU_RLC_DL_INS *pstruTxEntity, u8 *pu8SDUData, u16 u16SDUDatalen,u8 u8NewSduOrLeftSduFlag, 
    void *pvoidPara)
{
    u16 u16PopByteNum = 0;
    //STRU_UM_TX_ENTITY    *pstruUMTxEntity = C_SYS_NULL;
    SYS_BOOL bComplete = FALSE;
    u32 u32PduSize = U32_INVALID;
    //u32 u32Index = 0;
    //STRU_HL_PROTOCAL_DATA_UNIT *pstruPDUInfo = RLC_GetPduInfo();
    STRU_RLC_PACK_PARA *pstruRlcPackPara = C_SYS_NULL;

    if ((C_SYS_NULL == pstruTxEntity) || (C_SYS_NULL == pu8SDUData) || (C_SYS_NULL == pvoidPara))
    {

        return FALSE;
    }

    pstruRlcPackPara = (STRU_RLC_PACK_PARA *)pvoidPara;

	u32PduSize = g_au32DpchTfiByte[pstruRlcPackPara->u8TFI];

    g_struRlcSubpduInfo.u16HeaderLength = g_struRlcSubpduMsgReduceHeader.u8HeaderLen;

    /*如果从缓存区取出的数据与上次取出的数据的属性一致的话，继续组入subpdu,否则组入新的subpdu,将前一subpdu组入MAC PDU中*/
    if ((pstruRlcPackPara->u16DstId == g_au16SubPduHeaderValue[0])&&(pstruRlcPackPara->u8RbId == g_au16SubPduHeaderValue[3]))
    {
        /*同一包数据*/
        g_au16SubPduHeaderValue[4] = (pstruTxEntity->u16VtUs<<1) + 1;//Vtvs 实体中的
        bComplete = RLC_UM_AssembleSubpduData(pu8SDUData, u16SDUDatalen, u32PduSize, &u16PopByteNum);
    }
    else
    {

        /*SUBPDU第一包更新当前属性值*/
        if (0 == g_struRlcSubpduInfo.u16DataLength)
        {
            g_au8FI[0] = u8NewSduOrLeftSduFlag;
       
            g_au16SubPduHeaderValue[4] = (pstruTxEntity->u16VtUs<<1) + 1;//Vtvs 实体中的
            /*更新当前属性值*/
            g_au16SubPduHeaderValue[0] = pstruRlcPackPara->u16DstId;
            g_au16SubPduHeaderValue[3] = pstruRlcPackPara->u8RbId;

            //if (C_HL_RB_UM_PTTVOICE == g_au16SubPduHeaderValue[3])//modify by weizr 20180322
            {
                //g_u16SubPduHeaderPttSubnet = pstruRlcPackPara->u8SubNetFlag;
                //g_u16SubPduHeaderPttGroupId = pstruRlcPackPara->u16PttGroupId;
            }
			
            bComplete = RLC_UM_AssembleSubpduData(pu8SDUData,u16SDUDatalen,u32PduSize,&u16PopByteNum);
            /*更新SN*/  
            //pstruUMTxEntity->u16VtUs++;
        }
        else/*SUBPDU非第一包*/
        {
            
            /*先把已经组好的SUBPDU填入PDU中，再组新的SUBPDU*/
            /*把subpdu胚胎组好*/
            RLC_UM_PackSubpduToPDU(pstruRlcPackPara,pstruTxEntity);
            /*更新SN*/       
            //pstruUMTxEntity->u16VtUs++;
            //RLC_UM_UpdateSN(pstruRlcPackPara->u32PCHType, g_au16SubPduHeaderValue[4], 
               // (u8)g_au16SubPduHeaderValue[3], (u8)g_u16SubPduHeaderPttSubnet, g_u16SubPduHeaderPttGroupId);
            
            g_au8FI[0] = u8NewSduOrLeftSduFlag;
            /*更新当前属性值*/
            g_au16SubPduHeaderValue[0] = pstruRlcPackPara->u16DstId;
            g_au16SubPduHeaderValue[3] = pstruRlcPackPara->u8RbId;

            g_au16SubPduHeaderValue[4] = (pstruTxEntity->u16VtUs<<1) + 1;//Vtvs 实体中的

            //if (C_HL_RB_UM_PTTVOICE == g_au16SubPduHeaderValue[3])   
            {
                //g_u16SubPduHeaderPttSubnet = pstruRlcPackPara->u8SubNetFlag;
                //g_u16SubPduHeaderPttGroupId = pstruRlcPackPara->u16PttGroupId;
            }

            bComplete = RLC_UM_AssembleSubpduData(pu8SDUData,u16SDUDatalen,u32PduSize,&u16PopByteNum);

        }
    }

    pstruRlcPackPara->u16PackSDULen = u16PopByteNum;
    pstruRlcPackPara->u16LeftSize = RLC_UM_CalcLeftSize(u32PduSize);

    if (U16_INVALID == pstruRlcPackPara->u16LeftSize)
    {
        AOM_DebugInfo("RLC_UM_AssemblePDU:u32PduSize=%d\n",u32PduSize);
        bComplete = TRUE;
        return bComplete;
    }
    

    /*组好之后*/
    if (bComplete)
    {
        /*把subpdu胚胎组到PDU中*/
        RLC_UM_PackSubpduToPDU(pstruRlcPackPara,pstruTxEntity);
    }
    
    return bComplete;
    
}

/******************************************************************************
* 函数名称:  RLC_ParseUMHeader
*
* 功能说明: 解析UM数据Subpdu_header
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pu8Subpdu      u8 *      输入         xxxxx
* u16SubpduSize   u16
* STRU_UM_RX_PARSE_INFO *pstruUmRxParseInfo
*
* 函数返回: SYS_STATUS
* 说    明: 
*******************************************************************************/
SYS_STATUS RLC_UM_ParseSubPDUHeader(u8 *pu8Subpdu,u16 u16SubpduSize,STRU_UM_RX_PARSE_INFO *pstruUmRxParseInfo)
{
    STRU_SUBPDU_HEADER_INFO struSubpduHeaderInfo = {0};
    STRU_SUBPDU_HEADER_REDUCE_INFO struSubpduHeaderReduceInfo = {0};
    u16 au16OutputValue[C_HL_HEADER_PARA_MAX_NUM] = {0};
    u16 u16LIPosIndex = 0;
    u16 u16RbId = 0;

    if ((C_SYS_NULL == pu8Subpdu) || (C_SYS_NULL == pstruUmRxParseInfo))
    {
        //ALARM(ALARM_RLC_NULL_POINTER, 3, u16SubpduSize, 0, 0, 0);
        return C_SYS_ERR;
    }

    u16LIPosIndex = pstruUmRxParseInfo->u16Index;
#if 0
    /*先解固定头部分*/
    HL_ProtocolManage_GetHeaderValueForParse(pu8Subpdu,&g_struRlcSubpduMsgHeader,au16OutputValue);

    if (C_SYS_NULL == SP_Memcpy(&struSubpduHeaderInfo,au16OutputValue,sizeof(STRU_SUBPDU_HEADER_INFO)))
    {
        ALARM(ALARM_COPY_FAIL, 3, sizeof(STRU_SUBPDU_HEADER_INFO), 0, 0, 0);
        return C_SYS_ERR;
    }

    pstruUmRxParseInfo->u8RbId = (u8)(struSubpduHeaderInfo.u16RbId);
    pstruUmRxParseInfo->u16LinkId = struSubpduHeaderInfo.u16LinkId;
    pstruUmRxParseInfo->u16DstId = struSubpduHeaderInfo.u16DstId;   
    pstruUmRxParseInfo->u16FI = (struSubpduHeaderInfo.u16HeadFI<<1) + struSubpduHeaderInfo.u16TailFI;//liujisheng add 20180418
#endif

    {
        /*先解固定头部分*/
	    #if 0
        HL_ProtocolManage_GetHeaderValueForParse(pu8Subpdu,&g_struRlcSubpduMsgReduceHeader,au16OutputValue);

        if (C_SYS_NULL == memcpy(&struSubpduHeaderReduceInfo,au16OutputValue,sizeof(STRU_SUBPDU_HEADER_REDUCE_INFO)))
        {
            //ALARM(ALARM_COPY_FAIL, 3, sizeof(STRU_SUBPDU_HEADER_REDUCE_INFO), 0, 0, 0);
            return C_SYS_ERR;
        }
        #endif
        pstruUmRxParseInfo->u8RbId = (pu8Subpdu[1] & 0x30)>>4;
        pstruUmRxParseInfo->u16DstId = pu8Subpdu[0];

        pstruUmRxParseInfo->u16FI = (pu8Subpdu[1])>>6;

    }
    /*先解固定头部分*/
    if (1 == pstruUmRxParseInfo->u16SNFlag)
    {
        if (C_SYS_OK != RLC_UM_RxParseSubpduLI(pu8Subpdu, u16SubpduSize, &u16LIPosIndex, &(pstruUmRxParseInfo->u8LINum), 
            pstruUmRxParseInfo->au16LI))
        {
            AOM_DebugInfo("RLC_RX_SUBPDU_HEADER_ERROR:LINum=%d,LISum=%d,u16Index=%d,u16SN=%d\n",pstruUmRxParseInfo->u8LINum, pstruUmRxParseInfo->u16LISum, 
                pstruUmRxParseInfo->u16Index, pstruUmRxParseInfo->u16SN);
            return C_SYS_ERR;
        }
    }
    else
    {
        pstruUmRxParseInfo->u8LINum = 1;
        pstruUmRxParseInfo->au16LI[0] = u16SubpduSize - u16LIPosIndex;

        if (u16SubpduSize <= u16LIPosIndex)
        {
            AOM_DebugInfo("RLC_SUBPDU_LEN_ERROR:u16SubpduSize=%d,u16LIPosIndex=%d\n",u16SubpduSize, u16LIPosIndex);        
        }
        
    }
    
    pstruUmRxParseInfo->u16Index = u16LIPosIndex;
    return C_SYS_OK;
}
/*******************************************************************************
* 函数名称: RLC_RxParseUmSubpduForData
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pu8Subpdu      u8 *      输入         xxxxx
* u16RealSrcId   u16
* u16SubpduSize   u16
* u8RbId               u8
* u8LinkID            u8
* u16LISum          u16
* pu16LI               u16 *
* u16DstId             u16
* u16Index            u16
* u8LINum             u8
* pstruUmRxEntityInfoForData   STRU_UM_RX_ENTITY *
* pstruMeasureInfo                  STRU_RLC_MEASURE_INFO *
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void RLC_UM_RxParseSubpduForData(STRU_RLC_UL_INS *pstruRxEntity, 
    u8 *pu8Subpdu, u16 u16SubpduSize, u16 u16RealSrcId, STRU_UM_RX_PARSE_INFO *pstruUmRxParseInfo)
{
    u8 u8Index = 0;
    u16 u16LeftSize = 0;
    u16 u16TmpDataLen = 0;
    u16 u16DataPos = 0;
    u16 u16FI = 0;
    u16 u16AssembleDataLen = 0;
    u16 u16LeftSduLen = 0;
    u8 *pu8Assemble = NULL;
    u16 u16CurrentSfn = 0;
    u16 u16CurrentTsn = 0;
	u8 u8subnetflag = 0;


    if ((1 > u16RealSrcId) || (C_HL_MAX_NODE_NUM < u16RealSrcId))
    {
        
        return;
    }
    u8subnetflag = (u8)((pstruRxEntity->u32EntityID&0x000000FF)>>7);
    /*得到数据起始位置*/
    u16DataPos = pstruUmRxParseInfo->u16Index;
    pu8Subpdu += u16DataPos;
    if (pstruUmRxParseInfo->u16SN != pstruRxEntity->u16VrUs)
    {
        //if (pstruUmRxParseInfo->u16SN < pstruUmRxEntityInfoForData->u16VrUs)
        if((pstruUmRxParseInfo->u16SN + C_HL_MAX_SEQUENCE_NUM - pstruRxEntity->u16VrUs  + 500) % C_HL_MAX_SEQUENCE_NUM <  500)
        {

            if ((pstruUmRxParseInfo->u16SN + 1) % C_HL_MAX_SEQUENCE_NUM == pstruRxEntity->u16VrUs)
            {
                return;
            }
            //return;
        }
  
        //if (0 == u16CurrentSfn%2)
        {

        AOM_DebugInfo("RlcLostSn:SrcId=%d Rb=%d DstId=%d CurSN=%d VrUs=%d\n",u16RealSrcId,pstruUmRxParseInfo->u8RbId,pstruUmRxParseInfo->u16DstId,
			pstruUmRxParseInfo->u16SN,pstruRxEntity->u16VrUs);
		g_au32LostSlot[g_u32RlcLostNum%64] = g_u32RxAirTsn;
	    g_u32RlcLostNum++;
		}		
        RLC_LostDataCount(pstruUmRxParseInfo,u16RealSrcId,pstruRxEntity->u16VrUs);
        /*清空重组缓冲区*/
        //if (pstruRxEntity->struAssembleSdu.u16DataLen > 0)
        if ((pstruRxEntity->struAssembleSdu.u16DataLen > 0)&&(0 != pstruUmRxParseInfo->u8RbId))
        {
            if (C_SYS_NULL == memset(pstruRxEntity->struAssembleSdu.au8SduData, 0, pstruRxEntity->struAssembleSdu.u16DataLen))
            {
                //ALARM(ALARM_MEMSET_FAIL, 3, pstruUmRxEntityInfoForData->pstruAssemblyInfo->u16DataLength, 0, 0, 0);
            }
            pstruRxEntity->struAssembleSdu.u16DataLen = 0;
        }
        pstruRxEntity->u16VrUs = pstruUmRxParseInfo->u16SN;
    }

    u16FI = pstruUmRxParseInfo->u16FI;
    if(pstruUmRxParseInfo->u8LINum > 1)
    {
        /*处理第一个SDU或SDU段*/
        if ((u16FI & 0x2) == 0)
        {
            RLC_TxDataToUlr(u16RealSrcId,pstruUmRxParseInfo->u16DstId, \
                pstruUmRxParseInfo->u8RbId, pstruUmRxParseInfo->au16LI[0], \
                pu8Subpdu,u8subnetflag);    
                
            pu8Subpdu += pstruUmRxParseInfo->au16LI[0];
            
			pstruRxEntity->struAssembleSdu.u16DataLen = 0;
			pstruRxEntity->struAssembleSdu.u8CrcErrNum = 0;
            //if (C_SYS_NULL == memset(&pstruRxEntity->struAssembleSdu, 0,sizeof(STRU_RLC_UL_ASSEMBLE_SDU)))

            

        }
        else if ((u16FI & 0x2) == 2)
        {
            if (pstruRxEntity->struAssembleSdu.u16DataLen > 0)
            {
                u16AssembleDataLen = pstruRxEntity->struAssembleSdu.u16DataLen;
                if (C_SYS_NULL == memcpy(pstruRxEntity->struAssembleSdu.au8SduData + u16AssembleDataLen, pu8Subpdu,pstruUmRxParseInfo->au16LI[0]))
                {
                    //ALARM(ALARM_COPY_FAIL, 3, pstruUmRxParseInfo->au16LI[0], u16AssembleDataLen, 0, 0);
                }
                
                pstruRxEntity->struAssembleSdu.u16DataLen += pstruUmRxParseInfo->au16LI[0];
                if (pstruRxEntity->struAssembleSdu.u16DataLen > C_HL_MAX_SDU_LEN)
                {
                    AOM_DebugInfo("RLC sdu too long:sdulen=%d,Li=%d\n",pstruRxEntity->struAssembleSdu.u16DataLen,
                        pstruUmRxParseInfo->au16LI[0]);
                }                
                RLC_TxDataToUlr(u16RealSrcId,pstruUmRxParseInfo->u16DstId, \
                    pstruUmRxParseInfo->u8RbId, pstruRxEntity->struAssembleSdu.u16DataLen, \
                    pstruRxEntity->struAssembleSdu.au8SduData,u8subnetflag);  
            }
                /*告警:RLC SDU的前半部分丢了，无法组成完整的SDU*/
                //ALARM(ALARM_RLC_SDU_SEGMENT_LOST, ALARM_LEVEL_INDETERMINATE,pstruUmRxEntityInfoForData->struRxEntity.struHLEntity.u32EntityID,pstruUmRxParseInfo->u16SN,pstruUmRxParseInfo->au16LI[0], C_HL_MAX_SDU_LEN);

			pstruRxEntity->struAssembleSdu.u16DataLen = 0;
			pstruRxEntity->struAssembleSdu.u8CrcErrNum = 0;
            //if (C_SYS_NULL == memset(&pstruRxEntity->struAssembleSdu, 0,sizeof(STRU_RLC_UL_ASSEMBLE_SDU)))

            pu8Subpdu += pstruUmRxParseInfo->au16LI[0];
            
            
        }
        
        /*完整的SDU上报*/  
        for(u8Index = 1 ; u8Index < pstruUmRxParseInfo->u8LINum - 1; u8Index++)
        {
            RLC_TxDataToUlr(u16RealSrcId,pstruUmRxParseInfo->u16DstId, \
                pstruUmRxParseInfo->u8RbId, pstruUmRxParseInfo->au16LI[u8Index], \
                pu8Subpdu,u8subnetflag);
            pu8Subpdu += pstruUmRxParseInfo->au16LI[u8Index];

        }

        /*处理最后一个SDU或SDU段*/
        if ((u16FI & 0x1) == 0)
        {
            RLC_TxDataToUlr(u16RealSrcId,pstruUmRxParseInfo->u16DstId, \
                pstruUmRxParseInfo->u8RbId, pstruUmRxParseInfo->au16LI[pstruUmRxParseInfo->u8LINum - 1], \
                pu8Subpdu,u8subnetflag);
            
        }
        else if ((u16FI & 0x1) == 1)
        {
            u16LeftSduLen = pstruUmRxParseInfo->au16LI[pstruUmRxParseInfo->u8LINum - 1];
            pstruRxEntity->struAssembleSdu.u16DataLen = u16LeftSduLen;
            if (C_SYS_NULL == memcpy(pstruRxEntity->struAssembleSdu.au8SduData,pu8Subpdu, u16LeftSduLen))
            {
                
                pstruRxEntity->u16VrUs = (pstruRxEntity->u16VrUs + 1) % C_HL_MAX_SEQUENCE_NUM;
                return;
            }            

        }
    }
    else if (pstruUmRxParseInfo->u8LINum == 1)
    {
        if (0 == u16FI)
        {
            RLC_TxDataToUlr(u16RealSrcId,pstruUmRxParseInfo->u16DstId, \
                pstruUmRxParseInfo->u8RbId, pstruUmRxParseInfo->au16LI[0], \
                pu8Subpdu,u8subnetflag); 
			pstruRxEntity->struAssembleSdu.u16DataLen = 0;
			pstruRxEntity->struAssembleSdu.u8CrcErrNum = 0;
            //if (C_SYS_NULL == memset(&pstruRxEntity->struAssembleSdu, 0,sizeof(STRU_RLC_UL_ASSEMBLE_SDU)))

        }
        else if (1 == u16FI)
        {
            u16LeftSduLen = pstruUmRxParseInfo->au16LI[0];
            pstruRxEntity->struAssembleSdu.u16DataLen = u16LeftSduLen;
            if (C_SYS_NULL == memcpy(pstruRxEntity->struAssembleSdu.au8SduData,pu8Subpdu, u16LeftSduLen))
            {
                
                pstruRxEntity->u16VrUs = (pstruRxEntity->u16VrUs + 1) % C_HL_MAX_SEQUENCE_NUM;
                return;
            }           
        }
        else if (2 == u16FI)
        {
            if (pstruRxEntity->struAssembleSdu.u16DataLen > 0)
            {
                u16AssembleDataLen = pstruRxEntity->struAssembleSdu.u16DataLen;
                if (C_SYS_NULL == memcpy(pstruRxEntity->struAssembleSdu.au8SduData + u16AssembleDataLen, pu8Subpdu,pstruUmRxParseInfo->au16LI[0]))
                {
                    //ALARM(ALARM_COPY_FAIL, 3, pstruUmRxParseInfo->au16LI[0], u16AssembleDataLen, 0, 0);
                }
                pstruRxEntity->struAssembleSdu.u16DataLen += pstruUmRxParseInfo->au16LI[0];

                if (pstruRxEntity->struAssembleSdu.u16DataLen > C_HL_MAX_SDU_LEN)
                {
                    AOM_DebugInfo("RLC sdu too long:sdulen=%d,Li=%d\n",pstruRxEntity->struAssembleSdu.u16DataLen,
                        pstruUmRxParseInfo->au16LI[0]);

                }
                
                RLC_TxDataToUlr(u16RealSrcId,pstruUmRxParseInfo->u16DstId, \
                    pstruUmRxParseInfo->u8RbId, pstruRxEntity->struAssembleSdu.u16DataLen, \
                    pstruRxEntity->struAssembleSdu.au8SduData,u8subnetflag);  
            }
            else
            {
                /*告警:RLC SDU的前半部分丢了，无法组成完整的SDU*/
                //ALARM(ALARM_RLC_SDU_SEGMENT_LOST, ALARM_LEVEL_INDETERMINATE,pstruUmRxEntityInfoForData->struRxEntity.struHLEntity.u32EntityID,pstruUmRxParseInfo->u16SN,pstruUmRxParseInfo->au16LI[0], C_HL_MAX_SDU_LEN);
            }

			pstruRxEntity->struAssembleSdu.u16DataLen = 0;
			pstruRxEntity->struAssembleSdu.u8CrcErrNum = 0;
            //if (C_SYS_NULL == memset(&pstruRxEntity->struAssembleSdu, 0,sizeof(STRU_RLC_UL_ASSEMBLE_SDU)))

        }
        else if (3 == u16FI)
        {
            if (pstruRxEntity->struAssembleSdu.u16DataLen > 0)
            {
                u16AssembleDataLen = pstruRxEntity->struAssembleSdu.u16DataLen;
                if (C_SYS_NULL == memcpy(pstruRxEntity->struAssembleSdu.au8SduData + u16AssembleDataLen, pu8Subpdu,pstruUmRxParseInfo->au16LI[0]))
                {
                    //ALARM(ALARM_COPY_FAIL, 3, pstruUmRxParseInfo->au16LI[0], u16AssembleDataLen, 0, 0);
                }
                pstruRxEntity->struAssembleSdu.u16DataLen += pstruUmRxParseInfo->au16LI[0];

                if (pstruRxEntity->struAssembleSdu.u16DataLen > C_HL_MAX_SDU_LEN)
                {
                    AOM_DebugInfo("RLC sdu too long:sdulen=%d,Li=%d\n",pstruRxEntity->struAssembleSdu.u16DataLen,
                        pstruUmRxParseInfo->au16LI[0]);

                }
                
            }


        }

    }
    else
    {
        /*异常告警*/
        //ALARM(1825, 3, 0, 0, 0, 0);
    }
        
    pstruRxEntity->u16VrUs = (pstruRxEntity->u16VrUs + 1) % C_HL_MAX_SEQUENCE_NUM;
    return;
}


/******************************************************************************
* 函数名称: RLC_RxParseUmSubpdu
*
* 功能说明: 解析UM数据Subpdu
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pu8Subpdu          u8 *      输入         xxxxx
* u16SubpduSize    u16
* u16RealSrcId       u16
* pstruTxEntity       STRU_HL_ENTITY *
* pstruMeasureInfo  STRU_RLC_MEASURE_INFO *
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void RLC_UM_RxParseSubpdu(STRU_RLC_UL_INS *pstruRxEntity, u8 *pu8Subpdu, u16 u16SubpduSize, u16 u16RealSrcId)
{
    STRU_UM_RX_PARSE_INFO struUmRxParseInfo = {0};
    //u32 u32Index = U32_INVALID;
    //u16 u16DataPos = U16_INVALID;
    //u16 u16LeftSize = U16_INVALID;
    u16 u16TempSN = U16_INVALID;
    u16 u16RbId = 0;

	if ((C_SYS_NULL == pu8Subpdu) || (C_SYS_NULL == pstruRxEntity))
	{
        return;
	}

    struUmRxParseInfo.u8LINum = 0;

    struUmRxParseInfo.u16Index = g_struRlcSubpduMsgReduceHeader.u8HeaderLen;

    //u16TempSN = (((u16)(pu8Subpdu[struUmRxParseInfo.u16Index - 2]))<<8);
    u16TempSN = (((u16)(pu8Subpdu[struUmRxParseInfo.u16Index - 2] & 0x0F))<<8);
    u16TempSN += ((u16)(pu8Subpdu[struUmRxParseInfo.u16Index - 1]));
   
    struUmRxParseInfo.u16SN = (u16TempSN>>1);
    struUmRxParseInfo.u16SNFlag = ((u16TempSN)&0x1);
   
    if (C_SYS_OK != RLC_UM_ParseSubPDUHeader(pu8Subpdu,u16SubpduSize,&struUmRxParseInfo))
    {
        AOM_DebugInfo("RLC_UM_ParseSubPDUHeader err,u8LINum=%d,u16LISum=%d,u8RbId=%d,u16DstId=%d\n", struUmRxParseInfo.u8LINum, struUmRxParseInfo.u16LISum, 
            struUmRxParseInfo.u8RbId, struUmRxParseInfo.u16DstId);
        return;
    }


    AOM_DebugInfo("RLC_PARSESUBPDU_INFO:u32EntityID=0x%x,u16SN=%d,u8LINum=%d,u16DstId=%d\n",pstruRxEntity->u32EntityID, struUmRxParseInfo.u16SN,  
                struUmRxParseInfo.u8LINum, struUmRxParseInfo.u16DstId); 
    g_u32RlcRxNum++;
   
    RLC_UM_RxParseSubpduForData(pstruRxEntity,pu8Subpdu,u16SubpduSize,u16RealSrcId,&struUmRxParseInfo);


    //pstruUmRxEntityInfo->u16VrUs = (pstruUmRxEntityInfo->u16VrUs+1)%C_HL_MAX_SEQUENCE_NUM;
    return ;
}


/******************************************************************************
* 函数名称: RLC_UM_SetSubpduHeaderLI
*
* 功能说明: 填写subpduheaderLI
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pu8Subpdu          u8 *      输入         xxxxx
* u16SubpduSize    u16
* u16RealSrcId       u16
* pstruTxEntity       STRU_HL_ENTITY *
* pstruMeasureInfo  STRU_RLC_MEASURE_INFO *
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void RLC_UM_UpdateSubpduHeaderLI(u16 u16LI)
{
    HL_ProtocolManage_UpdateProtocalHeaderLI(&g_struRlcSubpduInfo,u16LI);

    return;
}


/******************************************************************************
* 函数名称: RLC_UM_SetSubpduHeaderLI
*
* 功能说明: 填写subpduheaderLI
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pu8Subpdu          u8 *      输入         xxxxx
* u16SubpduSize    u16
* u16RealSrcId       u16
* pstruTxEntity       STRU_HL_ENTITY *
* pstruMeasureInfo  STRU_RLC_MEASURE_INFO *
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void RLC_UM_UpdateSubpduDataAndHeaderLI(STRU_HL_PROTOCAL_DATA_UNIT *pstruL2ProtocalDataUnit, 
    u8 *pu8SDUData, u16 u16SDUDataLen)
{
    RLC_UM_UpdateSubpduHeaderLI(u16SDUDataLen);

    HL_ProtocolManage_UpdateProtocalData(pstruL2ProtocalDataUnit, pu8SDUData, u16SDUDataLen);

    return;
}


/******************************************************************************
* 函数名称: RLC_UM_PackSubpduToPDU
*
* 功能说明: 把SUBPDU填入PDU中
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pu8Subpdu          u8 *      输入         xxxxx
* u16SubpduSize    u16
* u16RealSrcId       u16
* pstruTxEntity       STRU_HL_ENTITY *
* pstruMeasureInfo  STRU_RLC_MEASURE_INFO *
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void RLC_UM_PackSubpduToPDU(STRU_RLC_PACK_PARA *pstruRlcPackPara,STRU_RLC_DL_INS *pstruTxEntity)
{
    u16 u16FI = 0;
    u16 u16RlcSN = 0;
    u16 au16SubPduReduceHeaderValue[7] = {0};
    STRU_HL_PROTOCAL_DATA_UNIT *pstruPDUInfo = &g_struMacPduInfo;
	if ((NULL == pstruRlcPackPara)||(NULL == pstruTxEntity))
	{
        return;
	}

    if (g_struRlcSubpduInfo.u16DataLength > 0)
    {
        /*先把已经组好的SUBPDU填入PDU中，再组新的SUBPDU*/
        /*把subpdu胚胎组好*/
		#if 0
        if (C_HL_RB_UM_DATA_LINK == g_au16SubPduHeaderValue[3])
        {
            au16SubPduReduceHeaderValue[3] = g_au16SubPduHeaderValue[3];
            au16SubPduReduceHeaderValue[4] = g_au16SubPduHeaderValue[5];//DstID与LinkId在RLC头部先后顺序调整一下，LINKID在前
            au16SubPduReduceHeaderValue[5] = g_au16SubPduHeaderValue[4];
			au16SubPduReduceHeaderValue[6] = g_au16SubPduHeaderValue[6]; 
			g_struRlcSubpduInfo.u16HeaderLength = g_struRlcSubpduMsgHeader.u8HeaderLen;
			//ALARM(ALARM_RLC_PACKSUBPDU_INFO, ALARM_LEVEL_INDETERMINATE,g_au16SubPduHeaderValue[4], g_au16SubPduHeaderValue[5],  
             //      g_au16SubPduHeaderValue[6],g_struRlcSubpduInfo.u16HeaderLength);
            HL_ProtocolManage_PackProtocalDataHeader(&g_struRlcSubpduInfo, au16SubPduReduceHeaderValue, &g_struRlcSubpduMsgHeader, 1,TRUE);
        }
        else
		#endif
        {
            au16SubPduReduceHeaderValue[3] = g_au16SubPduHeaderValue[3];
			#if 0
    	    if (C_HL_RB_UM_PTTVOICE == g_au16SubPduHeaderValue[3])
    	    {
    	    		if(IS_UNICAST_ADDR(pstruRlcPackPara->u16PttGroupId))
    	    		{
	                    au16SubPduReduceHeaderValue[4] = g_au16SubPduHeaderValue[4];

					}
					else
					{
			                    au16SubPduReduceHeaderValue[4] = pstruRlcPackPara->u16PttGroupId;
					}
    	    }
    	    else
			#endif
    	    {     
                au16SubPduReduceHeaderValue[4] = g_au16SubPduHeaderValue[4];
    	    }
            au16SubPduReduceHeaderValue[0] = g_au16SubPduHeaderValue[0];
            g_struRlcSubpduInfo.u16HeaderLength = g_struRlcSubpduMsgReduceHeader.u8HeaderLen;
            HL_ProtocolManage_PackProtocalDataHeader(&g_struRlcSubpduInfo, au16SubPduReduceHeaderValue, &g_struRlcSubpduMsgReduceHeader, 1,TRUE);

        }

        //HL_ProtocolManage_PackProtocalDataHeader(&g_struRlcSubpduInfo, g_au16SubPduHeaderValue, &g_struRlcSubpduMsgHeader, 1,TRUE);
        HL_ProtocolManage_PackProtocalData(&g_struRlcSubpduInfo);
        /*把subpdu填入PDU中*//*填写g_struMacPduInfo值*/   

        /*liujisheng add begin*/
        u16FI = (g_au8FI[0]<<1) + g_au8FI[1];
        u16RlcSN = g_au16SubPduHeaderValue[4]>>1;
       
        //if ((C_HL_RB_UM_DATA == g_au16SubPduHeaderValue[3])||(C_HL_RB_UM_PTTVOICE == g_au16SubPduHeaderValue[3]))
        {
            AOM_DebugInfo("RLC_PACKSUBPDU_INFO:dstid=%d,rbid=%d,rlcsn=%d,FI=%d\n",g_au16SubPduHeaderValue[0],g_au16SubPduHeaderValue[3], u16RlcSN,u16FI); 
            g_u32RlcTxNum++;
        }
        //ALARM(ALARM_RLC_PACKSUBPDU_INFO,ALARM_LEVEL_INDETERMINATE,u16RlcSN,u16FI,g_au8FI[0],g_au8FI[1]); 
        
        g_struRlcSubpduInfo.au8Data[1] |= ((u8)u16FI<<6);//liujisheng add 填入FI字段
		
        HL_ProtocolManage_UpdateProtocalHeaderLI(pstruPDUInfo, g_struRlcSubpduInfo.u16DataLength);
        HL_ProtocolManage_UpdateProtocalData(pstruPDUInfo, g_struRlcSubpduInfo.au8Data, g_struRlcSubpduInfo.u16DataLength);

        /*RLC SubPdu组完后即更新RLC SN*/
		pstruTxEntity->u16VtUs = (pstruTxEntity->u16VtUs + 1)%C_HL_MAX_SEQUENCE_NUM;
        //RLC_UM_UpdateSN(pstruRlcPackPara->u32PCHType, g_au16SubPduHeaderValue[4], 
        //    (u8)g_au16SubPduHeaderValue[3], (u8)g_u16SubPduHeaderPttSubnet, g_u16SubPduHeaderPttGroupId,pstruRlcPackPara->u16LinkId);
    }
    //清空g_struRlcSubpduInfo
    if (C_SYS_NULL == memset(&g_struRlcSubpduInfo, 0x00, sizeof(g_struRlcSubpduInfo)))
    {
       //ALARM(0,0,0,0,0,0);    //需要添加合适的告警号
    }

    g_struRlcSubpduInfo.u16HeaderLength = g_struRlcSubpduMsgReduceHeader.u8HeaderLen;

    if (C_SYS_NULL == memset(g_au16SubPduHeaderValue, 0, sizeof(u16)*7));
    {
       //ALARM(0,0,0,0,0,0);    //需要添加合适的告警号
    }
    
    return;
}


/*******************************************************************************
* 函数名称: RLC_UM_RxParseSubpduLI
*
* 功能说明: 正常状态解析业务LI
*
* 参数说明: 
* 参数名称      类型    输入/输出    描述
* u16SizeOfPDU                   u16      输入         xxxxx
* pu8PDUData                      u8 *      输入
* pstruCCMesureInfo  STRU_PHY_MEASURE_INFO *   输入
* pstruMACTsInfo        STRU_MAC_TS_INFO *   输入
* 函数返回: SYS_STATUS
* 说    明: 
*******************************************************************************/
SYS_STATUS RLC_UM_RxParseSubpduLI(u8 *pu8Subpdu, u16 u16SubpduSize, u16 *pu16LIPosIndex, u8 *pu8LINum, u16 *pu16LI)
{
    u16 u16TempLen = 0; 
    u8 u8LINum = 0;
    u16 u16TempLI = 0;
    u16 u16LIIndex = 0;
    u16 u16Flag = 1;

    if ((C_SYS_NULL == pu8Subpdu) || (C_SYS_NULL == pu16LIPosIndex) || (C_SYS_NULL == pu8LINum) 
        || (C_SYS_NULL == pu16LI))
    {
        //ALARM(ALARM_RLC_NULL_POINTER, 3, u16SubpduSize, 0, 0, 0);
        return C_SYS_ERR;
    }

    u16LIIndex = *pu16LIPosIndex;

    /*解析SUBPDU 头,把所有解析出来LI 保存到数组au16SID中*/
    //ASSERT_VOID(C_SYS_NULL != pu8Subpdu);
    while (1 == u16Flag)
    {
        /*li(14bit) + E字段*/
        /*先得到第一个字节中对应的LI内容*/
        u16TempLI = ((u16)(pu8Subpdu[u16LIIndex])) << 8;
        /*再得到第二个字节中对应的LI内容+ E内容*/
        u16TempLI += ((u16)(pu8Subpdu[u16LIIndex + 1])) ;
        u16Flag = (u16TempLI) & 0x01;
        pu16LI[u8LINum] = u16TempLI >> 1;

        u16TempLen += pu16LI[u8LINum];

        if (u16TempLen > u16SubpduSize)
        {
            AOM_DebugInfo("RLC_SUBPDU_LEN_ERROR:u8LINum=%d,u16TempLen=%d,u16SubpduSize=%d\n", u8LINum, u16TempLen, u16SubpduSize);
            return C_SYS_ERR;
        }

        if (pu16LI[u8LINum] > C_HL_MAX_SDU_LEN)
        {

			AOM_DebugInfo("RLC_LI_TOO_LOOG:u8LINum=%d,pu16LI=%d,u16SubpduSize=%d\n", u8LINum, pu16LI[u8LINum], u16SubpduSize);
        }

        u16LIIndex += 2; 
        u8LINum += 1;
        
        if (u8LINum >= C_RLC_MAX_LI_NUM_PER_SUBPDU)
        {
            //ALARM(ALARM_RLC_RX_TOO_MANY_LI_IN_SUBPDU, ALARM_LEVEL_MINOR, u8LINum, u16TempLen, u16SubpduSize, 0);
            return C_SYS_ERR;
        }
    }

    u16TempLen += u16LIIndex;
    if (u16TempLen > u16SubpduSize)
    {
		AOM_DebugInfo("RLC_SUBPDU_LEN_ERROR1:u8LINum=%d,u16TempLen=%d,u16SubpduSize=%d\n", u8LINum, u16TempLen, u16SubpduSize);
        return C_SYS_ERR;
    }
    
    pu16LI[u8LINum] = u16SubpduSize - u16TempLen;
    if (0 == pu16LI[u8LINum])
    {
       // ALARM(ALARM_RLC_RX_PARSESUBPDU_LASTLI_ZERO, ALARM_LEVEL_MINOR, u16SubpduSize, u16TempLen, u8LINum, 0);
        *pu8LINum = u8LINum;
    }
    else
    {
        *pu8LINum = u8LINum + 1;
    }

    //*pu8LINum = u8LINum;
    //*pu8LINum = u8LINum + 1;
    *pu16LIPosIndex = u16LIIndex;
    return C_SYS_OK;
}
#if 0
/*******************************************************************************
* 函数名称: RLC_UM_UpdateSN
*
* 功能说明: 更新序列号
*
* 参数说明: 
* 参数名称      类型    输入/输出    描述
* u32PchType             u32      输入         xxxxx
* u16DstId                u16       输入
* u8RbId                   u8        输入
* u8SubNetFlag          u8        输入
* u16PttGroupId         u16
* 函数返回: SYS_STATUS
* 说    明: 
*******************************************************************************/
void RLC_UM_UpdateSN(u32 u32PchType,u16 u16DstId, u8 u8RbId, u8 u8SubNetFlag, u16 u16PttGroupId,u16 u16LinkId)
{
    u32 u32EntityID = U32_INVALID;
    STRU_UM_TX_ENTITY    *pstruRLCTransferEntity = C_SYS_NULL;
    STRU_NET_CONFIG_PARA *pstruNetConfigPara = C_SYS_NULL;
    pstruNetConfigPara = MAC_GetAddrOfNetCfgInfo();

    /*获取传输实体*/
    u32EntityID = MAC_TransferEntityManage_CreateKey((ENUM_HL_PCH_TYPE)u32PchType, ENUM_SERVICE_DIRECTION_TX, \
        pstruNetConfigPara->u16NodeId, u16DstId, u8RbId, u8SubNetFlag, u16PttGroupId,u16LinkId);

    /*检查传输实体是否存在，不存在创建*/
    if (FALSE == RLC_TransferEntityManage_CheckAndCreateTransferEntityExist(u32EntityID))
    {
        ALARM(ALARM_MAC_GET_ENTITY_ERR, ALARM_LEVEL_INDETERMINATE, u32EntityID, 0, 0, 0);
        return;
    }
    
    pstruRLCTransferEntity = (STRU_UM_TX_ENTITY *)RLC_TransferEntityManage_GetEntity(u32EntityID);

    pstruRLCTransferEntity->u16VtUs = (pstruRLCTransferEntity->u16VtUs + 1)%C_HL_MAX_SEQUENCE_NUM;
    return;
}
#endif


/*******************************************************************************
* 函数名称: RLC_SubPduHeaderConfig
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pu8Buffer      u8 *      输入         xxxxx
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void RLC_InitConfig()
{
    u8      u8Index = 0;

	/*初始化RLC实体*/
	memset(&g_astruRlcUlIns[0],0,sizeof(STRU_RLC_UL_INS)*C_MAX_RB_NUM);
	memset(&g_astruRlcDlIns[0],0,sizeof(STRU_RLC_DL_INS)*C_MAX_RB_NUM);
	for (u8Index = 0;u8Index < C_MAX_RB_NUM;u8Index++)
	{
		g_astruRlcUlIns[u8Index].u32EntityID = U32_INVALID;
		g_astruRlcDlIns[u8Index].u32EntityID = U32_INVALID;
	
	}	

    g_struMACPDUMsgHeader.u8PDUParaNum = 1;
    g_struMACPDUMsgHeader.u8HeaderLen = 1;
    g_struMACPDUMsgHeader.astruHeaderPara[0].u8ParameterID = 0x00;
    g_struMACPDUMsgHeader.astruHeaderPara[0].u16ParaOffsetInBit = 0x0000;
    g_struMACPDUMsgHeader.astruHeaderPara[0].u8ParaLengthInBit = 0x08;



    /*缩减RLC固定头的长度，减少头部开销*/
    g_struRlcSubpduMsgReduceHeader.u8PDUParaNum = 5;
    g_struRlcSubpduMsgReduceHeader.u8HeaderLen = 3;/*取整*/
    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[0].u8ParameterID = 0x00;
    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[0].u16ParaOffsetInBit = 0x0000;
    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[0].u8ParaLengthInBit = 0x08;

    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[1].u8ParameterID = 0x01;
    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[1].u16ParaOffsetInBit = 0x0008;
    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[1].u8ParaLengthInBit = 0x01;

    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[2].u8ParameterID = 0x02;
    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[2].u16ParaOffsetInBit = 0x0009;
    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[2].u8ParaLengthInBit = 0x01;
    
    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[3].u8ParameterID = 0x03;
    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[3].u16ParaOffsetInBit = 0x000a;
    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[3].u8ParaLengthInBit = 0x02;

    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[4].u8ParameterID = 0x04;
    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[4].u16ParaOffsetInBit = 0x000c;
    g_struRlcSubpduMsgReduceHeader.astruHeaderPara[4].u8ParaLengthInBit = 0x0c;






    return;
}


/*******************************************************************************
* 函数名称: RLC_LostDataCount
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pstruAomRlcLostDataCountReq      STRU_AOMRLC_LOST_DATA_COUNT_REQ *      输入         xxxxx
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void RLC_LostDataCount(STRU_UM_RX_PARSE_INFO *pstruUmRxParseInfo,u16 u16RealSrcId,u16 u16VrUs)
{
    u8 u8Index = 0;
    #if 0
    /*修改丢包统计结构体*/
    for(u8Index = 0; u8Index < C_HL_RLC_MAX_LOST_DATA; u8Index++)
    {
        if ((1 == g_struRlcLostDataCount[u16RealSrcId].struAomRlcLostData[u8Index].u8Reserved)
            && (pstruUmRxParseInfo->u8RbId == g_struRlcLostDataCount[u16RealSrcId].struAomRlcLostData[u8Index].u8Rbid)
            && (pstruUmRxParseInfo->u16LinkId == g_struRlcLostDataCount[u16RealSrcId].struAomRlcLostData[u8Index].u16LinkId))
        {
            g_struRlcLostDataCount[u16RealSrcId].struAomRlcLostData[u8Index].u16LinkId 
                = pstruUmRxParseInfo->u16LinkId;
            g_struRlcLostDataCount[u16RealSrcId].struAomRlcLostData[u8Index].u8Rbid 
                = pstruUmRxParseInfo->u8RbId;
            g_struRlcLostDataCount[u16RealSrcId].struAomRlcLostData[u8Index].u8Reserved = 1;
            break;
        }
    }

    if (C_HL_RLC_MAX_LOST_DATA == u8Index)
    {
        for(u8Index = 0; u8Index < C_HL_RLC_MAX_LOST_DATA; u8Index++)
        {
            if (0 == g_struRlcLostDataCount[u16RealSrcId].struAomRlcLostData[u8Index].u8Reserved)
            {
                g_struRlcLostDataCount[u16RealSrcId].struAomRlcLostData[u8Index].u16LinkId 
                    = pstruUmRxParseInfo->u16LinkId;
                g_struRlcLostDataCount[u16RealSrcId].struAomRlcLostData[u8Index].u8Rbid 
                    = pstruUmRxParseInfo->u8RbId;
                g_struRlcLostDataCount[u16RealSrcId].struAomRlcLostData[u8Index].u8Reserved = 1;
                break;
			}

		}

	}
	#endif
    if (pstruUmRxParseInfo->u16SN >= u16VrUs)
    {
        g_struRlcDataCount[u16RealSrcId].u32DataLostCount
            += pstruUmRxParseInfo->u16SN - u16VrUs;    
    }
    else
    {
        g_struRlcDataCount[u16RealSrcId].u32DataLostCount
            += C_HL_MAX_SEQUENCE_NUM - u16VrUs + pstruUmRxParseInfo->u16SN; 
    }

    return;
}
void Rlc_PeriodProc(u16 u16tsn)
{  	
    u16 u16loop = 0;
	
	if (14 == u16tsn)
	{
        for (u16loop=0;u16loop < C_MAX_RB_NUM;u16loop++)
        {
            if (INS_BUSY == g_astruRlcDlIns[u16loop].u8Status)
            {
                if (0 != g_astruRlcDlIns[u16loop].u8Ttl)
                {
                    g_astruRlcDlIns[u16loop].u8Ttl--;
					if (0 == g_astruRlcDlIns[u16loop].u8Ttl)
					{
                        g_astruRlcDlIns[u16loop].u8Status = INS_IDLE;
						g_astruRlcDlIns[u16loop].u16VtUs = 0;
						g_astruRlcDlIns[u16loop].u32EntityID = U32_INVALID;
						
					}
				}
			}

            if (INS_BUSY == g_astruRlcUlIns[u16loop].u8Status)
            {
                if (0 != g_astruRlcUlIns[u16loop].u8Ttl)
                {
                    g_astruRlcUlIns[u16loop].u8Ttl--;
					if (0 == g_astruRlcUlIns[u16loop].u8Ttl)
					{
                        g_astruRlcUlIns[u16loop].u8Status = INS_IDLE;
						g_astruRlcUlIns[u16loop].u16VrUs = 0;
						g_astruRlcUlIns[u16loop].u32EntityID = U32_INVALID;
						memset(&g_astruRlcUlIns[u16loop].struAssembleSdu,0,sizeof(STRU_RLC_UL_ASSEMBLE_SDU));
					}
				}
			}			
		}
	}						
	
       


    return;
}

/*********************************************源文件结束******************************************/

