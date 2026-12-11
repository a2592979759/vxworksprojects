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

SEM_ID g_WNU_MutexSemTxSdu = 0;

u32 g_u32WNU_MicroSlotCnt = 0;/*2560个微时隙为1s，每隔1sSDU数据生存期减一*/
u32 g_u32WnuBufferNum = 0;
u8 g_u8slotdelay = 0;
u32 g_u32enterWnu = 0;
u8 g_u8WnuDataIndPre = 0;
u8 g_u8WnuDataInd = 0;
u8 g_u8DataSndFlag = 0;
u8 g_u8PttSndFlag = 0;
u8 g_u8PttSndFlagPre = 0;
//u8 g_u8PttReleaseFlag = 0;




u8 g_u8splitnum = U8_INVALID;
u8 *g_pu8wnudata = NULL;
u32 g_u32WNU_DeleteSduFailNum = 0;
u32 g_u32WnuDeleteNum = 0;
u8 g_u8bufferindex = 0;
u8 g_u8SduPriindex = 0;
u8 g_u8SduDataindex = 0;
u8 g_wnu_u8IpCompensation = 0;
u32 g_WNU_MaskAddr = 0xFFFFFF00;
u32 g_WNU_DevIpAddr = 0;
u16 g_WNU_WindowSize = 0;
u32 g_u32GetBufferMallocFail = 0;
u32 g_u32WnuPduEntityOverRange = 0;
u32 g_u32WnuDeletePduErr1 = 0;
u32 g_u32WnuDeletePduErr2 = 0;
u32 g_u32WnuMutexCreatErr = 0;
u32 g_u32WnuMutexSemTxSduErr = 0;
u32 g_u32MacGetSduErr = 0;
u32 g_u32MacGetSduIn = 0;
u32 g_u32MacGetSduOut = 0;
u32 g_u32WnuBoStatTooMany = 0;
u32 g_u32WnuMcmNum = 0;


STRU_WNU_TX_SDU_LIST  g_WNU_SDU_List;                                         /*WNU收到来自上层的数据存入的缓存，或者中继的数据*/

STRU_WNU_SDU_DST   g_WNU_SingleBrdDstEntity[C_HL_MAX_NODE_NUM + 1];        /*根据目的地址的不同,优先级不同，建立SDU索引和单播实体，用于快速寻找数据SDU*/
STRU_WNU_SDU_PRI    g_WNU_WholeBrdPri[C_HL_PRI_MAX];                      /*根据优先级来存储全网广播数据SDU,建立链表*/

STRU_TX_WNU_PDU_LIST   g_WNU_PDUList;    /*发送的PDU数据链表*/
STRU_WNU_GROUP_PRI  g_WNU_GroupEntity[WNU_GROUP_NODE_NUM];         /*全网广播，组播发送实体，实体的索引是目的地址- C_HL_MULTI_BRDCST_ADDR_MIN*/


STRU_WNU_RX_PDU_UNITE   g_WNU_Rx_Pdu;                       /*接收数据的PDU链表*/

STRU_WNU_STAT_MCM_TRAFFIC g_wnu_McmTafficStat = {0};
STRU_WNU_BO_STAT g_WNU_BoStat;                  /*Bo统计信息*/

extern u16 g_u16PttArriveSlot;
extern u16 g_u16CurrentSlot;

/*ip到id映射如果发生改变，同步更新WNU_Ip2Id*/
SYS_STATUS WNU_SrcIpAndDstIpMapId(u32 u32SrcIp, u32 u32DstIp, u16 *pu16SrcId,u16 *pu16DstId)
{
    u32 u32TempV;
    u32 u32SrcTempV;
    u32 u32TempIP;
    u8 u8DstId = 0;
    //STRU_WNC_LKMNG_RECORD_RT_INFO struRtInfo[C_ROUTE_MAX_RELAY_MEMBER_NUM];    

    u32TempIP = ((SP_Ntohl(g_WNU_DevIpAddr)) & g_WNU_MaskAddr);
    /*源IP的处理*/

    u32SrcTempV = (u32SrcIp << (32 - C_VALID_LENGTH));
    *pu16SrcId = (u16)(u32SrcTempV >>(32 - C_VALID_LENGTH));

    if (u32TempIP == (u32SrcIp& g_WNU_MaskAddr))
    {
        *pu16SrcId -= g_wnu_u8IpCompensation;
        if(!IS_UNICAST_ADDR(*pu16SrcId))
        {        
            return C_SYS_ERR;
        }
            
    }


    /*目的IP处理*/	
    u32TempV = (u32DstIp << (32 - C_VALID_LENGTH));
    *pu16DstId = (u16)(u32TempV >>(32 - C_VALID_LENGTH));
	
    /*单播:1 优先寻找属于自组网内部网段IP的节点，找到对应节点则跳出； 192.168.0.1-192.168.0.200*/
    if (u32TempIP == (u32DstIp& g_WNU_MaskAddr))
    {
        *pu16DstId -= g_wnu_u8IpCompensation;
        if(!IS_UNICAST_ADDR(*pu16DstId))
        {           
            return C_SYS_ERR;
        }
            
    }
    /*组播:1 寻找是否为组播地址，找到对应节点则跳出*/
    else if((C_HL_MULTI_BRDCST_RANGE_MIN  <= (u32DstIp & C_HL_MULTI_BRDCST_NET_MASK))&&(C_HL_MULTI_BRDCST_RANGE_MAX  >= (u32DstIp & C_HL_MULTI_BRDCST_NET_MASK)))
    {
			
		*pu16DstId = C_HL_ALL_BRDCST_ADDR;

    }
	else
	{

	}



    return  C_SYS_OK;
    
}

u8  WNU_PortMappedServType(u16  u16Port)
{
    u8 u8ServType = U8_INVALID;

    u8ServType = (u8)ENUM_WNU_EX_IP_SDU_TYPE_BE;           /* pri 3*/

    return u8ServType;
}


 /*******************************************************************************
* 函数名称: WNU_GetServPri()
* 功    能:业务类型映射到优先级
* 参数类型: void
* 参    数: 无
* 参数名称      类型                 输入/输出       描述
*
* 返 回 值:无
* 修改历史: 
*******************************************************************************/
u8 WNU_GetServPri(u8 u8ServType)
{
    u8    u8TrafficPri = U8_INVALID;

	if (ENUM_WNU_EX_IP_SDU_TYPE_BE == u8ServType)
	{
        u8TrafficPri = 3;
	}


	
    return   u8TrafficPri;
}

u8 WNU_GetSndSubNetFlag(u16 u16DstId)
{
    u8 u8SubNetFlag = U8_INVALID;
    
    if(IS_SINGLE_BRD(u16DstId))
    {
        return 1;
    }
	u8SubNetFlag = 1;
	#if 0
    //u8SubNetFlag = WNU_NodeIdInWhichSubNet();     
    if(RRM_bIsGatewayNode())   /*跨网节点*/
    {
        if((u16)C_HL_FIRST_NET_BRDCST_ADDR == u16DstId)
        {
            u8SubNetFlag = ENUM_HL_SUB_NET_FIRST;
        }
        else if(C_HL_SECOND_NET_BRDCST_ADDR == u16DstId)
        {
            u8SubNetFlag = ENUM_HL_SUB_NET_SECOND;
        }
        else
        {
            if(C_HL_ALL_BRDCST_ADDR== u16DstId)
            {
                u8SubNetFlag = WNC_GetOneSubNetbroadRt();
            }
            else
            {
                if(C_SYS_OK == WNC_GetOneSubNetGroupRt(u16DstId,ENUM_HL_SUB_NET_FIRST))
                {
                    if(C_SYS_ERR== WNC_GetOneSubNetGroupRt(u16DstId,ENUM_HL_SUB_NET_SECOND))
                    {
                        u8SubNetFlag = ENUM_HL_SUB_NET_FIRST;
                    }
                    else
                    {
                        u8SubNetFlag =  ENUM_HL_SUB_NET_FIRST_SECOND;
                    }
                }
                else
                {
                    if(C_SYS_OK == WNC_GetOneSubNetGroupRt(u16DstId,ENUM_HL_SUB_NET_SECOND))
                    {
                        u8SubNetFlag = ENUM_HL_SUB_NET_SECOND;

                    }
                    else
                    {
                        u8SubNetFlag = U8_INVALID;
                        AOM_DebugInfo("[WNU]GetSndSubNetFalg Fail!DstId:%d\r\n",u16DstId);                       
                        ALARM(ALARM_WNU_SUBNETFLAG_ERROR, ALARM_LEVEL_WARN, u16DstId, u8SubNetFlag, 0, 0);
                    }
                }
            }

        }
    }
    #endif
    return u8SubNetFlag;
}


/*******************************************************************************
* 函数名称: WNU_FillUlrWnuDataReq()
* 功    能:填写STRU_ULRWNU_DATA_REQ的各字段
* 参数类型: void
* 参    数: 无
* 参数名称      类型                 输入/输出       描述
*
* 返 回 值:无
* 修改历史:
*******************************************************************************/
void WNU_FillUlrWnuDataReq(u16 u16DstId,u8 u8TrafficType,STRU_IP_HEADER	*pstruIpHeader,u8 *pu8RecvBuf,STRU_ULRWNU_DATA_REQ  *pstruDatReq)
{
    u16 u16DataLen = 0;
    int s32ret;
    STRU_UDP_HEADER *pstruUdpHeader = (STRU_UDP_HEADER *)(pu8RecvBuf +(pstruIpHeader->u8VerLen & 0x0F)*4);

    if((u16)C_HL_NBR_BRDCST_ADDR == u16DstId)
    {
        pstruDatReq->bRoute = FALSE;
    }
    else
    {
        pstruDatReq->bRoute = TRUE; 
    }
	pstruDatReq->u16SrcId = g_u8MyNodeId;
    pstruDatReq->u16DstId = u16DstId;
    pstruDatReq->u8Type = u8TrafficType;
    pstruDatReq->u8Pri = WNU_GetServPri(u8TrafficType);
    pstruDatReq->enumDstMod = ENUM_DST_MODULE_MCM;
    pstruDatReq->u8SubNetFlag = WNU_GetSndSubNetFlag(u16DstId);
    u16DataLen = SP_Ntohs(pstruIpHeader->u16TotalLen);
    //pstruDatReq->u8Rsv[0] = C_WNU_DATA_UNCOMPRESS;
    //pstruDatReq->u16Rsv = u16DataLen; //数据压缩，但是bo上报实际长度

    if(ENUM_WNU_EX_IP_SDU_TYPE_BE == u8TrafficType)
    {

        memcpy(&pstruDatReq->au8ServiceData[0],&(pstruUdpHeader->u16SrcPort),sizeof(u16));
        memcpy(&pstruDatReq->au8ServiceData[2],&(pstruUdpHeader->u16DstPort),sizeof(u16));
        memcpy(&pstruDatReq->au8ServiceData[4],&(pstruIpHeader->u16Ident),sizeof(u16));
        memcpy(&pstruDatReq->au8ServiceData[6],&(pstruIpHeader->u16Flags),sizeof(u16));
        memcpy(&pstruDatReq->au8ServiceData[8],&(pstruIpHeader->u8Proto),sizeof(u8));
        memcpy(&pstruDatReq->au8ServiceData[9],&(pstruUdpHeader->u16CheckSum),sizeof(u16));
        memcpy(&pstruDatReq->au8ServiceData[11],&(pstruUdpHeader->u16Len),sizeof(u16));
        memcpy(&pstruDatReq->au8ServiceData[13],pu8RecvBuf + 28,u16DataLen - 28);
        //pstruDatReq->u8Rsv[1] = C_WNU_DATA_COMPRESS;
        pstruDatReq->u16Len = u16DataLen - 28 + 13;
		
        return;		
    }
#if 0		
    {
    	if(ENUM_WNU_EX_IP_SDU_TYPE_PTT == u8TrafficType)
    	{
    	#if 1  
             //lgg 非米模式下，不传ip、udp头
    		SP_Memcpy(&pstruDatReq->au8ServiceData[0],pu8RecvBuf + 28,u16DataLen - 28);
            //pstruDatReq->u8Rsv[1] = C_WNU_DATA_COMPRESS;
            pstruDatReq->u16Len = u16DataLen - 28;
        #endif

       #if 0
            /*不压缩数据，用于SDK数据测试*/
    		SP_Memcpy(&pstruDatReq->au8ServiceData[0],pu8RecvBuf,u16DataLen);
            pstruDatReq->u16Len = u16DataLen;
        #endif

    		return;
    	}
        else if(((ENUM_WNU_EX_IP_SDU_TYPE_VOICE == u8TrafficType) ||
    		((0 == g_wnu_u8PttRtpReduce)&&(ENUM_WNU_EX_IP_SDU_TYPE_PTT == u8TrafficType)))&&\
        (1 == g_WNU_u8ReducePTTIPHeader) && (0 == (SP_Ntohs(pstruIpHeader->u16Flags) & 0x1FFF))&&(IPPROTO_UDP == pstruIpHeader->u8Proto))
        {
            SP_Memcpy(&pstruDatReq->au8ServiceData[0],&(pstruUdpHeader->u16SrcPort),sizeof(u16));
            SP_Memcpy(&pstruDatReq->au8ServiceData[2],&(pstruUdpHeader->u16DstPort),sizeof(u16));
            SP_Memcpy(&pstruDatReq->au8ServiceData[4],&(pstruIpHeader->u16Ident),sizeof(u16));
            SP_Memcpy(&pstruDatReq->au8ServiceData[6],&(pstruIpHeader->u16Flags),sizeof(u16));
            SP_Memcpy(&pstruDatReq->au8ServiceData[8],&(pstruIpHeader->u8Proto),sizeof(u8));
            SP_Memcpy(&pstruDatReq->au8ServiceData[9],&(pstruUdpHeader->u16CheckSum),sizeof(u16));
            SP_Memcpy(&pstruDatReq->au8ServiceData[11],&(pstruUdpHeader->u16Len),sizeof(u16));
            SP_Memcpy(&pstruDatReq->au8ServiceData[13],pu8RecvBuf + 28,u16DataLen - 28);
            pstruDatReq->u8Rsv[1] = C_WNU_DATA_COMPRESS;
            pstruDatReq->u16Len = u16DataLen - 28 + 13;
    		
            return;
        }
        else if((1 == g_wnu_u8PttRtpReduce)&&((ENUM_WNU_EX_IP_SDU_TYPE_PTT == u8TrafficType))&&(1 == g_WNU_u8ReducePTTIPHeader) &&\
            (0 == (SP_Ntohs(pstruIpHeader->u16Flags) & 0x1FFF))&&(IPPROTO_UDP == pstruIpHeader->u8Proto))
        {
            SP_Memcpy(&pstruDatReq->au8ServiceData[0],&(pstruUdpHeader->u16SrcPort),2);
            SP_Memcpy(&pstruDatReq->au8ServiceData[2],&(pstruUdpHeader->u16DstPort),2);
            /*增加RTP协议的PlayLoadType 20181227*/
            pstruDatReq->au8ServiceData[4] = pu8RecvBuf[29]; /*流媒体的IP数据头，第30个字节是RTP的承载*/
            SP_Memcpy(&pstruDatReq->au8ServiceData[5],pu8RecvBuf + 28 + 12,u16DataLen - 28 - 12);
            pstruDatReq->u8Rsv[1] = C_WNU_DATA_COMPRESS;
            pstruDatReq->u16Len = u16DataLen - 28 + 5 -12;  //20181218 test for deleting the header of RTP , 12 bytes
    		//pstruDatReq->u8Rsv[0] = C_WNU_DATA_COMPRESS;  //20190115 该参数用于应用于具体的RTP头压缩//20190308该参数u8Rsv[0]用于具体的数据压缩

            return;
        }
        else if((ENUM_WNU_EX_IP_SDU_TYPE_VIDEO_1 == u8TrafficType) || (ENUM_WNU_EX_IP_SDU_TYPE_VIDEO == u8TrafficType)) //视频不压缩
        {
            pstruDatReq->u8Rsv[1] = C_WNU_DATA_UNCOMPRESS;
            pstruDatReq->u8Rsv[0] = C_WNU_DATA_UNCOMPRESS;
        }
        else
        {
            pstruDatReq->u8Rsv[1] = C_WNU_DATA_UNCOMPRESS;
        }
    }

	
    if((1 == g_WNU_u16CompressSwitch) && (C_HL_NBR_BRDCST_ADDR != u16DstId ))
    {
        if(u16DataLen >= 100)
        {
            SP_Memcpy(&pstruDatReq->au8ServiceData[0],pu8RecvBuf,20);

            s32ret = zlib_compress(Z_BEST_COMPRESSION, pu8RecvBuf + 20, u16DataLen - 20, &(pstruDatReq->au8ServiceData[20]), C_EX_ITRF_MAX_IP_DATA_LEN - 20);
            if(s32ret < 0)
            {
                ALARM(1200, ALARM_LEVEL_WARN, u16DataLen, 0, 0, 0);
            }
            else
            {
                if((s32ret + 20) < u16DataLen)
                {
                    u16DataLen =  s32ret + 20;
                    pstruDatReq->u16Len = u16DataLen;
                    pstruDatReq->u8Rsv[0] = C_WNU_DATA_COMPRESS;
                    return;
                }

            }
        }
    }
#endif    
#if 0
    if(pstruIpHeader->u8Proto == IPPROTO_UDP)
    { 
        if(5001 == SP_Ntohs(pstruUdpHeader->u16SrcPort))
        {
            //u16DataLen = 28 + 54;
            if(u16DataLen >= (28 + 54))
            {
                SP_Memcpy(&pstruDatReq->au8ServiceData[0],pu8RecvBuf,82);

                u16ret = zlib_compress(Z_BEST_COMPRESSION, pu8RecvBuf + 82, u16DataLen - 82, &(pstruDatReq->au8ServiceData[82]), C_EX_ITRF_MAX_IP_DATA_LEN-82);
                if(u16ret < 0)
                {
                    ALARM(1200, ALARM_LEVEL_WARN, u16DataLen, 0, 0, 0);
                }
                else
                {
                    ALARM(1201, ALARM_LEVEL_WARN, u16ret, u16DataLen, 0, 0);
                    u16DataLen =  u16ret + 82;
                    pstruDatReq->u16Len = u16DataLen;
                    pstruDatReq->u8TransLevel = WNU_GetServLevel(u16DstId,u8TrafficType);

                    pstruDatReq->u8SubNetFlag = WNU_GetSndSubNetFalg(u16DstId);

                    return;
                }
            }
            
        }
        else if(5001 == SP_Ntohs(pstruUdpHeader->u16DstPort))
        {
            //if(SP_Ntohs(pstruIpHeader->u16TotalLen) - 28 > 38)
            {
                //u16DataLen = 28 + 38;
                if(u16DataLen >= (28 + 38))
                {
                    SP_Memcpy(&pstruDatReq->au8ServiceData[0],pu8RecvBuf,66);
                    u16ret = zlib_compress(Z_BEST_COMPRESSION, pu8RecvBuf + 66, u16DataLen -66, &(pstruDatReq->au8ServiceData[66]), C_EX_ITRF_MAX_IP_DATA_LEN - 66);
                    if(u16ret < 0)
                    {
                        ALARM(1200, ALARM_LEVEL_WARN, u16DataLen, 0, 0, 0);
                    }
                    else
                    {
                        ALARM(1201, ALARM_LEVEL_WARN, u16ret, u16DataLen, 0, 0);
                        u16DataLen =  u16ret + 66;
                        pstruDatReq->u16Len = u16DataLen;
                        pstruDatReq->u8TransLevel = WNU_GetServLevel(u16DstId,u8TrafficType);

                        pstruDatReq->u8SubNetFlag = WNU_GetSndSubNetFalg(u16DstId);

                        return;
                    }
                }
                
            }
        }
    }
    pstruDatReq->u8TransLevel = WNU_GetServLevel(u16DstId,u8TrafficType);

    pstruDatReq->u8SubNetFlag = WNU_GetSndSubNetFalg(u16DstId);
#endif
    pstruDatReq->u16Len = u16DataLen;

    memcpy(&pstruDatReq->au8ServiceData[0],pu8RecvBuf,pstruDatReq->u16Len);
    return; 
}

