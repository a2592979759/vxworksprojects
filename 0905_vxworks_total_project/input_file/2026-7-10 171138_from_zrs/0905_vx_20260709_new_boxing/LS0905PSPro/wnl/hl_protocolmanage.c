
/******************************* 包含文件声明 *********************************/
#include "hl_com.h"
//#include "mac_packectpdu.h"

/******************************* 局部宏定义 ***********************************/


/******************************* 全局变量定义/初始化 **************************/
/*全局的协议数据单元结构体，MAC组包时使用,每次组包前要清空该结构体*/
STRU_HL_PROTOCAL_DATA_UNIT g_struMacPduInfo = {0};
STRU_HL_PROTOCAL_DATA_UNIT g_struRlcSubpduInfo = {0};

u8 g_au8Data[C_HL_MAX_MAC_PDU_LEN] = {0};
/******************************* 局部常数和类型定义 ***************************/


/******************************* 局部函数原型声明 *****************************/

u32 HL_ProtocolManage_GetNumByOffset(void *pBuffer, u32 u32offSet, u32 u32length);
void HL_ProtocolManage_SetHeaderValueForAssemble(u32 *pu32Buffer, u32 u32OffSet, u32 u32Length, u32 u32InputValue);

/******************************* 函数定义 ***************************/
/******************************************************************************
* 函数名称:  HL_ProtocolManage_GetHeaderValueForParse
*
* 功能说明: 解析UM数据Subpdu_header
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pu8Subpdu          u8 *      输入         xxxxx
* STRU_HL_HEADER_PARA      *pstruMsgHeader
* u16                *pu16OutputValue
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void HL_ProtocolManage_GetHeaderValueForParse(u8 *pu8Subpdu, STRU_HL_HEADER_INFO *pstruMsgHeader, u16 *pu16OutputValue)
{
    u8 u8Index = 0;

    if ((C_SYS_NULL == pu8Subpdu) || (C_SYS_NULL == pstruMsgHeader) || (C_SYS_NULL == pu16OutputValue))
    {
       
        return;
    }

    for (u8Index = 0; u8Index < pstruMsgHeader->u8PDUParaNum; u8Index++)//字节个数来循环
    {
        *pu16OutputValue = (u16)HL_ProtocolManage_GetNumByOffset(pu8Subpdu, pstruMsgHeader->astruHeaderPara[u8Index].u16ParaOffsetInBit,\
            pstruMsgHeader->astruHeaderPara[u8Index].u8ParaLengthInBit);

        pu16OutputValue++;
    }

}
/*******************************************************************************
* 函数名称: HL_ProtocolManage_GetNumByOffset
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pBuffer      void *      输入         xxxxx
* u32offSet        u32
* u32length       u32
*
* 函数返回: u32
* 说    明: 
*******************************************************************************/
u32 HL_ProtocolManage_GetNumByOffset(void *pBuffer, u32 u32offSet, u32 u32length)
{
    u32 u32theOffsetOfFirstByte = 0;
    u32 u32theOffsetOfNextByte = 0;
    u32 u32Num = 0;
    u32 u32NumNew = 0;
    u32 *pInt = C_SYS_NULL;
    u32 divNum = u32offSet / INT_WIDTHS;
    u32 modNum = u32offSet % INT_WIDTHS;
    u32 u32Temp = 0;
    u32 u32TempNew = 0;

    if (C_SYS_NULL == pBuffer)
    {
        
        return U32_INVALID;
    }

    pInt = (u32 *)pBuffer;

    pInt += divNum;

    if (u32length + modNum > INT_WIDTHS)
    {
        u32theOffsetOfFirstByte = u32length + modNum - INT_WIDTHS;
        u32Temp = SP_Ntohl(*pInt);
        u32Num = u32Temp;
        u32Num &= ((long int)pow(2.0, u32theOffsetOfFirstByte) - 1);

        pInt++;

        //下一个字的剩余部分处理
        //u32theOffsetOfNextByte = INT_WIDTHS - (u32length - u32theOffsetOfFirstByte);
        u32theOffsetOfNextByte = INT_WIDTHS - u32theOffsetOfFirstByte;
        u32TempNew = SP_Ntohl(*pInt);
        u32NumNew = u32TempNew >> u32theOffsetOfNextByte;
        u32NumNew &= ((long int)pow(2.0, (u32length - u32theOffsetOfFirstByte)) - 1);

        u32Num = (u32Num << u32theOffsetOfFirstByte) + u32NumNew;
    }
    else
    {   
        u32theOffsetOfFirstByte = INT_WIDTHS - modNum - u32length; 
        u32Temp = SP_Ntohl(*pInt);
        u32Num = u32Temp >> u32theOffsetOfFirstByte;
        u32Num &= ((long int)pow(2.0, u32length) - 1);
    }

    return u32Num;
}
/*******************************************************************************
* 函数名称: HL_ProtocolManage_SetHeaderValueForAssemble
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pu32Buffer      u32 *      输入         xxxxx
* u32offSet        u32
* u32length        u32
* u32InputValue  u32
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void HL_ProtocolManage_SetHeaderValueForAssemble(u32 *pu32Buffer, u32 u32OffSet, u32 u32Length, u32 u32InputValue)
{
    u32 u32theOffsetOfFirstByte = 0;
    u32 u32theOffsetOfNextByte = 0;
    u32 *pu32Int = C_SYS_NULL;
    u32 u32DivNum = u32OffSet / INT_WIDTHS;
    u32 u32ModNum = u32OffSet % INT_WIDTHS;

    if (C_SYS_NULL == pu32Buffer)
    {
        
        return;
    }

    pu32Int = pu32Buffer;
    
    pu32Int += u32DivNum;

    if (u32Length + u32ModNum > INT_WIDTHS)
    {
        u32theOffsetOfFirstByte = u32ModNum + u32Length - INT_WIDTHS;
        (*pu32Int) ^= (u32InputValue >> u32theOffsetOfFirstByte);

        pu32Int++;

        //下一个字的剩余部分处理
        //u32theOffsetOfNextByte = INT_WIDTHS - (u32Length - u32theOffsetOfFirstByte);
        u32theOffsetOfNextByte = INT_WIDTHS - u32theOffsetOfFirstByte;
        (*pu32Int) ^= (u32InputValue << u32theOffsetOfNextByte);
    }
    else
    {
        u32theOffsetOfFirstByte = INT_WIDTHS - u32ModNum - u32Length;
        (*pu32Int) ^= (u32InputValue << u32theOffsetOfFirstByte);
    }

    return;
}


/*******************************************************************************
* 函数名称: HL_ProtocolManage_SetFixedHeader
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pstruPDUInfo      STRU_HL_PROTOCAL_DATA_UNIT *      输入         xxxxx
* pu16HeaderValue        u16 *
* pstruMsgHeader        STRU_HL_HEADER_INFO *
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void HL_ProtocolManage_SetFixedHeader(STRU_HL_PROTOCAL_DATA_UNIT *pstruPDUInfo, u16 *pu16HeaderValue,STRU_HL_HEADER_INFO *pstruMsgHeader)
{
    u8 u8Index = 0;
    u32 *pu32Source = C_SYS_NULL;
    u32 au32HeaderMsg[20] = {0};

    if ((C_SYS_NULL == pstruPDUInfo) || (C_SYS_NULL == pu16HeaderValue) || (C_SYS_NULL == pstruMsgHeader))
    {
       
        return;
    }

	memset((void*)au32HeaderMsg, 0x00, 20);

    /*记录首地址*/
    pu32Source = au32HeaderMsg;

    for(u8Index = 0; u8Index < pstruMsgHeader->u8PDUParaNum; u8Index++)
    {
        HL_ProtocolManage_SetHeaderValueForAssemble(au32HeaderMsg, pstruMsgHeader->astruHeaderPara[u8Index].u16ParaOffsetInBit,\
            pstruMsgHeader->astruHeaderPara[u8Index].u8ParaLengthInBit,\
            pu16HeaderValue[u8Index]); 
    }

    for (u8Index = 0;u8Index<((pstruMsgHeader->u8HeaderLen/4)+1);u8Index++)
    {
        au32HeaderMsg[u8Index] = SP_Ntohl(au32HeaderMsg[u8Index]);
        //pu32HeaderMsg++;
    }
    memcpy(pstruPDUInfo->au8Header, pu32Source, (sizeof(u8) * (pstruMsgHeader->u8HeaderLen)));


    pstruPDUInfo->u16HeaderLength = pstruMsgHeader->u8HeaderLen;


	//SP_Free(pu32HeaderMsg);
    return;
}


