/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: mac_com.c
*
* 功能说明: (源文件的描述)
*
* 修改历史:
* 编号    日期          修改人              内容描述
* 001   20230601    liujisheng      创建基础版本
*******************************************************************************/
#include "mac_com.h"
#include "wnc_rrm.h"
#include "wnu.h"

#define _FILE_        ("mac_com.c")

/**********************************全局变量定义******************************************/
STRU_MAC_TS_TABLE g_struMacSlotTable = {0};

u8 g_au8BertestData[C_MAC_BER_TEST_DATA_LEN] = {0};
u8 g_u8TestFlag = 0;

u32 g_u32MacTsInfoMallocFailed = 0;
u8 g_u8slotdelay1 = 0;
u16 g_u16MallocResSlot = 0;
u16 g_u16MallocNum = 0;
u16 g_u16PttArriveSlot = 0;
u8 g_u8PttMallocSuccess = 0;
u8 g_u8PttMallocSuccessPre = 0;
u32 g_u32SlotErr = 0;
u32 g_u32TxSpeedlevel = 0;
u32 g_u32RxSpeedlevel = 0;

extern u32 g_u32enterWnu;
extern u8 g_u8WnuDataInd;
extern u8 g_u8WnuDataIndPre;
extern u8 g_u8slotdelay;
extern u8 g_u8DataSndFlag;
extern u8 g_u8PttSndFlag;
extern u8 g_u8PttSndFlagPre;
/********************函数定义**********************/
void MacInitBertestData()
{
    u16 u16i = 0;


	for (u16i = 0;u16i < C_MAC_BER_TEST_DATA_LEN;u16i++)
	{
        g_au8BertestData[u16i] = 0x1b;
	}


	return;

}
void MacInitSlotTable()
{
    u16 u16i = 0;

    g_struMacSlotTable.u16MaxSlotNum = C_MAC_MAX_SLOT_NUM;
	g_struMacSlotTable.pstruMacTsInfo = (STRU_MAC_TS_INFO *)malloc(C_MAC_MAX_SLOT_NUM*sizeof(STRU_MAC_TS_INFO));
    if (NULL == g_struMacSlotTable.pstruMacTsInfo)
    {
        printf("MacInitSlotTable:malloc fail!\n");
		g_u32MacTsInfoMallocFailed++;
		return;
	}
	for (u16i = 0;u16i < g_struMacSlotTable.u16MaxSlotNum;u16i++)
	{
        g_struMacSlotTable.pstruMacTsInfo[u16i].u8PttFlag = 0;
		g_struMacSlotTable.pstruMacTsInfo[u16i].u8PttIndex = 0;
		g_struMacSlotTable.pstruMacTsInfo[u16i].u16Corres_NodeId = 0;
		g_struMacSlotTable.pstruMacTsInfo[u16i].u8ServiceDirection = 0;
	    g_struMacSlotTable.pstruMacTsInfo[u16i].u8FreqUse = 1;
		g_struMacSlotTable.pstruMacTsInfo[u16i].u8jilianflag = 1;
		g_struMacSlotTable.pstruMacTsInfo[u16i].u8OccupyId = 0xFF;
	}


	return;

}

void MacInitGlobalPara()
{
//    u8 u8i = 0;
//	u8 u8EntityIndex = 0;

    /*初始化时隙表*/
	MacInitSlotTable();

	//MacInitBertestData();

	RLC_InitConfig();

    /*打桩设置时隙表*/
	//MacSetSlotTable();
	Wnu_Init();

	srand(time(0));
	return;

}



