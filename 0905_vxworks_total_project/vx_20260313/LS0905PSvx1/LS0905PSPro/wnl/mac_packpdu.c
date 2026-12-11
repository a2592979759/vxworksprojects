
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <main.h>
#include <stdint.h>
//#include "sp_vos.h"
#include "sys_comm_def.h"
#include "wnu.h"
#include "rlc.h"
#include "mac_com.h"





u16 g_au16PduHeaderValue[2] = {1,2};
u16 g_au16SubPduHeaderValue[7] = {0};//0-dstid(8bit);1&2-FI(2bit);3-rbid(2bit);4-sn+E(12bit)
STRU_HL_HEADER_INFO g_struMACPDUMsgHeader = {0};
u32 g_u32MacTxNum = 0;
u32 g_u32MacAssembleDataIn = 0;
u32 g_u32MacAssembleDataOut = 0;

extern SendMsg_t g_SendMsg;
extern u8 g_au8Data[C_HL_MAX_MAC_PDU_LEN];


extern void RLC_UM_PackSubpduToPDU(STRU_RLC_PACK_PARA *pstruRlcPackPara,STRU_RLC_DL_INS *pstruTxEntity);


/*******************************************************************************
* 函数名称: MAC_TransferEntityManage_CreateKey
*
* 功能说明: 通过u16Sfn和u16Tsn获取KEY
*
* 说    明: 
*******************************************************************************/
u32 MAC_EntityManage_CreateKey(ENUM_HL_PCH_TYPE enumPchType, 
    ENUM_HL_SERVICE_DIRECTION enumHlServiceDirection, u16 u16SrcId, u16 u16DstId, u8 u8RbId, 
    u8 u8SubNetFlag)
{
    u32 u32Key = U32_INVALID;
    u8 u8TransferEntityType = U8_INVALID;
    u8 u8LastByte = 0;

    /*入参检查*/
    if ((enumHlServiceDirection >= ENUM_SERVICE_DIRECTION_INVALID))
    {
        return u32Key;
    }

    if ((0 != u8SubNetFlag) && (1 != u8SubNetFlag))
    {
        
        return u32Key;
    }

	u8TransferEntityType = (u8)enumHlServiceDirection;

	
    if (U8_INVALID == u8TransferEntityType)
    {
        return u32Key;
    }

    u8LastByte = ((u8)((u8SubNetFlag & 0x1) << 7) | (u8)((u8RbId & 0xf) << 3) | (u8)(u8TransferEntityType & 0x7));

    /*由于需要支持多路PTT，RLC实体添加PTT组号，将key值的结构改为:
    8bit Src + 8bit Dst + 8bit Ptt + 1bit SubNetFlag + 4bit Rb + 3bit TransferEntityType, zhanghang, 20170926 1023*/
	
    /*生成KEY值*/
    //u32Key = ((u8)enumPchType<<24) + ((u8)u16DstId<<16) + ((u8)u8RbId<<8) + ((u8)u8TransferEntityType);
    //u32Key = ((u8)u16SrcId<<24) + ((u8)u16DstId<<16) + ((u8)u8RbId<<8) + ((u8)u8LastByte);
    //u32Key = ((u8)u16SrcId<<24) + ((u8)u16DstId<<16) + ((u8)u16PttGroupId<<8) + ((u8)u8LastByte);

    u16DstId = u16DstId | 0xFF00;
    u32Key = ((u8)u16SrcId<<24) + (u16DstId<<8) + ((u8)u8LastByte);
    
    return u32Key;
}

