
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <main.h>
//#include "sp_vos.h"
#include "sys_comm_def.h"
#include "wnu.h"
#include "rlc.h"
#include "mac_com.h"



u8 g_au8SubpduData[C_HL_MAX_MAC_PDU_LEN] = {0};
u32 g_u32MacRxNullPacket = 0;
u32 g_u32MacRxSIDerr = 0;
u32 g_u32MacRxErrNum = 0;
u32 g_u32RxAirTsn = 0;
u32 g_u32RxTxSlotErr = 0;

STRU_RLC_DATA_COUNT g_struRlcDataCount[C_HL_MAX_NODE_NUM + 1] = {0};


/****************************************************************************
* 功    能: MAC_RXParseSubpduDstIdAndRbId
* 修改历史：
* 001   20260121    ljsh    Create
*****************************************************************************/
void MAC_RXParseSubpduDstIdAndRbId(u8 *pu8Subpdu, u16 *pu16DstId, u8 *pu8RbId)
{
    //u16 au16OutputValue[C_HL_HEADER_PARA_MAX_NUM] = {0};
    //u16 u16RbId = 0;
    //STRU_SUBPDU_HEADER_INFO struSubpduHeaderInfo = {0};
    //STRU_SUBPDU_HEADER_REDUCE_INFO struSubpduHeaderReduceInfo = {0};

    if ((C_SYS_NULL == pu8Subpdu) || (C_SYS_NULL == pu16DstId) || (C_SYS_NULL == pu8RbId))
    {

        return;
    }

    *pu16DstId = pu8Subpdu[0];
    *pu8RbId = (pu8Subpdu[1] & 0x30)>>4;
    #if 0
    {
        HL_ProtocolManage_GetHeaderValueForParse(pu8Subpdu,&g_struRlcSubpduMsgReduceHeader,au16OutputValue);
        if (C_SYS_NULL == memcpy(&struSubpduHeaderReduceInfo,au16OutputValue,sizeof(STRU_SUBPDU_HEADER_REDUCE_INFO)))
        {

            return;
        }
        *pu8RbId = (u8)(struSubpduHeaderReduceInfo.u16RbId);
        *pu16DstId = struSubpduHeaderReduceInfo.u16DstId;

    }
    #endif
    return;

}


/****************************************************************************
* 功    能: MAC解析SID
* 修改历史：
* 001   20260121    ljsh    Create
*****************************************************************************/
SYS_STATUS MAC_RxParsePDUSID(u8 *pu8PDUData, u16 *pu16SidNum, STRU_HL_LI_PARSE_FLAG *pstruSIDInfo, u16 u16SizeOfPDU)
{
    u16 u16SIDIndex = U16_INVALID;
    u16 u16TmpSID = U16_INVALID;
    u16 u16Flag = 0;
    u16 u16TempLen = 0;
    u16 u16SidNum = 0;

    if ((C_SYS_NULL == pu8PDUData) || (C_SYS_NULL == pu16SidNum) || (C_SYS_NULL == pstruSIDInfo))
    {

        return C_SYS_ERR;
    }

    u16SIDIndex = g_struMACPDUMsgHeader.u8HeaderLen;
    u16TempLen = u16SIDIndex;

    while (0 == u16Flag)
    {
        /*SID(14bit) + F1(1bit) + F2(1bit)*/
        u16TmpSID = ((u16)(pu8PDUData[u16SIDIndex])) << 8;

        u16TmpSID += ((u16)(pu8PDUData[u16SIDIndex + 1])) ;

        pstruSIDInfo[u16SidNum].u16SID = (u16TmpSID>>2);
        if (0 == pstruSIDInfo[u16SidNum].u16SID)
        {
            AOM_DebugInfo("mac rx SID is zero\n");
			g_u32MacRxNullPacket++;
            return C_SYS_ERR;
        }
        pstruSIDInfo[u16SidNum].bOtherDataFlag = (u16TmpSID>>1)&0x01;

        if (u16SizeOfPDU <= pstruSIDInfo[u16SidNum].u16SID)
        {
            AOM_DebugInfo("mac rx SID err!pdulen=%d,SID=%d\n",u16SizeOfPDU,pstruSIDInfo[u16SidNum].u16SID);
			g_u32MacRxSIDerr++;
            return C_SYS_ERR;
        }


        u16TempLen += (C_SID_AND_F_BYTE_NUM + pstruSIDInfo[u16SidNum].u16SID);
        if (u16TempLen > u16SizeOfPDU)
        {

            return C_SYS_ERR;
        }

        u16SidNum++;

        if (u16SidNum >= C_MAX_SID_NUM)
        {

            return C_SYS_ERR;
        }

        u16Flag = u16TmpSID & 1;
        u16SIDIndex += 2;
    }

    *pu16SidNum = u16SidNum;
    return C_SYS_OK;
}