/*******************************************************************************
* 函数名称: HL_ProtocolManage_SetAmRlcFixedHeader
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pstruPDUInfo      STRU_HL_PROTOCAL_DATA_UNIT *      输入         xxxxx
* pu16HeaderValue        u16 *
* pstruMsgHeader        STRU_HL_HEADER_INFO *
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void HL_ProtocolManage_SetAmRlcFixedHeader(u8 *pu8Data, u16 *pu16HeaderValue,STRU_HL_HEADER_INFO *pstruMsgHeader)
{
    u8 u8Index = 0;
    u32 *pu32Source = C_SYS_NULL;
    u32 au32HeaderMsg[20] = {0};

    if ((C_SYS_NULL == pu8Data) || (C_SYS_NULL == pu16HeaderValue) || (C_SYS_NULL == pstruMsgHeader))
    {

        return;
    }

    memset((void*)au32HeaderMsg, 0x00, 20);

    /*记录首地址*/
    pu32Source = au32HeaderMsg;

    for(u8Index = 0; u8Index < pstruMsgHeader->u8PDUParaNum; u8Index++)
    {
        HL_ProtocolManage_SetHeaderValueForAssemble(au32HeaderMsg, pstruMsgHeader->astruHeaderPara[u8Index].u16ParaOffsetInBit,\
            pstruMsgHeader->astruHeaderPara[u8Index].u8ParaLengthInBit,\
            pu16HeaderValue[u8Index]); 
    }

    for (u8Index = 0;u8Index<((pstruMsgHeader->u8HeaderLen/4)+1);u8Index++)
    {
        au32HeaderMsg[u8Index] = SP_Ntohl(au32HeaderMsg[u8Index]);
        //pu32HeaderMsg++;
    }
    memcpy(pu8Data, pu32Source, (sizeof(u8) * (pstruMsgHeader->u8HeaderLen)));


    //pstruPDUInfo->u16HeaderLength = pstruMsgHeader->u8HeaderLen;


	//SP_Free(pu32HeaderMsg);
    return;
}