/*******************************************************************************
* 函数名称:  WNU_ParseServParam()
* 功    能: 解析业务类型
* 参数类型: void
* 参    数: 无
* 参数名称      类型                 输入/输出       描述
*
* 返 回 值:无
* 修改历史: 
*******************************************************************************/
s32 WNU_ParseServParam(u8        *u8RecvBuf,STRU_ULRWNU_DATA_REQ *pstruDatReq,u16 u16Len)
{   
    STRU_IP_HEADER  *pstruIpHeader;
    STRU_UDP_HEADER *pstruUdpHeader;
    STRU_TCP_HEADER *pstruTcpHeader;
    STRU_ICMP_HEADER *pstruIcmpHeader;
    //STRU_WNUWNC_ICMP_IND struWnuWncIcmpInd;
    u8  u8IcmpType;
    SYS_STATUS sysReturn;
    u16 u16MsgType;
    u8  u8TrafficType;
    u16 u16SrcId;
    u16 u16DstId;
    SYS_BOOL bDiscardIcmp = FALSE;
    u16 u16Fregment;
    u8 u8ipmadidway;
    u16 u16Random;
	u8 u8Precedence = 0;
	u8 u8MF;
	static u16 u16count = 0;
	
#ifdef ZZW_NET_IP_DATA
    pstruIpHeader =(STRU_IP_HEADER  *)u8RecvBuf;
    if((C_WNU_IPV4 == pstruIpHeader->u8VerLen >> 4) && (C_WNU_IPHEADER_LEN <= (pstruIpHeader->u8VerLen & 0x0F)))
    {    	
		pstruUdpHeader = (STRU_UDP_HEADER *)(u8RecvBuf +(pstruIpHeader->u8VerLen & 0x0F)*4);

        if(C_SYS_ERR == (WNU_SrcIpAndDstIpMapId(SP_Ntohl(pstruIpHeader->u32SourceIP),SP_Ntohl(pstruIpHeader->u32DestIP),&u16SrcId, &u16DstId)))
        {
            return C_SYS_ERR;       
        }

        if(g_u8MyNodeId == u16DstId)
        {
            /*告警*/
            
            return C_SYS_ERR;
        }
		
        /*对于分段IP数据的处理*/
        u16Fregment = SP_Ntohs(pstruIpHeader->u16Flags) & 0x1FFF;
        u8MF =  (u8)((SP_Ntohs(pstruIpHeader->u16Flags) & 0x2000) >> 13);
        //u16Fregment = SP_Ntohs(pstruIpHeader->u16Flags);
        if((0 != u16Fregment)||((0 == u16Fregment)&&((1 == u8MF))))
        {
            if(pstruIpHeader->u8Proto == IPPROTO_ICMP)
            {
                u8TrafficType = (u8)ENUM_WNU_EX_IP_SDU_TYPE_BE;
                WNU_FillUlrWnuDataReq(u16DstId,u8TrafficType,pstruIpHeader,u8RecvBuf,pstruDatReq);
                return C_SYS_OK;            
            }
            else
            {
        
                u8TrafficType = (u8)ENUM_WNU_EX_IP_SDU_TYPE_BE;
                WNU_FillUlrWnuDataReq(u16DstId,u8TrafficType,pstruIpHeader,u8RecvBuf,pstruDatReq);
                
                return   C_SYS_OK; 
            }
        } 
		
        if(pstruIpHeader->u8Proto == IPPROTO_UDP)
        {              
            pstruUdpHeader = (STRU_UDP_HEADER *)(u8RecvBuf +(pstruIpHeader->u8VerLen & 0x0F)*4);

            u8TrafficType = WNU_PortMappedServType(SP_Ntohs(pstruUdpHeader->u16DstPort));

            /* 针对透传业务适配优先级 */
            #if 0
            if(ENUM_WNU_EX_IP_SDU_TYPE_BE == u8TrafficType)
            {
                if((SP_Ntohs(pstruUdpHeader->u16DstPort) >= 13262) && (SP_Ntohs(pstruUdpHeader->u16DstPort) <= 13263))
                {
                    if(TRUE == IS_UNICAST_ADDR(u16DstId))
                    {
                        /* 根据TOS映射优先级 */
                        u8Precedence = (u8)(((pstruIpHeader->u8Tos) >> 5)&0x07);
                        if(0 == u8Precedence)
                        {
                            u8TrafficType = ENUM_WNU_EX_IP_SDU_TYPE_MESSAGE;
                        }
                        else if((1 == u8Precedence) || (2 == u8Precedence))
                        {
                            u8TrafficType = ENUM_WNU_EX_IP_SDU_TYPE_MESSAGE;
                        }
                        else if((3 == u8Precedence) || (4 == u8Precedence))
                        {
                            u8TrafficType = ENUM_WNU_EX_IP_SDU_TYPE_FILE;
                        }
                        else
                        {
                            /* 单播其它TOS的业务仍为尽力而为业务 */
                            ;
                        }
                    }
                    else if((TRUE == IS_MULTI_BRDCST_ADDR(u16DstId)) || (C_HL_ALL_BRDCST_ADDR == u16DstId))
                    {
                        /* 组播业务目前只有周期性定位,仍映射到尽力而为业务 */
                        ;
                    }
                }
                else 
                {
                    /* 其它端口仍为尽力而为业务 */
                    ;
                }
            }
            #endif            
            
            WNU_FillUlrWnuDataReq(u16DstId,u8TrafficType,pstruIpHeader,u8RecvBuf,pstruDatReq);

				
            
            return   C_SYS_OK;
        }
        else if(pstruIpHeader->u8Proto == IPPROTO_TCP)
        {		
            pstruTcpHeader = (STRU_TCP_HEADER *)(u8RecvBuf +(pstruIpHeader->u8VerLen & 0x0F)*4);

            u8TrafficType = WNU_PortMappedServType(SP_Ntohs(pstruTcpHeader->u16DstPort));
            
            WNU_FillUlrWnuDataReq(u16DstId,u8TrafficType,pstruIpHeader,u8RecvBuf,pstruDatReq);
          
            return   C_SYS_OK;
        }
        else if(pstruIpHeader->u8Proto == IPPROTO_ICMP)
        {
            pstruIcmpHeader = (STRU_ICMP_HEADER *)(u8RecvBuf +(pstruIpHeader->u8VerLen & 0x0F)*4);
            u8IcmpType = pstruIcmpHeader->u8Type;
            if(C_HL_WNU_ICMP_RELY == u8IcmpType)
            {
                u8TrafficType = (u8)ENUM_WNU_EX_IP_SDU_TYPE_BE;   /* PING映射为尽力而为业务 */
                
                WNU_FillUlrWnuDataReq(u16DstId,u8TrafficType,pstruIpHeader,u8RecvBuf,pstruDatReq);

                return   C_SYS_OK;
            
            }
            else if(C_HL_WNU_ICMP_REQUEST == u8IcmpType)
            {
                u8TrafficType = (u8)ENUM_WNU_EX_IP_SDU_TYPE_BE;   /* PING映射为尽力而为业务 */
                
                WNU_FillUlrWnuDataReq(u16DstId,u8TrafficType,pstruIpHeader,u8RecvBuf,pstruDatReq);

                return   C_SYS_OK;
            }
            else if(C_HL_WNU_ICMP_UNREACHABLE == u8IcmpType)
            {
                //ALARM(ALARM_WNU_SERVICE_TYPE_ERROR, ALARM_LEVEL_WARN,u8IcmpType, 0, 0, 0);
                return   C_SYS_ERR;
            }
            else
            {
                //ALARM(ALARM_WNU_SERVICE_TYPE_ERROR, ALARM_LEVEL_WARN,u8IcmpType, 0, 0, 0);
                return   C_SYS_ERR;
            }

        }
        else
        {
            u8TrafficType = (u8)ENUM_WNU_EX_IP_SDU_TYPE_BE;
            WNU_FillUlrWnuDataReq(u16DstId,u8TrafficType,pstruIpHeader,u8RecvBuf,pstruDatReq);

            return   C_SYS_OK;
        }
    }
    else
    {
        //ALARM(ALARM_WNU_ABNORMAL_OTHER, ALARM_LEVEL_WARN, pstruIpHeader->u8VerLen, 0, 0, 0);
        return   C_SYS_ERR;
    }
#else
    if (1 == g_u8MyNodeId)
    {
        u16DstId = 2;        
	}
	else if (2 == g_u8MyNodeId)
	{
        u16DstId = 1;
	}
	else
	{
        u16DstId = C_HL_ALL_BRDCST_ADDR;
	}
    u16DstId = C_HL_ALL_BRDCST_ADDR;
	u8TrafficType = (u8)ENUM_WNU_EX_IP_SDU_TYPE_BE;

    if((u16)C_HL_NBR_BRDCST_ADDR == u16DstId)
    {
        pstruDatReq->bRoute = FALSE;
    }
    else
    {
        pstruDatReq->bRoute = TRUE; 
    }
	pstruDatReq->u16SrcId = g_u8MyNodeId;
    pstruDatReq->u16DstId = u16DstId;
    pstruDatReq->u8Type = u8TrafficType;
    pstruDatReq->u8Pri = WNU_GetServPri(u8TrafficType);
    pstruDatReq->enumDstMod = ENUM_DST_MODULE_MCM;
    pstruDatReq->u8SubNetFlag = WNU_GetSndSubNetFlag(u16DstId); 
	pstruDatReq->u16Len = u16Len;
	//memcpy(&pstruDatReq->au8ServiceData[0],u8RecvBuf,u16Len);

    return   C_SYS_OK;
#endif
}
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
void Wnu_Init()
{
    s32 s32Ret = 0;
	/*全局变量的初始化*/
    memset(&g_WNU_SDU_List, 0, sizeof(g_WNU_SDU_List));
    memset(&(g_WNU_SingleBrdDstEntity[0]),0,sizeof(STRU_WNU_SDU_DST)*(C_HL_MAX_NODE_NUM + 1));	
	

    WNU_ParameterPriInit(&(g_WNU_WholeBrdPri[0]));  
	/*创建互斥量*/	
	g_WNU_MutexSemTxSdu = (SEM_ID)(semMCreate(SEM_Q_PRIORITY | SEM_DELETE_SAFE | SEM_INVERSION_SAFE));
	if (g_WNU_MutexSemTxSdu < 0)
	{
	    AOM_DebugInfo("g_WNU_MutexSemTxSdu creat err\n");
		g_u32WnuMutexCreatErr++;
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
void WNU_ProcSlotInd()
{
	g_u32WNU_MicroSlotCnt++;
	if (g_u32WNU_MicroSlotCnt >= 5)
	{
	    g_u32WNU_MicroSlotCnt = 0;
  		if(C_SYS_ERR == semTake(g_WNU_MutexSemTxSdu,WAIT_FOREVER))   
	    {
	        return;
		}
		
        WNU_TxSduDataTimeOut(WNU_SINGLE_ADDR, &(g_WNU_SDU_List.struSingleBrdcstList));
		WNU_TxSduDataTimeOut(WNU_ALL_ADDR, &(g_WNU_SDU_List.struWholeBrdcstList));

		semGive(g_WNU_MutexSemTxSdu);
	}


    return;
}
#if 0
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
        WNU_DistributeMessage(pstruMacWnuDataInd, pstruMacWnuDataInd->u16SourceId, pstruMacWnuDataInd->u16DstId,ENUM_DST_MODULE_MCM);
		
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
#endif
#if 1
/*******************************************************************************
* 函数名称: WNU_DistributeMessage
*
* 功能说明: WNU根据u8DstMod分发消息
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230606    liujisheng      创建基础版本
*******************************************************************************/
SYS_STATUS WNU_DistributeMessage(STRU_WNU_RX_SDU_DATA *pstruRxSduData,u16 u16SrcId,u16 u16DstId,u8 u8DstMod)
{
    u16 u16OpCode = U16_INVALID;
	u16 u16MsgLen = 0;
	s32 s32Ret = 0;
	STRU_WNUMCM_IP_DATA_IND  struWnuMcmIpDataInd; 
	
    switch (u8DstMod)
    {
        case ENUM_DST_MODULE_MCM:
        {
            #if 0
			struWnuMcmIpDataInd.struMsgHeader.u16MsgType = O_WNUMCM_IP_DATA_IND;
			struWnuMcmIpDataInd.struMsgHeader.u16MsgLength = pstruMacWnuDataInd->u16DataLength;
			SP_GetSfnTsn(&struWnuMcmIpDataInd.struMsgHeader.u16SuperFrameNum, &struWnuMcmIpDataInd.struMsgHeader.u16FrameNum, 
			    &struWnuMcmIpDataInd.struMsgHeader.u16TimeSlotNum);
			u16MsgLen = struWnuMcmIpDataInd.struMsgHeader.u16MsgLength + sizeof(STRU_MSG_HEADER);
			
            s32Ret = SP_Tx(C_MODULE_ID_WNL_WNU, C_MODULE_ID_AP_DATA, O_WNUMCM_IP_DATA_IND, &struWnuMcmIpDataInd, u16MsgLen, 0);
            if (C_SYS_OK != s32Ret)
			{
			    AOM_DebugInfo("WNU_DistributeMessage:sp_tx[C_MODULE_ID_AP_DATA] fail!\n");
                return C_SYS_ERR;
			}
			#endif
			udp_data_send_to_pc_task(pstruRxSduData->pu8SduData,pstruRxSduData->u16SduLen);
            if(C_HL_RB_UM_PTTVOICE == pstruRxSduData->u8RbId)
            {
                g_wnu_McmTafficStat.u32PTTWnuMcmNum++;
            }
            else
            {
                g_wnu_McmTafficStat.u32WnuMcmNum++;
				g_u32WnuMcmNum++;
            }	
			AOM_DebugInfo("WNU_DistributeMessage:srcid=%d,dstid=%d,len=%d,data:0x%x,0x%x,0x%x,0x%x,0x%x\n",
			    u16SrcId,u16DstId,pstruRxSduData->u16SduLen,pstruRxSduData->pu8SduData[0],pstruRxSduData->pu8SduData[1],
			    pstruRxSduData->pu8SduData[2],pstruRxSduData->pu8SduData[3],pstruRxSduData->pu8SduData[4]);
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
    pstruSduAttribute->u8Pri = pstruUlWnudataReq->u8Pri;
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

    u8TempPri = u8Pri % C_HL_PRI_MAX;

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
            u16DstIdIndex = (u16)(u16DstID - C_HL_ALL_BRDCST_ADDR);
			
            if(u16DstIdIndex > WNU_GROUP_NODE_NUM)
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


	g_u8WnuDataInd = 1;

    if ((0 == g_u8WnuDataIndPre)&&(1 == g_u8WnuDataInd)&&(0 == g_WNU_SDU_List.u16MaxBuffNum))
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
    if(C_SYS_OK == semTake(g_WNU_MutexSemTxSdu,WAIT_FOREVER))
    {   
	    /*修改sdu释放时间*/
	    if (0 == g_u8TestFlag)
	    {
            pstruWnuSdudata->u32SduDataReleaseTime = C_SDU_DATA_RELEASE_TIMER_LGTH;
	    }
		else
		{
            pstruWnuSdudata->u32SduDataReleaseTime = 2;
		}

        /*根据目的地址和优先级将数据插入到链表中*/
        if(C_SYS_ERR == WNU_InsertListAccodingDstAndPri(u8addrType,u16SrcId,pstruUlWnudataReq->u16DstId,u8pri,pstruWnuSdudata))
        {
            free(pstruWnuSdudata);
            pstruWnuSdudata = NULL;
            free(pu8data);
            pu8data = NULL;   
			/*释放信号量*/ 	 
			semGive(g_WNU_MutexSemTxSdu);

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
		
        /*缓存的数据进行累加*/
        g_WNU_SDU_List.u16MaxBuffNum++;

        /*释放信号量*/      
        semGive(g_WNU_MutexSemTxSdu);		
		AOM_DebugInfo("WNU_ApplyBufferAndAddList:u8Pri=%d,u16MaxBuffNum=%d\n",pstruUlWnudataReq->u8Pri,g_WNU_SDU_List.u16MaxBuffNum); 
    }
    else
    {
        /*获取信号量失败，释放内存*/
	    g_u32WnuMutexSemTxSduErr++;
        free(pstruWnuSdudata);     
        pstruWnuSdudata = NULL;
        free(pu8data);    
        pu8data = NULL;
		g_u8splitnum = U8_INVALID;
        return;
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
void WNU_SortDstID(u16 u16SrcId,u8 u8SduOrPdu,STRU_ULRWNU_DATA_REQ *pstruUlWnudataReq)
{
    u16 u16DstID;
    u16DstID = pstruUlWnudataReq->u16DstId;
	
    if((u16)C_HL_NBR_BRDCST_ADDR == u16DstID) /*邻居广播*/
    {
        //WNU_ApplyBufferAndAddList(u16SrcId,u8SduOrPdu,(u8)WNU_NBR_ADDR,&(g_WNU_SDU_List.struNeighboureBrdcstList),pstruUlWnudataReq,pstruUlWnudataReq->au8ServiceData);
    }
    else if ((u16)C_HL_ALL_BRDCST_ADDR == u16DstID)  /*全网广播*/
    {
        WNU_ApplyBufferAndAddList(u16SrcId,u8SduOrPdu,(u8)WNU_ALL_ADDR,&(g_WNU_SDU_List.struWholeBrdcstList),pstruUlWnudataReq,pstruUlWnudataReq->au8ServiceData);
    
    }
    else if (IS_GROUP_BRD(u16DstID))  /*组播,子网广播*/
    {
        //WNU_ApplyBufferAndAddList(u16SrcId,u8SduOrPdu,(u8)WNU_GROUP_PRI_ADDR,&(g_WNU_SDU_List.struGroupBrdcstList),pstruUlWnudataReq,pstruUlWnudataReq->au8ServiceData);
    }

    else if(IS_SINGLE_BRD(u16DstID))  /*单播*/
    {
        #if 0
    	if(0 == g_WNU_SDU_List.struSingleBrdcstList.u16DListNum)
    	{
			g_wnu_u32SingleBrdSequence = 0;             /*当没有数据时，序列号更新为0*/
		}
        #endif
        
        WNU_ApplyBufferAndAddList(u16SrcId,u8SduOrPdu,(u8)WNU_SINGLE_ADDR,&(g_WNU_SDU_List.struSingleBrdcstList),pstruUlWnudataReq,pstruUlWnudataReq->au8ServiceData); 
        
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
		else if(IS_SINGLE_BRD(u16DstId))  /*单播*/
        {
            WNU_ApplyBufferAndAddList(u16SrcId,u8SduOrPdu,(u8)WNU_SINGLE_ADDR,&(g_WNU_SDU_List.struSingleBrdcstList),pstruUlWnudataReq,pu8buffer);
        }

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
void WNU_IpDataReq(u8      *pu8Buffer,u16 u16Len,u8 u8Datatype)
{
    //STRU_MCMWNU_IP_DATA_REQ *pstruIpDataReq = (STRU_MCMWNU_IP_DATA_REQ *)pu8Buffer;

	STRU_ULRWNU_DATA_REQ struDataReq = {0};
	STRU_IP_HEADER  *pstruIpHeader;
    STRU_UDP_HEADER *pstruUdpHeader;
	u16 u16Destport = 0;
	s32 s32Return = 0;

	if (1 == u8Datatype)
	{
	    s32Return = WNU_ParseServParam(pu8Buffer,&struDataReq,u16Len);
		if (C_SYS_ERR == s32Return)
		{
            return;
		}
		g_u8DataSndFlag = 1;
	}
	else
	{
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
		struDataReq.u8SubNetFlag = 1;

	    struDataReq.u16Len = u16Len;
		AOM_DebugInfo("ip srcid=%d,dstid=%d,totallen=%d\n",struDataReq.u16SrcId,struDataReq.u16DstId,struDataReq.u16Len);

	    //memcpy(&(struDataReq.au8ServiceData[0]),pu8Buffer,u16Len);
	    g_u32enterWnu = 100;
	    g_u16PttArriveSlot = g_u16CurrentSlot;
        g_u8PttSndFlag = 1;
		//PTT资源未申请出来之前不缓存PTT话音包
		if ((1 == g_u8PttSndFlag)&&(0 == g_u8PttSndFlagPre))
		{
            return;
		}
	
	}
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
            if (1 == flag) 
            {
	            /*根据目的地址查找路由，是否存在路由*/
				//if (NULL != WNC_GetDstIdRouteInfo(u16DstIndex))
	            {
	                //s32Ret = WNC_GetNextSkipIdAndSkipNum(u16DstIndex,&u16DpIdNext,&u8SkipNum);
					//if (C_SYS_ERR == s32Ret)
					{
	                    //continue;
					}
					//临时加的固定路由20260306
                    u16DpIdNext = u16DstIndex;

	                /*是单播且下一跳相同*/
	                //if((IS_SINGLE_BRD(u16Dpid))&&(u16Dpid == u16DpIdNext))
					if((IS_SINGLE_BRD(u16Dpid)))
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
				#if 0
	            else
	            {
	                /*没有找到路由，重新再找数据*/
	                continue;
	            }
				#endif
            }
			
        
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
	//return  pstruWnuSduData;
#if 1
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
    u16 u16PriIndex = u8Pri % C_HL_PRI_MAX;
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
        g_u32WNU_DeleteSduFailNum++;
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
* 函数名称: WNU_FindPduInPduList
* 功    能: 在已经组成的PDU缓存区找到所需要的PDU
*    
*******************************************************************************/
u8 * WNU_FindPduInPduList(STRU_WNU_PDU_LIST *pstruWnuPduList , u16 u16Dpid,u8 u8SubNetFlag,u8 *pu8rbid, u16 *pu16Dpidnext, u16 *pu16Datalen, u8 *pu8NewSduOrLeftSduFlag)
{
    u8 u8PduIndex;
    u8 u8ValidPudIndex = 0;
    u8 u8PduNum;
    u16 u16PduOffset;
    u8 *pu8data = NULL;
    //SYS_BOOL bReuseCh = FALSE;
    STRU_WNU_PDU_DATA  *pstruWnuPduData = NULL;
    
    u8PduNum = pstruWnuPduList->u8PduNum;
    if(0 == u8PduNum)        /*PDU中没有数据*/
    {
        return pu8data;
    }

    if(u8PduNum > C_HL_TX_PDU_MAX_BUFFER)
    {
        //ALARM(ALARM_WNU_ARRAY_OVER_RANGE, ALARM_LEVEL_MAJOR, u8PduNum, 0, 0, 0);             
        return pu8data;
    }

    for(u8PduIndex = 0; u8PduIndex < C_HL_TX_PDU_MAX_BUFFER; u8PduIndex++)
    {   
        pstruWnuPduData = &(pstruWnuPduList->struWnuPdudata[u8PduIndex]);

        if(WNU_DATA_VALID== pstruWnuPduData->u8DataFlag)
        {              	
            if(((u16Dpid == pstruWnuPduData->u16dpidnext)||(u16Dpid == C_HL_NODE_ID_MAX)||   //临时测试加上(u16Dpid == C_HL_NODE_ID_MAX)这个条件20260310
                (C_HL_NBR_BRDCST_ADDR == u16Dpid))&&(u8SubNetFlag == pstruWnuPduData->u8SubNetFlag))
            {
                *pu8rbid = pstruWnuPduData->u8rbid;
                *pu16Dpidnext = pstruWnuPduData->u16dpidnext;
                u16PduOffset = pstruWnuPduData->u16PduOffset;
                *pu16Datalen = pstruWnuPduData->u16dataLen;
                pu8data = (u8 *)&(pstruWnuPduData->au8data[u16PduOffset]);

                if(0 == u16PduOffset)
                {
                    *pu8NewSduOrLeftSduFlag = 0;
                }
                else
                {
                    *pu8NewSduOrLeftSduFlag = 1;
                }
                 break;
            }
            else
            {
                 //ALARM(ALARM_WNU_GET_SEGMENT_PDU, ALARM_LEVEL_WARN, pstruWnuPduData->u16dataLen, pstruWnuPduData->u16PduOffset, pstruWnuPduData->u8SubNetFlag, pstruWnuPduData->u16dpidnext);
            }

            u8ValidPudIndex++;
            if(u8ValidPudIndex == u8PduNum)
            {
                break;
            }
        }
    }
    
    return pu8data;
}


/*******************************************************************************
* 函数名称: WNU_GetTxPduIndex
* 功    能:获取发送PDU缓存的索引
*
*******************************************************************************/
u8 WNU_GetTxPduIndex(STRU_WNU_PDU_LIST *pstruWnuPduList,u16 u16DstId,u16 u16SrcId,u8 u8Pri,u8 u8SubnetFlag)
{
    STRU_WNU_PDU_DATA *pstruWnuPduData;
    u8 u8PduIndex;

    for(u8PduIndex = 0; u8PduIndex < C_HL_TX_PDU_MAX_BUFFER; u8PduIndex++)
    {
        pstruWnuPduData = &(pstruWnuPduList->struWnuPdudata[u8PduIndex]);
        if(WNU_DATA_INVALID == pstruWnuPduData->u8DataFlag)
        {
            return u8PduIndex;
        }
        else
        {

            if((u16DstId == pstruWnuPduData->u16DstId) && (u16SrcId == pstruWnuPduData->u16SrcId) &&(u8Pri == pstruWnuPduData->u8Pri)&&(u8SubnetFlag == pstruWnuPduData->u8SubNetFlag))
            {
                pstruWnuPduData->u8DataFlag = WNU_DATA_INVALID;
                pstruWnuPduData->u16PduOffset = 0;
                pstruWnuPduData->u16dataLen = 0;
                if(0!= pstruWnuPduList->u8PduNum)
                {
	                pstruWnuPduList->u8PduNum--;
					AOM_DebugInfo("[WNU_SN]D]Discard Data:Left the part of pdu data !SrcId:%d,u16DstId:%d,u8Pri:%d subnet:%d,u8RbId:%d\r\n", u16SrcId,u16DstId,u8Pri,u8SubnetFlag,pstruWnuPduData->u8rbid);
                }
                else
                {
                    //ALARM(ALARM_WNU_TX_PDU_BUFFER_OVERFLOW, ALARM_LEVEL_WARN, pstruWnuPduData->u8SubNetFlag, pstruWnuPduData->u16dataLen, pstruWnuPduData->u16PduOffset, pstruWnuPduData->u16DstId);
                }
                return u8PduIndex;
            }

        }
    }
    return u8PduIndex;
}


/*******************************************************************************
* 函数名称: WNU_GetEntitySN
* 功    能: 获取实体的序列号
*      
*******************************************************************************/

u16  WNU_GetEntitySN(u8      u8AddrType, STRU_WNU_SDU_ATTRIBUTE *ptruWnuSduAttribute)
{
    u16 *u16SequnceNo;
    u16 u16OldSequnceNum = U16_INVALID;
    u16 u16DstIdIndex;
    u8 u8LinkIdIndex;
    u8 u8PttNumIndex;
    u8 u8SubNetFlag = ptruWnuSduAttribute->u8SubnetFlag;
    u16 u16DstId = ptruWnuSduAttribute->u16DstId;
    u16 u16SrcId = ptruWnuSduAttribute->u16SrcId;
    u8 u8Pri =ptruWnuSduAttribute->u8Pri;
    u8 u8TempPri = u8Pri % C_HL_PRI_MAX;
	
    switch(u8AddrType)
    {
        case WNU_SINGLE_ADDR:
        {
            /*用于单播查找实体*/
            if((u16DstId > C_HL_NODE_ID_MAX )||(u8Pri >= ENUM_HL_SERVICE_PRI_INVALID))
            {
                //ALARM(ALARM_WNU_ARRAY_OVER_RANGE, ALARM_LEVEL_WARN, u16DstId, u8Pri, 0, 0);
                return u16OldSequnceNum;
            }

            /*设置启动计数器，用于长时间没有被发送的数据*/
            g_WNU_SingleBrdDstEntity[u16DstId].struSameDstAndPri[u8TempPri].u32ReleaseCounter = WNU_SINGLE_BRD_ENTITY_RELEASE_LGTH;
            
            u16SequnceNo =&(g_WNU_SingleBrdDstEntity[u16DstId].struSameDstAndPri[u8TempPri].u16SequnceNo);
            break;
        }
        case WNU_ALL_ADDR:
        case WNU_GROUP_PRI_ADDR:
        {
            /*用于组播查找实体*/
            if(u16DstId < C_HL_ALL_BRDCST_ADDR)
            {
                //ALARM(ALARM_WNU_ARRAY_OVER_RANGE, ALARM_LEVEL_MAJOR, 0, u16DstId, 0, 0);        
                return u16OldSequnceNum;
            }   
            u16DstIdIndex = (u16)(u16DstId - C_HL_ALL_BRDCST_ADDR);
			
            if((u16DstIdIndex >= WNU_GROUP_NODE_NUM)||(u8Pri >= ENUM_HL_SERVICE_PRI_INVALID))
            {
                
                return u16OldSequnceNum;
            }

            /*设置启动计数器，用于长时间没有被发送的数据*/
            g_WNU_GroupEntity[u16DstIdIndex].struGroupEntity[u8TempPri].u32ReleaseCounter = WNU_GROUP_BRD_ENTITY_RELEASE_LGTH;
            
            u16SequnceNo =&(g_WNU_GroupEntity[u16DstIdIndex].struGroupEntity[u8TempPri].u16SequnceNo);
            break;
        }
                  		
        default:
        {
            
            return u16OldSequnceNum;
        }
    }

    if(NULL == u16SequnceNo)
    {
       
       return U16_INVALID;
    }
    u16OldSequnceNum = *u16SequnceNo;
    *u16SequnceNo =( *u16SequnceNo + 1 ) % WNU_MOD_FIELD;
    return u16OldSequnceNum;


}

/*******************************************************************************
* 函数名称: WNU_AddPduHead()
* 功    能:组包
* 参数类型: void
* 参    数: 无
* 参数名称      类型                 输入/输出       描述 
*******************************************************************************/
void WNU_AddPduHead(u8 u8SubNetFlag,STRU_WNU_SDU_ATTRIBUTE       *ptruWnuSduAttribute,u8 *pu8WnuPduHead,u16 u16SeqNo)
{ 

    u16 u16Len;
    u16 u16NofBit = 0;/*已经编码的bit个数*/
    u32 u32BitStringValue;/*bit串，有效bit放在最低位，即最右位*/

	pu8WnuPduHead[0] = (ptruWnuSduAttribute->bRoute<<7)|((ptruWnuSduAttribute->u8Pri&0x07)<<4)|((u8)(u16SeqNo>>8));
	pu8WnuPduHead[1] = ((u8)(u16SeqNo&0x00FF));
	pu8WnuPduHead[2] = ((u8)(ptruWnuSduAttribute->u16SrcId));
	pu8WnuPduHead[3] = ((u8)(ptruWnuSduAttribute->u16DstId));
    

    return;	
}
	
/*******************************************************************************
* 函数名称: WNU_CreatPdu
* 功    能: 产生PDU数据,并更新数据
*     
*******************************************************************************/
SYS_STATUS WNU_CreatPdu(u8 u8SubNetFlag,u8 u8addrType,STRU_WNU_SDU_DATA *pstruWnuSduData,STRU_WNU_PDU_DATA *pstruWnuPduData,u16 *dpidnext,u8 *rbid, u16 *datalen)
{
    u8 u8PduHeadLen=0;
    u16 u16SduDataLen=0;
    u16 u16DstId=0;
    u16 u16SrcId=0;
    u16 u16LinkId=0;
    u16 u16SequnceNo = U16_INVALID;
    u8 u8pri=0;
    u8 u8RelayFillByteNum = 0;
    u8* pu8data = &(pstruWnuPduData->au8data[0]);
    //STRU_UL_WNU_PDU_HEAD   astruWnuPduHead = {0};
    u8 au8WnuPduHead[30] = {0};
	u8 u8WnuPduHeadLen = 0;
    STRU_WNU_SDU_ATTRIBUTE   *ptruWnuSduAttribute = &(pstruWnuSduData->struWnuSduAttribute);

    u16DstId = ptruWnuSduAttribute->u16DstId;
    u16SrcId = ptruWnuSduAttribute->u16SrcId;
    u8pri =ptruWnuSduAttribute->u8Pri;
    *rbid = u8pri;
   

    {
        
        if((WNU_PDU_RELAY == ptruWnuSduAttribute->u8SduOrPdu)||(WNU_PDU_ISRT == (ptruWnuSduAttribute->u8SduOrPdu&0x02)))   /*中继pdu处理*/
        {
            //u16SequnceNo=WNU_GetRelaySequnce(&(pstruWnuSduData->pu8SduData[0]));
            //WNU_SndRelayPdu(u8SubNetFlag,u16SequnceNo,pstruWnuSduData,pstruRelayList,&astruWnuPduHead,&u8RelayFillByteNum);
        }
        else if(WNU_SDU == ptruWnuSduAttribute->u8SduOrPdu)
        {

            if(TRUE == ptruWnuSduAttribute->bRoute)
            {
			    
                u16SequnceNo = WNU_GetEntitySN(u8addrType,ptruWnuSduAttribute);
                if(U16_INVALID == u16SequnceNo)
                {
                    
                    *datalen = 0;
                    return C_SYS_ERR;
                }				
			    
            }
            else
            {
                u16SequnceNo = 0;/*用于不需要路由的数据*/
            }
            
            WNU_AddPduHead(u8SubNetFlag,ptruWnuSduAttribute,&au8WnuPduHead[0],u16SequnceNo);
			u8WnuPduHeadLen = 4;
        }
        

        u16SduDataLen = ptruWnuSduAttribute->u16SduDataLength;
        u8PduHeadLen = u8WnuPduHeadLen;//暂时固定是4个字节，后续需要携带组播中继节点则是变长
        
        if((u16SduDataLen > C_HL_MAX_SDU_LEN))
        {
            //ALARM(ALARM_WNU_ARRAY_OVER_RANGE, ALARM_LEVEL_WARN, u16SequnceNo, u16SrcId, u16DstId, u8pri);
            *datalen = 0;
            return C_SYS_ERR;
        }

        if(WNU_SDU == ptruWnuSduAttribute->u8SduOrPdu)
        {
            memcpy(&(pu8data[0]), &(au8WnuPduHead[0]), u8PduHeadLen);
            memcpy((&pu8data[u8PduHeadLen]), &(pstruWnuSduData->pu8SduData[0]), u16SduDataLen);
            *datalen = u16SduDataLen + u8PduHeadLen;
        }
        else if((WNU_PDU_RELAY == ptruWnuSduAttribute->u8SduOrPdu)||(WNU_PDU_ISRT == (ptruWnuSduAttribute->u8SduOrPdu&0x02)))
        {
            if((IS_GROUP_BRD(u16DstId))||(C_HL_ALL_BRDCST_ADDR == u16DstId))
            {
                memcpy(&(pu8data[0]), &(au8WnuPduHead[0]), u8PduHeadLen);
                memcpy(&(pu8data[u8PduHeadLen]), &(pstruWnuSduData->pu8SduData[u8RelayFillByteNum + WNU_GROUP_BRD_RELAY_START_POS]), (u16SduDataLen - (u8RelayFillByteNum + WNU_GROUP_BRD_RELAY_START_POS)));
                *datalen = u8PduHeadLen + (u16SduDataLen - (u8RelayFillByteNum + WNU_GROUP_BRD_RELAY_START_POS));
            }
            else
            {
                 memcpy((&pu8data[0]), &(pstruWnuSduData->pu8SduData[0]), u16SduDataLen);
                 *datalen = u16SduDataLen;
            }
        }

    }
    pstruWnuPduData->u8DataFlag = WNU_DATA_VALID;
    pstruWnuPduData->u8rbid = *rbid;
    pstruWnuPduData->u16dpidnext = *dpidnext;
    pstruWnuPduData->u16dataLen = *datalen;
    pstruWnuPduData->u8DstMod = ptruWnuSduAttribute->u8DstMod;
    //pstruWnuPduData->u8Type = ptruWnuSduAttribute->u8Type;
    //pstruWnuPduData->u8ServiceType = ptruWnuSduAttribute->u8ServiceType;
    pstruWnuPduData->u8Pri = ptruWnuSduAttribute->u8Pri;
    pstruWnuPduData->u16DstId = u16DstId;
    pstruWnuPduData->u16SrcId = u16SrcId;
    pstruWnuPduData->u16LinkId = u16LinkId;
    pstruWnuPduData->u8SubNetFlag = u8SubNetFlag;



    /*统计数据*/
    if(C_HL_RB_UM_PTTVOICE == *rbid)
    {
    	g_wnu_McmTafficStat.u32PTTWnuRlcNum++;
    }
    else
    {
    	g_wnu_McmTafficStat.u32WnuRlcNum++;
    }
    return C_SYS_OK;
}

/*******************************************************************************
* 函数名称: WNU_InsertPduList
* 功    能: 将找的的SDU数据放入PDU列表中
*    
*******************************************************************************/

u8 *WNU_InsertPduList(u8 u8SubNetFlag,u8 u8addrType,STRU_WNU_PDU_LIST *pstruWnuPduList, STRU_WNU_SDU_DATA *pstruWnuSduData,u16 *dpidnext,u8 *rbid,u16 *datalen)
{
    u8 u8PduIndex;
    STRU_WNU_PDU_DATA *pstruWnuPduData = NULL;
    
    /*组成PDU数据*/
 
    u8PduIndex = WNU_GetTxPduIndex(pstruWnuPduList,pstruWnuSduData->struWnuSduAttribute.u16DstId,pstruWnuSduData->struWnuSduAttribute.u16SrcId,pstruWnuSduData->struWnuSduAttribute.u8Pri,u8SubNetFlag);
    /*PDU数据缓存已经满了*/
    if(u8PduIndex == C_HL_TX_PDU_MAX_BUFFER)
    {
        //ALARM(ALARM_WNU_TX_PDU_BUFFER_OVERFLOW, ALARM_LEVEL_WARN, 0, 0, 0, 0);
        return NULL;
    }
    pstruWnuPduData = (STRU_WNU_PDU_DATA *)&(pstruWnuPduList->struWnuPdudata[u8PduIndex]);
    pstruWnuPduData->u16dpidnext = *dpidnext;
	
    if(pstruWnuPduList->u8PduNum == C_HL_TX_PDU_MAX_BUFFER)
    {
        //ALARM(ALARM_WNU_TX_PDU_BUFFER_OVERFLOW, ALARM_LEVEL_WARN, 0, 0, 0, 0);
        return NULL;
    }
	
    if(C_SYS_ERR == WNU_CreatPdu(u8SubNetFlag,u8addrType,pstruWnuSduData,pstruWnuPduData,dpidnext,rbid,datalen))
    {
        return NULL;
    }
    else
    {
        pstruWnuPduList->u8PduNum++;
        return &(pstruWnuPduData->au8data[0]);
    }
}


/*******************************************************************************
* 函数名称: WNU_FindSduPriInSingle
* 功    能: 在单播数据里根据优先级获取数据
*
*******************************************************************************/
u8 *WNU_FindSduPriInSingle(u8 u8SubNetFlag,u16 u16Dpid,u8 u8Pri,u8 *pu8rbid, u16 *pu16Dpidnext, u16 *pu16Datalen,u8 **pu8PduBuff,u8 *pu8NewSduOrLeftSduFlag)
{
    u8 *pdata = NULL;
    STRU_WNU_SDU_DATA *pstruWnuSduData = NULL;
	STRU_WNU_SDU_ATTRIBUTE   *pstruWnuSduAttribute = NULL;
    u8 u8addrType = 0;

	/*半包的优先级最高*/
	*pu8PduBuff = (u8*)&(g_WNU_PDUList.struWnuSingBrdPdudataList);  

	pdata = WNU_FindPduInPduList((STRU_WNU_PDU_LIST *)*pu8PduBuff,u16Dpid, u8SubNetFlag,pu8rbid, pu16Dpidnext, pu16Datalen,pu8NewSduOrLeftSduFlag);
	
	if(NULL != pdata)
	{

		return pdata;

	}
	#if 0
	/*非速率自适应*/
	if(C_HL_NBR_BRDCST_ADDR== u16Dpid)
	{
	    if(NULL == pdata)
	    {
	        /*在单播链表里获取指定优先级的SDU数据*/
	        pstruWnuSduData = WNU_GetSduPriInSingleBrd(u8SubNetFlag,rbid, dpidnext,&struRelayList,u8Pri,pstruWnuData);
	        
	        if(NULL == pstruWnuSduData)
	        {
	            return NULL;
	        }
			//*pu8PduBuff = (u8*)&(g_WNU_PDUList.struWnuSingBrdPdudataList);
	        pdata = WNU_InsertPduList(u8SubNetFlag,(u8)WNU_SINGLE_ADDR,(STRU_WNU_PDU_LIST *)*pu8PduBuff,&struRelayList,pstruWnuSduData,dpidnext, rbid,datalen);
	        if(C_SYS_OK == WNU_DeleteSdu((u8)WNU_SINGLE_ADDR, pstruWnuSduData))
	        {
	            return pdata;
	        }
	        else
	        {
	            //ALARM(ALARM_WNU_DELETE_SDU_DATA_FAILURE, ALARM_LEVEL_WARN, 0, 0, 0, 0);
	        }
	    }

	    
	}
	else if(IS_SINGLE_BRD(u16Dpid))
	#endif
	if(IS_SINGLE_BRD(u16Dpid))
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

			/*插入到Pdu链表中*/
		
			//*pu8PduBuff = (u8*)&(g_WNU_PDUList.struWnuSingBrdPdudataList);
			pdata = WNU_InsertPduList(u8SubNetFlag,u8addrType,(STRU_WNU_PDU_LIST *)*pu8PduBuff,pstruWnuSduData,pu16Dpidnext, pu8rbid,pu16Datalen);
			if(C_SYS_OK == WNU_DeleteSdu(u8addrType, pstruWnuSduData))
			{
				return pdata;
			}
			else
			{
				//ALARM(ALARM_WNU_DELETE_SDU_DATA_FAILURE, ALARM_LEVEL_WARN, 0, 0, 0, 0);
			}
		}


	}
	else
	{
		/**/
        //ALARM(ALARM_WNU_ABNORMAL_OTHER, ALARM_LEVEL_WARN, dpid, 0, 0, 0);
	}
    return pdata;
}

/*******************************************************************************
* 函数名称: WNU_GetPdchPdu
*
* 功能说明: WNU从缓存链表中获取SDU数据包，并添加网络层的协议头（如有需要）
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20260120	liujisheng		创建基础版本
*******************************************************************************/
u8 *WNU_GetPdchPdu(u8 u8SubNetFlag,u16 u16Dpid, u8 *pu8rbid,u16 *pu16Dpidnext,u16 *pu16Datalen, u8 u8Pri,u8 **pu8PduBuff,u8 *pu8NewSduOrLeftSduFlag)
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
			//*pu16SourceId = pstruWnuSduAttribute->u16SrcId;
			//*pu16DestId = pstruWnuSduAttribute->u16DstId;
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
		//*pu16SourceId = pstruWnuSduAttribute->u16SrcId;
		//*pu16DestId = pstruWnuSduAttribute->u16DstId;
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
		*pu8rbid = u8Pri;
	}	
	else if(IS_SINGLE_BRD(u16Dpid))
	{
		pdata = WNU_FindSduPriInSingle(u8SubNetFlag,u16Dpid,u8Pri,pu8rbid, pu16Dpidnext, pu16Datalen,pu8PduBuff,pu8NewSduOrLeftSduFlag);    
	    #if 0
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
			//*pu16SourceId = pstruWnuSduAttribute->u16SrcId;
			//*pu16DestId = pstruWnuSduAttribute->u16DstId;
            *pu16Datalen = pstruWnuSduAttribute->u16SduDataLength;
		
			#if 0
			pdata = WNU_InsertPduList(u8SubNetFlag,u8addrType,(STRU_WNU_PDU_LIST *)*pu8PduBuff,&struRelayList,pstruWnuSduData,dpidnext, rbid,datalen);
			if(C_SYS_OK == WNU_DeleteSdu(u8addrType, pstruWnuSduData))
			{
				return pdata;
			}
			#endif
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
        #endif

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
    u8 u8TempPri = u8Pri %C_HL_PRI_MAX;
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
    AOM_DebugInfo("WNU_GetSduRoadNode:no find listnode!srcid=%d,destid=%d,pri=%d\n",pstruWnuSduPri->u16SrcId,pstruWnuSduPri->u16DstId,pstruWnuSduPri->u8Pri);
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
            AOM_DebugInfo("WNU_TxSduDataTimeOut:discard srcid=%d,destid=%d,pri=%d\n",pstruWnuSduData->struWnuSduAttribute.u16SrcId,pstruWnuSduData->struWnuSduAttribute.u16DstId,pstruWnuSduData->struWnuSduAttribute.u8Pri);
         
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
u8 *MAC_GetSdu(u8 u8SubNetFlag,u16 u16dpid,u8 u8Pri,u8 *pu8Rbid, u16 *pu16Dpidnext,u16 *pu16Datalen, u8 **pu8PduBuff,u8 *pu8NewSduOrLeftSduFlag)
{
    u8 *pdata = NULL;

    g_u32MacGetSduIn++;
    //*pu8NewSduOrLeftSduFlag = 0;   
    //osa_obtain_mutex(g_WNU_MutexSemTxSdu,OSA_WAIT_FOREVER);
    #if 1
    if(C_SYS_ERR == semTake(g_WNU_MutexSemTxSdu,WAIT_FOREVER))   
    {
        g_u32MacGetSduErr++;
        return NULL;
	}
    #endif

	pdata = WNU_GetPdchPdu(u8SubNetFlag,u16dpid,pu8Rbid, pu16Dpidnext,pu16Datalen,u8Pri,pu8PduBuff,pu8NewSduOrLeftSduFlag);

    //osa_release_mutex(g_WNU_MutexSemTxSdu);
    
	semGive(g_WNU_MutexSemTxSdu);

    if(NULL == pdata)
    {
        *pu16Datalen = 0;
        *pu16Dpidnext = U16_INVALID;
        *pu8PduBuff = NULL;		
    }
    g_u32MacGetSduOut++;
    return pdata; 
}


/*******************************************************************************
* 函数名称: WNU_DeletePduData
* 功    能: 用于删除已经发送的PDU数据。根据RBID选择PDU链表，根据dpid，datalen删除找到的PDU
*     
*******************************************************************************/
SYS_STATUS WNU_DeletePduData(u8 u8SubNetFlag,STRU_WNU_PDU_LIST *pstruWnuPdu,u16 dpid,u8 rbid,u16 datalen)
{
    u16 u16PdudataLen;
    u8 u8PduNum;
    u8 u8PduValid = 0;
    u8 u8PduIndex = 0;
    u8 u8TrafficType;
    //u16 u16DstId = pstruMacWnuPttInfo->u16DstId;
    //u16 u16SrcId = pstruMacWnuPttInfo->u16SrcId;
    //u8 u8Pri = pstruMacWnuPttInfo->u8Pri;
	u8 u8SubNet;
    STRU_WNU_PDU_DATA *pstruWnuPduData;
    
    if(NULL == pstruWnuPdu)
    {
        
        return C_SYS_ERR;
    }
    u8PduNum = pstruWnuPdu->u8PduNum;

    if(0 == u8PduNum)
    {
        g_u32WnuDeletePduErr1++;
        return C_SYS_ERR;
    }
    else
    {
        for(u8PduIndex = 0; u8PduIndex < C_HL_TX_PDU_MAX_BUFFER; u8PduIndex++)
        {
            pstruWnuPduData = &(pstruWnuPdu->struWnuPdudata[u8PduIndex]);
            if(WNU_DATA_INVALID == pstruWnuPduData->u8DataFlag)
            {
                continue;
            }
            else
            {
                if(u8PduNum == u8PduValid)
                {
                    return C_SYS_ERR;
                }
                u8PduValid++;
                if((rbid == pstruWnuPduData->u8rbid))   
                {
                    u16PdudataLen = pstruWnuPduData->u16dataLen;
                    if(datalen > u16PdudataLen)
                    {                        
						g_u32WnuDeletePduErr2++;
                        return C_SYS_ERR;
                    }
                    if(u16PdudataLen == datalen)
                    {
                        pstruWnuPduData->u8DataFlag = WNU_DATA_INVALID;
                        pstruWnuPduData->u16PduOffset = 0;
                        pstruWnuPduData->u16dataLen = 0;
                        pstruWnuPdu->u8PduNum--;
                    }
                    else
                    {
                        pstruWnuPduData->u16PduOffset = pstruWnuPduData->u16PduOffset + datalen;
                        pstruWnuPduData->u16dataLen = pstruWnuPduData->u16dataLen - datalen;

                    }
	
                    break;
                }
                else
                {
                   //ALARM(1088, ALARM_LEVEL_WARN, pstruWnuPduData->u16PduOffset, pstruWnuPduData->u16dataLen, pstruWnuPduData->u8SubNetFlag, datalen);
                   //ALARM(1088, ALARM_LEVEL_WARN, pstruWnuPduData->u8rbid, pstruWnuPduData->u16DstId, pstruWnuPduData->u16SrcId, pstruWnuPduData->u16LinkId);
                }
				
            }
        }

    }
    return C_SYS_OK;



}

/*******************************************************************************
* 函数名称: MAC_PopSdu
*
* 功能说明: MAC组帧后，WNU更新或删除该数据包
* 修改历史
* 编号	日期			修改人			   内容描述
* 001	20230608	liujisheng		创建基础版本
*******************************************************************************/
SYS_STATUS MAC_PopSdu(u8 u8SubnetFlag,u16 u16Dpid,u16 u16Datalen,u8 u8Rbid,u8 *pu8PduBuff,u8 *u8Pttflag)
{
    u8 u8addrType = 0;
    STRU_WNU_SDU_PRI *pstruWnuSduPri = NULL;
    STRU_WNU_SDU_PRI_NODE *pstruSduPriNode = NULL;
	STRU_WNU_SDU_DATA *pstruWnuSduData = NULL;
	STRU_WNU_SDU_ATTRIBUTE *pstruWnuSduAttribute = NULL;
	
	*u8Pttflag = 0;
    if (NULL == pu8PduBuff)
    {
        AOM_DebugInfo("MAC_PopSdu:point NULL\n");
        return C_SYS_ERR;
	}
	#if 1
    if(C_SYS_ERR == semTake(g_WNU_MutexSemTxSdu,WAIT_FOREVER))   
    {
        return C_SYS_ERR;
	}	
	#endif
	/*rbid为0是PTT话音业务*/
	if ((0 == u8Rbid)||(C_HL_ALL_BRDCST_ADDR == u16Dpid))
	{
	    pstruWnuSduData = (STRU_WNU_SDU_DATA *)pu8PduBuff;
		pstruWnuSduAttribute = &(pstruWnuSduData->struWnuSduAttribute);

	    AOM_DebugInfo("MAC_PopSdu:srcid=%d,dstid=%d,popDatalen=%d\n",pstruWnuSduAttribute->u16SrcId,pstruWnuSduAttribute->u16DstId,u16Datalen);
		
		if (u16Datalen > pstruWnuSduAttribute->u16SduDataLength)
		{
		    AOM_DebugInfo("MAC_PopSdu:Datalen err!Datalen=%d,u16SduDataLength=%d\n",u16Datalen,pstruWnuSduAttribute->u16SduDataLength);
			semGive(g_WNU_MutexSemTxSdu);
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
	}
	else
	{
	    AOM_DebugInfo("MAC_PopSdu:WNU_DeletePduData u16Dpid=%d,u8Rbid=%d,datalen=%d\n",u16Dpid,u8Rbid,u16Datalen);
        WNU_DeletePduData(1,(STRU_WNU_PDU_LIST *)pu8PduBuff,u16Dpid,u8Rbid,u16Datalen);
	}
    semGive(g_WNU_MutexSemTxSdu);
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
/*******************************************************************************
* 函数名称: WNU_GetBuffer
* 功    能: 对申请内存，获取内存的地址和大小
*    
*******************************************************************************/
u8 *WNU_GetBuffer(u32 u32len)
{
    u8 *pstruData = NULL;
	
    pstruData = (u8 *)malloc(u32len);
    if(NULL == pstruData)
    {
        g_u32GetBufferMallocFail++;        
        return NULL;
    }
    memset(pstruData, 0,u32len);
    return pstruData;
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
 
/*******************************************************************************
  * 函数名称: WNU_ParsePduHead()
  * 功    能: 拆包
  * 参数类型: void
  * 参    数: 无
  * 参数名称      类型                 输入/输出       描述 
  *******************************************************************************/
 SYS_STATUS WNU_ParsePduHead(u8 *pu8Data, u8 u8RbId,STRU_WNU_DL_PDU_HEAD_ATTRIBUTE *pstruWnuPduHeadAttribute)
 {
    u16     u16NofBit = 0;/*已经编码的bit个数*/
    u32     u32BitStringValue;/*bit串，有效bit放在最低位，即最右位*/   
    u8      u8Flag;
    u32    u32Index;
    u16    u16Len;
    
    if ((NULL == pu8Data) || (NULL == pstruWnuPduHeadAttribute))
    {
        return C_SYS_ERR;
	}


    pstruWnuPduHeadAttribute->u8RbId = u8RbId;
    pstruWnuPduHeadAttribute->u8Type= 0;
    pstruWnuPduHeadAttribute->u8DstMod= (u8)ENUM_DST_MODULE_MCM;
    pstruWnuPduHeadAttribute->bRout= pu8Data[0]>>7;
    pstruWnuPduHeadAttribute->u8Pri= (pu8Data[0]&0x70)>>4;
    pstruWnuPduHeadAttribute->u16SeqNum = (((u16)(pu8Data[0]&0x0F))<<8)|(u16)pu8Data[1];
    pstruWnuPduHeadAttribute->u16SrcId = pu8Data[2];		
    pstruWnuPduHeadAttribute->u16DstId = pu8Data[3];	
   
    
    /*不需要路由*/
    if(pstruWnuPduHeadAttribute->bRout == 0)
    {
        pstruWnuPduHeadAttribute->u8PduHeadLen = 4;
	}
    /*需要路由*/
    else
    {       			
        /*单播*/
        if(IS_SINGLE_BRD(pstruWnuPduHeadAttribute->u16DstId))
        {		
            pstruWnuPduHeadAttribute->u8PduHeadLen = 4;  
        }
        /*组播*/
        else  if(IS_GROUP_BRD(pstruWnuPduHeadAttribute->u16DstId) || (pstruWnuPduHeadAttribute->u16DstId == C_HL_ALL_BRDCST_ADDR))
        {								
            //WNU_BitFlowConvertU32Byte(&(pstruRlcWnuDataInd->au8ServiceData[0]),&u16NofBit,&u32BitStringValue, C_WNU_CODE_SRCIDNET);
	        /*---解析发送数据的源在哪个子网*/
            //pstruWnuPduHeadAttribute->u8SrcNetLev = (u8)u32BitStringValue;

			/*获取中继节点*/
			u32Index = 0;
            while(TRUE)
            {
                HL_BitFlowConvertU32Byte(&(pu8Data[4]),&u16NofBit,&u32BitStringValue, 1);
                u8Flag= (u8)u32BitStringValue;
                HL_BitFlowConvertU32Byte(&(pu8Data[4]),&u16NofBit,&u32BitStringValue, 7);
				if(GATEWAY_NODE_MAX_NUM > u32Index)
				{
                    pstruWnuPduHeadAttribute->struWnuRelayList.u16RelayId[u32Index] = (u16)u32BitStringValue; 
					u32Index++;
				}
				else
				{
					
					break;
				}                    
                if(u8Flag == 0)
                {
                    break;
                }

            } 
            pstruWnuPduHeadAttribute->struWnuRelayList.u8RelayNum = (u8)u32Index;
			
            pstruWnuPduHeadAttribute->u8PduHeadLen = (u16NofBit % 8 == 0) ? (u8)(u16NofBit / 8) : (u8)(u16NofBit / 8 + 1) ;
			pstruWnuPduHeadAttribute->u8PduHeadLen += 4; /*加上固定头长4个字节*/
        }
        else
        {
            
            return C_SYS_ERR;
        }
        

    }

	
    return C_SYS_OK;
 }
 
 /*---add,根据传输级别获取业务类型---*/
 u8 WNU_AccordingLevelGetServType(u8 u8Pri)
 {
	 
	 u8 u8ServiceType;
	 
	 switch (u8Pri)
	 {
 
		 case ENUM_HL_SERVICE_PRI_0:
			 u8ServiceType = (u8)ENUM_WNU_EX_IP_SDU_TYPE_PTT;
			 break;
 
		 case ENUM_HL_SERVICE_PRI_1:
			 u8ServiceType = (u8)ENUM_WNU_EX_IP_SDU_TYPE_MESSAGE;
			 break;
		 case ENUM_HL_SERVICE_PRI_2:
			 u8ServiceType = (u8)ENUM_WNU_EX_IP_SDU_TYPE_VIDEO;
			 break;
		 case ENUM_HL_SERVICE_PRI_3:
			 u8ServiceType = (u8)ENUM_WNU_EX_IP_SDU_TYPE_BE;
			 break;
 
		 default:
			 u8ServiceType = (u8)ENUM_WNU_EX_IP_SDU_TYPE_BE;
			 break;
			 
	 }
	 return u8ServiceType;
 
 
 }
 
 
 
 /*******************************************************************************
 * 函数名称: WNU_SavePdu
 * 功	  能: 收到SDU数据保存
 *	    
 *******************************************************************************/
 void WNU_SavePdu(u8 u8RelayFlag,u16 u16DataLength,u8 *pu8RlcData,STRU_WNU_DL_PDU_HEAD_ATTRIBUTE   *pstruWnuDlPduHeadAttribute, STRU_WNU_RX_PDU *pstruWnuRxPdu)
 {
	 u8 u8pri;
	 u16 u16SrcId;
	 u16 u16DstId;
	 u16 u16SeqNum;
	 STRU_WNU_RX_ENTITY  *pstruWnuRxEntity;
	 STRU_WNU_WS_SDU	 *pstruWnuWsSdu;
	 STRU_WNU_RX_SDU_DATA *pstruWnuRxSduData; 
	 u8 *pu8data;
	 u16 u16Len;
	 u8  u8RlcSduHead = pstruWnuDlPduHeadAttribute->u8PduHeadLen;
	 u8pri = pstruWnuDlPduHeadAttribute->u8Pri;
	 u16SrcId = pstruWnuDlPduHeadAttribute->u16SrcId;
	 u16DstId = pstruWnuDlPduHeadAttribute->u16DstId;
	 
	 if(u8pri >= ENUM_HL_SERVICE_PRI_INVALID)
	 {
		 		  
		 return; 
	 }
 
	 u16SeqNum = pstruWnuDlPduHeadAttribute->u16SeqNum;
	 pstruWnuRxEntity = &(pstruWnuRxPdu->struWnuRxEntity);
	 u16Len = u16DataLength - u8RlcSduHead;
	 
	 if(NULL == pstruWnuRxEntity->pu8WSRcv)
	 {
		 	  
		 return;
	 }
	 g_WNU_WindowSize = pstruWnuRxEntity->u16WindowSize;
	 if(0 == g_WNU_WindowSize)
	 {
		 pstruWnuWsSdu = &(pstruWnuRxEntity->pu8WSRcv[0]);	  
		 
	 }
	 else
	 {
		 pstruWnuWsSdu = &(pstruWnuRxEntity->pu8WSRcv[u16SeqNum % g_WNU_WindowSize]);	
	 }
	 pstruWnuRxEntity->u8ServiceType = pstruWnuDlPduHeadAttribute->u8ServiceType;
	 pstruWnuRxSduData = &(pstruWnuWsSdu->astruWnuRxSduData);
	 pstruWnuRxSduData->u8DstMod = pstruWnuDlPduHeadAttribute->u8DstMod;
	 pstruWnuRxSduData->u8Type = pstruWnuDlPduHeadAttribute->u8ServiceType;
	 //pstruWnuRxSduData->u8RcvNetFalg = pstruRlcWnuDataInd->u8SubNetFlag;
	 pstruWnuRxSduData->u8Rsv[0] = pstruWnuDlPduHeadAttribute->u8DataCmPOrNot;
	 pstruWnuRxSduData->u8Rsv[1] = 0;
	 pstruWnuRxSduData->u8RbId = pstruWnuDlPduHeadAttribute->u8RbId;
	 if((WNU_SND_SDU == u8RelayFlag) && (WNU_SN_ABSENT_IN_WS == pstruWnuWsSdu->u8WSRcvFlag))
	 {
		 pstruWnuRxSduData->u16SduLen = u16Len;
		 pu8data = WNU_GetBuffer(u16Len);

		 if(NULL == pu8data)
		 {
			 	   
			 return;
		 }
		 memcpy(pu8data, &(pu8RlcData[u8RlcSduHead]),u16Len);
		 pstruWnuRxSduData->pu8SduData = pu8data;
		 if((C_HL_RB_UM_DATA == pstruWnuRxEntity->u8Rbid)||(C_HL_RB_UM_VIDEO == pstruWnuRxEntity->u8Rbid)||(C_HL_RB_UM_MESSAGE == pstruWnuRxEntity->u8Rbid))
		 {
			 pstruWnuRxEntity->u16PackNumInWindows++;
		 }
 
	 }
	 pstruWnuWsSdu->u8WSRcvFlag = WNU_SN_BEING_IN_WS;
	 return;	
	 
 }
 
 
 /*******************************************************************************
 * 函数名称: WNU_DelPdu
 * 功	  能:	  删除申请的用于保存数据的缓存区	  
 *******************************************************************************/
 void WNU_DelPdu(u8 *pu8data)
 {
	 if(NULL == pu8data)
	 {
	  
		 return;
	 }
	 else
	 {
		 free(pu8data);	  
	 }
	 return;
 }
 /*******************************************************************************
 * 函数名称: WNU_SndSdu
 * 功	  能:根据接收状态，将接收的数据拆包，并发送个目的模块，同时更新Vr_Ur
 	  
 *******************************************************************************/
 void WNU_SndSdu(u8 u8RelayFlag,u8 u8RcvStatus, u16 u16StarPos, u16 u16EndPos, STRU_WNU_RX_ENTITY  *pstruWnuRxEntity)
 {
	 u16 u16WsIndex;
	 u16 u16WsCycleProtect = 0; 	 /*循环保护*/
	 SYS_STATUS sysReturn = C_SYS_ERR;
	 STRU_WNU_WS_SDU *pstruWnuWsSdu = NULL;
	 STRU_WNU_RX_SDU_DATA *pstruRxSduData = NULL;
 
	 g_WNU_WindowSize = pstruWnuRxEntity->u16WindowSize;
	 for(u16WsIndex = u16StarPos; u16WsCycleProtect <= WNU_MOD_FIELD ; u16WsIndex = (u16WsIndex + 1) % WNU_MOD_FIELD,u16WsCycleProtect++)
	 {
		 if(u16WsIndex == u16EndPos)
		 {
			 u8RcvStatus = WNU_RCV_NORMAL;
		 }
		 
		 if(NULL == pstruWnuRxEntity->pu8WSRcv)
		 {
 
			 return;
		 }
	 
		 if(0 == g_WNU_WindowSize)
		 {
			 pstruWnuWsSdu = &(pstruWnuRxEntity->pu8WSRcv[0]);
		 }
		 else
		 {
			 pstruWnuWsSdu = &(pstruWnuRxEntity->pu8WSRcv[u16WsIndex % g_WNU_WindowSize]);
		 }	  
	   
		 if(WNU_SN_ABSENT_IN_WS==pstruWnuWsSdu->u8WSRcvFlag)
		 {

			 pstruWnuRxEntity->u16Vr_Ur = u16WsIndex;
			 if(WNU_RCV_INITIAL == u8RcvStatus)
			 {
				 continue;
			 }
			 else						/*正常接收*/
			 {
				 break;
			 }
		 }
		 else
		 {
			 pstruRxSduData = &(pstruWnuWsSdu->astruWnuRxSduData);
			 if(WNU_SND_SDU == u8RelayFlag)
			 {
				 //pstruRxSduData = &(pstruWnuWsSdu->astruWnuRxSduData);
				 if(ENUM_DST_MODULE_AOM != pstruRxSduData->u8DstMod)
				 {
					 sysReturn = WNU_DistributeMessage(pstruRxSduData, pstruWnuRxEntity->u16SrcId,pstruWnuRxEntity->u16DstId,ENUM_DST_MODULE_MCM); 
					 if(sysReturn == C_SYS_ERR)
					 {
						 //ALARM(ALARM_WNU_SND_MESSAGE_FAILURE, ALARM_LEVEL_MAJOR, 0, 0, 0, 0);
					 }
 
					 WNU_DelPdu(&(pstruRxSduData->pu8SduData[0]));
					 pstruRxSduData->pu8SduData = NULL;
					 pstruRxSduData->u16SduLen = 0;
					 if((0 != pstruWnuRxEntity->u16PackNumInWindows)&&((C_HL_RB_UM_DATA == pstruWnuRxEntity->u8Rbid)
						 ||(C_HL_RB_UM_VIDEO == pstruWnuRxEntity->u8Rbid)||(C_HL_RB_UM_MESSAGE == pstruWnuRxEntity->u8Rbid)))
					 {
						 pstruWnuRxEntity->u16PackNumInWindows--;
					 }
				 }
 
			 }
			 if((C_HL_RB_UM_PTTVOICE == pstruWnuRxEntity->u8Rbid)&&(ENUM_DST_MODULE_MCM == pstruRxSduData->u8DstMod))
			 {
				 
				 pstruWnuRxEntity->u16PttSequencNum += 1;
				 pstruWnuRxEntity->u32PttTimestamp += 480;

			 }
			 
			 pstruWnuRxEntity->u16Vr_Ur = (u16WsIndex + 1) % WNU_MOD_FIELD;
 
			 pstruWnuWsSdu->u8WSRcvFlag = WNU_SN_ABSENT_IN_WS;
		 }
 
	 }
	 return;	
		 
 }
 
 
 /*******************************************************************************
 * 函数名称: WNU_IsRelayOrRcv
 * 功	  能: 是否只是用于中继，而不需要接收
 *	    
 *******************************************************************************/
 u8 WNU_IsRelayOrRcv(STRU_WNU_RX_ENTITY  *pstruWnuRxEntity)
 {
	 u8 u8RelayFlag;
	 u16 u16DstId = pstruWnuRxEntity->u16DstId;
	 
	 if((g_u8MyNodeId == pstruWnuRxEntity->u16DstId) ||\
	 (C_HL_ALL_BRDCST_ADDR == u16DstId))
	 //((IS_GROUP_BRD(u16DstId)) && (C_SYS_OK == WNC_LinkWhetherTheNodeInGroup(g_WNU_Node_ID,u16DstId))))//组播暂时不考虑
	 {
		 u8RelayFlag  = WNU_SND_SDU;
	 }
	 else
	 {
		 u8RelayFlag = WNU_NOT_SND_SDU;
	 }
	 return u8RelayFlag;
 }
 
 /*******************************************************************************
 * 函数名称: WNU_IsSnInWindows
 * 功	  能: 判断接收的序列号SN是否在窗口之中
 *	    
 *******************************************************************************/
 SYS_STATUS  WNU_IsSnInWindows(u16 u16SeqNum, u16 u16Vr_Uh, u16 u16WindowSize)
 {
	 s16 s16tempV;
	 s16tempV = (( (u16SeqNum + WNU_MOD_FIELD - (u16Vr_Uh - u16WindowSize))) % WNU_MOD_FIELD);
	 
	 if((s16tempV >=0)&&((((u16Vr_Uh + WNU_MOD_FIELD - (u16Vr_Uh - u16WindowSize))) % WNU_MOD_FIELD) > s16tempV))
	 {
 
		 return C_SYS_OK;
	 }
	 else
	 {
		 return C_SYS_ERR;
	 }
 
 
 }
 
 
 /*******************************************************************************
 * 函数名称: WNU_IsOkInequation
 * 功	  能: a<=x<b,X表示在[a,b)之间的判断
 *******************************************************************************/
 SYS_STATUS WNU_IsOkInequation( u16 u16LeftPara, u16 u16MiddlePara,u16 u16RightPara)
 {
	 s16 s16tempV;
	 s16tempV = (((u16MiddlePara + WNU_MOD_FIELD- u16LeftPara)) % WNU_MOD_FIELD);
	 
	 if((s16tempV >= 0)&&((((u16RightPara +WNU_MOD_FIELD- u16LeftPara)) % WNU_MOD_FIELD) > s16tempV))
	 {
 
		 return C_SYS_OK;
	 }
	 else
	 {
		 return C_SYS_ERR;
	 }
 
 }
	 
 
 /*******************************************************************************
 * 函数名称: WNU_IsRvcdSnInWindows
 * 功	  能: 在接收窗口内的数据是否接收到
 *	    
 *******************************************************************************/
 
 u8 WNU_IsRvcdSnInWindows(u16 u16SeqNum, u16 u16Vr_Ur, u16 u16Vr_Uh,u16 u16WindowSize)
 {
	 u16 u16EndVal = 0;
	 
	 if(C_SYS_OK == WNU_IsSnInWindows(u16SeqNum,u16Vr_Uh,u16WindowSize))
	 {
		 if(C_SYS_OK == WNU_IsOkInequation(u16Vr_Ur,u16SeqNum,u16Vr_Uh)) 
		 {
			 return WNU_SN_ABSENT_IN_WS;
		 }
		 else
		 {
			 return WNU_SN_BEING_IN_WS;
		 }
	 }
	 else
	 {
		 if(0 == u16WindowSize)
		 {
			 return WNU_SN_OUTSIDE_WS;
		 }
		 else
		 {
			 /*在窗口之外，但是序列号小于vr,这些数据为无效*/
			 /*
			 u16EndVal =  (u16Vr_Uh + u16WindowSize ) % WNU_MOD_FIELD;
			 if(C_SYS_ERR== WNU_IsOkInequation(u16Vr_Uh ,u16SeqNum,u16EndVal))
			 {
				 return WNU_SN_BEING_IN_WS;
			 }
			 */
			 /*在窗口之外，但是序列号小于vr - 2*WS <= SN < Vr之间数据无效*/
			 
			 u16EndVal =  (WNU_MOD_FIELD + u16Vr_Ur - 2 * u16WindowSize ) % WNU_MOD_FIELD;
			 if(C_SYS_OK== WNU_IsOkInequation(u16EndVal ,u16SeqNum,u16Vr_Ur))
			 {
				 return WNU_SN_BEING_IN_WS;
			 }
			 
		 }
	 }
 
	 return WNU_SN_OUTSIDE_WS;
 }
 
 /*******************************************************************************
 * 函数名称: WNU_UpdataRcvVariable
 * 功	  能: 接收的SN在窗口之外，重新调整接收窗口
 *	    
 *******************************************************************************/
 void  WNU_UpdataRcvVariable(u8 u8RelayFlag,u8 u8RcvStatus, u16 u16SeqNum, STRU_WNU_RX_ENTITY  *pstruWnuRxEntity)
 {
	 u16 *u16Vr_Uh = &(pstruWnuRxEntity->u16Vr_Uh);
	 u16 u16OldVr_Ur =	pstruWnuRxEntity->u16Vr_Ur;
	 u16 u16NewVr_Ur;
 
	 g_WNU_WindowSize = pstruWnuRxEntity->u16WindowSize;
	 *u16Vr_Uh =( u16SeqNum + 1) % WNU_MOD_FIELD;
	 //若SN落在重排序窗口之外，更新u16Vr_Uh,若u16Vr_Ur也落在重排序窗口之外，更新u16Vr_Ur
	 if(C_SYS_ERR== WNU_IsSnInWindows(u16OldVr_Ur, *u16Vr_Uh,g_WNU_WindowSize))
	 {
		 if(*u16Vr_Uh >= g_WNU_WindowSize)
		 {
			 u16NewVr_Ur = *u16Vr_Uh - g_WNU_WindowSize;
		 }
		 else 
		 {
			 u16NewVr_Ur = (WNU_MOD_FIELD + *u16Vr_Uh - g_WNU_WindowSize) % WNU_MOD_FIELD; 
			 
		 }
 
		 if(IS_SINGLE_BRD(pstruWnuRxEntity->u16DstId))
		 {
			 /*更新Vr_Ur ,并发送数据*/
			 WNU_SndSdu(u8RelayFlag, u8RcvStatus,u16OldVr_Ur, ((WNU_MOD_FIELD + (u16NewVr_Ur - 1)) % WNU_MOD_FIELD), pstruWnuRxEntity);
		 }
		 else
		 {
			 /*更新Vr_Ur ,并发送数据*/
			 WNU_SndSdu(u8RelayFlag, u8RcvStatus,u16OldVr_Ur, u16NewVr_Ur, pstruWnuRxEntity);
		 }
	 }
	 return;
 }
 
 
 u32 WNU_GetInitialTimeLgth(u16 u16DstId, u8 u8Rbid)
 {
	 u32 u32tInitial = U32_INVALID;
	 
	 switch(u8Rbid)
	 {
		 case C_HL_RB_UM_PTTVOICE:
			 u32tInitial = C_WNU_PTT_INITIAL_TIME_LENGTH;
			 break;
		 case C_HL_RB_UM_DATA:
		 case C_HL_RB_UM_MESSAGE:
		 case C_HL_RB_UM_VIDEO:
		 {
			 if(IS_SINGLE_BRD(u16DstId))
			 {
				 u32tInitial = C_WNU_SINGLE_INITIAL_TIME_LENGTH;
			 }
			 else if(IS_GROUP_BRD(u16DstId)||(C_HL_ALL_BRDCST_ADDR == u16DstId))
			 {
			     u32tInitial = C_WNU_GROUP_INITIAL_TIME_LENGTH;
			 }
			 else
			 {
				 
				 u32tInitial = C_WNU_INITIAL_TIME_LENGTH;	 
			 }
 
		 }
			 break;
		 default:
			 u32tInitial = C_WNU_INITIAL_TIME_LENGTH;
			 break;
 
	 }
	 return u32tInitial;
 }
 u32 WNU_GetReoderingTimeLgth(u16 u16DstId, u8 u8Rbid)
 {
	 u32 u32tReordering = U32_INVALID;
	 
	 switch(u8Rbid)
	 {
		 case C_HL_RB_UM_PTTVOICE:
			 u32tReordering = C_WNU_PTT_REORDERING_TIME_LENGTH;
			 break;

		 case C_HL_RB_UM_DATA:
		 case C_HL_RB_UM_MESSAGE:
			 {
				 if(IS_SINGLE_BRD(u16DstId))
				 {
					 u32tReordering = C_WNU_SINGLE_BRD_REORDERING_TIME_LENGTH;
				 }
				 else if(IS_GROUP_BRD(u16DstId)||(C_HL_ALL_BRDCST_ADDR == u16DstId))
				 {
						 u32tReordering = C_WNU_GROUP_BRD_REORDERING_TIME_LENGTH;
				 }
				 else
				 {
					 
					 u32tReordering = C_WNU_REORDERING_TIME_LENGTH;    
				 }
 
				 
			 }
			 break ;
		 default:
			 u32tReordering = C_WNU_REORDERING_TIME_LENGTH;
			 break;
 
	 }
	 return u32tReordering;
 }
 
 
 /*******************************************************************************
 * 函数名称: WNU_ReorderingTimeout
 * 功	  能: t_Reordering定时器超时，更新Vr
 *	  
 *******************************************************************************/
 void WNU_ReorderingTimeout(STRU_WNU_RX_ENTITY *pstruWnuRxEntity)
 {
	 u16 u16Vr_Uh = pstruWnuRxEntity->u16Vr_Uh;
	 u16 u16Vr_Ur = pstruWnuRxEntity->u16Vr_Ur;
	 u16 u16Vr_Ux = pstruWnuRxEntity->u16Vr_Ux;
	 u32 *u32ReorderingTimer = &(pstruWnuRxEntity->u32ReorderingTimer);
	 u32 *u32InitialTimer = &(pstruWnuRxEntity->u32IntialTimer);
 
	 if(C_SYS_OK == WNU_IsOkInequation(u16Vr_Ur,u16Vr_Ux,(u16Vr_Uh + 1) % WNU_MOD_FIELD))
	 {
		 WNU_SndSdu(WNU_IsRelayOrRcv(pstruWnuRxEntity), WNU_RCV_INITIAL,u16Vr_Ur, u16Vr_Ux , pstruWnuRxEntity);
	 }
	 u16Vr_Ur = pstruWnuRxEntity->u16Vr_Ur;
	 if(u16Vr_Uh != u16Vr_Ur) 
	 {
 
		 //*u32ReorderingTimer = C_WNU_REORDERING_TIME_LENGTH;		
		 *u32ReorderingTimer = WNU_GetReoderingTimeLgth(pstruWnuRxEntity->u16DstId,pstruWnuRxEntity->u8Rbid);
		 pstruWnuRxEntity->u16Vr_Ux = u16Vr_Uh;
	 }
	 else
	 {
		 pstruWnuRxEntity->u32ReorderingTimer = U32_INVALID;
	 }
	 if(u16Vr_Uh == u16Vr_Ur)
	 {
		 //*u32InitialTimer = C_WNU_INITIAL_TIME_LENGTH;	 
		 *u32InitialTimer = WNU_GetInitialTimeLgth(pstruWnuRxEntity->u16DstId,pstruWnuRxEntity->u8Rbid);  
	 }	  
	 return;	
 }
 /*******************************************************************************
 * 函数名称: WNU_RcvCounter
 * 功	  能: 对WNU接收侧实体定时器的处理
 *	    
 *******************************************************************************/
 void WNU_RcvCounter(STRU_WNU_RX_ENTITY  *pstruWnuRxEntity)
 {
	 u16 u16Vr_Uh;
	 u16 u16Vr_Ur;
	 u16 u16Vr_Ux;
	 u32 *u32ReorderingTimer;
	 u32 *u32InitialTimer;
 
	 u32ReorderingTimer = &(pstruWnuRxEntity->u32ReorderingTimer);
	 u32InitialTimer = &(pstruWnuRxEntity->u32IntialTimer);
 
	 u16Vr_Uh = pstruWnuRxEntity->u16Vr_Uh;
	 u16Vr_Ur = pstruWnuRxEntity->u16Vr_Ur;
	 u16Vr_Ux = pstruWnuRxEntity->u16Vr_Ux;
	 
	 if(U32_INVALID != *u32ReorderingTimer)
	 {
		 if((C_SYS_OK == WNU_IsOkInequation(u16Vr_Ux,u16Vr_Ur,u16Vr_Uh)) || \
			 ((C_SYS_ERR== WNU_IsSnInWindows(u16Vr_Ux, u16Vr_Uh,pstruWnuRxEntity->u16WindowSize))&&(u16Vr_Ux != u16Vr_Uh))) 	 
		 {
			 *u32ReorderingTimer = WNU_GetReoderingTimeLgth(pstruWnuRxEntity->u16DstId,pstruWnuRxEntity->u8Rbid);
		 }
 
	 }
	
	 if((U32_INVALID == *u32ReorderingTimer)&&(u16Vr_Ur != u16Vr_Uh))
	 {
		 *u32ReorderingTimer = WNU_GetReoderingTimeLgth(pstruWnuRxEntity->u16DstId,pstruWnuRxEntity->u8Rbid);
		 pstruWnuRxEntity->u16Vr_Ux = u16Vr_Uh;
 
	 }
 
	 if(u16Vr_Uh == u16Vr_Ur)
	 {
		 pstruWnuRxEntity->u16Vr_Ux = u16Vr_Uh;
		 if(U32_INVALID == *u32InitialTimer)
		 {
			 *u32InitialTimer = WNU_GetInitialTimeLgth(pstruWnuRxEntity->u16DstId,pstruWnuRxEntity->u8Rbid);;
		 }
	 }
	 return;
 
 }
 
 
 void WNU_RcvSingleBrd(STRU_WNU_RX_ENTITY  *pstruWnuRxEntity)
 {
	 if((C_HL_RB_UM_DATA == pstruWnuRxEntity->u8Rbid)||(C_HL_RB_UM_VIDEO == pstruWnuRxEntity->u8Rbid)||(C_HL_RB_UM_MESSAGE == pstruWnuRxEntity->u8Rbid))
	 {
		 if(pstruWnuRxEntity->u16Vr_Ur == pstruWnuRxEntity->u16Vr_Uh)
		 {
			 return;
		 }
		 
		 /*用于群组短信，不在延迟上报*/
		 if(C_HL_RB_UM_MESSAGE == pstruWnuRxEntity->u8Rbid)
		 {
			 if(U32_INVALID != pstruWnuRxEntity->u32ReorderingTimer)
			 {
				 pstruWnuRxEntity->u32ReorderingTimer = 0;
				 WNU_ReorderingTimeout(pstruWnuRxEntity); 
			 }
		 
			 return ;
		 }
		 #if 0
		 if(((IS_GROUP_BRD(pstruWnuRxEntity->u16DstId)) || (C_HL_ALL_BRDCST_ADDR == pstruWnuRxEntity->u16DstId))&&(C_HL_WNU_POS_OR_BE_PRI== pstruWnuRxEntity->u8Pri))
		 {
 
			 if(U32_INVALID != pstruWnuRxEntity->u32ReorderingTimer)
			 {
				 pstruWnuRxEntity->u32ReorderingTimer = 0;
				 WNU_ReorderingTimeout(pstruWnuRxEntity); 
			 }
		 
			 return ;		 
		 }
		 #endif
		 
		 if(((IS_GROUP_BRD(pstruWnuRxEntity->u16DstId)) || (C_HL_ALL_BRDCST_ADDR == pstruWnuRxEntity->u16DstId)) && (pstruWnuRxEntity->u16PackNumInWindows > WNU_GROUP_WINDOWS_PACK_NUM_MAX))
		 {		 
			 if(U32_INVALID != pstruWnuRxEntity->u32ReorderingTimer)
			 {
				 pstruWnuRxEntity->u32ReorderingTimer = 0;
				 WNU_ReorderingTimeout(pstruWnuRxEntity); 
			 }
		 }
		 else if(IS_SINGLE_BRD(pstruWnuRxEntity->u16DstId))
		 {
			 if(C_WNU_SINGLE_BRD_REORDERING_TIME_LENGTH == pstruWnuRxEntity->u32ReorderingTimer)
			 {
				 WNU_ReorderingTimeout(pstruWnuRxEntity);	 
			 }
 
		 
		 }
	 }
	 return;
 
 }
 
 
 
 /*******************************************************************************
 * 函数名称: WNU_FindRxPduList
 * 功	  能: 在接收的数据缓存中查找是否接收到该实体的数据，如果没有,则建立该接收实体，如果有则找到该实体
 *	    
 *******************************************************************************/
 
 STRU_WNU_RX_PDU  *WNU_FindRxPduList(STRU_WNU_RX_PDU_BUFF *pstruWnuRxPduBuff,u16 u16SrcId, u16 u16DstId,u8 u8Pri)
 {
	 u16 u16PduIndex;
	 u16 u16PduNum;
	 u16 u16ValidPos = 0;
	 u16 u16InvalidPos = U16_INVALID;
	 STRU_WNU_RX_PDU *pstruWnuRxPdu;
	 
	 pstruWnuRxPdu = (STRU_WNU_RX_PDU*)&(pstruWnuRxPduBuff->struWnuRxPdu[0]);
	 u16PduNum = pstruWnuRxPduBuff->u16PduNum;
 
	 if(0 == u16PduNum)
	 {
		 pstruWnuRxPduBuff->u16PduNum++;
		 return (STRU_WNU_RX_PDU*)&(pstruWnuRxPdu[0]);
	 }
 
	 if(WNU_RCVD_BUFF_SIZE < u16PduNum)
	 {
		 //ALARM(ALARM_WNU_ARRAY_OVER_RANGE, ALARM_LEVEL_WARN, u16PduNum, 0, 0, 0);
		 return NULL;
	 }
	 
	 for(u16PduIndex = 0; u16PduIndex < WNU_RCVD_BUFF_SIZE; u16PduIndex++)
	 {
 
		 if(WNU_DATA_VALID == pstruWnuRxPdu[u16PduIndex].u8PduDstFlag)
		 {
			 if((u16SrcId == pstruWnuRxPdu[u16PduIndex].u16SrcId) \
				 && (u16DstId == pstruWnuRxPdu[u16PduIndex].u16DstId) && (u8Pri == pstruWnuRxPdu[u16PduIndex].u8Pri))
			 {
				 break;
			 }			 
			 u16ValidPos++;
			 if(u16ValidPos == u16PduNum)
			 {
				 u16PduIndex++;
				 break;
			 }
		 }
		 else
		 {
			 if(U16_INVALID == u16InvalidPos)
			 {
				 u16InvalidPos = u16PduIndex;
			 }
		 }
 
	 }
 
	 if(u16ValidPos == u16PduNum)
	 {
		 if(U16_INVALID != u16InvalidPos)
		 {
			 u16PduIndex = u16InvalidPos; 
		 }
		 if(WNU_RCVD_BUFF_SIZE == pstruWnuRxPduBuff->u16PduNum)
		 {
			 g_u32WnuPduEntityOverRange++;
			 return NULL;
		 }		 
		 pstruWnuRxPduBuff->u16PduNum++;	 
	 }
 
	 if(WNU_RCVD_BUFF_SIZE == u16PduIndex)
	 {
		 g_u32WnuPduEntityOverRange++;
		 return NULL;
	 }
		 
	 return (STRU_WNU_RX_PDU*)&(pstruWnuRxPdu[u16PduIndex]);
 }
 
 u16 WNU_GetWindowSize(u16 u16DstId)
 {

	 if(IS_SINGLE_BRD(u16DstId))
	 {
		 return WNU_SINGLE_WINDOWS_SIZE;
	 }
	 else if(IS_GROUP_BRD(u16DstId) ||(C_HL_ALL_BRDCST_ADDR ==u16DstId))
	 {
		 return WNU_GROUP_WINDOWS_SIZE;
	 }
	 else
	 {
		 
	     return WNU_SINGLE_WINDOWS_SIZE;
	 }


 }
 
 void WNU_IntialPduEntityPara(STRU_WNU_DL_PDU_HEAD_ATTRIBUTE  *pstruWnuDlPduHeadAttribute,STRU_WNU_RX_ENTITY *pstruWnuRxEntity)
 {
	 u16 *u16Vr_Ur;
	 u16 *u16Vr_Uh;
	 u16 *u16Vr_Ux;
	 u8 *pu8data;
 
	 u16 u16PttSn = 0;
 
	 pstruWnuRxEntity->u16WindowSize = WNU_GetWindowSize(pstruWnuDlPduHeadAttribute->u16DstId);

 
	 if(C_HL_RB_UM_PTTVOICE == pstruWnuDlPduHeadAttribute->u8RbId)
	 {
		 pstruWnuRxEntity->u16WindowSize = WNU_PTT_WINDOWS_SIZE;	
	 }
	 
	 g_WNU_WindowSize = pstruWnuRxEntity->u16WindowSize;
	 
	 if(WNU_PDU_INVALID == pstruWnuRxEntity->u8PduPriFlag)
	 {
		 if(0 == g_WNU_WindowSize)
		 {
			 pu8data = (u8 *)WNU_GetBuffer(sizeof(STRU_WNU_WS_SDU));
		 }
		 else
		 {
			 pu8data = (u8 *)WNU_GetBuffer((g_WNU_WindowSize * sizeof(STRU_WNU_WS_SDU)));
		 }
		 if(NULL == pu8data)
		 {
			 	  
			 return;
		 }		 
		 pstruWnuRxEntity->pu8WSRcv = (STRU_WNU_WS_SDU *)pu8data;
		 pstruWnuRxEntity->u16DstId = pstruWnuDlPduHeadAttribute->u16DstId;
		 pstruWnuRxEntity->u16SrcId = pstruWnuDlPduHeadAttribute->u16SrcId;
		 pstruWnuRxEntity->u8Pri = pstruWnuDlPduHeadAttribute->u8Pri;
		 pstruWnuRxEntity->u8Rbid = pstruWnuDlPduHeadAttribute->u8RbId;
		 pstruWnuRxEntity->u8PduPriFlag = WNU_PDU_VALID;
		 pstruWnuRxEntity->IsRelayTimer = 0;
		 pstruWnuRxEntity->u16PackNumInWindows = 0;
		 pstruWnuRxEntity->u16PttSequencNum = 0;
		 pstruWnuRxEntity->u32PttTimestamp = 0;
		 //pstruWnuRxEntity->u8PttMaxDelayTime = WNU_PTT_RCV_MAX_DELAY_TIME_LGTH;
	  
	 }
 
	 if((C_HL_RB_UM_PTTVOICE != pstruWnuDlPduHeadAttribute->u8RbId))
	 {
		 pstruWnuRxEntity->bIsUpdatedVrVh = TRUE;
		 pstruWnuRxEntity->bIsSndSduToMcm = FALSE;
		 u16Vr_Uh = &(pstruWnuRxEntity->u16Vr_Uh);
		 u16Vr_Ur = &(pstruWnuRxEntity->u16Vr_Ur);
		 u16Vr_Ux = &(pstruWnuRxEntity->u16Vr_Ux);
		 
		 *u16Vr_Uh = (pstruWnuDlPduHeadAttribute->u16SeqNum+ 1)%WNU_MOD_FIELD;
 
		 if(*u16Vr_Uh >= g_WNU_WindowSize)
		 {
			 *u16Vr_Ur = *u16Vr_Uh - g_WNU_WindowSize;
		 }
		 else 
		 {
			 *u16Vr_Ur = (WNU_MOD_FIELD + *u16Vr_Uh - g_WNU_WindowSize) % WNU_MOD_FIELD; 
			 
		 }
		 
		 *u16Vr_Ux = *u16Vr_Uh;
 
		 if(*u16Vr_Ur != *u16Vr_Uh)
		 {
			 pstruWnuRxEntity->u32ReorderingTimer = WNU_GetReoderingTimeLgth(pstruWnuRxEntity->u16DstId,pstruWnuRxEntity->u8Rbid);
		 }
 
		 if(U32_INVALID == pstruWnuRxEntity->u32IntialTimer)
		 {
			 pstruWnuRxEntity->u32IntialTimer = WNU_GetInitialTimeLgth(pstruWnuRxEntity->u16DstId,pstruWnuRxEntity->u8Rbid);
		 }
	 }
	 return;
 }
 
 void WNU_IntialPduEntity(STRU_WNU_DL_PDU_HEAD_ATTRIBUTE  *pstruWnuDlPduHeadAttribute,STRU_WNU_RX_PDU *pstruWnuRxPdu)
 {
 
	 STRU_WNU_RX_ENTITY *pstruWnuRxEntity = NULL;
	 
	 if(pstruWnuDlPduHeadAttribute->u8Pri >= ENUM_HL_SERVICE_PRI_INVALID)
	 {
		 //ALARM(ALARM_WNU_ARRAY_OVER_RANGE, ALARM_LEVEL_MAJOR, pstruWnuDlPduHeadAttribute->u8Pri, 0, 0, 0);		  
		 return; 
	 }
 
	 if(WNU_PDU_INVALID == pstruWnuRxPdu->u8PduDstFlag)
	 {
		 pstruWnuRxPdu->u16DstId = pstruWnuDlPduHeadAttribute->u16DstId;
		 pstruWnuRxPdu->u16SrcId = pstruWnuDlPduHeadAttribute->u16SrcId;
		 //pstruWnuRxPdu->u16LinkId = pstruWnuDlPduHeadAttribute->u16LinkId;
		 pstruWnuRxPdu->u8Pri = pstruWnuDlPduHeadAttribute->u8Pri;
		 pstruWnuRxPdu->u8PduDstFlag = WNU_PDU_VALID;
		 
	 }
	 
	 WNU_IntialPduEntityPara(pstruWnuDlPduHeadAttribute,&(pstruWnuRxPdu->struWnuRxEntity));
	 return;
 }

 /*******************************************************************************
 * 函数名称: WNU_IsRcvdPdu
 * 功	  能: 此SN的数据是否接收到
 *	   
 *******************************************************************************/
 u8 WNU_IsRcvdPdu(STRU_WNU_RX_PDU_BUFF *pstruRxPduBuff ,STRU_WNU_DL_PDU_HEAD_ATTRIBUTE	*pstruWnuDlPduHeadAttribute, STRU_WNU_RX_PDU **pstruWnuRxPdu )
 {
	 u8 u8Return = U8_INVALID;
	 STRU_WNU_RX_ENTITY *pstruWnuRxEntity = NULL;
	 u8 u8WSRcvFlag = U8_INVALID;
	 u16 u16SeqNum = pstruWnuDlPduHeadAttribute->u16SeqNum;
	 
	 if(pstruWnuDlPduHeadAttribute->u8Pri >= ENUM_HL_SERVICE_PRI_INVALID)
	 {
		 return u8Return;
	 }
	 
	 *pstruWnuRxPdu = (STRU_WNU_RX_PDU *)WNU_FindRxPduList(pstruRxPduBuff,pstruWnuDlPduHeadAttribute->u16SrcId,pstruWnuDlPduHeadAttribute->u16DstId, pstruWnuDlPduHeadAttribute->u8Pri);
	 if(NULL == *pstruWnuRxPdu)
	 {
		 return u8Return;
	 }
	 pstruWnuRxEntity = &((*pstruWnuRxPdu)->struWnuRxEntity);
	 if(WNU_PDU_INVALID == (*pstruWnuRxPdu)->u8PduDstFlag)
	 {
		 WNU_IntialPduEntity(pstruWnuDlPduHeadAttribute,*pstruWnuRxPdu);
		 return WNU_SN_ABSENT_IN_WS;
	 }
	 else
	 {
		 if(WNU_PDU_INVALID == pstruWnuRxEntity->u8PduPriFlag)/*找到PDU实体*/
		 {
			 WNU_IntialPduEntity(pstruWnuDlPduHeadAttribute,*pstruWnuRxPdu);
			 return WNU_SN_ABSENT_IN_WS;
		 }
		 
		 g_WNU_WindowSize = pstruWnuRxEntity->u16WindowSize;
		 u8Return = (WNU_IsRvcdSnInWindows(u16SeqNum, pstruWnuRxEntity->u16Vr_Ur, pstruWnuRxEntity->u16Vr_Uh, g_WNU_WindowSize));
 
		 if(WNU_SN_ABSENT_IN_WS == u8Return)
		 {
			 if(0 == g_WNU_WindowSize)
			 {
				 u8WSRcvFlag = pstruWnuRxEntity->pu8WSRcv[0].u8WSRcvFlag;
			 }
			 else
			 {
				 u8WSRcvFlag = pstruWnuRxEntity->pu8WSRcv[u16SeqNum % g_WNU_WindowSize].u8WSRcvFlag;
			 }
			 
 
			 return u8WSRcvFlag;
		 }
		 else if(WNU_SN_OUTSIDE_WS == u8Return)
		 {
			 u8Return = WNU_SN_ABSENT_IN_WS;
		 }
		 else
		 {
			 /*窗口不接收的数据*/
		 }
	 }
	 return u8Return;
 }

 /*******************************************************************************
 * 函数名称: WNU_DealRxSdu
 * 功	  能: 处理接收的数据  
 *******************************************************************************/
 void WNU_DealRxSdu(u8 u8RelayFlag, STRU_WNU_RX_PDU *pstruWnuRxPdu, u16 u16RlcDataLen,u8  *pu8RlcData, STRU_WNU_DL_PDU_HEAD_ATTRIBUTE	 *pstruWnuDlPduHeadAttribute)
 {
	 u8 u8RcvStatus;
	 u16 u16SeqNum;  
	 u16 *u16Vr_Uh;
	 u16 *u16Vr_Ur;
	 STRU_WNU_RX_ENTITY  *pstruWnuRxEntity;
	 u16 u16DstId = pstruWnuDlPduHeadAttribute->u16DstId;
	 u8 u8Pri = pstruWnuDlPduHeadAttribute->u8Pri;
 
	 if(NULL == pstruWnuRxPdu)
	 {
		 
		 return;
	 }
	 
	 if(u8Pri >= ENUM_HL_SERVICE_PRI_INVALID)
	 {
		 
		 return;
	 }
	 
	 pstruWnuRxEntity = &(pstruWnuRxPdu->struWnuRxEntity);
 
	 if(U32_INVALID != pstruWnuRxEntity->u32IntialTimer)
	 {
		 pstruWnuRxEntity->u32IntialTimer = U32_INVALID;
	 }
	 
	 pstruWnuRxEntity->u8Pri = u8Pri;
	 u16SeqNum = pstruWnuDlPduHeadAttribute->u16SeqNum;
	 u16Vr_Uh = &(pstruWnuRxEntity->u16Vr_Uh);
	 u16Vr_Ur = &(pstruWnuRxEntity->u16Vr_Ur);
	 g_WNU_WindowSize = pstruWnuRxEntity ->u16WindowSize;
	 
	 /*出现接收数据不连续时，告警*/
	 if((FALSE == pstruWnuRxEntity->bIsUpdatedVrVh)&&(u16SeqNum != *u16Vr_Uh))
	 {
		 AOM_DebugInfo("[WNU_RCV]ERR:Do not Ptt Lost data !SrcId:%d,DstId:%d,u8Pri:%d,u16SeqNum:%d,u16Uh:%d\r\n", pstruWnuDlPduHeadAttribute->u16SrcId,u16DstId,pstruWnuDlPduHeadAttribute->u8Pri,u16SeqNum, *u16Vr_Uh);
	 }
	 
	 if(C_SYS_OK == WNU_IsSnInWindows(u16SeqNum,*u16Vr_Uh,pstruWnuRxEntity->u16WindowSize))
	 {
		 /*收到数据，如果不是中继保存数据*/
		 WNU_SavePdu(u8RelayFlag,u16RlcDataLen,pu8RlcData,pstruWnuDlPduHeadAttribute, pstruWnuRxPdu);
		 if(*u16Vr_Ur == u16SeqNum)
		 {		
			 u8RcvStatus = WNU_RCV_NORMAL;
			 /*收到新的PDU数据，如果与Vr_Ur相同，则需要将接收的数据拆包，并发送个目的模块，同时更新Vr_Ur*/
			 WNU_SndSdu(u8RelayFlag,u8RcvStatus, *u16Vr_Ur, *u16Vr_Uh,pstruWnuRxEntity);
			 if((U32_INVALID !=  pstruWnuRxEntity->u32ReorderingTimer) && (pstruWnuRxEntity->u16Vr_Ur == pstruWnuRxEntity->u16Vr_Uh))
			 {
				 pstruWnuRxEntity->u32ReorderingTimer = U32_INVALID;
			 }
			 
		 }
		 if(TRUE == pstruWnuRxEntity->bIsUpdatedVrVh)
		 {
			 pstruWnuRxEntity->bIsUpdatedVrVh = FALSE;
 
			 if(0 == u16SeqNum)
			 {
				 WNU_SndSdu(u8RelayFlag,WNU_RCV_INITIAL, pstruWnuRxEntity->u16Vr_Ur,u16SeqNum,pstruWnuRxEntity);
				 pstruWnuRxEntity->u32ReorderingTimer = U32_INVALID;
			 }
		 }
		 
	 }
	 else
	 {
		 if(FALSE == pstruWnuRxEntity->bIsUpdatedVrVh)
		 {
			 /*重新调整数据接收窗口*/
			 u8RcvStatus = WNU_RCV_INITIAL;
			 WNU_UpdataRcvVariable(u8RelayFlag,u8RcvStatus, u16SeqNum, pstruWnuRxEntity);
		 }
		 /*收到数据，如果不是中继保存数据*/
		 WNU_SavePdu(u8RelayFlag,u16RlcDataLen,pu8RlcData,pstruWnuDlPduHeadAttribute, pstruWnuRxPdu);
		 if(TRUE == pstruWnuRxEntity->bIsUpdatedVrVh)
		 {
			 /*收到新的PDU数据，如果与Vr_Ur相同，则需要将接收的数据拆包，并发送个目的模块，同时更新Vr_Ur*/
 
			 if(0 == g_WNU_WindowSize)
			 {
 
				 WNU_SndSdu(u8RelayFlag,WNU_RCV_INITIAL,u16SeqNum, pstruWnuRxEntity->u16Vr_Ur,pstruWnuRxEntity);
			 
			 }
			 else
			 {
				 WNU_SndSdu(u8RelayFlag,WNU_RCV_INITIAL, pstruWnuRxEntity->u16Vr_Ur,u16SeqNum,pstruWnuRxEntity);
 
				 
			 }
			 pstruWnuRxEntity->bIsUpdatedVrVh = FALSE;
		 }
		 else
		 {
			 if(0 == g_WNU_WindowSize)
			 {
				 WNU_SndSdu(u8RelayFlag,WNU_RCV_INITIAL, pstruWnuRxEntity->u16Vr_Ur,u16SeqNum,pstruWnuRxEntity);
			 }
		 }
	 
		 
		 if(pstruWnuRxEntity->u16Vr_Ur == u16SeqNum)
		 {		 
			 /*收到新的PDU数据，如果与Vr_Ur相同，则需要将接收的数据拆包，并发送个目的模块，同时更新Vr_Ur*/
			 WNU_SndSdu(u8RelayFlag,WNU_RCV_NORMAL, pstruWnuRxEntity->u16Vr_Ur, *u16Vr_Uh,pstruWnuRxEntity);
			 if((U32_INVALID !=  pstruWnuRxEntity->u32ReorderingTimer)&&(pstruWnuRxEntity->u16Vr_Ur == pstruWnuRxEntity->u16Vr_Uh))
			 {
				 pstruWnuRxEntity->u32ReorderingTimer = U32_INVALID;
			 }
		 }			 
	 }	 
	 /*实体定时器处理*/
	 WNU_RcvCounter(pstruWnuRxEntity);
 
	 /*单播数据丢包，直接将数据发送上去*/
	 WNU_RcvSingleBrd(pstruWnuRxEntity);
	 
	 return;
 
 }
 
 
 
 /*******************************************************************************
 * 函数名称: WNU_data_req
 * 功	  能: 处理接收到AOM，WNC和MCM的数据
	  
 *******************************************************************************/
 void WNU_UlDataReq(u16 u16SrcId,u8 u8SduOrPdu,u8 *pu8data)
 {
	 u8 u8DstMod;
	 u8 u8ServiceType;
	 u16 u16DstId;
	 u8 u8MultiDstBoFlag = 0;
	 STRU_ULRWNU_DATA_REQ  *pstruUlWnudataReq = (STRU_ULRWNU_DATA_REQ *)pu8data;
 
 
	 if((0 == pstruUlWnudataReq->u16DstId)||(pstruUlWnudataReq->u16DstId > C_HL_MULTI_BRDCST_ADDR_MAX))
	 {
		 	
		 return;
	 }
	 
	 if((0 == u16SrcId)||(u16SrcId > C_HL_NODE_ID_MAX))
	 {
		 		 
		 return;
	 }
 
	 if(0 == pstruUlWnudataReq->u16Len)
	 {
		 
		 return;
	 }
		 
	 u8DstMod = (u8)pstruUlWnudataReq->enumDstMod;

	 if((u8)ENUM_DST_MODULE_MCM== u8DstMod)  /*来源是MCM的消息*/
	 {
		 /*判断建链和非建链和Ptt*/
		 
		 u8ServiceType = pstruUlWnudataReq->u8Type;
 
		 if((u8)ENUM_WNU_EX_IP_SDU_TYPE_PTT == u8ServiceType)
		 {
			 //WNU_DealPttSdu(u16SrcId,u8SduOrPdu,pstruUlWnudataReq);
			 g_wnu_McmTafficStat.u32PTTMcmWnuNum++;
 
		 }		 
		 else
		 {
 
			 WNU_SortDstID(u16SrcId, u8SduOrPdu,pstruUlWnudataReq);
			 g_wnu_McmTafficStat.u32McmWnuNum++;
 
			 
		 }
	 }
	 else if((u8)ENUM_DST_MODULE_WNU== u8DstMod)
	 {
		 WNU_SortDstID(u16SrcId, u8SduOrPdu,pstruUlWnudataReq);
	 }
	 else
	 {
		 
		 return;
	 }
	 return;
 }
 /*******************************************************************************
 * 函数名称: WNU_SimulateWnuWnuMsg
 * 功	  能: 中继数据
 *	   
 *******************************************************************************/
 void WNU_SimulateWnuWnuMsg(u8 u8BuffTable,u16 u16RlcDataLen,u8 *pu8RlcData,STRU_WNU_DL_PDU_HEAD_ATTRIBUTE   *pstruWnuDlPduHeadAttribute)
 {
	 u16 u16Len;
	 u8 u8RbId = pstruWnuDlPduHeadAttribute->u8RbId;
	 u8 u8DstMod =pstruWnuDlPduHeadAttribute->u8DstMod;
	 STRU_ULRWNU_DATA_REQ struWnuWnuDataReq;
 
	 struWnuWnuDataReq.bRoute = pstruWnuDlPduHeadAttribute->bRout;
	 struWnuWnuDataReq.u16DstId = pstruWnuDlPduHeadAttribute->u16DstId;
	 struWnuWnuDataReq.u8Pri = pstruWnuDlPduHeadAttribute->u8Pri;
	 struWnuWnuDataReq.u8SubNetFlag = pstruWnuDlPduHeadAttribute->u8Subnetflag;
	 //struWnuWnuDataReq.u8Rsv[0] = pstruWnuDlPduHeadAttribute->u8DataCmPOrNot;
	 //struWnuWnuDataReq.u8Rsv[1] = pstruWnuDlPduHeadAttribute->u8PttRateFlag;
	 //struWnuWnuDataReq.u16Rsv = u16Len; /*数据压缩时，bo 上报按实际长度使用该字段*/
	 switch(u8DstMod)
	 {		 
		 case ENUM_DST_MODULE_MCM:
		 {
			 struWnuWnuDataReq.enumDstMod = ENUM_DST_MODULE_MCM;

			 if(((u8)ENUM_WNU_PTT == u8BuffTable) || (C_HL_RB_UM_PTTVOICE == u8RbId))
			 {
				 struWnuWnuDataReq.u8Type = (u8)ENUM_WNU_EX_IP_SDU_TYPE_PTT;
 
			 }
			 else
			 {
				 if(C_HL_RB_UM_VIDEO == u8RbId)
				 {
					 struWnuWnuDataReq.u8Type = (u8)ENUM_WNU_EX_IP_SDU_TYPE_VIDEO;
				 }
				 else if(C_HL_RB_UM_MESSAGE == u8RbId)
				 {
					 struWnuWnuDataReq.u8Type = (u8)ENUM_WNU_EX_IP_SDU_TYPE_MESSAGE;
				 }
				 else
				 {
					 struWnuWnuDataReq.u8Type = pstruWnuDlPduHeadAttribute->u8ServiceType;
					 
				 }
			 }
 
			 break;
		 }
		 case ENUM_DST_MODULE_WNU:
		 {

			 struWnuWnuDataReq.enumDstMod = ENUM_DST_MODULE_WNU;
			 break;
		 }
		 default:
		 {
			 struWnuWnuDataReq.enumDstMod = ENUM_DST_MODULE_INVALID;

			 break;
		 }
	 }
	 
	 struWnuWnuDataReq.u16Len = u16RlcDataLen;
 
	 memcpy(&(struWnuWnuDataReq.au8ServiceData[0]),&(pu8RlcData[0]),u16RlcDataLen);
 
	 if((pstruWnuDlPduHeadAttribute->u8ISTR&0x02) == WNU_PDU_ISRT)
	 {
		 WNU_UlDataReq(pstruWnuDlPduHeadAttribute->u16SrcId,pstruWnuDlPduHeadAttribute->u8ISTR,(u8 *)&struWnuWnuDataReq);
	 }
	 else
	 {
		 WNU_UlDataReq(pstruWnuDlPduHeadAttribute->u16SrcId,WNU_PDU_RELAY,(u8 *)&struWnuWnuDataReq);
	 }

	 return;
 }

void WNU_RxSingleDataPro(u16 u16RlcDataLen,u8 *pu8RlcData,STRU_WNU_DL_PDU_HEAD_ATTRIBUTE   *pstruWnuDlPduHeadAttribute)
{
   u8 u8Return = U8_INVALID;
   STRU_WNU_RX_PDU *pstruWnuRxPdu = NULL;

   if(g_u8MyNodeId == pstruWnuDlPduHeadAttribute->u16DstId)	/*本节点数据*/
   {
	   u8Return = WNU_IsRcvdPdu(&(g_WNU_Rx_Pdu.struWnuRxSingleBrdPdu),pstruWnuDlPduHeadAttribute,&pstruWnuRxPdu);

	   if(WNU_SN_ABSENT_IN_WS == u8Return)
	   {
		   WNU_DealRxSdu(WNU_SND_SDU, pstruWnuRxPdu, u16RlcDataLen,pu8RlcData,pstruWnuDlPduHeadAttribute);
	   }
	   else
	   {
		   if(NULL == pstruWnuRxPdu)
		   {
			   //ALARM(ALARM_WNU_RCV_ENTITY_FAILURE, ALARM_LEVEL_MAJOR, 0, 0, 0, 0);
			   return;
		   }
	   }
   }
   else
   {

	   WNU_SimulateWnuWnuMsg((u8)ENUM_WNU_SINGLE_BRD,u16RlcDataLen,pu8RlcData,pstruWnuDlPduHeadAttribute);

   }		   

}

 
 
#if 1
 SYS_STATUS WNU_Rcv_GetRxUmEntity(STRU_WNU_RX_PDU_BUFF *pstruRxPduBuff ,STRU_WNU_DL_PDU_HEAD_ATTRIBUTE	*pstruWnuDlPduHeadAttribute,STRU_WNU_RX_PDU **pstruWnuRxPdu )
 {
	 STRU_WNU_RX_ENTITY *pstruWnuRxEntity = NULL;
	 
	 if(pstruWnuDlPduHeadAttribute->u8Pri >= ENUM_HL_SERVICE_PRI_INVALID)
	 {
		 		  
		 return C_SYS_ERR;
	 }
	 
	 *pstruWnuRxPdu = (STRU_WNU_RX_PDU *)WNU_FindRxPduList(pstruRxPduBuff,pstruWnuDlPduHeadAttribute->u16SrcId,pstruWnuDlPduHeadAttribute->u16DstId, pstruWnuDlPduHeadAttribute->u8Pri);
	 if(NULL == *pstruWnuRxPdu)
	 {
		 return C_SYS_ERR;
	 }
	 pstruWnuRxEntity = &((*pstruWnuRxPdu)->struWnuRxEntity);
	 if(WNU_PDU_INVALID == (*pstruWnuRxPdu)->u8PduDstFlag)
	 {
		 WNU_IntialPduEntity(pstruWnuDlPduHeadAttribute,*pstruWnuRxPdu);
	 }
	 else
	 {
		 if(WNU_PDU_INVALID == pstruWnuRxEntity->u8PduPriFlag)/*找到PDU实体*/
		 {
			 WNU_IntialPduEntity(pstruWnuDlPduHeadAttribute,*pstruWnuRxPdu);
		 }
	 }
	 return C_SYS_OK;
 }
 
 
 void WNU_TransToMcm(u16 u16RlcDataLen,u8 *pu8RlcData,STRU_WNU_DL_PDU_HEAD_ATTRIBUTE  *pstruWnuDlPduHeadAttribute)
 {
	 u16 u16OpCode = U16_INVALID;
	 u16 u16DstModule = U16_INVALID;
	 u8 u8PduHeadLen = 0;
	 u16 u16PduLen = 0;
	 u16 u16MsgLen = 0;
	 SYS_STATUS sysReturn = C_SYS_ERR;
	 STRU_WNUMCM_IP_DATA_IND  struWnuMcmIpDataInd;
 
	 
	 u8 u8DstMod = pstruWnuDlPduHeadAttribute->u8DstMod;
	 u8PduHeadLen = pstruWnuDlPduHeadAttribute->u8PduHeadLen;
	 u16PduLen = u16RlcDataLen;
	 /*合法性检验*/
	 if((C_HL_MAX_SDU_LEN < u16PduLen))
	 {
		 //ALARM(ALARM_WNU_RCV_SDU_LGTH_ERROR, ALARM_LEVEL_MAJOR, u8PduHeadLen, u16PduLen, 0, 0);
		 return;
	 }
	 if(u8PduHeadLen >= u16PduLen)
	 {
		 //ALARM(ALARM_WNU_RCV_SDU_LGTH_ERROR, ALARM_LEVEL_MAJOR, u8PduHeadLen, u16PduLen, 0, 0);
		 return;
	 }
	 switch (u8DstMod)
	 {
 
		 case ENUM_DST_MODULE_MCM:
		 {
			 u16OpCode = O_WNUMCM_IP_DATA_IND;

			 memcpy(&(struWnuMcmIpDataInd.au8IpData[0]),&(pu8RlcData[u8PduHeadLen]),(u16PduLen - u8PduHeadLen)); 		 

             #if 0
			 if(C_WNU_DATA_COMPRESS == pstruWnuDlPduHeadAttribute->u8DataCmPOrNot)/*数据压缩使用压缩算法*/
			 {
				 if(C_SYS_ERR == WNU_IperfRcvData(&struWnuMcmIpDataInd,&u16MsgLen))
			     return;
			 }
			 u16MsgLen = struWnuMcmIpDataInd.struMsgHeader.u16MsgLength + sizeof(STRU_MSG_HEADER);
             #endif

 
			 break;
		 }
		 default:
		 {
			 break;
		 }
			 
	 }
	 

	 return;
 }
 
 SYS_STATUS WNU_RxRelayAndISRT(u16 u16RlcDataLen,u8 *pu8RlcData,STRU_WNU_DL_PDU_HEAD_ATTRIBUTE	*pstruWnuDlPduHeadAttribute,STRU_WNU_RX_ENTITY *pstruRxPduEntity)
 {
	 //u8 u8SubNetRelayPdu = WNU_NO_NEED_RELAY;
	 //u8 u8StrideNetRelayPdu = WNU_NO_NEED_RELAY;
	 u8 u8RelayPdu = 0xFF;
	 u8 u8SubNetFlag = U8_INVALID;
     u8 u8NtrId = 0;
	 #if 0
	 /*该子网是否需要中继该数据*/
	 if(C_SYS_OK == WNU_IsRcvInGroupBrdRelayList(pstruWnuDlPduHeadAttribute))
	 {
		 /*本子网中继数据，增加和更新中继列表*/
		 u8SubNetRelayPdu = WNU_SUB_NET_RELAY;
	 }
	   /*该数据需要跨网节点跨网中继*/	  
	 //if(C_SYS_OK == WNU_CheckOutISRT(&(pstruWnuDlPduHeadAttribute->struWnuStrideNode)))
	 if(C_SYS_OK == WNU_IfSelfIsIsrt())
	 {
		 /*合适数据需要跨网中继*/
		 if(C_SYS_OK == WNU_VerifyWhetherStrideNet(pstruRlcWnuDataInd->u8SubNetFlag,pstruRlcWnuDataInd->u16SourceId,pstruWnuDlPduHeadAttribute))
		 {
			 u8StrideNetRelayPdu = WNU_STRIDE_NET_RELAY;
		 }
 
	 }
	 u8RelayPdu = u8StrideNetRelayPdu | u8SubNetRelayPdu;
	 
	  /*对于中继的数据，用于释放实体*/
	 if(pstruRxPduEntity->u32IntialTimer != U32_INVALID)
	 {
		 pstruRxPduEntity->u32IntialTimer = WNU_GetInitialTimeLgth(pstruWnuDlPduHeadAttribute->u16DstId,pstruWnuDlPduHeadAttribute->u8RbId);
	 }	 
	 
	 if(WNU_NO_NEED_RELAY == u8RelayPdu)
	 {
		 /*没有数据中继*/
		 return C_SYS_ERR; 
	 }
	 #endif
	 //u8SubNetFlag = WNU_WhichNetRelayPdu(pstruWnuDlPduHeadAttribute,u8RelayPdu,pstruRlcWnuDataInd->u8SubNetFlag,pstruRxPduEntity);
     if(RRM_bIsGatewayNode())
     {
		 if(0 == pstruWnuDlPduHeadAttribute->u8Subnetflag)
	     {
	         u8SubNetFlag = 1;
		 }
		 else
		 {
	         u8SubNetFlag = 1;
		 }
     }
	 else
	 {
	    WNC_GetNtrNodeInfo(&u8NtrId);
	    if(u8NtrId != g_u8MyNodeId)//非簇首节点不发资源确认消息
	    {

	        return C_SYS_ERR;
	    } 
		else
		{
            u8SubNetFlag = pstruWnuDlPduHeadAttribute->u8Subnetflag;
		}
	 }
	 
	 if(U8_INVALID == u8SubNetFlag)
	 {
		 /*没有数据中继*/
		 return C_SYS_ERR; 
	 }
 
	 //pstruRlcWnuDataInd->u8SubNetFlag = u8SubNetFlag;	//表示此数据在哪个子网上发送
	 //WNU_SimulateWnuWnuMsg((u8)ENUM_WNU_GROUP_BRD,pstruRlcWnuDataInd,pstruWnuDlPduHeadAttribute,U16_INVALID);
	 return C_SYS_OK;
 
 }
 
 void WNU_RxGroupDataPro(u16 u16RlcDataLen,u8 *pu8RlcData,STRU_WNU_DL_PDU_HEAD_ATTRIBUTE  *pstruWnuDlPduHeadAttribute,STRU_WNU_RX_PDU_BUFF *pstruRxPduBuff )
 {

    s32 sIsInGroupMem = C_SYS_ERR;
    STRU_WNC_LKMNG_RECORD_RT_INFO struRoutInfo;
    SYS_STATUS sReturn = C_SYS_ERR;
    STRU_WNU_RX_PDU *pstruWnuRxPdu = NULL;
    
    memset(&struRoutInfo,0,sizeof(STRU_WNC_LKMNG_RECORD_RT_INFO));

	#if 0
    /*仅处理上一跳是邻居收到组播和广播数据*/
    if(TRUE == WNC_FindUniDstRoute(pstruRlcWnuDataInd->u16SourceId,&struRoutInfo))
    {
        if(1 != struRoutInfo.u8Hops)
        {
            AOM_DebugInfo("[WNU_RCV]ERR:group rcv rt is not one hop !SrcId:%d\r\n", pstruRlcWnuDataInd->u16SourceId);
            ALARM(ALARM_WNU_GET_SINGLE_NEXT_HOP_ERROR, ALARM_LEVEL_MAJOR, pstruRlcWnuDataInd->u16SourceId, struRoutInfo.u8Hops, 0, 0);           
            return;
        }
       
    }
    else
    {
        ALARM(ALARM_WNU_GET_DST_ROUTER_FAILURE, ALARM_LEVEL_MAJOR, pstruRlcWnuDataInd->u16SourceId, 0, 0, 0);           
        return;                    
    }

	#endif
#if 0
        if(1 != g_u8SilentModeSwitch) //静默模式,不判断双向链路
        {
			/*文件和短信不进行双向链路判断*/
			if((C_HL_RB_UM_MESSAGE != pstruWnuDlPduHeadAttribute->u8RbId)&&(C_HL_RB_UM_MUTICAST_AMC != pstruWnuDlPduHeadAttribute->u8RbId))
			{
	            if(FALSE == WNC_RoutebNeighbourIsDoubleLinkStatus(pstruRlcWnuDataInd->u16SourceId,pstruRlcWnuDataInd->u8SubNetFlag))
	            {
	                AOM_DebugInfo("[WNU_RCV]ERR:group rcv rt is not double one hop !SrcId:%d,subnet:%d\r\n", pstruRlcWnuDataInd->u16SourceId,pstruRlcWnuDataInd->u8SubNetFlag);
	                return;                    
	            }
			}
        }
#endif
	
	
    sReturn = WNU_Rcv_GetRxUmEntity(pstruRxPduBuff,pstruWnuDlPduHeadAttribute,&pstruWnuRxPdu);
    if(C_SYS_ERR == sReturn)
    {
        //ALARM(ALARM_WNU_RCV_ENTITY_FAILURE, ALARM_LEVEL_MAJOR, pstruWnuDlPduHeadAttribute->u16SrcId, pstruWnuDlPduHeadAttribute->u16DstId, pstruWnuDlPduHeadAttribute->u8Pri, pstruWnuDlPduHeadAttribute->u16SeqNum);
        return;
    }
	
    //sIsInGroupMem = WNC_LinkWhetherTheNodeInGroup(g_WNU_Node_ID,pstruWnuDlPduHeadAttribute->u16DstId);

    //if((C_SYS_OK == sIsInGroupMem))
    {

		/*组播业务不重排序,直接透传给MCM*/
	    WNU_TransToMcm(u16RlcDataLen,pu8RlcData, pstruWnuDlPduHeadAttribute);

		#if 0
		else
		{
	        if(WNU_SN_ABSENT_IN_WS == WNU_Rcv_RcvdUmPdu(&(pstruWnuRxPdu->struWnuRxEntity),pstruWnuDlPduHeadAttribute->u16SeqNum,U16_INVALID))
	        {

	            WNU_DealRxSdu(WNU_SND_SDU, pstruWnuRxPdu,pstruRlcWnuDataInd, pstruWnuDlPduHeadAttribute);
	        }
	        else
	        {

                AOM_DebugInfo("[WNU_RCV]ERR:Data SnOutSideWs!DstId:%d,SrcId:%d,pri:%d,Vr:%d,Vh:%d,Sn:%dr\n", pstruWnuDlPduHeadAttribute->u16DstId,pstruWnuDlPduHeadAttribute->u16SrcId,pstruWnuDlPduHeadAttribute->u8Pri,\
                              pstruWnuRxPdu->struWnuRxEntity.u16Vr_Ur, pstruWnuRxPdu->struWnuRxEntity.u16Vr_Uh,pstruWnuDlPduHeadAttribute->u16SeqNum);

                if(TRUE == WNU_IsSnInvalidOutOfWindow(pstruWnuRxPdu->struWnuRxEntity.u16Vr_Ur,pstruWnuRxPdu->struWnuRxEntity.u16WindowSize,pstruWnuDlPduHeadAttribute->u16SeqNum))
                {
                    return;
                }
	        }
		}
		#endif
    }

	
    if(C_SYS_ERR == WNU_RxRelayAndISRT(u16RlcDataLen,pu8RlcData,pstruWnuDlPduHeadAttribute,&(pstruWnuRxPdu->struWnuRxEntity)))
    {
        /*告警*/
    }
    return;
 }
#endif
/*******************************************************************************
* 函数名称: WNU_RlcDataInd
* 功    能: 接收来自RLC的数据，解析数据并根据不同的数据格式进行处理
*     
*******************************************************************************/

void WnuRxRlcDataInd(u8 *pu8data,u16 u16Len,u8 u8Rbid,u8 u8Subnetflag,u16 u16RlcSrcId,u16 u16RlcDstId)
{
    u8 u8IsLinkOrNot = U8_INVALID;
    //u16 u16Len;
    u16 u16DstId;
    u16 u16SrcID;
    u8 u8TransMod;
    u8 u8pri;
    STRU_WNU_DL_PDU_HEAD_ATTRIBUTE   struWnuDlPduHeadAttribute = {0};
    u16 u16Dstport = 0;
	s32 s32Return = 0;
	STRU_WNU_RX_SDU_DATA struWnuRxSduData = {0};

    if(u16Len > C_HL_MAX_SDU_LEN)
    {        
        return;
    }
    
    if ((IS_GROUP_BRD(u16RlcDstId)) ||(C_HL_ALL_BRDCST_ADDR == u16RlcDstId))
    {
        g_wnu_McmTafficStat.u32RlcWnuNum++;
		struWnuRxSduData.pu8SduData = pu8data;
		struWnuRxSduData.u16SduLen = u16Len;
		struWnuRxSduData.u8RbId = u8Rbid;
		s32Return = WNU_DistributeMessage(&struWnuRxSduData, u16RlcSrcId,u16RlcDstId,ENUM_DST_MODULE_MCM); 
		if(s32Return == C_SYS_ERR)
		{
		    
		}		
        return;
	}
    //if ((u8)C_ENUM_HL_TRAN_UM_MODE == u8TransMod)
    {

        memset(&struWnuDlPduHeadAttribute,0,sizeof(struWnuDlPduHeadAttribute));

        /*UM传输模式*/
        /*解析RLC给的数据头，拆出WNU PDU Head*/ 
        if(C_SYS_ERR == WNU_ParsePduHead(pu8data,u8Rbid, &struWnuDlPduHeadAttribute))
        {
            return;
        }  
	    struWnuDlPduHeadAttribute.u8Subnetflag = u8Subnetflag;
        if(FALSE == struWnuDlPduHeadAttribute.bRout)
        {
            /*邻居广播消息处理*/
            //WNU_SndNbrBrdSdu(pstruRlcWnuDataInd, &struWnuDlPduHeadAttribute);
            
            return;
        }
 
        u8IsLinkOrNot = struWnuDlPduHeadAttribute.u8Type;
		

        u16DstId = struWnuDlPduHeadAttribute.u16DstId;
        u16SrcID = struWnuDlPduHeadAttribute.u16SrcId;      
        if(g_u8MyNodeId == u16SrcID)
        {
            //ALARM(ALARM_WNU_GET_DST_ID_ERROR, ALARM_LEVEL_MAJOR, u16SrcID, g_WNU_Node_ID, 0, 0);
            return;
        }
		
        struWnuDlPduHeadAttribute.u8ServiceType = WNU_AccordingLevelGetServType(struWnuDlPduHeadAttribute.u8Pri);
		
        if(C_HL_RB_UM_PTTVOICE == u8Rbid)
        {            
        	g_wnu_McmTafficStat.u32PTTRlcWnuNum++;

        }
        else
        {
        	g_wnu_McmTafficStat.u32RlcWnuNum++;
        }
        

        /*非建链，非PTT业务*/
        if((C_HL_RB_UM_DATA == u8Rbid)||(C_HL_RB_UM_VIDEO == u8Rbid)||(C_HL_RB_UM_MESSAGE == u8Rbid))
        {
        
            if(IS_SINGLE_BRD(u16DstId))             /*单播处理*/
            {
                WNU_RxSingleDataPro(u16Len,pu8data,&struWnuDlPduHeadAttribute);
            }
            else if((IS_GROUP_BRD(u16DstId)) ||(C_HL_ALL_BRDCST_ADDR == u16DstId))
            {
                WNU_RxGroupDataPro(u16Len,pu8data,&struWnuDlPduHeadAttribute,&(g_WNU_Rx_Pdu.struWnuRxGroupBrdPdu));
            }

        
        }
        /*PTT业务*/
        else if (C_HL_RB_UM_PTTVOICE == u8Rbid)
        {
            //WNU_RxPttPdu(pstruRlcWnuDataInd,&struWnuDlPduHeadAttribute);
        }
        else
        {
            //ALARM(ALARM_WNU_SERVICE_TYPE_ERROR, ALARM_LEVEL_MAJOR, struWnuDlPduHeadAttribute.u8PttType, 0, 0, 0);
        }
			   
			

 

    }

    return;        
}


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




/*******************************************************************************
* 函数名称: WNU_FindTrafficIndexInBoStat
* 功    能: 在BO统计表里，寻找业务统计索引
*******************************************************************************/
u16 WNU_FindTrafficIndexInBoStat(u16 u16DstID, u8 u8Pri, u8 u8SubNetFlag)
{
    u16 u16TrafficIndex;
    STRU_TRAFFIC_STAT_DST *pstruDstTrafficStatHead = &(g_WNU_BoStat.astDstTrafficStat[0]);
    STRU_TRAFFIC_STAT_DST *pstruDstTrafficStat = NULL;
    u16 u32TrafficNum = g_WNU_BoStat.u32TrafficNum;

    if(u32TrafficNum > C_WNUWNC_BO_STAT_NODE_NUM)   
    {
        return C_WNUWNC_BO_STAT_NODE_NUM;
    }
    /*在BO统计列表中寻找已经存在的统计索引*/
    for(u16TrafficIndex = 0; u16TrafficIndex < u32TrafficNum; u16TrafficIndex++)
    {
        pstruDstTrafficStat = &pstruDstTrafficStatHead[u16TrafficIndex];
		if((u16DstID == pstruDstTrafficStat->u16DstId)&&(u8Pri == pstruDstTrafficStat->u8Pri))
		{
			break;
		}
#if 0
        if(IS_SINGLE_BRD(u16DstID))
        {
            if((u16DstID == pstruDstTrafficStat->u16DstId)&&(u8Pri == pstruDstTrafficStat->u8Pri))
            {
                break;
            }
        }
        else
        {
            if((u16DstID == pstruDstTrafficStat->u16DstId)&&(u8Pri == pstruDstTrafficStat->u8Pri)&&(u8SubNetFlag == pstruDstTrafficStat->u8SubNetFlag))
            {
                break;
            }
        }
    
#endif
    }
    
    if(u32TrafficNum == C_WNUWNC_BO_STAT_NODE_NUM)  
    {
        return C_WNUWNC_BO_STAT_NODE_NUM;
    }   
    /*在BO统计列表中取一个新的索引*/
    if(u16TrafficIndex == u32TrafficNum)
    {
        g_WNU_BoStat.u32TrafficNum++;
    }
    return u16TrafficIndex;
}

void WNU_BoStatTotal(u16 u16SrcId, u16 u16DstID, u8 u8Pri, u16 u16Len,u8 u8SubNetFlag)
{
    u16 u16TrafficIndex;
    STRU_TRAFFIC_STAT_DST *pstruDstTrafficStat;
    u32 u32SduDataRelease = 0;
    u8 u8Index = 0;
    //u8 u8NetFlag = WNU_NodeIdInWhichSubNet();

    /*优先级不正确不统计*/
    if(u8Pri >= ENUM_HL_SERVICE_PRI_INVALID)
    {   
        return;
    }

    
    u16TrafficIndex = WNU_FindTrafficIndexInBoStat(u16DstID,u8Pri, u8SubNetFlag);
    /*BO统计数组占满，不统计*/
    if(C_WNUWNC_BO_STAT_NODE_NUM == u16TrafficIndex)
    {
        g_u32WnuBoStatTooMany++;
        return; 
    }
    pstruDstTrafficStat = (STRU_TRAFFIC_STAT_DST *)&(g_WNU_BoStat.astDstTrafficStat[u16TrafficIndex]);
    pstruDstTrafficStat->u16DstId = u16DstID;
    pstruDstTrafficStat->u8Pri = u8Pri;
    //pstruDstTrafficStat->u8ServiceType = 0;

    if(IS_SINGLE_BRD(u16DstID))
    {
        pstruDstTrafficStat->u8SubNetFlag = U8_INVALID;
    }
    else
    {
        pstruDstTrafficStat->u8SubNetFlag = u8SubNetFlag;
    }
	
    pstruDstTrafficStat->u32BufferLeft += u16Len;

    return;

}

/*******************************************************************************
* 函数名称: WNU_CountBoLeftTrafficInBuffer
* 功    能:在各个接收buffer里统计剩余的数据
*    
*******************************************************************************/
void  WNU_CountBoLeftTrafficInBuffer(u8 u8SubnetFlag,STRU_WNU_TX_SDU *pstruWnuTxSdu)
{
    STRU_WNU_SDU_DATA   *pstruWnuSduData = NULL;
    STRU_WNU_SDU_ATTRIBUTE   *pstruWnuSduAttribute;
    u16 u16DListNum = pstruWnuTxSdu->u16DListNum;
    u8 u8TrafficType = 0;
    u16 u16DListIndex = 0;
    u32 u32SduDataRelease;
    u8 u8SignalBoFlag = U8_INVALID;/*该参数应用于如果组播数据，本节点是网关节点，在两个子网都发送数据时，仅在一级子网上申请bo*/
    u8 u8NetFlag;
    u8 u8ReleaseTime = U8_INVALID;


    for(u16DListIndex = 0; u16DListIndex < u16DListNum; u16DListIndex++)
    {
        if(0 == u16DListIndex)
        {
            pstruWnuSduData = (STRU_WNU_SDU_DATA  *)pstruWnuTxSdu->struDLList.pstHead;
        }
        else
        {
            if(NULL == pstruWnuSduData)
            {
                        
                return;
            }       
            pstruWnuSduData = (STRU_WNU_SDU_DATA  *)pstruWnuSduData->struNextDLNode.pstNext;
        }
		
        if(NULL == pstruWnuSduData)
        {
                
            return;
        }
		
        pstruWnuSduAttribute = &(pstruWnuSduData->struWnuSduAttribute);
		/*优先级0是PTT业务，不统计业务，分配固定的时隙*/
		if (0 == pstruWnuSduAttribute->u8Pri)
		{
		    pstruWnuSduData = (STRU_WNU_SDU_DATA  *)pstruWnuSduData->struNextDLNode.pstNext;
            continue;
		}
     
	    WNU_BoStatTotal(pstruWnuSduAttribute->u16SrcId,pstruWnuSduAttribute->u16DstId,pstruWnuSduAttribute->u8Pri,pstruWnuSduAttribute->u16SduDataLength,pstruWnuSduAttribute->u8SubnetFlag);   

    }
    return;
}

/*******************************************************************************
* 函数名称: WNU_CountLeftTraffic
* 功    能:统计本周期内Buffer业务的总量
*
*******************************************************************************/

void WNU_CountLeftTraffic(u8 u8SubnetFlag)
{
    u8 u8ApplyFlag = 0;
    
    //osa_obtain_mutex(g_WNU_MutexSemTxSdu, OSA_WAIT_FOREVER);
    //osa_obtain_mutex(g_WNU_MutexSemBoStatSdu, OSA_WAIT_FOREVER);
    if(C_SYS_ERR == semTake(g_WNU_MutexSemTxSdu,WAIT_FOREVER))   
    {
        return;
	}    
    memset(&g_WNU_BoStat,0,sizeof(g_WNU_BoStat));//每次统计前清零
    if ((0 != g_u32enterWnu) &&(1 == g_u8PttSndFlag))
    {
        g_WNU_BoStat.u32TrafficNum += 1;
		g_WNU_BoStat.astDstTrafficStat[0].u16DstId = C_HL_ALL_BRDCST_ADDR;
		g_WNU_BoStat.astDstTrafficStat[0].u8Pri = 0;
		g_WNU_BoStat.astDstTrafficStat[0].u8SubNetFlag = 1;
		g_WNU_BoStat.astDstTrafficStat[0].u32BufferLeft = C_HL_PTT_BUFFER_LEN;
	}
	else if ((0 == g_u32enterWnu) &&(1 == g_u8PttSndFlag))
	{
        g_WNU_BoStat.u32TrafficNum += 1;
		g_WNU_BoStat.astDstTrafficStat[0].u16DstId = C_HL_ALL_BRDCST_ADDR;
		g_WNU_BoStat.astDstTrafficStat[0].u8Pri = 0;
		g_WNU_BoStat.astDstTrafficStat[0].u8SubNetFlag = 1;
		g_WNU_BoStat.astDstTrafficStat[0].u32BufferLeft = 0;

	}
    WNU_CountBoLeftTrafficInBuffer(u8SubnetFlag,&(g_WNU_SDU_List.struWholeBrdcstList));
    WNU_CountBoLeftTrafficInBuffer(u8SubnetFlag,&(g_WNU_SDU_List.struSingleBrdcstList));
         	
    semGive(g_WNU_MutexSemTxSdu);
    //osa_release_mutex(g_WNU_MutexSemBoStatSdu);
    //osa_release_mutex(g_WNU_MutexSemTxSdu);
    return;
}