/****************************************************************************
* 功    能: MAC解析数据PDU的主函数
* 修改历史：
* 001   20260121    ljsh    Create
*****************************************************************************/
SYS_STATUS MAC_RxParseServiceDataPDU(ENUM_HL_PCH_TYPE enumHlPchType,u8 *pu8Data, u16 u16AirTsn,u8 u8SpeedLevel)
{
    u32 u32EntityID = U32_INVALID;
    //STRU_RX_ENTITY *pstruRLCTransferEntity = C_SYS_NULL;
    //ENUM_HL_SERVICE_DIRECTION enumServiceDirection = ENUM_SERVICE_DIRECTION_INVALID;
    u16 u16SidNum = 0;
    SYS_STATUS sysResult = C_SYS_OK;
    u16 u16SubpduDataIndex = U16_INVALID;
    //u16 u16TmpSID = U16_INVALID;
    u32 u32Index = 0;
    u16 u16SizeOfPDU = 0;
    u8 u8loop = 0;
    u16 u16DstId = 0;
    //u16 u16LinkId = 0;
    //u16 u16TmpSID = 0;
    //u16 u16RealSrcId = 0;
    u8 u8RbId = 0;
    //u16 u16PttGroupId = 0;
    u8  u8Mode = 0;
    u8 *pu8Subpdu = NULL;
    u8 u8FreqUse = 0;
    //u8 au8SubpduData[C_HL_MAX_PDU_LEN];
    STRU_MAC_TS_INFO *pstruMACTsInfo = C_SYS_NULL;
    //u16 au16OutputValue[C_HL_HEADER_PARA_MAX_NUM] = {0};
    STRU_MAC_PDU_HEADER_INFO struPDUHeaderInfo = {0};
    STRU_HL_LI_PARSE_FLAG astruParseSIDAndFlag[C_MAX_SID_NUM];

    if (C_SYS_NULL == pu8Data)
    {

        return C_SYS_ERR;
    }
    if (1 == g_u8TestFlag)
    {
        for (u32Index=0;u32Index < g_au32TestDpchTfiByte[u8SpeedLevel];u32Index++)
        {
            if (pu8Data[u32Index] != g_au8TestData[u32Index])
            {
                g_u32MacRxErrNum++;
				return C_SYS_OK;
			}
		}
        return C_SYS_OK;
	}	
	g_u32RxAirTsn = u16AirTsn;
    u8FreqUse = 1;
#if 1
    pstruMACTsInfo = Mac_SlotManage_GetSlotInfo(u16AirTsn);
    if(C_SYS_NULL == pstruMACTsInfo)
    {
        return C_SYS_ERR;
    }
    u8FreqUse = pstruMACTsInfo->u8FreqUse;
	if (ENUM_SERVICE_DIRECTION_RX != pstruMACTsInfo->u8ServiceDirection)
	{
	    AOM_DebugInfo("mac slot ServiceDirection=%d err!\n",pstruMACTsInfo->u8ServiceDirection);
		g_u32RxTxSlotErr++;
        return C_SYS_ERR;
	}
    if ((pstruMACTsInfo->u16Corres_NodeId < 1) || (pstruMACTsInfo->u16Corres_NodeId > C_HL_MAX_NODE_NUM))
    {
        AOM_DebugInfo("mac slot rx nodeid=%d err\n",pstruMACTsInfo->u16Corres_NodeId);
        return C_SYS_ERR;
	}
#endif
    //struPDUHeaderInfo.u16SrcIDOfPDU = pu8Data[0];
    if (1 == pstruMACTsInfo->u8PttFlag)
    {
        struPDUHeaderInfo.u16SrcIDOfPDU = pstruMACTsInfo->u16Corres_NodeId;
	}
	else
	{
        struPDUHeaderInfo.u16SrcIDOfPDU = pu8Data[0];
	}
    

    if (struPDUHeaderInfo.u16SrcIDOfPDU == g_u8MyNodeId)
    {
        //ALARM(ALARM_MAC_INVALID_SPID,ALARM_LEVEL_INDETERMINATE,struPDUHeaderInfo.u16SrcIDOfPDU,pstruCCMACData->u16TbsLength,0,0);
        AOM_DebugInfo("mac data srcid=%d conflict!\n",struPDUHeaderInfo.u16SrcIDOfPDU);
        return C_SYS_ERR;
    }

    if ((1 > struPDUHeaderInfo.u16SrcIDOfPDU) || (C_HL_MAX_NODE_NUM < struPDUHeaderInfo.u16SrcIDOfPDU))
    {
		AOM_DebugInfo("mac data srcid=%d err!\n",struPDUHeaderInfo.u16SrcIDOfPDU);

        return C_SYS_ERR;
    }

    u16SizeOfPDU = g_au32DpchTfiByte[u8SpeedLevel];

    if (C_SYS_ERR == MAC_RxParsePDUSID(pu8Data, &u16SidNum, astruParseSIDAndFlag, u16SizeOfPDU))
    {
		//AOM_DebugInfo("MAC_RxParsePDUSID return err!\n");
        return C_SYS_ERR;    
    }

    u16SubpduDataIndex = u16SidNum*sizeof(u16) + g_struMACPDUMsgHeader.u8HeaderLen;


    for (u32Index = 0; u32Index < u16SidNum; u32Index++)
    {
        #if 0
        if(C_SYS_NULL == memcpy(g_au8SubpduData, &(pu8Data[u16SubpduDataIndex]),astruParseSIDAndFlag[u32Index].u16SID))
        {

            return C_SYS_ERR;
        }
		#endif
		pu8Subpdu = pu8Data+u16SubpduDataIndex;

        u16SubpduDataIndex += astruParseSIDAndFlag[u32Index].u16SID;

        /*0:MAC SDU 1:RLC PDU*/
        if (astruParseSIDAndFlag[u32Index].bOtherDataFlag)
        {
            /* 0-um */
            if(0 == u8Mode)
            {
                /*解析目的ID和RBid*/
                MAC_RXParseSubpduDstIdAndRbId(pu8Subpdu, &u16DstId, &u8RbId);

	            g_struRlcDataCount[struPDUHeaderInfo.u16SrcIDOfPDU].u32DataTotalCount++;

                /*单播目的地址不是自己，则不处理*/
                if ((u16DstId <= C_HL_NODE_ID_MAX) && (u16DstId != g_u8MyNodeId))
                {
                    continue;
                }

                u32EntityID = MAC_EntityManage_CreateKey(enumHlPchType, \
                    ENUM_SERVICE_DIRECTION_RX, struPDUHeaderInfo.u16SrcIDOfPDU, u16DstId, u8RbId,u8FreqUse);
                #if 0
                if (FALSE == RLC_TransferEntityManage_CheckAndCreateTransferEntityExist(u32EntityID))
                {
                    ALARM(ALARM_MAC_GET_ENTITY_ERR, ALARM_LEVEL_INDETERMINATE, u32EntityID, 0, 0, 0);
                    return C_SYS_ERR;
                }

                pstruRLCTransferEntity = (STRU_RX_ENTITY *)RLC_TransferEntityManage_GetEntity(u32EntityID);

                if (C_SYS_NULL == pstruRLCTransferEntity)
                {
                    ALARM(ALARM_MAC_GET_TRANSFERENTITY_ERR, ALARM_LEVEL_MAJOR, 0, 0, 0, 0);
                    return C_SYS_ERR;
                }
                #endif
				for(u8loop = 0;u8loop < C_MAX_RB_NUM;u8loop++)
				{
					if(u32EntityID == g_astruRlcUlIns[u8loop].u32EntityID)
					{
						g_astruRlcUlIns[u8loop].u8Ttl = C_RLC_ENTITY_MAX_TTL;
						break;
					}
				}

				/* 未找到则建立新的实例 */
				if(C_MAX_RB_NUM == u8loop)
				{
					for(u8loop = 0;u8loop < C_MAX_RB_NUM;u8loop++)
					{
						if(INS_IDLE == g_astruRlcUlIns[u8loop].u8Status)
						{
							/* 记录相应值 */
							g_astruRlcUlIns[u8loop].u32EntityID = u32EntityID;
							g_astruRlcUlIns[u8loop].u8Status = INS_BUSY;
                            g_astruRlcUlIns[u8loop].u8Ttl = C_RLC_ENTITY_MAX_TTL;
							break;
						}
					}
				}
				/*第一个PTT话音包到来时把之前可能存的数据得清除*/
				if ((1 == pstruMACTsInfo->u8PttFlag)&&(0 == pstruMACTsInfo->u8PttIndex))
				{
                    g_astruRlcUlIns[u8loop].struAssembleSdu.u16DataLen = 0;
					g_astruRlcUlIns[u8loop].struAssembleSdu.u8CrcErrNum = 0;
				}

                RLC_UM_RxParseSubpdu(&g_astruRlcUlIns[u8loop], pu8Subpdu, astruParseSIDAndFlag[u32Index].u16SID, \
                    struPDUHeaderInfo.u16SrcIDOfPDU);
            }


        }
        else
        {
            //sysResult = MAC_RxParseSdu(struPDUHeaderInfo.u16SrcIDOfPDU, astruParseSIDAndFlag[u32Index].u16SID, g_au8SubpduData);

        }
    }



    return sysResult;
}