/*******************************************************************************
* 函数名称: HL_ProtocolManage_CalcUesdSize
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pstruL2ProtocalDataUnit      STRU_HL_PROTOCAL_DATA_UNIT *      输入         xxxxx
*
* 函数返回: u16
* 说    明: 
*******************************************************************************/
u16 HL_ProtocolManage_CalcUesdSize(STRU_HL_PROTOCAL_DATA_UNIT *pstruL2ProtocalDataUnit)
{
    u16    u16PDULength = 0;

    if (C_SYS_NULL == pstruL2ProtocalDataUnit)
    {

        return U16_INVALID;
    }

    /*头长度 + 数据长度 + LI字节数(2字节*个数)*/
    u16PDULength = pstruL2ProtocalDataUnit->u16HeaderLength + \
        pstruL2ProtocalDataUnit->u16DataLength + \
        ((pstruL2ProtocalDataUnit->u16SumLiNum)*C_SID_AND_F_BYTE_NUM);

    return u16PDULength;
}


/*******************************************************************************
* 函数名称: HL_ProtocolManage_PackProtocalData
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pstruL2ProtocalDataUnit      STRU_HL_PROTOCAL_DATA_UNIT *      输入         xxxxx
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void HL_ProtocolManage_PackProtocalData(STRU_HL_PROTOCAL_DATA_UNIT *pstruL2ProtocalDataUnit)
{
    u16 u16PDULength = 0;
    //u8 au8Data[C_HL_MAX_PDU_LEN] = {0};

    if (C_SYS_NULL == pstruL2ProtocalDataUnit)
    {
        return;
    }

    //memset(g_au8Data, 0, C_HL_MAX_MAC_PDU_LEN);

    u16PDULength = pstruL2ProtocalDataUnit->u16HeaderLength + pstruL2ProtocalDataUnit->u16DataLength;
    if ((u16PDULength == 0)||(u16PDULength > C_HL_MAX_MAC_PDU_LEN))
    {
        return;
    }
    
    /*头部分*/
    if (pstruL2ProtocalDataUnit->u16HeaderLength > 0)
    {
        memcpy(g_au8Data , pstruL2ProtocalDataUnit->au8Header, pstruL2ProtocalDataUnit->u16HeaderLength);

    }
    
    #if 0
    /*头LI部分*/
    if (pstruL2ProtocalDataUnit->u16SumLiNum > 0)
    {
        SP_Memcpy(au8Data + pstruL2ProtocalDataUnit->u16HeaderLength, \
            pstruL2ProtocalDataUnit->au16LI, \
            pstruL2ProtocalDataUnit->u16SumLiNum*2);
    }
    #endif

    /*数据部分*/
    if (pstruL2ProtocalDataUnit->u16DataLength > 0)
    {
        if (C_SYS_NULL == memcpy(g_au8Data + pstruL2ProtocalDataUnit->u16HeaderLength, \
            pstruL2ProtocalDataUnit->au8Data, \
            pstruL2ProtocalDataUnit->u16DataLength))
        {
            return;
		}

    }

    /*将组好的数据放入au8Data中*/ 
    if (C_SYS_NULL == memcpy(pstruL2ProtocalDataUnit->au8Data, g_au8Data, u16PDULength))
    {
        //ALARM(ALARM_COPY_FAIL, ALARM_LEVEL_MINOR, u16PDULength, 0, 0, 0);
    }
    pstruL2ProtocalDataUnit->u16DataLength = u16PDULength;
    
    return;
}