/*******************************************************************************
* 函数名称: Mac_SlotManage_GetSlotInfo
*
* 功能说明:
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/
STRU_MAC_TS_INFO *Mac_SlotManage_GetSlotInfo(u16 u16Tsn)
{
    STRU_MAC_TS_INFO *pstruMacTsInfo = NULL;

    if (u16Tsn >= C_MAC_MAX_SLOT_NUM)
    {
        AOM_DebugInfo("u16Tsn calc err!u16Tsn=%d\n",u16Tsn);
		g_u32SlotErr++;
		return NULL;
	}

    pstruMacTsInfo = &g_struMacSlotTable.pstruMacTsInfo[u16Tsn];
	return pstruMacTsInfo;

}
unsigned int g_uw_speed_level = RATE_1_5M;
void Mac_UpdateTsInfoBaseOnResTable(u16 u16Tsn)
{
	u8 u8Loop = 0;
	u8 u8Loop_1 = 0;
	u16 u16Tsoffset = 0;
	u8 u8selfflag = 0;
	u16 u16TsnMod = 0;
	u8 u8PttIndex = 0;
	STRU_MAC_TS_INFO *pstruMacTsInfo = NULL;
	STRU_RRM_DPCH_INFO *pstruRrmDpchInfo = NULL;
	
	g_u8SpeedLevel = g_uw_speed_level;
    #if 0
    g_u8SpeedLevel = RATE_2M;
    if (0 != g_u32enterWnu)
    {
        g_u32enterWnu--;
	}
	if (0 != g_WNU_SDU_List.u16MaxBuffNum)
	{
        g_u32enterWnu = 200;
	}
    if (0 != g_u8slotdelay)
    {
         g_u8slotdelay--;
    }
    if (0 != g_u8slotdelay1)
    {
        g_u8slotdelay1--;
	}
	if (0 == g_u8WnuDataInd)
	{
            u8selfflag = 0;  //自己收,固定时隙才更新时隙表
	}
	else if ((0 == g_u32enterWnu)&&(1 == g_u8WnuDataInd))
	{
            u8selfflag = 2;  //自己收
            g_u8WnuDataInd = 0;
	    g_u8WnuDataIndPre = 0;
		g_u8PttSndFlag = 0;
		g_u8DataSndFlag = 0;
	}
	else if ((0 == g_u8WnuDataIndPre)&&(1 == g_u8WnuDataInd))
	{
	    g_u16MallocResSlot = u16Tsn;
	    u16TsnMod = (u16Tsn+6)%50;
	    if ((u16TsnMod >= 20) &&(u16TsnMod <= 32)&&(1 == g_u8PttSndFlag))
	    {
            g_u8slotdelay1 = 28;
		}
	    if (g_u8slotdelay <= 2)
	    {
                u8selfflag = 1;  //自己fa
                g_u8WnuDataIndPre = g_u8WnuDataInd;
                g_u16MallocNum++;
	    }
	    else
	    {
                return;
	    }
	}
	else if ((1 == g_u8WnuDataIndPre)&&(1 == g_u8WnuDataInd))
	{
            return;
	}
	//if (18 == u16Tsn)
	{
        for (u8Loop = 0;u8Loop < g_struRrmDpchList.u16ResNum;u8Loop++)
        {
            pstruRrmDpchInfo = &g_struRrmDpchList.astruDpchInfo[u8Loop];
            //if ((6 == u8Loop)||(7 == u8Loop)||(14 == u8Loop)||(15 == u8Loop)
			//	||(22 == u8Loop)||(23 == u8Loop)||(30 == u8Loop))
            if (((3 <= u8Loop)&&(7 >= u8Loop))||((11 <= u8Loop)&&(15 >= u8Loop))
				||((19 <= u8Loop)&&(23 >= u8Loop))||((27 <= u8Loop)&&(30 >= u8Loop)))
            {
                pstruRrmDpchInfo->struResUserInfo.u8PchType = ENUM_PCH_TYPE_DPCH;
                //continue;
			}
			else
			{
                //pstruRrmDpchInfo->struResUserInfo.u8PchType = ENUM_PCH_TYPE_PTTDPCH;
                pstruRrmDpchInfo->struResUserInfo.u8PchType = ENUM_PCH_TYPE_DPCH;
			}			
            if (0 == u8selfflag)
            {
                if (16 != u16Tsn)
                {
                    return;
		        }
                pstruRrmDpchInfo->enumSlotState = ENUM_SLOT_STATE_BUSY;
				pstruRrmDpchInfo->struResUserInfo.u8IsDelay = 0;
				pstruRrmDpchInfo->u16OccupyNodeId = C_HL_NODE_ID_MAX;
				pstruRrmDpchInfo->struResUserInfo.u16SrcId = C_HL_NODE_ID_MAX;
				pstruRrmDpchInfo->struResUserInfo.u16DstId = g_u8MyNodeId;
				pstruRrmDpchInfo->struResUserInfo.u8SpeedLevel = g_u8SpeedLevel;
            }

            else if (2 == u8selfflag)
            {

                pstruRrmDpchInfo->enumSlotState = ENUM_SLOT_STATE_BUSY;
				pstruRrmDpchInfo->struResUserInfo.u8IsDelay = 0;
				pstruRrmDpchInfo->u16OccupyNodeId = C_HL_NODE_ID_MAX;
				pstruRrmDpchInfo->struResUserInfo.u16SrcId = C_HL_NODE_ID_MAX;
				pstruRrmDpchInfo->struResUserInfo.u16DstId = C_HL_ALL_BRDCST_ADDR;
				pstruRrmDpchInfo->struResUserInfo.u8SpeedLevel = g_u8SpeedLevel;
			}
			else if (1 == u8selfflag)
            {

                pstruRrmDpchInfo->enumSlotState = ENUM_SLOT_STATE_BUSY;
				pstruRrmDpchInfo->struResUserInfo.u8IsDelay = 0;
				pstruRrmDpchInfo->u16OccupyNodeId = g_u8MyNodeId;
				pstruRrmDpchInfo->struResUserInfo.u16SrcId = g_u8MyNodeId;
				if (ENUM_PCH_TYPE_DPCH == pstruRrmDpchInfo->struResUserInfo.u8PchType)
				{
                    //pstruRrmDpchInfo->struResUserInfo.u16DstId = C_HL_NODE_ID_MAX; 
					pstruRrmDpchInfo->struResUserInfo.u16DstId = C_HL_ALL_BRDCST_ADDR;
				}
				else
				{
				    pstruRrmDpchInfo->struResUserInfo.u16DstId = C_HL_ALL_BRDCST_ADDR;
				}
				pstruRrmDpchInfo->struResUserInfo.u8SpeedLevel = g_u8SpeedLevel;
				
			}
			/*test end 20260122*/
            u16Tsoffset = pstruRrmDpchInfo->u16TsOffset;
            for (u8Loop_1 = 0;u8Loop_1 < pstruRrmDpchInfo->u8jilian_slotnum;u8Loop_1++)
            {
                pstruMacTsInfo = Mac_SlotManage_GetSlotInfo(u16Tsoffset+u8Loop_1);
				if (NULL == pstruMacTsInfo)
				{
                    return;
				}
				if ((ENUM_SLOT_STATE_IDLE == pstruRrmDpchInfo->enumSlotState)
					||((ENUM_SLOT_STATE_BUSY == pstruRrmDpchInfo->enumSlotState)
					&&(1 == pstruRrmDpchInfo->struResUserInfo.u8IsDelay)))
				{
                    pstruMacTsInfo->u8ServiceDirection = 0;
					pstruMacTsInfo->u16Corres_NodeId = ENUM_SLOT_STATE_INVALID;

				}
				else if ((ENUM_SLOT_STATE_BUSY == pstruRrmDpchInfo->enumSlotState)
					&&(0 == pstruRrmDpchInfo->struResUserInfo.u8IsDelay))
				{
				    if (ENUM_PCH_TYPE_DPCH == pstruRrmDpchInfo->struResUserInfo.u8PchType)
				    {
                        pstruMacTsInfo->u8PttFlag = 0;
					}
					else
					{
					    if (RATE_2M==pstruRrmDpchInfo->struResUserInfo.u8SpeedLevel)
					    {
	                        u8PttIndex %= 12;
							if (u8PttIndex == 11)
							{
							    u8PttIndex++;
	                            continue;
							}
						}
						else if (RATE_5M==pstruRrmDpchInfo->struResUserInfo.u8SpeedLevel)
						{
	                        u8PttIndex %= 8;
							if ((u8PttIndex == 5) ||(u8PttIndex == 6)||(u8PttIndex == 7))
							{
							    u8PttIndex++;
	                            continue;
							}
						}
						pstruMacTsInfo->u8PttFlag = 1;
						pstruMacTsInfo->u8PttIndex = u8PttIndex;
						u8PttIndex++;
					}
					if (g_u8MyNodeId == pstruRrmDpchInfo->u16OccupyNodeId)
					{
					    pstruMacTsInfo->u8ServiceDirection = 1;
						pstruMacTsInfo->u16Corres_NodeId = pstruRrmDpchInfo->struResUserInfo.u16DstId;
					}
					else if ((g_u8MyNodeId == pstruRrmDpchInfo->struResUserInfo.u16DstId)
						||(C_HL_ALL_BRDCST_ADDR == pstruRrmDpchInfo->struResUserInfo.u16DstId))
					{
	                    pstruMacTsInfo->u8ServiceDirection = 2;
						pstruMacTsInfo->u16Corres_NodeId = pstruRrmDpchInfo->struResUserInfo.u16SrcId;
					}
					else
					{
	                    pstruMacTsInfo->u8ServiceDirection = 0;
						pstruMacTsInfo->u16Corres_NodeId = ENUM_SLOT_STATE_INVALID;
					}
					pstruMacTsInfo->u8jilianflag = 1;
					pstruMacTsInfo->u8Speedlevel = pstruRrmDpchInfo->struResUserInfo.u8SpeedLevel;

				}
				else if (ENUM_SLOT_STATE_WAITING_DEL == pstruRrmDpchInfo->enumSlotState)
				{
				    /*待删除时如果是自己发送，则不要发送；如果是自己接收，则可以先配置接收*/
					if (g_u8MyNodeId == pstruRrmDpchInfo->u16OccupyNodeId)
					{
					    pstruMacTsInfo->u8ServiceDirection = 0;
						pstruMacTsInfo->u16Corres_NodeId = ENUM_SLOT_STATE_INVALID;
					}
					else if (g_u8MyNodeId == pstruRrmDpchInfo->struResUserInfo.u16DstId)
					{
	                    pstruMacTsInfo->u8ServiceDirection = 2;
						pstruMacTsInfo->u16Corres_NodeId = pstruRrmDpchInfo->struResUserInfo.u16SrcId;
					}
					else
					{
	                    pstruMacTsInfo->u8ServiceDirection = 0;
						pstruMacTsInfo->u16Corres_NodeId = ENUM_SLOT_STATE_INVALID;
					}
					pstruMacTsInfo->u8jilianflag = 1;
					pstruMacTsInfo->u8Speedlevel = pstruRrmDpchInfo->struResUserInfo.u8SpeedLevel;

				}
			}

		}
	}
	#endif
    if (0 != g_u32enterWnu)
    {
        g_u32enterWnu--;
	}
	if ((0 == g_u32enterWnu)&&(1 == g_u8PttSndFlag))
	{
        g_u8PttSndFlag = 0;
	    g_u8PttSndFlagPre = 0;
	}

    if (0 != g_u8slotdelay1)
    {
        g_u8slotdelay1--;
	}	

	if (12 == u16Tsn)
	{
        for (u8Loop = 0;u8Loop < g_struRrmDpchList.u16ResNum;u8Loop++)
        {
            pstruRrmDpchInfo = &g_struRrmDpchList.astruDpchInfo[u8Loop];
            u16Tsoffset = pstruRrmDpchInfo->u16TsOffset;
            for (u8Loop_1 = 0;u8Loop_1 < pstruRrmDpchInfo->u8jilian_slotnum;u8Loop_1++)
            {         
                pstruMacTsInfo = Mac_SlotManage_GetSlotInfo(u16Tsoffset+u8Loop_1);
				if (NULL == pstruMacTsInfo)
				{
                    return;
				}
				if ((ENUM_SLOT_STATE_IDLE == pstruRrmDpchInfo->enumSlotState)
					||((ENUM_SLOT_STATE_BUSY == pstruRrmDpchInfo->enumSlotState)
					&&(1 == pstruRrmDpchInfo->struResUserInfo.u8IsDelay)))
				{
                    pstruMacTsInfo->u8ServiceDirection = 0;
					pstruMacTsInfo->u16Corres_NodeId = U16_INVALID;
                    pstruMacTsInfo->u8PttFlag = 0;
                    pstruMacTsInfo->u8OccupyId = U8_INVALID;
					/*簇首节点PTT资源删除时将标志位都置为0*/
					if ((ENUM_SLOT_STATE_IDLE == pstruRrmDpchInfo->enumSlotState)&&(ENUM_PCH_TYPE_PTTDPCH == pstruRrmDpchInfo->struResUserInfo.u8PchType))
					{
						g_u8PttMallocSuccess = 0;
						g_u8PttMallocSuccessPre = 0;
						pstruRrmDpchInfo->struResUserInfo.u8PchType = U8_INVALID;
					}                    
				}
				else if ((ENUM_SLOT_STATE_BUSY == pstruRrmDpchInfo->enumSlotState)
					&&(0 == pstruRrmDpchInfo->struResUserInfo.u8IsDelay))
				{
				    if (ENUM_PCH_TYPE_DPCH == pstruRrmDpchInfo->struResUserInfo.u8PchType)
				    {
                        pstruMacTsInfo->u8PttFlag = 0;
					}
					else
					{
					    if (RATE_1_5M==pstruRrmDpchInfo->struResUserInfo.u8SpeedLevel)
					    {
	                        u8PttIndex %= 12;
							if (u8PttIndex == 11)
							{
							    u8PttIndex++;
								pstruMacTsInfo->u8ServiceDirection = 0;
	                            continue;
							}
						}
						else if (RATE_4_5M==pstruRrmDpchInfo->struResUserInfo.u8SpeedLevel)
						{
	                        u8PttIndex %= 6;
							if ((u8PttIndex == 5))
							{
							    u8PttIndex++;
								pstruMacTsInfo->u8ServiceDirection = 0;
	                            continue;
							}
						}
						pstruMacTsInfo->u8PttFlag = 1;
						pstruMacTsInfo->u8PttIndex = u8PttIndex;
						u8PttIndex++;
					}					
					if (g_u8MyNodeId == pstruRrmDpchInfo->u16OccupyNodeId)
					{
					    pstruMacTsInfo->u8ServiceDirection = 1;
						pstruMacTsInfo->u16Corres_NodeId = pstruRrmDpchInfo->struResUserInfo.u16DstId;
						g_u32TxSpeedlevel = pstruRrmDpchInfo->struResUserInfo.u8SpeedLevel;
						//g_u8PttSndFlagPre = g_u8PttSndFlag;
						if (ENUM_PCH_TYPE_PTTDPCH == pstruRrmDpchInfo->struResUserInfo.u8PchType)
						{
                            g_u8PttMallocSuccess = 1;
                            g_u8PttSndFlagPre = g_u8PttSndFlag;
						}
					}
					else if ((g_u8MyNodeId == pstruRrmDpchInfo->struResUserInfo.u16DstId)
						||(C_HL_ALL_BRDCST_ADDR == pstruRrmDpchInfo->struResUserInfo.u16DstId))
					{
	                    pstruMacTsInfo->u8ServiceDirection = 2;
						pstruMacTsInfo->u16Corres_NodeId = pstruRrmDpchInfo->struResUserInfo.u16SrcId;
						g_u32RxSpeedlevel = pstruRrmDpchInfo->struResUserInfo.u8SpeedLevel;
					}
					else
					{
	                    pstruMacTsInfo->u8ServiceDirection = 0;
						pstruMacTsInfo->u16Corres_NodeId = U16_INVALID;
					}
					pstruMacTsInfo->u8jilianflag = 1;
					pstruMacTsInfo->u8Speedlevel = pstruRrmDpchInfo->struResUserInfo.u8SpeedLevel;
					pstruMacTsInfo->u8OccupyId = pstruRrmDpchInfo->struResUserInfo.u16SrcId;
				
				}
				else if (ENUM_SLOT_STATE_WAITING_DEL == pstruRrmDpchInfo->enumSlotState)
				{
				    /*待删除时如果是自己发送，则不要发送；如果是自己接收，则可以先配置接收*/
					if (g_u8MyNodeId == pstruRrmDpchInfo->u16OccupyNodeId)
					{
					    pstruMacTsInfo->u8ServiceDirection = 0;
						pstruMacTsInfo->u16Corres_NodeId = U16_INVALID;
						pstruMacTsInfo->u8OccupyId = U8_INVALID;
						/*PTT资源删除时将标志位都置为0*/
						if (ENUM_PCH_TYPE_PTTDPCH == pstruRrmDpchInfo->struResUserInfo.u8PchType)
						{
							g_u8PttMallocSuccess = 0;
							g_u8PttMallocSuccessPre = 0;

						}
					}
					else if ((g_u8MyNodeId == pstruRrmDpchInfo->struResUserInfo.u16DstId)
						||(C_HL_ALL_BRDCST_ADDR == pstruRrmDpchInfo->struResUserInfo.u16DstId))
					{
	                    pstruMacTsInfo->u8ServiceDirection = 2;
						pstruMacTsInfo->u16Corres_NodeId = pstruRrmDpchInfo->struResUserInfo.u16SrcId;
						pstruMacTsInfo->u8OccupyId = pstruRrmDpchInfo->struResUserInfo.u16SrcId;
					}
					else
					{
	                    pstruMacTsInfo->u8ServiceDirection = 0;
						pstruMacTsInfo->u16Corres_NodeId = U16_INVALID;
						pstruMacTsInfo->u8OccupyId = U8_INVALID;
					}
					pstruMacTsInfo->u8jilianflag = 1;
					pstruMacTsInfo->u8Speedlevel = pstruRrmDpchInfo->struResUserInfo.u8SpeedLevel;
                    pstruMacTsInfo->u8PttFlag = 0;
				}
			}
            
		}

		if ((0 == g_u8PttMallocSuccessPre)&&(1 == g_u8PttMallocSuccess))
		{
			u16TsnMod = (g_u16PttArriveSlot+3)%50;
			if ((u16TsnMod >= 20) &&(u16TsnMod <= 30))
			{
				g_u8slotdelay1 = 28;
			}
			g_u8PttMallocSuccessPre = g_u8PttMallocSuccess;
		}
        #if 0
        for(u8Loop_1=0; u8Loop_1<200; u8Loop_1++)
        {
            pstruMacTsInfo = Mac_SlotManage_GetSlotInfo(u8Loop_1);
			    AOM_DebugInfo("MAC_TableInfo:u8Loop:%d, PttFlag:%d,PttIndex:%d,TxRx:%d,Dstid:%d,tfi:%d,subnet:%d\n"\
					 ,u8Loop_1, pstruMacTsInfo->u8PttFlag, pstruMacTsInfo->u8PttIndex,pstruMacTsInfo->u8ServiceDirection,pstruMacTsInfo->u16Corres_NodeId,
					 pstruMacTsInfo->u8Speedlevel,pstruMacTsInfo->u8FreqUse);		 


        } 
		#endif 		
	}	
	return;
}