/****************************************************************************
* 功    能: MAC调用RLC组包函数开始组包
* 修改历史：
* 001   20260120    ljsh    Create   
*****************************************************************************/
void MAC_GetSduPackSubpdu(u32 u32TsPchType, STRU_RLC_PACK_PARA *pstruRlcPackPara)
{
    u8 *pu8SduData = C_SYS_NULL;
	u8 *pu8PduBuff = C_SYS_NULL;
    u16 u16DstIdNext = U16_INVALID;
	u16 u16SourceId = 0;
	u16 u16DestId = 0;
    u16 u16DataLen = 0;
    u8 u8RbId = 0;
    SYS_BOOL bComplete = FALSE;
    u32 u32PduSize = 0;
    u32 u32EntityID = U32_INVALID;
    u16    u16CurrentTsn = 0;  
    u16    u16CurrentSfn = 0;  
	u16    u16CurrentSuperSfn = 0;
    u16 u16GetSduNum = 0;    
	//u8 au8ServiceData[C_HL_MAX_SDU_LEN] = {0};
    //STRU_TX_ENTITY *pstruRLCTransferEntity = C_SYS_NULL;
	//STRU_WNU_DATA  struWnuData = {0};
    u16 u16Index = 0;
    u8 u8SubNetFlag = 0;
    //STRU_MACWNU_PTT_INFO struMacWnuPttInfo = {0};
    u8 u8NewSduOrLeftSduFlag =0;
    u16 u16SID = 0;
    u8 u8MacWnuTfiValue = 0;
    u8 u8Mode = 0; //0-um;1-am
    u32 u32loop = 0;
    u32 u32AmCount = 0;
    u16 u16InitDstId = 0;
    u16 u16WnuGetSduNum = 0;
    u32 u32PchType = 0;
	u8 u8loop = 0;
	u8 u8Pttflag = 0;

    if (C_SYS_NULL == pstruRlcPackPara)
    {
        //ALARM(ALARM_MAC_NULL_POINTER, ALARM_LEVEL_MAJOR, u32PchType, 0, 0, 0);
        return;
    }
    

    u32PchType = u32TsPchType;
    pstruRlcPackPara->u32PCHType = u32PchType;

    u8SubNetFlag = pstruRlcPackPara->u8SubNetFlag;

    u16InitDstId = pstruRlcPackPara->u16DstId;//liujisheng add begin 20260103


	if (ENUM_PCH_TYPE_DPCH == u32PchType)
	{
	    pstruRlcPackPara->u16LeftSize = g_au32DpchTfiByte[pstruRlcPackPara->u8TFI];
	}
    while (!bComplete)
    {        
        if (ENUM_PCH_TYPE_DPCH == u32PchType) 
        {
            pstruRlcPackPara->u16DstId = u16InitDstId;//liujisheng add begin 20260103      
			
            //MAC_GetWnuSduPara(&u8MacWnuTfiValue, pstruRlcPackPara,&struMacWnuPttInfo);
            
            //g_u8ServTypePri = pstruRlcPackPara->u8Pri;
            pu8SduData = MAC_GetSdu(u8SubNetFlag,
                    pstruRlcPackPara->u16DstId, pstruRlcPackPara->u8Pri,&u8RbId, &u16DstIdNext,&u16DataLen, &pu8PduBuff, &u8NewSduOrLeftSduFlag);
            //g_u8ServTypePri = U8_INVALID;

            //g_u8RbId = u8RbId;
                   
            
        }
        
        if (C_SYS_NULL == pu8SduData)
        {
            AOM_DebugInfo("MAC_GetSdu:pu8SduData null\n");
            if(0 == u8Mode)
            {
                if (g_struRlcSubpduInfo.u16DataLength > 0) 
                {                    
                    RLC_UM_PackSubpduToPDU(pstruRlcPackPara,&g_astruRlcDlIns[u8loop]);  

                }        

            }
           
            break;

        }
		#if 0
        else
        {

            if ((ENUM_PCH_TYPE_DPCH == u32PchType)&&(C_WNCMAC_SERV_TYPE_MULTICAST_MIDDLE_RATE == pstruRlcPackPara->u8ServType))
            {
                if (C_HL_RB_UM_MESSAGE == u8RbId)
                {
                    pstruRlcPackPara->u8TFI = 1;
                }
                else
                {
                    pstruRlcPackPara->u8TFI = 2;
                    if ((C_HL_RB_UM_MESSAGE == pstruRlcPackPara->u8RbId)&&(pstruRlcPackPara->u8RbId != u8RbId))
                    {
                        if (g_struRlcSubpduInfo.u16DataLength > 0)
                        {
                            if(1 != u8Mode)
                            {
                                RLC_UM_PackSubpduToPDU(pstruRlcPackPara);  
                                break;
                            } 
                        }
                    }
                }
            }
        }
        #endif
		
        if (0 == u8Mode)
        {
	        u16GetSduNum++;
			
	        if (C_MAC_MAX_SDU_NUM_IN_PDU <= u16GetSduNum)
	        {
	            AOM_DebugInfo("MAC_TOO_MANY_SUBPDUS_IN_PDU:getsdunum=%d,nextid=%d,datalen=%d\n",u16GetSduNum, u16DstIdNext, u16DataLen);
	            if((g_struRlcSubpduInfo.u16DataLength > 0) && (0 == u8Mode))
	            {
	                RLC_UM_PackSubpduToPDU(pstruRlcPackPara,&g_astruRlcDlIns[u8loop]);
	            }

	            break;
	        }
        }
        
#if 0
        if ((C_HL_ALL_BRDCST_ADDR == pstruRlcPackPara->u16DstId)||(C_HL_NBR_BRDCST_ADDR == pstruRlcPackPara->u16DstId)||\
           ((pstruRlcPackPara->u16DstId <= C_HL_MULTI_BRDCST_ADDR_MAX)&&(pstruRlcPackPara->u16DstId >= C_HL_MULTI_BRDCST_ADDR_MIN)))
        {
            
            if (pstruRlcPackPara->u16DstId != u16DstIdNext)
            {
                pstruRlcPackPara->u16DstId = u16DstIdNext;
            }
            //pstruRlcPackPara->u16DstId = C_HL_NBR_BRDCST_ADDR;
        }
 #endif
        AOM_DebugInfo("MAC_GetSdu:nextid=%d,datalen=%d,SduFlag=%d\n", u16DstIdNext, u16DataLen,u8NewSduOrLeftSduFlag);
        pstruRlcPackPara->u16DstId = u16DstIdNext;

        pstruRlcPackPara->u8RbId = u8RbId;  

        u32EntityID = MAC_EntityManage_CreateKey((ENUM_HL_PCH_TYPE)u32PchType, ENUM_SERVICE_DIRECTION_TX, \
            g_u8MyNodeId, pstruRlcPackPara->u16DstId, pstruRlcPackPara->u8RbId, u8SubNetFlag);

        #if 0
        if (FALSE == RLC_TransferEntityManage_CheckAndCreateTransferEntityExist(u32EntityID))
        {
            
            break;
        }
        
        pstruRLCTransferEntity = (STRU_TX_ENTITY *)RLC_TransferEntityManage_GetEntity(u32EntityID);
     
        if (C_SYS_NULL == pstruRLCTransferEntity)
        {
            //ALARM(ALARM_RLC_GET_TRANSFER_ENTITY_ERROR, ALARM_LEVEL_MINOR, u32EntityID, u16CurrentSfn, u16CurrentTsn, 0);
            return;
        }
		#endif
		for(u8loop = 0;u8loop < C_MAX_RB_NUM;u8loop++)
		{
			if(u32EntityID == g_astruRlcDlIns[u8loop].u32EntityID)
			{
				g_astruRlcDlIns[u8loop].u8Ttl = C_RLC_ENTITY_MAX_TTL;
				break;
			}			 
		}
		
		/* 未找到则建立新的实例 */
		if(C_MAX_RB_NUM == u8loop)
		{
			for(u8loop = 0;u8loop < C_MAX_RB_NUM;u8loop++)
			{
				if(INS_IDLE == g_astruRlcDlIns[u8loop].u8Status)
				{
					/* 记录相应值 */
					g_astruRlcDlIns[u8loop].u32EntityID = u32EntityID;
					g_astruRlcDlIns[u8loop].u8Status = INS_BUSY;
					g_astruRlcDlIns[u8loop].u16VtUs = 0;
					g_astruRlcDlIns[u8loop].u8Ttl = C_RLC_ENTITY_MAX_TTL;
					break;
				}				
			}
		}	 


        //bComplete = pstruRLCTransferEntity->pFuncPack((STRU_HL_ENTITY *)pstruRLCTransferEntity, pu8SduData, u16DataLen,u8NewSduOrLeftSduFlag,pstruRlcPackPara);
        bComplete = RLC_UM_AssemblePDU(&g_astruRlcDlIns[u8loop], pu8SduData, u16DataLen,u8NewSduOrLeftSduFlag,pstruRlcPackPara);
		
        if (C_SYS_ERR == MAC_PopSdu(u8SubNetFlag,pstruRlcPackPara->u16DstId, pstruRlcPackPara->u16PackSDULen,pstruRlcPackPara->u8RbId, pu8PduBuff,&u8Pttflag))

        {
            AOM_DebugInfo("MAC_PopSdu err!dstid=%d,rb=%d,datalen=%d\n",pstruRlcPackPara->u16DstId, pstruRlcPackPara->u8RbId, u16DataLen);
            //return;
        }        
		if (1 == u8Pttflag)
		{
			if (g_struRlcSubpduInfo.u16DataLength > 0)
			{
				RLC_UM_PackSubpduToPDU(pstruRlcPackPara,&g_astruRlcDlIns[u8loop]);
			}
			break;
		}

        #if 0
        if (pstruRlcPackPara->u16LeftSize < (C_SID_AND_F_BYTE_NUM))
        {
            bComplete = TRUE;
        }       
        #endif
        if ((pstruRlcPackPara->u16LeftSize < (C_SID_AND_F_BYTE_NUM - 1))||(U16_INVALID == pstruRlcPackPara->u16LeftSize))
        {
            bComplete = TRUE;
        } 
    }
    
    
    if (C_SYS_NULL == memset(g_au16SubPduHeaderValue, 0, sizeof(u16)*7))
    {
       //ALARM(0,0,0,0,0,0);    
    }


    return;
}