/*******************************************************************************
* 函数名称: HL_ProtocolManage_UpdateProtocalData
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pstruL2ProtocalDataUnit      STRU_HL_PROTOCAL_DATA_UNIT *      输入         xxxxx
* pu8Data                             u8 *
* u16DataLen                        u16
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void HL_ProtocolManage_UpdateProtocalData(STRU_HL_PROTOCAL_DATA_UNIT *pstruL2ProtocalDataUnit, u8 *pu8Data, u16 u16DataLen)
{
    if ((C_SYS_NULL == pstruL2ProtocalDataUnit) || (C_SYS_NULL == pu8Data))
    {

        return;
    }

    if ((u16DataLen == 0)||(u16DataLen >= C_HL_MAX_MAC_PDU_LEN))
    {
        return;
	}

    ///*更新LI及其个数*/
    //HL_ProtocolManage_UpdateProtocalHeaderLI(pstruL2ProtocalDataUnit,u16DataLen);
    
    /*更新数据及数据长度*/
    if (C_SYS_NULL == memcpy(pstruL2ProtocalDataUnit->au8Data + pstruL2ProtocalDataUnit->u16DataLength, pu8Data, u16DataLen))
    {
        //ALARM(ALARM_COPY_FAIL, ALARM_LEVEL_MINOR, pstruL2ProtocalDataUnit->u16DataLength, u16DataLen, 0, 0);
    }
    pstruL2ProtocalDataUnit->u16DataLength += u16DataLen;
    
    return;
}


/*******************************************************************************
* 函数名称: HL_ProtocolManage_UpdateProtocalHeaderLI
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pstruL2ProtocalDataUnit      STRU_HL_PROTOCAL_DATA_UNIT *      输入         xxxxx
* u16DataLen                        u16
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void HL_ProtocolManage_UpdateProtocalHeaderLI(STRU_HL_PROTOCAL_DATA_UNIT *pstruL2ProtocalDataUnit, u16 u16DataLen)
{
    if (C_SYS_NULL == pstruL2ProtocalDataUnit)
    {
        
        return;
    }

    /*更新LI及其个数*/
    pstruL2ProtocalDataUnit->au16LI[pstruL2ProtocalDataUnit->u16SumLiNum] = u16DataLen;
    pstruL2ProtocalDataUnit->u16SumLiNum++;

    return;
}


/*******************************************************************************
* 函数名称: HL_ProtocolManage_PackProtocalDataHeader
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pstruPDUInfo      STRU_HL_PROTOCAL_DATA_UNIT *      输入         xxxxx
* pu16HeaderValue    u16 *
* pstruHlHeaderInfo   STRU_HL_HEADER_INFO *
* u8LIOffset              u8
* bFollowLIFlag          SYS_BOOL
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void HL_ProtocolManage_PackProtocalDataHeader(STRU_HL_PROTOCAL_DATA_UNIT *pstruPDUInfo, 
    u16 *pu16HeaderValue, STRU_HL_HEADER_INFO *pstruHlHeaderInfo, u8 u8LIOffset, SYS_BOOL bFollowLIFlag)
{
    if ((C_SYS_NULL == pstruPDUInfo) || (C_SYS_NULL == pu16HeaderValue) || (C_SYS_NULL == pstruHlHeaderInfo))
    {
        
        return;
    }
 #if 0   
    HL_ProtocolManage_SetFixedHeader(pstruPDUInfo,pu16HeaderValue,pstruHlHeaderInfo);
 #endif

    if (C_MAC_PDU_FLAG_OFFSET == u8LIOffset)
    {
        pstruPDUInfo->au8Header[0]= pu16HeaderValue[MAC_PDU_SRCID];
        pstruPDUInfo->u16HeaderLength = pstruHlHeaderInfo->u8HeaderLen;
    }
    else
    {
        HL_ProtocolManage_SetFixedHeader(pstruPDUInfo,pu16HeaderValue,pstruHlHeaderInfo);
    }

    /*MACPDU*/
    /*设置PDU头其它部分SID + F1 + F2*/
    HL_ProtocolManage_PackHeaderLI(pstruPDUInfo, u8LIOffset, bFollowLIFlag);

    /*最后一位取反表示后面跟着数据*/
    if (pstruPDUInfo->u16HeaderLength > 0)
    {
        pstruPDUInfo->au8Header[pstruPDUInfo->u16HeaderLength - 1] ^= (0x01);
    }

    return;
}


