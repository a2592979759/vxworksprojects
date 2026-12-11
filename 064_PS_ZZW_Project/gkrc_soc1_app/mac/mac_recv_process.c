/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: mac_rx_process.c
*
* 功能说明: (源文件的描述)
*
* 修改历史: 
* 编号    日期          修改人              内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/
#include "mac_com.h"
#include <main.h>

#include <mac_recv_process.h>
#include "CRC.h"
#include "commen.h"


extern u16 g_u16DestId;
extern u16 g_u16InitSrcId;
extern node_state_para my_state_para;
extern node_time_para my_time_para;


/******************************全局变量定义***********************************************/
STRUCT_MAC_WAVE_BEAM_NEIGHBER_TABLE g_struMacWaveBeamNeighberTable[C_HL_MAX_NODE_NUM+1]={0};
STRUCT_RECV_WAVE_BEAM g_struRecvWaveBeam[3600]={0};
STRU_MAC_RELAY_DESTID_INFO g_astruMacRelayDestIdInfo[C_HL_MAX_NODE_NUM]={0};
u8 g_u8MacRelayDestIdNum = 0;
u8 g_u8RelayCnt = 0;

u32 g_u32RecvWaveBeamNum = 0;
u32 g_u32NoFindFrameflagNum = 0;
u32 g_u32SweepNum = 0;
u32 g_u32SweepFdbkNum = 0;

u32 g_u32TrackNum = 0;
u32 g_u32TrackFdbkNum = 0;
u16 g_u16CurrentSlotDelay = 0;
float g_AvgSlotDelay = 0.0;


STRU_MAC_RX_ENTITY g_astruMacRxEntity[C_MAC_MAX_ENTITY_NUM] ={0};

u16 g_u16SelfRecvWaveBeamStrength[C_HL_RX_MAX_WAVEBEAM_NUM+1] = {1,2,3,4,5,6,7,8,9,10,
	                                                           11,12,13,14,15,16,17,18,19,20,
	                                                           21,22,23,24,25,26,27,28,29,30,
	                                                           31,32,33,34,35,36,37,38,39,40,
	                                                           41,42,43,44,45,46,47,48,49,50,
	                                                           51,52,53,54,55,56,57,58};