/****************************************************************************
* 功    能: MAC组包主函数
* 修改历史：
* 001   20260120    ljsh    Create   
*****************************************************************************/
void MAC_AssembleData(u16 u16Tsn)
{
    u16 u16LinkId = U16_INVALID;
    SYS_BOOL bLinkFlag = FALSE;
    STRU_RLC_PACK_PARA struRlcPackPara = {0};
    u8 u8TFI = 0;
    u8 u8BandFlag = 0;
    u32 u32AssembleTimeStart = 0;
    u32 u32AssembleTimeEnd = 0;
    static u32 u32NumberToPrint = 0;
	u16 u16SuperSfn = 0;
    u16 u16Sfn = 0;
    //u16 u16Tsn = 0;
    u16 u16SID = 0;
    STRU_MAC_TS_INFO *pstruMACTsInfo = C_SYS_NULL;	

    g_u32MacAssembleDataIn++;
    //SP_GetSfnTsn(&u16SuperSfn,&u16Sfn, &u16Tsn);
    //仿真测试需要注释
    //u16Tsn =  (u16Tsn + C_MAC_SLOT_NUM_PREPARE_DATA + 1) % C_HL_MAX_SLOT_NUM;    

    pstruMACTsInfo = Mac_SlotManage_GetSlotInfo(u16Tsn);

    if (C_SYS_NULL == pstruMACTsInfo)
    {
        
        return;
    }

    u8TFI = pstruMACTsInfo->u8Speedlevel;      
    
    //struRlcPackPara.u16DstId = C_HL_ALL_BRDCST_ADDR;
	
    struRlcPackPara.u8ServType = 0;
	if (1 == pstruMACTsInfo->u8PttFlag)
	{
	    struRlcPackPara.u8Pri = 0;
		struRlcPackPara.u16DstId = C_HL_ALL_BRDCST_ADDR;
	}
	else
	{
        struRlcPackPara.u8Pri = 3;
		struRlcPackPara.u16DstId = pstruMACTsInfo->u16Corres_NodeId;
	}
    if ((0 < u8TFI) && (C_MAX_DATA_TFI >= u8TFI))
    {
        struRlcPackPara.u8TFI = u8TFI;
    }
	else
	{
        struRlcPackPara.u8TFI = C_MAX_DATA_TFI;
	}


    struRlcPackPara.u8SubNetFlag = pstruMACTsInfo->u8FreqUse;
    g_struMacPduInfo.u16HeaderLength = g_struMACPDUMsgHeader.u8HeaderLen;
		
	
    MAC_GetSduPackSubpdu(ENUM_PCH_TYPE_DPCH, &struRlcPackPara);
    
    if (g_struMacPduInfo.u16DataLength > 0)
    {

        if (0xff == g_struMacPduInfo.au8Data[0])
        {
            //ALARM(ALARM_MAC_RESOURCE_PACKET, 3, pstruCommonChannelEntity->enumPchType,pstruNetCfgInfo->u16NodeId, struRlcPackPara.u16DstId, g_struMacPduInfo.u16DataLength);
            return;
        }
        
        g_au16PduHeaderValue[MAC_PDU_SRCID] = g_u8MyNodeId;
        g_au16PduHeaderValue[MAC_PDU_DSTID] = C_HL_ALL_BRDCST_ADDR;
        HL_ProtocolManage_PackProtocalDataHeader(&g_struMacPduInfo, \
            g_au16PduHeaderValue, &g_struMACPDUMsgHeader,C_MAC_PDU_FLAG_OFFSET, FALSE);

        //HL_ProtocolManage_PackProtocalData(&g_struMacPduInfo);
	    /*头部分*/
	    if (g_struMacPduInfo.u16HeaderLength > 0)
	    {
	        memcpy(g_au8Data , g_struMacPduInfo.au8Header, g_struMacPduInfo.u16HeaderLength);

	    }    

	    /*数据部分*/
	    if (g_struMacPduInfo.u16DataLength > 0)
	    {
	        if (C_SYS_NULL == memcpy(g_au8Data + g_struMacPduInfo.u16HeaderLength, \
	            g_struMacPduInfo.au8Data, \
	            g_struMacPduInfo.u16DataLength))
	        {
	            return;
			}

	    }	
		g_struMacPduInfo.u16DataLength += g_struMacPduInfo.u16HeaderLength;

        memcpy(g_SendMsg.data,&g_au8Data[0],g_struMacPduInfo.u16DataLength);
        g_u32MacTxNum++;
    }
    else
    {
    #if 0

        g_au16PduHeaderValue[MAC_PDU_SRCID] = pstruNetCfgInfo->u16NodeId;
        g_au16PduHeaderValue[MAC_PDU_DSTID] = pstruMACDpIdChannelInfo->u16DstId;
        g_struMacPduInfo.au8Data[0] = pstruNetCfgInfo->u16NodeId;
        g_struMacPduInfo.u16HeaderLength = g_struMACPDUMsgHeader.u8HeaderLen;
        u16SID = 0;
        u16SID = ntohs(u16SID);/*??С?????*/
        if (C_SYS_NULL == SP_Memcpy(&g_struMacPduInfo.au8Data[1], &u16SID, sizeof(u16SID)))
        {
            ALARM(ALARM_COPY_FAIL, ALARM_LEVEL_MINOR, g_struMacPduInfo.u16HeaderLength, u16SID, 0, 0);
        }
        g_struMacPduInfo.u16HeaderLength += sizeof(u16SID);
        g_struMacPduInfo.u16DataLength = g_struMacPduInfo.u16HeaderLength;
        if (190 == g_WNU_u8AlarmSwitch)
        {
            ALARM(ALARM_MAC_TX_NULL_PACKET,ALARM_LEVEL_INDETERMINATE,pstruNetCfgInfo->u16NodeId,pstruCommonChannelEntity->enumPchType,struRlcPackPara.u16DstId,g_struMacPduInfo.u16DataLength);
        }
    #endif
    }
    AOM_DebugInfo("MAC_AssembleData:datalen=%d\n",g_struMacPduInfo.u16DataLength);
	memset(&g_struMacPduInfo,0,sizeof(g_struMacPduInfo));

	g_u32MacAssembleDataOut++;
    return;
}