/****************************************************************************
* 功    能: MAC处理crc错误的话音数据
* 修改历史：
*****************************************************************************/
SYS_STATUS MAC_RxProcCrcErrorServiceDataPDU(ENUM_HL_PCH_TYPE enumHlPchType,u8 *pu8Data, u16 u16AirTsn,u8 u8SpeedLevel)
{
    u32 u32EntityID = U32_INVALID;
    //STRU_RX_ENTITY *pstruRLCTransferEntity = C_SYS_NULL;
    //ENUM_HL_SERVICE_DIRECTION enumServiceDirection = ENUM_SERVICE_DIRECTION_INVALID;
    u16 u16SidNum = 0;
    SYS_STATUS sysResult = C_SYS_OK;
    u16 u16SubpduDataIndex = U16_INVALID;
    //u16 u16TmpSID = U16_INVALID;
    u32 u32Index = 0;
    u16 u16SizeOfPDU = 0;
    u8 u8loop = 0;
    u16 u16DstId = 0;
    //u16 u16LinkId = 0;
    //u16 u16TmpSID = 0;
    //u16 u16RealSrcId = 0;
    u8 u8RbId = 0;
    //u16 u16PttGroupId = 0;
    u8  u8Mode = 0;
    u8 *pu8Subpdu = NULL;
    u8 u8FreqUse = 0;
    //u8 au8SubpduData[C_HL_MAX_PDU_LEN];
    STRU_MAC_TS_INFO *pstruMACTsInfo = C_SYS_NULL;
    //u16 au16OutputValue[C_HL_HEADER_PARA_MAX_NUM] = {0};
    STRU_MAC_PDU_HEADER_INFO struPDUHeaderInfo = {0};
    //STRU_HL_LI_PARSE_FLAG astruParseSIDAndFlag[C_MAX_SID_NUM];
    u16 u16MaxIndex = 0;
	u16 u16offset = 0;
	u16 u16Len = 0;
	STRU_RLC_UL_INS *pstruRxEntity = NULL;

    if (C_SYS_NULL == pu8Data)
    {

        return C_SYS_ERR;
    }
    u8FreqUse = 1;
#if 1
    pstruMACTsInfo = Mac_SlotManage_GetSlotInfo(u16AirTsn);
    if(C_SYS_NULL == pstruMACTsInfo)
    {
        return C_SYS_ERR;
    }
	/*非话音数据crc错误不处理*/
	if (0 == pstruMACTsInfo->u8PttFlag)
	{
        return C_SYS_OK;
	}
    u8FreqUse = pstruMACTsInfo->u8FreqUse;
	if (ENUM_SERVICE_DIRECTION_RX != pstruMACTsInfo->u8ServiceDirection)
	{
	    AOM_DebugInfo("mac slot ServiceDirection=%d err!\n",pstruMACTsInfo->u8ServiceDirection);
        return C_SYS_ERR;
	}
    if ((pstruMACTsInfo->u16Corres_NodeId < 1) || (pstruMACTsInfo->u16Corres_NodeId > C_HL_MAX_NODE_NUM))
    {
        AOM_DebugInfo("mac slot rx nodeid=%d err\n",pstruMACTsInfo->u16Corres_NodeId);
        return C_SYS_ERR;
	}
#endif
    struPDUHeaderInfo.u16SrcIDOfPDU = pstruMACTsInfo->u16Corres_NodeId;

    if (struPDUHeaderInfo.u16SrcIDOfPDU == g_u8MyNodeId)
    {
        //ALARM(ALARM_MAC_INVALID_SPID,ALARM_LEVEL_INDETERMINATE,struPDUHeaderInfo.u16SrcIDOfPDU,pstruCCMACData->u16TbsLength,0,0);
        AOM_DebugInfo("mac data srcid=%d conflict!\n",struPDUHeaderInfo.u16SrcIDOfPDU);
        return C_SYS_ERR;
    }

    if ((1 > struPDUHeaderInfo.u16SrcIDOfPDU) || (C_HL_MAX_NODE_NUM < struPDUHeaderInfo.u16SrcIDOfPDU))
    {
		AOM_DebugInfo("mac data srcid=%d err!\n",struPDUHeaderInfo.u16SrcIDOfPDU);

        return C_SYS_ERR;
    }
	u16DstId = C_HL_ALL_BRDCST_ADDR;
	u8RbId = 0;
	u32EntityID = MAC_EntityManage_CreateKey(enumHlPchType, \
		ENUM_SERVICE_DIRECTION_RX, struPDUHeaderInfo.u16SrcIDOfPDU, u16DstId, u8RbId,u8FreqUse);

	for(u8loop = 0;u8loop < C_MAX_RB_NUM;u8loop++)
	{
		if(u32EntityID == g_astruRlcUlIns[u8loop].u32EntityID)
		{
			g_astruRlcUlIns[u8loop].u8Ttl = C_RLC_ENTITY_MAX_TTL;
			break;
		}
	}

	/* 未找到则建立新的实例 */
	if(C_MAX_RB_NUM == u8loop)
	{
		for(u8loop = 0;u8loop < C_MAX_RB_NUM;u8loop++)
		{
			if(INS_IDLE == g_astruRlcUlIns[u8loop].u8Status)
			{
				/* 记录相应值 */
				g_astruRlcUlIns[u8loop].u32EntityID = u32EntityID;
				g_astruRlcUlIns[u8loop].u8Status = INS_BUSY;
				g_astruRlcUlIns[u8loop].u8Ttl = C_RLC_ENTITY_MAX_TTL;
				break;
			}
		}
	}

    if (RATE_1_5M == u8SpeedLevel)
    {
        u16MaxIndex = C_RATE_2M_PTT_MAX_INDEX;
		if (C_RATE_2M_PTT_MAX_INDEX == pstruMACTsInfo->u8PttIndex)
		{
            u16offset = 8;
			u16Len = 180;
		}
		else
		{
            u16offset = 6;
			u16Len = 302;

		}
	}
	else if (RATE_4_5M == u8SpeedLevel)
	{
        u16MaxIndex = C_RATE_5M_PTT_MAX_INDEX;
		if (C_RATE_5M_PTT_MAX_INDEX == pstruMACTsInfo->u8PttIndex)
		{
            u16offset = 8;
			u16Len = 112;
		}
		else
		{
            u16offset = 6;
			u16Len = 772;

		}
	}
	else
	{
        return C_SYS_ERR;
	}
    pstruRxEntity = &g_astruRlcUlIns[u8loop];
	if (0 == pstruMACTsInfo->u8PttIndex)
	{
        pstruRxEntity->struAssembleSdu.u8CrcErrNum = 0;
        pstruRxEntity->struAssembleSdu.u16DataLen = 0;
	}
    pstruRxEntity->struAssembleSdu.u8CrcErrNum++;
#if 0
	if (pstruRxEntity->struAssembleSdu.u8CrcErrNum >= C_MAX_CRC_ERR_NUM_PER)
	{
        pstruRxEntity->struAssembleSdu.u16DataLen = 0;
		if (u16MaxIndex == pstruMACTsInfo->u8PttIndex)
		{
            pstruRxEntity->struAssembleSdu.u8CrcErrNum = 0;
		}
	}
	else
#endif
	{

        memset(pstruRxEntity->struAssembleSdu.au8SduData+pstruRxEntity->struAssembleSdu.u16DataLen,
			0x00,u16Len);
		pstruRxEntity->struAssembleSdu.u16DataLen += u16Len;

	    if (u16MaxIndex == pstruMACTsInfo->u8PttIndex)
	    {
	        RLC_TxDataToUlr(struPDUHeaderInfo.u16SrcIDOfPDU, u16DstId, 0, pstruRxEntity->struAssembleSdu.u16DataLen, pstruRxEntity->struAssembleSdu.au8SduData,u8FreqUse);
	        pstruRxEntity->struAssembleSdu.u16DataLen = 0;
			pstruRxEntity->struAssembleSdu.u8CrcErrNum = 0;
		}

	}




    return sysResult;
}