/*******************************************************************************
* 函数名称: Mac_Rx_WaveBeam_Manage
*
* 功能说明: Mac接收到网络控制帧时统计波束的能量，建立邻节点表
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/
s32 Mac_Rx_WaveBeam_Manage(STRU_PLMAC_DATA *pstruPlMacData,u8 u8SrcId,u8 u8DstId,u8 u8FrameType,s16 s16Rfrscp,u8 u8SendWaveBeamNo,u8 u8OptimalSrcTxWaveBeamNo,u8 u8SelfRecvWaveBeamNo)
{
	ENUM_SLOT_STATE enumSlotState = ENUM_SLOT_STATE_INVALID;
	u16 u16Index = 0;
	u16 u16WaveBeamIndex = U16_INVALID;

	if ((0 == u8SrcId)||(u8SrcId > C_HL_MAX_NODE_NUM))
	{
	    //AOM_DebugInfo("Mac_Rx_WaveBeam_Manage:u8SrcId err!u8SrcId=%d\n",u8SrcId);
        return C_SYS_ERR;
	}

	
	//enumSlotState = Mac_GetSlotState(pstruPlMacData->u16SuperSfn,pstruPlMacData->u16Sfn,pstruPlMacData->u16Tsn);
    enumSlotState = pstruPlMacData->u8SlotState;

	//if (ENUM_SLOT_STATE_SCN == enumSlotState)
	{
        if (ENUM_FRAME_FORMAT_TYPE_SWEEP == u8FrameType)
        {
            for(u16Index=0;u16Index<g_struMacWaveBeamNeighberTable[u8SrcId].u16RecvWaveBeamTotalNum;u16Index++)
            {
                if ((u8SendWaveBeamNo==g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16Index].u8SrcTxNo)&&
					(u8SelfRecvWaveBeamNo==g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16Index].u8SelfRxNo))
                {
                    u16WaveBeamIndex=u16Index;
					break;
				}
            }
			if(U16_INVALID == u16WaveBeamIndex)
			{
			    if(g_struMacWaveBeamNeighberTable[u8SrcId].u16RecvWaveBeamTotalNum >= C_MAX_RECV_WAVE_BEAM_NUM)
			    {
                    return C_SYS_OK;
				}
                u16WaveBeamIndex = g_struMacWaveBeamNeighberTable[u8SrcId].u16RecvWaveBeamTotalNum;
				g_struMacWaveBeamNeighberTable[u8SrcId].u16RecvWaveBeamTotalNum++;
				g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16WaveBeamIndex].u8SrcTxNo = u8SendWaveBeamNo;
				g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16WaveBeamIndex].u8SelfRxNo = u8SelfRecvWaveBeamNo;
				g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16WaveBeamIndex].s16RecvSNR = s16Rfrscp;
			}
			else
			{
                g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16WaveBeamIndex].s16RecvSNR = (s16Rfrscp+g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16WaveBeamIndex].s16RecvSNR)/2;
			}
			g_struMacWaveBeamNeighberTable[u8SrcId].bRcvSweep = TRUE;
			
			if(TRUE == g_struMacWaveBeamNeighberTable[u8SrcId].bRcvFdbk)
			{
			    g_struMacWaveBeamNeighberTable[u8SrcId].u8LinkStatus = C_ENUM_DOUBLE_LINK_STATUS;
			    g_struMacWaveBeamNeighberTable[u8SrcId].u8LinkTtl = C_LINKSTATUS_TTL;
			}			
			g_struRecvWaveBeam[g_u32RecvWaveBeamNum].u8SrcTxNo = u8SendWaveBeamNo;
			g_struRecvWaveBeam[g_u32RecvWaveBeamNum].u8SelfRxNo = u8SelfRecvWaveBeamNo;
			g_struRecvWaveBeam[g_u32RecvWaveBeamNum].s16RecvSNR = s16Rfrscp;
			g_u32RecvWaveBeamNum++;
			if(g_u32RecvWaveBeamNum >= 3600)
			{
                g_u32RecvWaveBeamNum = 3599;
			}
		}
		else if (ENUM_FRAME_FORMAT_TYPE_SWEEP_FDBK == u8FrameType)
		{
            if (u8DstId != my_node_id)
            {
		        //AOM_DebugInfo("Mac_Rx_WaveBeam_Manage:u8DstId not myself!u8DstId=%d\n",u8DstId);
				return C_SYS_ERR;                
			}
			g_struMacWaveBeamNeighberTable[u8SrcId].bRcvFdbk = TRUE;
			g_struMacWaveBeamNeighberTable[u8SrcId].u8OptimalTxNo = u8OptimalSrcTxWaveBeamNo;
			if(TRUE == g_struMacWaveBeamNeighberTable[u8SrcId].bRcvSweep)
			{
			    g_struMacWaveBeamNeighberTable[u8SrcId].u8LinkStatus = C_ENUM_DOUBLE_LINK_STATUS;
			    g_struMacWaveBeamNeighberTable[u8SrcId].u8LinkTtl = C_LINKSTATUS_TTL;
			}
		}
        else if (ENUM_FRAME_FORMAT_TYPE_TRACK == u8FrameType)
        {
            for(u16Index=0;u16Index<g_struMacWaveBeamNeighberTable[u8SrcId].u16RecvWaveBeamTotalNum;u16Index++)
            {
                if ((u8SendWaveBeamNo==g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16Index].u8SrcTxNo)&&
					(u8SelfRecvWaveBeamNo==g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16Index].u8SelfRxNo))
                {
                    u16WaveBeamIndex=u16Index;
					break;
				}
            }
			if(U16_INVALID == u16WaveBeamIndex)
			{
			    if(g_struMacWaveBeamNeighberTable[u8SrcId].u16RecvWaveBeamTotalNum >= C_MAX_RECV_WAVE_BEAM_NUM)
			    {
                    return C_SYS_OK;
				}
                u16WaveBeamIndex = g_struMacWaveBeamNeighberTable[u8SrcId].u16RecvWaveBeamTotalNum;
				g_struMacWaveBeamNeighberTable[u8SrcId].u16RecvWaveBeamTotalNum++;
				g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16WaveBeamIndex].u8SrcTxNo = u8SendWaveBeamNo;
				g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16WaveBeamIndex].u8SelfRxNo = u8SelfRecvWaveBeamNo;
				g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16WaveBeamIndex].s16RecvSNR = s16Rfrscp;
			}
			else
			{
                g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16WaveBeamIndex].s16RecvSNR = (s16Rfrscp+g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16WaveBeamIndex].s16RecvSNR)/2;
			}
			g_struMacWaveBeamNeighberTable[u8SrcId].bRcvTrack = TRUE;			
		}
		else if (ENUM_FRAME_FORMAT_TYPE_TRACK_FDBK == u8FrameType)
		{
            if (u8DstId != my_node_id)
            {
		        //AOM_DebugInfo("Mac_Rx_WaveBeam_Manage:u8DstId not myself!u8DstId=%d\n",u8DstId);
				return C_SYS_ERR;                
			}
			g_struMacWaveBeamNeighberTable[u8SrcId].bRcvFdbk = TRUE;
			g_struMacWaveBeamNeighberTable[u8SrcId].u8OptimalTxNo = u8OptimalSrcTxWaveBeamNo;
			if(TRUE == g_struMacWaveBeamNeighberTable[u8SrcId].bRcvSweep)
			{
			    g_struMacWaveBeamNeighberTable[u8SrcId].u8LinkStatus = C_ENUM_DOUBLE_LINK_STATUS;
			    g_struMacWaveBeamNeighberTable[u8SrcId].u8LinkTtl = C_LINKSTATUS_TTL;
			}
		}		
		else
	    {
		    return C_SYS_ERR;
		}
	}
	return C_SYS_OK;
}

/*******************************************************************************
* 函数名称: Mac_RxParseServiceDataPduHead
*
* 功能说明: Mac解析数据帧
* 入参：PL上报的数据帧
* 出参：数据帧数据包
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230602    liujisheng      创建基础版本
*******************************************************************************/
s32 Mac_RxParseServiceDataPduHead(STRU_PLMAC_DATA *pstruPlMacData)
{
    u16 u16StartBit = 0;
	u32 u32BitStringValue = 0;
	u16 u16BitStringValue= 0;
	u8 u8ProtocolType = 0;
	u8 u8FrameType = 0;
	u16 u16ByteIndex = 0;
	u32 u32EntityID = 0;
	u8 u8EntityIndex = U8_INVALID;
	u8 u8loop = 0;
	u8 u8ValidNum = 0;
	u8 u8ValidIndex = 0;
	u16 u16OffsetLen = 0;
	//u8 au8Data[100] = {0};
    STRU_MAC_DATA_PDU_HEAD struMacDataPduHead = {0};
	STRU_MAC_P2P_DATA_PDU_HEAD struMacP2PDataPduHead = {0};
	STRU_MAC_RX_ENTITY *pstruMacRxEntity = NULL;
	u8 *pu8Data = NULL;
	u8 u8OptimalTxBeanNo = 0;
	u32 u32DataLength = 0;

    //ValidNum = pu8Data[10];
	//u8ValidNum = pu8Data[12];
	//for (u8ValidIndex = 0;u8ValidIndex < u8ValidNum;u8ValidIndex++)
	for (u32DataLength = 0;u32DataLength < pstruPlMacData->u32TbsLength;u32DataLength+=12)
	{
		//u16StartBit = C_MAC_FRAME_BIT_LEN*u8ValidIndex;	
		u16StartBit = 0;
		pu8Data = pstruPlMacData->au8Data+u32DataLength;
	    //HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_PROTOCOL_TYPE_BIT);
		//u8ProtocolType = (u8)u32BitStringValue;
		u8ProtocolType = pu8Data[0]&0x0F;
        if((u8ProtocolType != 1)&&(u8ProtocolType != 2))
        {
        	return 0;
        }
		/*组网模式*/
	    if (C_NETWORK_MODE == u8ProtocolType)
	    {
	        struMacDataPduHead.u8ProtocolType = u8ProtocolType;

			struMacDataPduHead.u8FrameType = pu8Data[1];
			u16BitStringValue = ((u16)pu8Data[2]<<8)|pu8Data[3];
			struMacDataPduHead.u32PduLen = SP_Ntohs(u16BitStringValue);
			struMacDataPduHead.u8PreHopId = pu8Data[4]>>4;
			struMacDataPduHead.u8NextHopId = pu8Data[4]&0xF;
			struMacDataPduHead.u8DestId = pu8Data[5]>>4;
			struMacDataPduHead.u8SrcId = pu8Data[5]&0xF;
			u16BitStringValue = ((u16)pu8Data[6]<<8)|pu8Data[7];
			struMacDataPduHead.u16PduSN = SP_Ntohs(u16BitStringValue);	
			struMacDataPduHead.u8ValidPacketNum = pu8Data[8];
			struMacDataPduHead.u8DataPacketSn = pu8Data[9];
			u16BitStringValue = ((u16)pu8Data[10]<<8)|pu8Data[11];
			struMacDataPduHead.u16DataPacketLen = u16BitStringValue;


			//AOM_DebugInfo("Mac_RxParseServiceDataPdu:ProtocolType=%d,u8FrameType=%d,u32PduLen=%d,u8PreHopId=%d,u8NextHopId=%d,u8DestId=%d,u8SrcId=%d,PduSN=%d,validnum=%d,packetsn=%d,packetlen=%d\n",struMacDataPduHead.u8ProtocolType,struMacDataPduHead.u8FrameType,struMacDataPduHead.u32PduLen,
			//	struMacDataPduHead.u8PreHopId,struMacDataPduHead.u8NextHopId,struMacDataPduHead.u8DestId,struMacDataPduHead.u8SrcId,struMacDataPduHead.u16PduSN,
			//	struMacDataPduHead.u8ValidPacketNum,struMacDataPduHead.u8DataPacketSn,struMacDataPduHead.u16DataPacketLen);
			if(struMacDataPduHead.u8SrcId == my_node_id)
			{
				return 0;
			}		  			
			if ((struMacDataPduHead.u8NextHopId==0)||(struMacDataPduHead.u8NextHopId>C_HL_MAX_NODE_NUM))
			{
                continue;
			}			
			if ((struMacDataPduHead.u8PreHopId==0)||(struMacDataPduHead.u8PreHopId>C_HL_MAX_NODE_NUM))
			{
                continue;
			}
			if ((struMacDataPduHead.u8DestId==0)||(struMacDataPduHead.u8DestId>C_HL_MAX_NODE_NUM))
			{
                continue;
			}		
			if ((struMacDataPduHead.u8DestId != my_node_id)&&(struMacDataPduHead.u8NextHopId != my_node_id))
			{
                return 0;
			}
			/*下一跳节点ID小于等于最大节点ID且不等于本节点ID，则不处理*/
			if ((struMacDataPduHead.u8NextHopId <= C_HL_MAX_NODE_NUM)&&(struMacDataPduHead.u8NextHopId != my_node_id))
			{
                return 0;
			}			
			if (0 == u32DataLength)
			{
			    g_u16InitSrcId = struMacDataPduHead.u8SrcId;
				if (struMacDataPduHead.u8DestId == my_node_id)
				{
	                //g_u16DestId = struMacDataPduHead.u8DestId;
				}
				else
				{
					if (struMacDataPduHead.u8NextHopId == my_node_id)
					{

		                //g_u16DestId = struMacDataPduHead.u8DestId;
						for (u8loop = 1;u8loop < g_u8MacRelayDestIdNum;u8loop++)
						{
                            if (struMacDataPduHead.u8DestId == g_astruMacRelayDestIdInfo[u8loop].u8RelayDestId)
                            {
                                g_astruMacRelayDestIdInfo[u8loop].u8Ttl = C_RELAY_TTL;
								break;
							}
						}
						if (u8loop == g_u8MacRelayDestIdNum)
						{
                            g_astruMacRelayDestIdInfo[u8loop].u8RelayDestId = struMacDataPduHead.u8DestId;
							g_astruMacRelayDestIdInfo[u8loop].u8Ttl = C_RELAY_TTL;
							g_u8MacRelayDestIdNum++;
						}
					}	
				}

				if(my_time_para.complex_number < struMacDataPduHead.u16PduSN)
				{
                    g_u16CurrentSlotDelay = (my_time_para.complex_number+480-struMacDataPduHead.u16PduSN)*8+my_time_para.slot_number-struMacDataPduHead.u8ValidPacketNum;
				}
				else
				{
                    g_u16CurrentSlotDelay = (my_time_para.complex_number-struMacDataPduHead.u16PduSN)*8+my_time_para.slot_number-struMacDataPduHead.u8ValidPacketNum;
                
				}
				if (0.0 == g_AvgSlotDelay)
				{
                    g_AvgSlotDelay = g_u16CurrentSlotDelay;
				}
				else
				{
                    g_AvgSlotDelay = (g_AvgSlotDelay+g_u16CurrentSlotDelay)/2;
				}
				break;
			}			
	        u32EntityID = MAC_SetEntityID(ENUM_SERVICE_DIRECTION_RX, struMacDataPduHead.u8PreHopId, struMacDataPduHead.u8NextHopId);
			if (U32_INVALID == u32EntityID)
			{
	            continue;
			}
			for (u8loop = 0;u8loop < C_MAC_MAX_ENTITY_NUM;u8loop++)
			{
			    if (u32EntityID == g_astruMacRxEntity[u8loop].u32EntityID)
			    {
			        u8EntityIndex = u8loop;
			        g_astruMacRxEntity[u8loop].u8Ttl = 0;
	                break;
				}
				if (ENTITY_IDLE == g_astruMacRxEntity[u8loop].u8Status)
			    {
	                if (U8_INVALID == u8EntityIndex)
	                {
	                    u8EntityIndex = u8loop;
					}
				}
			
			}  		
			if (C_MAC_MAX_ENTITY_NUM == u8loop)
		    {
	            if (U8_INVALID == u8EntityIndex)
	            {
	                //AOM_DebugInfo("mac entity no idle!\n");
	                continue;
				}
				else
				{
	                g_astruMacRxEntity[u8EntityIndex].u8Status = ENTITY_BUSY;
					g_astruMacRxEntity[u8EntityIndex].u8Ttl = 0;
					g_astruMacRxEntity[u8EntityIndex].u32EntityID = u32EntityID;
					memset(&g_astruMacRxEntity[u8EntityIndex].struMacAssembleInfo,0,sizeof(STRU_MAC_ASSEMBLE_INFO));
				}
			}
			pstruMacRxEntity = &g_astruMacRxEntity[u8EntityIndex];

			if (struMacDataPduHead.u8DataPacketSn != pstruMacRxEntity->u16VrUs)
            {
                //AOM_DebugInfo("MacLostSn:PreHopId=%d,NextId=%d,CurSn=%d,VrUs=%d\n",struMacDataPduHead.u8PreHopId,struMacDataPduHead.u8NextHopId,struMacDataPduHead.u8DataPacketSn,pstruMacRxEntity->u16VrUs);
			}


			pstruMacRxEntity->u16VrUs = (struMacDataPduHead.u8DataPacketSn+1)%C_MAC_DATA_PACKET_MAX_SN;

		}
		else if (C_P2P_MODE == u8ProtocolType)/*点对点模式*/
		{
	        struMacP2PDataPduHead.u8ProtocolType = u8ProtocolType;

			#if 0
			HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_TYPE_BIT);
			struMacP2PDataPduHead.u8FrameType = (u8)u32BitStringValue;

			HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_LEN_BIT);
			struMacP2PDataPduHead.u32PduLen = u32BitStringValue;		

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_PRE_HOP_ID_BIT);
			struMacP2PDataPduHead.u8PreHopId = (u8)u32BitStringValue;

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_NEXT_HOP_ID_BIT);
			struMacP2PDataPduHead.u8NextHopId = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_DEST_ID_BIT);
			struMacP2PDataPduHead.u8DestId = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_SRC_ID_BIT);
			struMacP2PDataPduHead.u8SrcId = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_SN_BIT);
			struMacP2PDataPduHead.u16PduSN = (u16)u32BitStringValue;			

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_VALID_NUM_BIT);
			struMacP2PDataPduHead.u8ValidPacketNum = (u8)u32BitStringValue;

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_DATA_PACKET_SN_BIT);
			struMacP2PDataPduHead.u8DataPacketSn = (u8)u32BitStringValue;		

		    //HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_RESERVED_BIT);
			//struMacDataPduHead.u8Reserved = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_DATA_PACKET_LEN_BIT);
			struMacP2PDataPduHead.u16DataPacketLen = ((u16)u32BitStringValue); /*bit转换为byte*/
            #endif
			struMacP2PDataPduHead.u8FrameType = pu8Data[1];
			u16BitStringValue = ((u16)pu8Data[2]<<8)|pu8Data[3];
			struMacP2PDataPduHead.u32PduLen = u16BitStringValue;
			struMacP2PDataPduHead.u8PreHopId = pu8Data[4]>>4;
			struMacP2PDataPduHead.u8NextHopId = pu8Data[4]&0xF;
			struMacP2PDataPduHead.u8DestId = pu8Data[5]>>4;
			struMacP2PDataPduHead.u8SrcId = pu8Data[5]&0xF;
			u16BitStringValue = ((u16)pu8Data[6]<<8)|pu8Data[7];
			struMacP2PDataPduHead.u16PduSN = u16BitStringValue;			
			struMacP2PDataPduHead.u8ValidPacketNum = pu8Data[8];
			struMacP2PDataPduHead.u8DataPacketSn = pu8Data[9];
			u16BitStringValue = ((u16)pu8Data[10]<<8)|pu8Data[11];
			struMacP2PDataPduHead.u16DataPacketLen = u16BitStringValue;			
			//AOM_DebugInfo("Mac_RxParseServiceDataPdu:ProtocolType=%d,u8FrameType=%d,u32PduLen=%d,u8DestId=%d,u8SrcId=%d,validnum=%d,packetsn=%d,TxWBno=%d,packetlen=%d\n",struMacP2PDataPduHead.u8ProtocolType,struMacP2PDataPduHead.u8FrameType,struMacP2PDataPduHead.u32PduLen,
			//	struMacP2PDataPduHead.u8DestId,struMacP2PDataPduHead.u8SrcId,struMacP2PDataPduHead.u8ValidPacketNum,
			//	struMacP2PDataPduHead.u8DataPacketSn,struMacP2PDataPduHead.u8TxBeamNo,struMacP2PDataPduHead.u16DataPacketLen);
			if(struMacP2PDataPduHead.u8SrcId == my_node_id)
			{
				return 0;
			}

			if ((struMacP2PDataPduHead.u8DestId != my_node_id))
		  	{
                return;
			}
			/*下一跳节点ID小于等于最大节点ID且不等于本节点ID，则不处理*/
			if (0 == u32DataLength)
			{
			    g_u16InitSrcId = struMacP2PDataPduHead.u8SrcId;
				if (struMacP2PDataPduHead.u8DestId == my_node_id)
				{
	                //g_u16DestId = struMacP2PDataPduHead.u8DestId;
				}
				else
				{
					if (struMacP2PDataPduHead.u8NextHopId == my_node_id)
					{
					    //AOM_DebugInfo("Mac_RxParseServiceDataPdu:p2p mode DstID[%d] err!",struMacP2PDataPduHead.u8DestId);
		                //continue;
		                g_u16DestId = struMacP2PDataPduHead.u8DestId;
					}	
				}
				if(my_time_para.complex_number < struMacDataPduHead.u16PduSN)
				{
                    g_u16CurrentSlotDelay = (my_time_para.complex_number+480-struMacDataPduHead.u16PduSN)*8+my_time_para.slot_number-struMacDataPduHead.u8ValidPacketNum;
				}
				else
				{
                    g_u16CurrentSlotDelay = (my_time_para.complex_number-struMacDataPduHead.u16PduSN)*8+my_time_para.slot_number-struMacDataPduHead.u8ValidPacketNum;
                
				}
				if (0.0 == g_AvgSlotDelay)
				{
                    g_AvgSlotDelay = g_u16CurrentSlotDelay;
				}
				else
				{
                    g_AvgSlotDelay = (g_AvgSlotDelay+g_u16CurrentSlotDelay)/2;
				}				
				break;
			}
	        u32EntityID = MAC_SetEntityID(ENUM_SERVICE_DIRECTION_RX, struMacP2PDataPduHead.u8SrcId, struMacP2PDataPduHead.u8DestId);
			if (U32_INVALID == u32EntityID)
			{
	            continue;
			}
			for (u8loop = 0;u8loop < C_MAC_MAX_ENTITY_NUM;u8loop++)
			{
			    if (u32EntityID == g_astruMacRxEntity[u8loop].u32EntityID)
			    {
			        u8EntityIndex = u8loop;
			        g_astruMacRxEntity[u8loop].u8Ttl = 0;
	                break;
				}
				if (ENTITY_IDLE == g_astruMacRxEntity[u8loop].u8Status)
			    {
	                if (U8_INVALID == u8EntityIndex)
	                {
	                    u8EntityIndex = u8loop;
					}
				}
			
			}  		
			if (C_MAC_MAX_ENTITY_NUM == u8loop)
		    {
	            if (U8_INVALID == u8EntityIndex)
	            {
	                //AOM_DebugInfo("mac entity beyond max!\n");
	                continue;
				}
				else
				{
	                g_astruMacRxEntity[u8EntityIndex].u8Status = ENTITY_BUSY;
					g_astruMacRxEntity[u8EntityIndex].u8Ttl = 0;
					g_astruMacRxEntity[u8EntityIndex].u32EntityID = u32EntityID;
					memset(&g_astruMacRxEntity[u8EntityIndex].struMacAssembleInfo,0,sizeof(STRU_MAC_ASSEMBLE_INFO));
				}
			}
			pstruMacRxEntity = &g_astruMacRxEntity[u8EntityIndex];
			if (struMacP2PDataPduHead.u8DataPacketSn != pstruMacRxEntity->u16VrUs)
            {
                //AOM_DebugInfo("MacLostSn:u8SrcId=%d,u8DestId=%d,CurSn=%d,VrUs=%d\n",struMacP2PDataPduHead.u8SrcId,struMacP2PDataPduHead.u8DestId,struMacP2PDataPduHead.u8DataPacketSn,pstruMacRxEntity->u16VrUs);
			}			

			pstruMacRxEntity->u16VrUs = (struMacP2PDataPduHead.u8DataPacketSn+1)&0xFF;

		}
	
    }  

	return C_SYS_OK;
}