/*******************************************************************************
* 函数名称: HL_ProtocolManage_PackHeaderLI
*
* 功能说明: 
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pstruPDUInfo       STRU_HL_PROTOCAL_DATA_UNIT      输入         xxxxx
* u8LIOffset          u8
* u8FollowLIFlag     u8
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void HL_ProtocolManage_PackHeaderLI(STRU_HL_PROTOCAL_DATA_UNIT *pstruPDUInfo, u8 u8LIOffset, SYS_BOOL u8FollowLIFlag)
{
    u16 u16Index = 0;
    u16 u16SID = 0;
    u8 u8TempOffset = 0;
    u8 u8TempValidFlag = 1;
    u8 u8SelfDataLIFlag = 0;
    u8 u8OtherDataLIFlag = 0;

    if (C_SYS_NULL == pstruPDUInfo)
    {
        
        return;
    }

    /*生成初始Flag*/
    u8TempOffset = (u8LIOffset-1);
    if (u8LIOffset > 1)
    {
        u8SelfDataLIFlag = (0<<u8TempOffset) + u8FollowLIFlag;/*0表示自身数据*//*bFollowLIFlag表示后面跟着LI标志位*/
        u8OtherDataLIFlag = (1<<u8TempOffset) + u8FollowLIFlag;/*1表示其它模块数据*//*bFollowLIFlag表示后面跟着LI标志位*/
    }
    else
    {
        u8SelfDataLIFlag = u8FollowLIFlag;/*0表示自身数据*//*bFollowLIFlag表示后面跟着LI标志位*/
        u8OtherDataLIFlag = u8FollowLIFlag;/*1表示其它模块数据*//*bFollowLIFlag表示后面跟着LI标志位*/
    }

    /*根据计算LIFlag有效位数*/
    while (u8TempOffset)
    {
        u8TempValidFlag += 1<<u8TempOffset;
        u8TempOffset--;
    }

    /*初始Flag和有效位数相与，生成最后的LIFlag*/
    u8SelfDataLIFlag &= u8TempValidFlag;/*0表示自身数据*/
    u8OtherDataLIFlag &= u8TempValidFlag;/*1表示自身数据*/

    /*初始Flag和有效位数相与，生成最后的LIFlag*/   
    for(u16Index = 0; u16Index < pstruPDUInfo->u16SelfDataLiNum; u16Index++)
    {
        /*SID(14bit) + (MACsduFlag 1bit:0) + (SID or DATA FLAG 1bit:0表示后面跟着SID,1表示后面跟着数据)*/
        u16SID = (pstruPDUInfo->au16LI[u16Index]<<u8LIOffset) + u8SelfDataLIFlag;
        u16SID = SP_Ntohs(u16SID);/*大小端转换*/
        if (C_SYS_NULL == memcpy(pstruPDUInfo->au8Header + pstruPDUInfo->u16HeaderLength, &u16SID, sizeof(u16SID)))
        {
             //ALARM(ALARM_COPY_FAIL, ALARM_LEVEL_MINOR, pstruPDUInfo->u16HeaderLength, u16SID, 0, 0);
        }
        pstruPDUInfo->u16HeaderLength += sizeof(u16SID);
    }

    /*RLCPDU*/
    for(u16Index = pstruPDUInfo->u16SelfDataLiNum; u16Index < pstruPDUInfo->u16SumLiNum; u16Index++)
    {
        /*SID(14bit) + (RLCpduFlag 1bit:1) + (SID or DATA FLAG 1bit:0表示后面跟着SID)*/
        u16SID = (pstruPDUInfo->au16LI[u16Index]<<u8LIOffset) + u8OtherDataLIFlag;
        u16SID = SP_Ntohs(u16SID);/*大小端转换*/
        if (C_SYS_NULL == memcpy(pstruPDUInfo->au8Header + pstruPDUInfo->u16HeaderLength, &u16SID, sizeof(u16SID)))
        {
            //ALARM(ALARM_COPY_FAIL, ALARM_LEVEL_MINOR, pstruPDUInfo->u16HeaderLength, u16SID, 0, 0);
        }
        pstruPDUInfo->u16HeaderLength += sizeof(u16SID);
    }

    return;
}
/******************************* 源文件结束 ***********************************/