/*******************************************************************************
* 函数名称: Mac_RxParseServiceDataPdu
*
* 功能说明: Mac解析数据帧
* 入参：PL上报的数据帧
* 出参：数据帧数据包
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230602    liujisheng      创建基础版本
*******************************************************************************/
s32 Mac_RxParseServiceDataPdu(STRU_PLMAC_DATA *pstruPlMacData)
{
    u16 u16StartBit = 0;
	u32 u32BitStringValue = 0;
	u8 u8ProtocolType = 0;
	u8 u8FrameType = 0;
	u16 u16ByteIndex = 0;
	u32 u32EntityID = 0;
	u8 u8EntityIndex = U8_INVALID;
	u8 u8loop = 0;
	u8 u8ValidNum = 0;
	u8 u8ValidIndex = 0;
	u16 u16OffsetLen = 0;
	u8 au8Data[1500] = {0};
    STRU_MAC_DATA_PDU_HEAD struMacDataPduHead = {0};
	STRU_MAC_P2P_DATA_PDU_HEAD struMacP2PDataPduHead = {0};
	STRU_MAC_RX_ENTITY *pstruMacRxEntity = NULL;
	u8 *pu8Data = NULL;
	u8 u8OptimalTxBeanNo = 0;
	u32 u32DataLength = 0;
	u32 u32CalcCrc = 0;
	u32 u32Crc = 0;

    //ValidNum = pu8Data[10];
	//u8ValidNum = pu8Data[12];
	//for (u8ValidIndex = 0;u8ValidIndex < u8ValidNum;u8ValidIndex++)
	for (u32DataLength = 0;u32DataLength < pstruPlMacData->u32TbsLength;u32DataLength+=892)
	{
	    #if 0
		u32CalcCrc = SP_Htonl(PY_CRC_32_M(pstruPlMacData->au8Data+u32DataLength, 892-4));
		
		memcpy(&u32Crc,pstruPlMacData->au8Data+u32DataLength+888,sizeof(u32));
		if (u32CalcCrc != u32Crc)
		{
		    AOM_DebugInfo("MAC_RxCCData:Mac_RxParseServiceDataPdu crc err!u32DataLength=%d,u32CalcCrc=0x%x,u32Crc=0x%x\n",u32DataLength,u32CalcCrc,u32Crc);
            continue;
		}	
		#endif
	    memset(au8Data,0,1500);
		//u16StartBit = C_MAC_FRAME_BIT_LEN*u8ValidIndex;	
		u16StartBit = 0;
		pu8Data = pstruPlMacData->au8Data+u32DataLength;
	    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_PROTOCOL_TYPE_BIT);
		u8ProtocolType = (u8)u32BitStringValue;
		/*组网模式*/
	    if (C_NETWORK_MODE == u8ProtocolType)
	    {
	        struMacDataPduHead.u8ProtocolType = u8ProtocolType;
			HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_TYPE_BIT);
			struMacDataPduHead.u8FrameType = (u8)u32BitStringValue;

			HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_LEN_BIT);
			struMacDataPduHead.u32PduLen = u32BitStringValue;		

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_PRE_HOP_ID_BIT);
			struMacDataPduHead.u8PreHopId = (u8)u32BitStringValue;

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_NEXT_HOP_ID_BIT);
			struMacDataPduHead.u8NextHopId = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_DEST_ID_BIT);
			struMacDataPduHead.u8DestId = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_SRC_ID_BIT);
			struMacDataPduHead.u8SrcId = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_SN_BIT);
			struMacDataPduHead.u16PduSN = (u16)u32BitStringValue;			

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_VALID_NUM_BIT);
			struMacDataPduHead.u8ValidPacketNum = (u8)u32BitStringValue;

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_DATA_PACKET_SN_BIT);
			struMacDataPduHead.u8DataPacketSn = (u8)u32BitStringValue;		

		    //HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_RESERVED_BIT);
			//struMacDataPduHead.u8Reserved = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_DATA_PACKET_LEN_BIT);
			struMacDataPduHead.u16DataPacketLen = ((u16)u32BitStringValue); /*bit转换为byte*/
            #if 0
		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, 8);
			struMacDataPduHead.u8TxBeamNo = (u8)u32BitStringValue;	

			u8OptimalTxBeanNo = g_struMacWaveBeamNeighberTable[struMacDataPduHead.u8PreHopId].struMacRxWaveBeamInfo.u8OptimalSrcTxNo;
			if (struMacDataPduHead.u8TxBeamNo != u8OptimalTxBeanNo)
			{
			    //AOM_DebugInfo("Mac_RxParseServiceDataPdu:txbeam different no pro,u8TxBeamNo=%d,localrecordtxbeamno=%d\n",struMacDataPduHead.u8TxBeamNo,u8OptimalTxBeanNo);
                //continue;
			}
			#endif
            #if 0
		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_FI_BIT);
			struMacDataPduHead.u8FI = (u8)u32BitStringValue;

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_RETRANS_BIT);
			struMacDataPduHead.u8RetransFlag = (u8)u32BitStringValue;
            #endif
			for (u16ByteIndex = 0;u16ByteIndex < struMacDataPduHead.u16DataPacketLen;u16ByteIndex++)
			{
		        HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, 8);
			    au8Data[u16ByteIndex] =  (u8)u32BitStringValue;		 
			}
			//AOM_DebugInfo("Mac_RxParseServiceDataPdu:ProtocolType=%d,u8FrameType=%d,u32PduLen=%d,u8PreHopId=%d,u8NextHopId=%d,u8DestId=%d,u8SrcId=%d,PduSN=%d,validnum=%d,packetsn=%d,packetlen=%d\n",struMacDataPduHead.u8ProtocolType,struMacDataPduHead.u8FrameType,struMacDataPduHead.u32PduLen,
			//	struMacDataPduHead.u8PreHopId,struMacDataPduHead.u8NextHopId,struMacDataPduHead.u8DestId,struMacDataPduHead.u8SrcId,struMacDataPduHead.u16PduSN,
			//	struMacDataPduHead.u8ValidPacketNum,struMacDataPduHead.u8DataPacketSn,struMacDataPduHead.u16DataPacketLen);
		  			
			/*下一跳节点ID小于等于最大节点ID且不等于本节点ID，则不处理*/
			if ((struMacDataPduHead.u8NextHopId <= C_HL_MAX_NODE_NUM)&&(struMacDataPduHead.u8NextHopId != my_node_id))
			{
                continue;
			}
	        u32EntityID = MAC_SetEntityID(ENUM_SERVICE_DIRECTION_RX, struMacDataPduHead.u8PreHopId, struMacDataPduHead.u8NextHopId);
			if (U32_INVALID == u32EntityID)
			{
	            continue;
			}
			for (u8loop = 0;u8loop < C_MAC_MAX_ENTITY_NUM;u8loop++)
			{
			    if (u32EntityID == g_astruMacRxEntity[u8loop].u32EntityID)
			    {
			        u8EntityIndex = u8loop;
			        g_astruMacRxEntity[u8loop].u8Ttl = 0;
	                break;
				}
				if (ENTITY_IDLE == g_astruMacRxEntity[u8loop].u8Status)
			    {
	                if (U8_INVALID == u8EntityIndex)
	                {
	                    u8EntityIndex = u8loop;
					}
				}
			
			}  		
			if (C_MAC_MAX_ENTITY_NUM == u8loop)
		    {
	            if (U8_INVALID == u8EntityIndex)
	            {
	                //AOM_DebugInfo("mac entity no idle!\n");
	                continue;
				}
				else
				{
	                g_astruMacRxEntity[u8EntityIndex].u8Status = ENTITY_BUSY;
					g_astruMacRxEntity[u8EntityIndex].u8Ttl = 0;
					g_astruMacRxEntity[u8EntityIndex].u32EntityID = u32EntityID;
					memset(&g_astruMacRxEntity[u8EntityIndex].struMacAssembleInfo,0,sizeof(STRU_MAC_ASSEMBLE_INFO));
				}
			}
			pstruMacRxEntity = &g_astruMacRxEntity[u8EntityIndex];

			if (struMacDataPduHead.u8DataPacketSn != pstruMacRxEntity->u16VrUs)
            {
                //AOM_DebugInfo("MacLostSn:PreHopId=%d,NextId=%d,CurSn=%d,VrUs=%d\n",struMacDataPduHead.u8PreHopId,struMacDataPduHead.u8NextHopId,struMacDataPduHead.u8DataPacketSn,pstruMacRxEntity->u16VrUs);
			}
			if (0 == struMacDataPduHead.u8FI)
		    {
			    Mac_TxDataToWnl(struMacDataPduHead.u8FrameType,struMacDataPduHead.u8SrcId,struMacDataPduHead.u8DestId,struMacDataPduHead.u8PreHopId,struMacDataPduHead.u8NextHopId,au8Data,struMacDataPduHead.u16DataPacketLen,pstruPlMacData->u16Tsn);
	            memset(&(pstruMacRxEntity->struMacAssembleInfo),0,sizeof(STRU_MAC_ASSEMBLE_INFO));
			}
			else if (1 == struMacDataPduHead.u8FI)
			{
				memcpy(&pstruMacRxEntity->struMacAssembleInfo.au8SduData[0],au8Data,struMacDataPduHead.u16DataPacketLen);
				pstruMacRxEntity->struMacAssembleInfo.u16DataLength = struMacDataPduHead.u16DataPacketLen;
				pstruMacRxEntity->struMacAssembleInfo.u16PreSN = struMacDataPduHead.u8DataPacketSn;
				pstruMacRxEntity->struMacAssembleInfo.u8PreFiEnd = 1;

			}
			else if (2 == struMacDataPduHead.u8FI)
			{
	            if ((struMacDataPduHead.u8DataPacketSn == (pstruMacRxEntity->struMacAssembleInfo.u16PreSN + 1)%C_MAC_DATA_PACKET_MAX_SN)
					&&(1 == pstruMacRxEntity->struMacAssembleInfo.u8PreFiEnd))
	            {
	                u16OffsetLen = pstruMacRxEntity->struMacAssembleInfo.u16DataLength;
	                memcpy(&pstruMacRxEntity->struMacAssembleInfo.au8SduData[u16OffsetLen],au8Data,struMacDataPduHead.u16DataPacketLen);
					pstruMacRxEntity->struMacAssembleInfo.u16DataLength += struMacDataPduHead.u16DataPacketLen;
			        Mac_TxDataToWnl(struMacDataPduHead.u8FrameType,struMacDataPduHead.u8SrcId,struMacDataPduHead.u8DestId,struMacDataPduHead.u8PreHopId,struMacDataPduHead.u8NextHopId,pstruMacRxEntity->struMacAssembleInfo.au8SduData,pstruMacRxEntity->struMacAssembleInfo.u16DataLength,pstruPlMacData->u16Tsn);
	                memset(&(pstruMacRxEntity->struMacAssembleInfo),0,sizeof(STRU_MAC_ASSEMBLE_INFO));				
				}
				else
				{
	                memset(&(pstruMacRxEntity->struMacAssembleInfo),0,sizeof(STRU_MAC_ASSEMBLE_INFO));
				}
			}
			else if (3 == struMacDataPduHead.u8FI)
			{
	            if ((struMacDataPduHead.u8DataPacketSn == (pstruMacRxEntity->struMacAssembleInfo.u16PreSN + 1)%C_MAC_DATA_PACKET_MAX_SN)
					&&(1 == pstruMacRxEntity->struMacAssembleInfo.u8PreFiEnd))
	            {
	                u16OffsetLen = pstruMacRxEntity->struMacAssembleInfo.u16DataLength;
	                memcpy(&pstruMacRxEntity->struMacAssembleInfo.au8SduData[u16OffsetLen],au8Data,struMacDataPduHead.u16DataPacketLen);
					pstruMacRxEntity->struMacAssembleInfo.u16DataLength += struMacDataPduHead.u16DataPacketLen;
					
				}
				else
				{
	                memset(&(pstruMacRxEntity->struMacAssembleInfo),0,sizeof(STRU_MAC_ASSEMBLE_INFO));
				}

			}
			else
			{
	            //AOM_DebugInfo("FI ERR\n");
			}

			pstruMacRxEntity->u16VrUs = (struMacDataPduHead.u8DataPacketSn+1)%C_MAC_DATA_PACKET_MAX_SN;

		}
		else if (C_P2P_MODE == u8ProtocolType)/*点对点模式*/
		{
		    #if 0
	        struMacP2PDataPduHead.u8ProtocolType = u8ProtocolType;
			HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_TYPE_BIT);
			struMacP2PDataPduHead.u8FrameType = (u8)u32BitStringValue;

			HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_LEN_BIT);
			struMacP2PDataPduHead.u32PduLen = u32BitStringValue;		

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, 8);
			struMacP2PDataPduHead.u8DestId = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, 8);
			struMacP2PDataPduHead.u8SrcId = (u8)u32BitStringValue;				

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_VALID_NUM_BIT);
			struMacP2PDataPduHead.u8ValidPacketNum = (u8)u32BitStringValue;

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_DATA_PACKET_SN_BIT);
			struMacP2PDataPduHead.u8DataPacketSn = (u8)u32BitStringValue;		

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, 8);
			struMacP2PDataPduHead.u8FixTxWaveBeamNo = (u8)u32BitStringValue;
		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, 8);
			struMacP2PDataPduHead.u8FixRxWaveBeamNo = (u8)u32BitStringValue;			

		    //HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_RESERVED_BIT);
			//struMacP2PDataPduHead.u8Reserved = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_DATA_PACKET_LEN_BIT);
			struMacP2PDataPduHead.u16DataPacketLen = ((u16)u32BitStringValue/8); /*bit转换为byte*/

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_FI_BIT);
			struMacP2PDataPduHead.u8FI = (u8)u32BitStringValue;

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_RETRANS_BIT);
			struMacP2PDataPduHead.u8RetransFlag = (u8)u32BitStringValue;

			for (u16ByteIndex = 0;u16ByteIndex < struMacP2PDataPduHead.u16DataPacketLen;u16ByteIndex++)
			{
		        HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, 8);
			    au8Data[u16ByteIndex] =  (u8)u32BitStringValue;		 
			}
			#endif
	        struMacP2PDataPduHead.u8ProtocolType = u8ProtocolType;
			HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_TYPE_BIT);
			struMacP2PDataPduHead.u8FrameType = (u8)u32BitStringValue;

			HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_LEN_BIT);
			struMacP2PDataPduHead.u32PduLen = u32BitStringValue;		

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_PRE_HOP_ID_BIT);
			struMacP2PDataPduHead.u8PreHopId = (u8)u32BitStringValue;

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_NEXT_HOP_ID_BIT);
			struMacP2PDataPduHead.u8NextHopId = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_DEST_ID_BIT);
			struMacP2PDataPduHead.u8DestId = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_SRC_ID_BIT);
			struMacP2PDataPduHead.u8SrcId = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_SN_BIT);
			struMacP2PDataPduHead.u16PduSN = (u16)u32BitStringValue;			

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_VALID_NUM_BIT);
			struMacP2PDataPduHead.u8ValidPacketNum = (u8)u32BitStringValue;

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_DATA_PACKET_SN_BIT);
			struMacP2PDataPduHead.u8DataPacketSn = (u8)u32BitStringValue;		

		    //HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_RESERVED_BIT);
			//struMacDataPduHead.u8Reserved = (u8)u32BitStringValue;	

		    HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_DATA_PACKET_LEN_BIT);
			struMacP2PDataPduHead.u16DataPacketLen = ((u16)u32BitStringValue); /*bit转换为byte*/

		    //HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, 8);
			//struMacP2PDataPduHead.u8TxBeamNo = (u8)u32BitStringValue;	
			for (u16ByteIndex = 0;u16ByteIndex < struMacP2PDataPduHead.u16DataPacketLen;u16ByteIndex++)
			{
		        HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, 8);
			    au8Data[u16ByteIndex] =  (u8)u32BitStringValue;		 
			}			
			//AOM_DebugInfo("Mac_RxParseServiceDataPdu:ProtocolType=%d,u8FrameType=%d,u32PduLen=%d,u8DestId=%d,u8SrcId=%d,validnum=%d,packetsn=%d,TxWBno=%d,packetlen=%d\n",struMacP2PDataPduHead.u8ProtocolType,struMacP2PDataPduHead.u8FrameType,struMacP2PDataPduHead.u32PduLen,
			//	struMacP2PDataPduHead.u8DestId,struMacP2PDataPduHead.u8SrcId,struMacP2PDataPduHead.u8ValidPacketNum,
			//	struMacP2PDataPduHead.u8DataPacketSn,struMacP2PDataPduHead.u8TxBeamNo,struMacP2PDataPduHead.u16DataPacketLen);
		  			
			/*下一跳节点ID小于等于最大节点ID且不等于本节点ID，则不处理*/
			if (struMacP2PDataPduHead.u8DestId != g_u8MyNodeId)
			{
			    //AOM_DebugInfo("Mac_RxParseServiceDataPdu:p2p mode DstID[%d] err!",struMacP2PDataPduHead.u8DestId);
                //continue;
			}	
			
	        u32EntityID = MAC_SetEntityID(ENUM_SERVICE_DIRECTION_RX, struMacP2PDataPduHead.u8SrcId, struMacP2PDataPduHead.u8DestId);
			if (U32_INVALID == u32EntityID)
			{
	            continue;
			}
			for (u8loop = 0;u8loop < C_MAC_MAX_ENTITY_NUM;u8loop++)
			{
			    if (u32EntityID == g_astruMacRxEntity[u8loop].u32EntityID)
			    {
			        u8EntityIndex = u8loop;
			        g_astruMacRxEntity[u8loop].u8Ttl = 0;
	                break;
				}
				if (ENTITY_IDLE == g_astruMacRxEntity[u8loop].u8Status)
			    {
	                if (U8_INVALID == u8EntityIndex)
	                {
	                    u8EntityIndex = u8loop;
					}
				}
			
			}  		
			if (C_MAC_MAX_ENTITY_NUM == u8loop)
		    {
	            if (U8_INVALID == u8EntityIndex)
	            {
	                //AOM_DebugInfo("mac entity beyond max!\n");
	                continue;
				}
				else
				{
	                g_astruMacRxEntity[u8EntityIndex].u8Status = ENTITY_BUSY;
					g_astruMacRxEntity[u8EntityIndex].u8Ttl = 0;
					g_astruMacRxEntity[u8EntityIndex].u32EntityID = u32EntityID;
					memset(&g_astruMacRxEntity[u8EntityIndex].struMacAssembleInfo,0,sizeof(STRU_MAC_ASSEMBLE_INFO));
				}
			}
			pstruMacRxEntity = &g_astruMacRxEntity[u8EntityIndex];
			if (struMacP2PDataPduHead.u8DataPacketSn != pstruMacRxEntity->u16VrUs)
            {
                //AOM_DebugInfo("MacLostSn:u8SrcId=%d,u8DestId=%d,CurSn=%d,VrUs=%d\n",struMacP2PDataPduHead.u8SrcId,struMacP2PDataPduHead.u8DestId,struMacP2PDataPduHead.u8DataPacketSn,pstruMacRxEntity->u16VrUs);
			}			
			if (0 == struMacP2PDataPduHead.u8FI)
		    {
			    Mac_TxDataToWnl(struMacP2PDataPduHead.u8FrameType,struMacP2PDataPduHead.u8SrcId,struMacP2PDataPduHead.u8DestId,struMacP2PDataPduHead.u8SrcId,struMacP2PDataPduHead.u8DestId,au8Data,struMacP2PDataPduHead.u16DataPacketLen,pstruPlMacData->u16Tsn);
	            memset(&(pstruMacRxEntity->struMacAssembleInfo),0,sizeof(STRU_MAC_ASSEMBLE_INFO));
			}
			else if (1 == struMacP2PDataPduHead.u8FI)
			{
				memcpy(&pstruMacRxEntity->struMacAssembleInfo.au8SduData[0],au8Data,struMacP2PDataPduHead.u16DataPacketLen);
				pstruMacRxEntity->struMacAssembleInfo.u16DataLength = struMacP2PDataPduHead.u16DataPacketLen;
				pstruMacRxEntity->struMacAssembleInfo.u16PreSN = struMacP2PDataPduHead.u8DataPacketSn;
				pstruMacRxEntity->struMacAssembleInfo.u8PreFiEnd = 1;

			}
			else if (2 == struMacP2PDataPduHead.u8FI)
			{
	            if ((struMacP2PDataPduHead.u8DataPacketSn == (pstruMacRxEntity->struMacAssembleInfo.u16PreSN + 1)%C_MAC_DATA_PACKET_MAX_SN)
					&&(1 == pstruMacRxEntity->struMacAssembleInfo.u8PreFiEnd))
	            {
	                u16OffsetLen = pstruMacRxEntity->struMacAssembleInfo.u16DataLength;
	                memcpy(&pstruMacRxEntity->struMacAssembleInfo.au8SduData[u16OffsetLen],au8Data,struMacP2PDataPduHead.u16DataPacketLen);
					pstruMacRxEntity->struMacAssembleInfo.u16DataLength += struMacP2PDataPduHead.u16DataPacketLen;
			        Mac_TxDataToWnl(struMacP2PDataPduHead.u8FrameType,struMacP2PDataPduHead.u8SrcId,struMacP2PDataPduHead.u8DestId,struMacP2PDataPduHead.u8SrcId,struMacP2PDataPduHead.u8DestId,pstruMacRxEntity->struMacAssembleInfo.au8SduData,pstruMacRxEntity->struMacAssembleInfo.u16DataLength,pstruPlMacData->u16Tsn);
	                memset(&(pstruMacRxEntity->struMacAssembleInfo),0,sizeof(STRU_MAC_ASSEMBLE_INFO));				
				}
				else
				{
				   // AOM_DebugInfo("sn no continue,presn=%d,cursn=%d,FI=%d,preFiEnd=%d\n",pstruMacRxEntity->struMacAssembleInfo.u16PreSN,struMacP2PDataPduHead.u8DataPacketSn,
				   //		struMacP2PDataPduHead.u8FI,pstruMacRxEntity->struMacAssembleInfo.u8PreFiEnd);
	                memset(&(pstruMacRxEntity->struMacAssembleInfo),0,sizeof(STRU_MAC_ASSEMBLE_INFO));
				}
			}
			else if (3 == struMacP2PDataPduHead.u8FI)
			{
	            if ((struMacP2PDataPduHead.u8DataPacketSn == (pstruMacRxEntity->struMacAssembleInfo.u16PreSN + 1)%C_MAC_DATA_PACKET_MAX_SN)
					&&(1 == pstruMacRxEntity->struMacAssembleInfo.u8PreFiEnd))
	            {
	                u16OffsetLen = pstruMacRxEntity->struMacAssembleInfo.u16DataLength;
	                memcpy(&pstruMacRxEntity->struMacAssembleInfo.au8SduData[u16OffsetLen],au8Data,struMacP2PDataPduHead.u16DataPacketLen);
					pstruMacRxEntity->struMacAssembleInfo.u16DataLength += struMacP2PDataPduHead.u16DataPacketLen;
					
				}
				else
				{
				    //AOM_DebugInfo("sn no continue,presn=%d,cursn=%d,FI=%d,preFiEnd=%d\n",pstruMacRxEntity->struMacAssembleInfo.u16PreSN,struMacP2PDataPduHead.u8DataPacketSn,
					//	struMacP2PDataPduHead.u8FI,pstruMacRxEntity->struMacAssembleInfo.u8PreFiEnd);				
	                memset(&(pstruMacRxEntity->struMacAssembleInfo),0,sizeof(STRU_MAC_ASSEMBLE_INFO));
				}

			}
			else
			{
	            //AOM_DebugInfo("FI ERR\n");
			}

			pstruMacRxEntity->u16VrUs = (struMacP2PDataPduHead.u8DataPacketSn+1)%C_MAC_DATA_PACKET_MAX_SN;

		}
	
    }  

	return C_SYS_OK;
}
/*******************************************************************************
* 函数名称: Mac_RxParseNetCtrPdu
*
* 功能说明: Mac解析网络控制帧
* 入参：PL上报的数据帧
* 出参：控制帧数据体
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230602    liujisheng      创建基础版本
*******************************************************************************/
s32 Mac_RxParseNetCtrPdu(STRU_PLMAC_DATA *pstruPlMacData)
{
    u16 u16StartBit = 0;
	u32 u32BitStringValue = 0;
	u16 u16OffsetLen = 0;
	u16 u16DataLen = 0;
	u8  u8SelfRecvWaveBeamNo = 0;
	s32 s32Ret = 0;	
	u16 u16BitStringValue = 0;
	u32 u32crc = 0;
	u32 u32CalCrc = 0;
	u16 u16SuperFrame = 0;
	u8  u8i = 0;
	u16 u16Sn = 0;
	u8 u8offset = 0;
	u16 u16Neigher_info = 0;
	STRU_MAC_NET_CTR_PDU_HEAD struMacNetCtrPduHead = {0};
	u8  *pu8Data = pstruPlMacData->au8Data;

	//AOM_DebugInfo("Mac_RxParseNetCtrPdu:supersfn=%d,sfn=%d,tsn=%d,microtsn=%d\n",pstruPlMacData->u16SuperSfn,pstruPlMacData->u16Sfn,pstruPlMacData->u16Tsn,pstruPlMacData->u16MicroTsn);
	struMacNetCtrPduHead.u8ProtocolType = pu8Data[0];
	if((struMacNetCtrPduHead.u8ProtocolType != 1) && (struMacNetCtrPduHead.u8ProtocolType != 2))
	{
		return 0;
	}
	if(systype != struMacNetCtrPduHead.u8ProtocolType)
	{
		//return 0;
	}
	struMacNetCtrPduHead.u8SrcId = pu8Data[5] & 0xF;
	if(struMacNetCtrPduHead.u8SrcId == my_node_id)
	{
		return 0;
	}
	if ((struMacNetCtrPduHead.u8SrcId==0)||(struMacNetCtrPduHead.u8SrcId>C_HL_MAX_NODE_NUM))
	{
        return 0;
	}



	//u16crc = ((u16)pu8Data[889]<<8)|pu8Data[888];
	//u16CalCrc = crc_ccitt(pu8Data,888);
	u32crc = ((u32)pu8Data[63]<<24)|((u32)pu8Data[62]<<16)|((u32)pu8Data[61]<<8)|pu8Data[60];
	u32CalCrc = PY_CRC_32_M(pu8Data,60);
	//XGpio_DiscreteWrite(&Gpio, 1, PS_BRAM_MASK);

	//XGpio_DiscreteWrite(&Gpio, 1, ~PS_BRAM_MASK);
	if (u32crc != u32CalCrc)
	{
		return 0;
	}

	struMacNetCtrPduHead.u8FrameType = pu8Data[1];
	u16BitStringValue = ((u16)pu8Data[2]<<8)|pu8Data[3];
	//struMacNetCtrPduHead.u32PduLen = SP_Ntohs(u16BitStringValue);
	struMacNetCtrPduHead.u32PduLen = u16BitStringValue;
	struMacNetCtrPduHead.u8PreHopId = pu8Data[4]>>4;
	struMacNetCtrPduHead.u8NextHopId = pu8Data[4]&0xF;
	struMacNetCtrPduHead.u8DestId = pu8Data[5]>>4;

	struMacNetCtrPduHead.u16PduSN = ((u16)pu8Data[6]<<8)|pu8Data[7];	
	struMacNetCtrPduHead.u16SendWaveBeamNo = pu8Data[8];
	struMacNetCtrPduHead.u16OppositeNodeOptimalTxWaveBeamNo = pu8Data[9];
	u16SuperFrame = ((u16)pu8Data[10]<<8)|pu8Data[11];


    u8offset = 28;
	for(u8i=1;u8i<9;u8i++)
	{
        u16Sn = ((u16)pu8Data[u8offset+u8i*4-4]<<8)|pu8Data[u8offset+u8i*4-3];
		if(u16Sn > g_struMacWaveBeamNeighberTable[u8i].u16Sn)
		{
		    u16Neigher_info = ((u16)pu8Data[u8offset+u8i*4-2]<<8)|pu8Data[u8offset+u8i*4-1];
            g_struMacWaveBeamNeighberTable[u8i].u16Sn = u16Sn;
			g_struMacWaveBeamNeighberTable[u8i].u8NeigerInfoTtl = C_NEIGER_INFO_TTL;
			g_struMacWaveBeamNeighberTable[u8i].au8NeigerConnectStatus[1]=u16Neigher_info>>14;
			g_struMacWaveBeamNeighberTable[u8i].au8NeigerConnectStatus[2]=(u16Neigher_info>>12)&0x03;
			g_struMacWaveBeamNeighberTable[u8i].au8NeigerConnectStatus[3]=(u16Neigher_info>>10)&0x03;
			g_struMacWaveBeamNeighberTable[u8i].au8NeigerConnectStatus[4]=(u16Neigher_info>>8)&0x03;
			g_struMacWaveBeamNeighberTable[u8i].au8NeigerConnectStatus[5]=(u16Neigher_info>>6)&0x03;
			g_struMacWaveBeamNeighberTable[u8i].au8NeigerConnectStatus[6]=(u16Neigher_info>>4)&0x03;
			g_struMacWaveBeamNeighberTable[u8i].au8NeigerConnectStatus[7]=(u16Neigher_info>>2)&0x03;
			g_struMacWaveBeamNeighberTable[u8i].au8NeigerConnectStatus[8]=(u16Neigher_info)&0x03;
		}
		else if(u16Sn==g_struMacWaveBeamNeighberTable[u8i].u16Sn)
		{
            //g_struMacWaveBeamNeighberTable[u8i].u8NeigerInfoTtl = C_NEIGER_INFO_TTL;
		}
		else
		{
            continue;
		}
	}
	
	if (ALLDATA_STATE == my_state_para.node_net_state)
	{
		if (g_struMacWaveBeamNeighberTable[struMacNetCtrPduHead.u8SrcId].u8LinkStatus == C_ENUM_DOUBLE_LINK_STATUS)
		{
			if ((ENUM_FRAME_FORMAT_TYPE_SWEEP == struMacNetCtrPduHead.u8FrameType)||(ENUM_FRAME_FORMAT_TYPE_SWEEP_FDBK == struMacNetCtrPduHead.u8FrameType))
			{
				return 0;
			}
		}
	}
    if(SCN_state == my_state_para.node_state)
	{
		if ((ENUM_FRAME_FORMAT_TYPE_TRACK == struMacNetCtrPduHead.u8FrameType)||(ENUM_FRAME_FORMAT_TYPE_TRACK_FDBK == struMacNetCtrPduHead.u8FrameType))
		{
			return 0;
		}
	}

	/*打桩发送波束号大于5，则不处理*/
    if ((ENUM_FRAME_FORMAT_TYPE_SWEEP == struMacNetCtrPduHead.u8FrameType)||(ENUM_FRAME_FORMAT_TYPE_TRACK == struMacNetCtrPduHead.u8FrameType))
    {
        if (struMacNetCtrPduHead.u16SendWaveBeamNo > 5)
        {
            //return C_SYS_OK;
		}
	}

    //HL_BitFlowBigConvertU32Byte(pu8Data, &u16StartBit,&u32BitStringValue, C_MAC_PDU_WAVEBEAM_NO_BIT);
	//struMacNetCtrPduHead.u16OppositeNodeOptimalTxWaveBeamNo = (u16)u32BitStringValue;
	

	//	struMacNetCtrPduHead.u8PreHopId,struMacNetCtrPduHead.u8NextHopId,struMacNetCtrPduHead.u8DestId,struMacNetCtrPduHead.u8SrcId,struMacNetCtrPduHead.u16SendWaveBeamNo,
	//	struMacNetCtrPduHead.u16OppositeNodeOptimalTxWaveBeamNo,struMacNetCtrPduHead.u16PduSN);

    if ((ENUM_FRAME_FORMAT_TYPE_SWEEP_FDBK == struMacNetCtrPduHead.u8FrameType)||(ENUM_FRAME_FORMAT_TYPE_TRACK_FDBK == struMacNetCtrPduHead.u8FrameType))
    {
        if (struMacNetCtrPduHead.u8DestId != my_node_id)
        {
            //AOM_DebugInfo("Mac_RxParseNetCtrPdu:fdbk destid no selfid,no pro!\n");
            return C_SYS_ERR;
		}
	}

	if ((ENUM_FRAME_FORMAT_TYPE_TRACK == struMacNetCtrPduHead.u8FrameType)||(ENUM_FRAME_FORMAT_TYPE_TRACK_FDBK == struMacNetCtrPduHead.u8FrameType))
	{
        if (FALSE == MacIfNeighberNodeOnline(struMacNetCtrPduHead.u8SrcId))
        {
            //AOM_DebugInfo("Mac_RxParseNetCtrPdu:node[%d] is not online,TRACK OR TRACKfdbk no pro!\n",struMacNetCtrPduHead.u8SrcId);
            return C_SYS_ERR;      
		}
	}
	if (struMacNetCtrPduHead.u8FrameType==9)
	{
        pstruPlMacData->u8FrameFlag = ENUM_SLOT_FLAG_7;
		g_u32SweepNum++;
	}
	else if (struMacNetCtrPduHead.u8FrameType==10)
	{
        pstruPlMacData->u8FrameFlag = ENUM_SLOT_FLAG_9;
		g_u32SweepFdbkNum++;
	}
	else if (struMacNetCtrPduHead.u8FrameType==11)
	{
        pstruPlMacData->u8FrameFlag = ENUM_SLOT_FLAG_2;
		g_u32TrackNum++;
		g_struMacWaveBeamNeighberTable[struMacNetCtrPduHead.u8SrcId].u8NodeNetState = pu8Data[10];
	}	
	else if (struMacNetCtrPduHead.u8FrameType==12)
	{
        pstruPlMacData->u8FrameFlag = ENUM_SLOT_FLAG_0;
		g_u32TrackFdbkNum++;
	}	
	u8SelfRecvWaveBeamNo = Mac_ReturnWaveBeamNo(struMacNetCtrPduHead.u8SrcId,pstruPlMacData->u8SlotState,pstruPlMacData->u8FrameFlag,pstruPlMacData->u16SuperSfn,pstruPlMacData->u16Sfn,pstruPlMacData->u16Tsn,pstruPlMacData->u16MicroTsn);
    //AOM_DebugInfo("Mac_ReturnWaveBeamNo:u8SelfRecvWaveBeamNo=%d\n",u8SelfRecvWaveBeamNo);
	if ((u8SelfRecvWaveBeamNo == 255)&&((struMacNetCtrPduHead.u8FrameType==9) || (struMacNetCtrPduHead.u8FrameType==11)))
	{
		g_u32NoFindFrameflagNum++;
		return C_SYS_ERR;

	}
	s32Ret = Mac_Rx_WaveBeam_Manage(pstruPlMacData,struMacNetCtrPduHead.u8SrcId,struMacNetCtrPduHead.u8DestId,struMacNetCtrPduHead.u8FrameType,pstruPlMacData->s16RfRscp,struMacNetCtrPduHead.u16SendWaveBeamNo,struMacNetCtrPduHead.u16OppositeNodeOptimalTxWaveBeamNo,u8SelfRecvWaveBeamNo);
    if (C_SYS_OK != s32Ret)
    {
        return C_SYS_ERR;
	}
    /*将控制帧数据体内容发给网络层解析*/
    u16OffsetLen = C_HL_NET_CTR_PDU_VALID_HEAD_LEN;/*网络控制帧有效的数据长度*/
	u16DataLen = C_HL_NET_CTR_PDU_DATA_LEN;        /*网络控制帧数据体的长度*/
	Mac_TxDataToWnl(struMacNetCtrPduHead.u8FrameType,struMacNetCtrPduHead.u8SrcId,struMacNetCtrPduHead.u8DestId,struMacNetCtrPduHead.u8SrcId,struMacNetCtrPduHead.u8DestId,&pu8Data[u16OffsetLen],u16DataLen,pstruPlMacData->u16Tsn);
		
	return C_SYS_OK;
}
/*******************************************************************************
* 函数名称: Mac_TxDataToWnl
*
* 功能说明: Mac把网络控制帧数据体和数据帧数据包发给无线网络层，网络控制帧发给控制面，数据包发给用户名
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230605    liujisheng      创建基础版本
*******************************************************************************/

void Mac_TxDataToWnl(u8 u8FrameType,u8 u8SrcId,u8 u8DstId,u8 u8PreHopId,u8 u8NextHopId,u8 *pu8Data,u16 u16DataLen,u16 u16AirTsn)
{
#if 0
    STRU_MACWNU_DATA_IND struMacWnuDataInd = {0};
    
	u16 u16SuperSfn = 0;
	u16 u16Sfn = 0;
	u16 u16Tsn = 0;
	u16 u16MicroTsn = 0;
	u16 u16MsgLen = 0;

	if (NULL == pu8Data)
	{
	    AOM_DebugInfo("Mac_TxDataToWnl:point is null!\n");
        return;
	}

	SP_GetSfnTsn(&u16SuperSfn,&u16Sfn,&u16Tsn,&u16MicroTsn);

	struMacWnuDataInd.struMsgHeader.u16SuperFrameNum = u16SuperSfn;
	struMacWnuDataInd.struMsgHeader.u16FrameNum = u16Sfn;
	struMacWnuDataInd.struMsgHeader.u16TimeSlotNum = u16Tsn;
	struMacWnuDataInd.struMsgHeader.u16MicroSlotNum = u16MicroTsn;

	struMacWnuDataInd.u16DstId = u8DstId;
	struMacWnuDataInd.u16SourceId = u8SrcId;
	struMacWnuDataInd.u16PreHopId = u8PreHopId;
	struMacWnuDataInd.u16NextHopId = u8NextHopId;
	struMacWnuDataInd.u16DataLength = u16DataLen;
	struMacWnuDataInd.u16Tsn = u16AirTsn;
	if ((0 == u16DataLen)||(C_HL_MAC_MAX_PDU_LEN < u16DataLen))
	{
	    AOM_DebugInfo("Mac_TxDataToWnl:u16DataLen[%d] err!\n",u16DataLen);
        return;
	}

    memcpy(struMacWnuDataInd.au8ServiceData,pu8Data,u16DataLen);
    if ((ENUM_FRAME_FORMAT_TYPE_SWEEP <= u8FrameType)&&(u8FrameType <= ENUM_FRAME_FORMAT_TYPE_TRACK_FDBK))
    {
        struMacWnuDataInd.struMsgHeader.u16MsgType = O_MACWNC_DATA_IND;
		struMacWnuDataInd.struMsgHeader.u16MsgLength = sizeof(struMacWnuDataInd)-C_HL_MAC_MAX_PDU_LEN-sizeof(STRU_MSG_HEADER)+struMacWnuDataInd.u16DataLength;
		u16MsgLen = struMacWnuDataInd.struMsgHeader.u16MsgLength + sizeof(STRU_MSG_HEADER);
		/*
		if (C_SYS_ERR == semTake(g_semSpTxMux, WAIT_FOREVER))
		{
		    AOM_DebugInfo("Mac_TxDataToWnl:semTake err!\n");
		    return C_SYS_ERR;
		}*/
        if (C_SYS_ERR == SP_Tx(C_MODULE_ID_MAC_RECV,C_MODULE_ID_WNL_WNC, O_MACWNC_DATA_IND, &struMacWnuDataInd, u16MsgLen,0))
        {
            AOM_DebugInfo("Mac_TxDataToWnl:SP_Tx[wnc] fail!\n");
            //return;
		}
		//semGive(g_semSpTxMux);
	}
	else if ((ENUM_FRAME_FORMAT_TYPE_DATA <= u8FrameType)&&(u8FrameType <= ENUM_FRAME_FORMAT_TYPE_DATA_FDBK))
	{
        struMacWnuDataInd.struMsgHeader.u16MsgType = O_MACWNU_DATA_IND;
		struMacWnuDataInd.struMsgHeader.u16MsgLength = sizeof(struMacWnuDataInd)-C_HL_MAC_MAX_PDU_LEN-sizeof(STRU_MSG_HEADER)+struMacWnuDataInd.u16DataLength;
		u16MsgLen = struMacWnuDataInd.struMsgHeader.u16MsgLength + sizeof(STRU_MSG_HEADER);	
		/*
		if (C_SYS_ERR == semTake(g_semSpTxMux, WAIT_FOREVER))
		{
		    AOM_DebugInfo("Mac_TxDataToWnl:semTake err!\n");
		    return C_SYS_ERR;
		}
		*/
        if (C_SYS_ERR == SP_Tx(C_MODULE_ID_MAC_RECV,C_MODULE_ID_WNL_WNU, O_MACWNU_DATA_IND, &struMacWnuDataInd, u16MsgLen,0))
        {
            AOM_DebugInfo("Mac_TxDataToWnl:SP_Tx[wnu] fail!\n");
            //return;
		}
		//semGive(g_semSpTxMux);

	}
#endif
	return;
}



/*******************************************************************************
* 函数名称: MAC_SetEntityID
*
* 功能说明: 通过u16Sfn和u16Tsn获取KEY
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* enumPchType      ENUM_HL_PCH_TYPE      输入         xxxxx
* enumHlServiceDirection    ENUM_HL_SERVICE_DIRECTION
* u16SrcId          u16
* u16DstId           u16
* u8RbId               u8
* u8SubNetFlag      u8
* u16PttGroupId    u16
*
* 函数返回: u32
* 说    明: 
*******************************************************************************/
u32 MAC_SetEntityID(ENUM_HL_SERVICE_DIRECTION enumHlServiceDirection, u16 u16SrcId, u16 u16DstId)
{
    u32 u32Key = U32_INVALID;
    u8 u8TransferEntityType = U8_INVALID;
    u8 u8LastByte = 0;

    /*入参检查*/
    if (enumHlServiceDirection >= ENUM_SERVICE_DIRECTION_INVALID)
    {
        return u32Key;
    }

    u8TransferEntityType = (u8)enumHlServiceDirection;
	
    if (U8_INVALID == u8TransferEntityType)
    {
        return u32Key;
    }

    u8LastByte = u8TransferEntityType;

    u32Key = ((u32)u16SrcId<<24) + ((u32)u16DstId<<8) + ((u8)u8LastByte);
    
    return u32Key;
}

