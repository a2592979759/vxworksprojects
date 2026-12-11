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
#include <main.h>
#include "commen.h"
#define _FILE_        ("mac_com.c")
//STRUCT_MAC_WAVE_BEAM_NEIGHBER_TABLE g_struMacWaveBeamNeighberTable[C_HL_MAX_NODE_NUM+1]={0};
extern node_state_para my_state_para;
/**********************************全局变量定义******************************************/
STRU_MAC_TS_TABLE g_struMacSlotTable = {0};

STRU_MAC_TX_ENTITY g_astruMacTxEntity[C_MAC_MAX_ENTITY_NUM] ={0};
u8 g_u8UpdateSnFlag = 0;
u8 g_u8IndoorMode = 1;//室内测试为1，室外测试为0，默认室外测试模式
u8 u8_cnt = 0;
u8 g_au8NodeOnline[C_HL_MAX_NODE_NUM+1]={0};


/*在入网状态下在自己的扫描帧0-56帧发送的波束编号*/
u8 g_aau8MacScnSendSweepWaveBeamNo[C_TSN_MAX_NUM][C_MICRO_TSN_MAX_NUM] = {{1,2,3,4,5,6,7,8},
																		  {9,10,11,12,13,14,15,16},
																		  {17,18,19,20,21,22,23,24},
																		  {25,26,27,28,29,30,31,32},
																		  {33,34,35,36,37,38,39,40},
																		  {41,42,43,44,45,46,47,48},
									                                      {49,50,51,52,53,54,55,56},
									                                      {57,58,59,60,61,62,63,1}
																		 };
///*在入网状态下在自己的扫描反馈帧57-59帧接收其他节点反馈使用的波束编号*/
//u8 g_aau8MacScnRecvSweepFdbkWaveBeamNo[C_TSN_MAX_NUM][C_MICRO_TSN_MAX_NUM] = {{1,2,3,4,5,6,7,8},
//																		  {9,10,11,12,13,14,15,16},
//																		  {17,18,19,20,21,22,23,24},
//																		  {25,26,27,28,29,30,31,32},
//																		  {33,34,35,36,37,38,39,40},
//																		  {41,42,43,44,45,46,47,48},
//									                                      {49,50,51,52,53,54,55,56},
//									                                      {57,1,2,3,4,5,6,7}
//																		 };
/*在入网状态下在自己的扫描反馈帧57-59帧接收其他节点反馈使用的波束编号*/
u8 g_aau8MacScnRecvSweepFdbkWaveBeamNo[C_TSN_MAX_NUM][C_MICRO_TSN_MAX_NUM] = {{1,2,3,4,5,6,7,8},
																		  {9,10,11,12,13,14,15,16},
																		  {17,18,19,1,2,3,4,5},
																		  {6,7,8,9,10,11,12,13},
																		  {14,15,16,17,18,19,1,2},
																		  {3,4,5,6,7,8,9,10},
									                                      {11,12,13,14,15,16,17,18},
									                                      {19,1,2,3,4,5,6,7}
																		 };

/*在数传状态下在自己的跟踪帧56-58帧发送的波束编号*/
u8 g_aau8MacNetSendTrackWaveBeamNo[C_TSN_MAX_NUM][C_MICRO_TSN_MAX_NUM] = {{1,2,3,4,5,6,7,8},
																		{9,10,11,12,13,14,15,16},
																		{17,18,19,20,21,1,2,3},
																		{4,5,6,7,8,9,10,11},
																		{12,13,14,15,16,17,18,19},
																		{20,21,1,2,3,4,5,6},
																		{7,8,9,10,11,12,13,14},
																		{15,16,17,18,19,20,21,1}
																	   };
																		


/********************函数定义**********************/
void MacInitSlotTable()
{
    u16 u16i = 0;

    g_struMacSlotTable.u16MaxSlotNum = C_MAC_MAX_SLOT_NUM;
	if(NULL == g_struMacSlotTable.pstruMacTsInfo)
	{
		g_struMacSlotTable.pstruMacTsInfo = (STRU_MAC_TS_INFO *)malloc(C_MAC_MAX_SLOT_NUM*sizeof(STRU_MAC_TS_INFO));
	    if (NULL == g_struMacSlotTable.pstruMacTsInfo)
	    {
//	        printf("MacInitSlotTable:malloc fail!\n");
			return;
		}
	}
	for (u16i = 0;u16i < g_struMacSlotTable.u16MaxSlotNum;u16i++)
	{
        g_struMacSlotTable.pstruMacTsInfo[u16i].u8SlotState = ENUM_SLOT_STATE_INVALID;
		g_struMacSlotTable.pstruMacTsInfo[u16i].u8FrameFlag = ENUM_SLOT_FLAG_INVALID;
		g_struMacSlotTable.pstruMacTsInfo[u16i].u16Corres_NodeId = 0;
	
	}

	
	return;

}
void MacSetSlotTable()
{
    #if 0
	for (u16loop = 0;u16loop < g_struMacSlotTable.u16MaxSlotNum;u16loop++)
	{
	    /*本节点发扫描帧的时隙*/
	    if (((g_u8MyNodeId-1)*60*8 <= u16loop)&&(u16loop <= ((g_u8MyNodeId-1)*60+56)*8))
	    {
			g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
			g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_5;
			g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = C_HL_MAX_NODE_NUM+1;

		}
		/*本节点收扫描反馈帧的时隙*/
		else if ((((g_u8MyNodeId-1)*60+56)*8 < u16loop)&&(u16loop <= ((g_u8MyNodeId-1)*60+59)*8))
		{
			g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
			g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_2;
			g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = g_u8MyNodeId;

		}
		/*本节点收扫描帧的时隙*/
		else if ((0 <= (u16loop/8)%60)&&((u16loop/8)%60 <= 56))
		{
			g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
			g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_3;
			g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = u16loop/60+1;            
		}
		/*各节点发扫描反馈帧的时隙*/
		else if ((56 < u16loop%60)&&(u16loop%60 <= 59))
		{
            if (1 == g_u8MyNodeId)
            {
                if (57 == (u16loop/8)%60)
                {
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;                    
				}
				else 
				{
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_6;
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

				}
			}
			else if (2 == g_u8MyNodeId)
			{
			    if ((0 == (u16loop/8)/60)&&(57 == (u16loop/8)%60))
			    {
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

				}
				else
				{
	                if (58 == (u16loop/8)%60)
	                {
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;                    
					}
					else 
					{
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_6;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

					}   

				}
			}
            else if (3 == g_u8MyNodeId)
            {
                if (57 == (u16loop/8)%60)
                {
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;                    
				}
				else 
				{
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_6;
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

				}
			}
			else if (4 == g_u8MyNodeId)
			{
			    if ((0 == (u16loop/8)/60)&&(58 == (u16loop/8)%60))
			    {
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

				}
				else if ((1 == (u16loop/8)/60)&&(58 == (u16loop/8)%60))
				{
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

				}
				else
				{
	                if (59 == (u16loop/8)%60)
	                {
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;                    
					}
					else 
					{
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_6;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

					}   

				}
			}
			else if (5 == g_u8MyNodeId)
			{
			    if ((2 == (u16loop/8)/60)&&(57 == (u16loop/8)%60))
			    {
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

				}
				else
				{
	                if (58 == (u16loop/8)%60)
	                {
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;                    
					}
					else 
					{
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_6;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

					}   

				}
			}
			else if (6 == g_u8MyNodeId)
			{
                if (57 == (u16loop/8)%60)
                {
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;                    
				}
				else 
				{
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_6;
			        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

				}   

			}
			else if (7 == g_u8MyNodeId)
			{
			    if ((5 == (u16loop/8)/60)&&(57 == (u16loop/8)%60))
			    {
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

				}
				else
				{
	                if (58 == (u16loop/8)%60)
	                {
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;                    
					}
					else 
					{
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_6;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

					}   

				}
			}
			else if (8 == g_u8MyNodeId)
			{
			    if ((5 == (u16loop/8)/60)&&(58 == (u16loop/8)%60))
			    {
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

				}
			    else if ((6 == (u16loop/8)/60)&&(58 == (u16loop/8)%60))
			    {
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

				}				
				else
				{
	                if (59 == (u16loop/8)%60)
	                {
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;                    
					}
					else 
					{
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_SCN;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_6;
				        g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

					}   

				}
			}			
		}	
	}
	#endif
	#if 0
	for (u16loop = 0;u16loop < g_struMacSlotTable.u16MaxSlotNum;u16loop++)
	{
	    /*发数据帧的时隙*/
	    if ((0 <= (u16loop/8)%60)&&((u16loop/8)%60 <= 55))
	    {
	        /*本节点发数据帧的时隙*/
	        if ((g_u8MyNodeId - 1) == u16loop%8)
	        {
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_NET;
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_5;
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = C_HL_MAX_NODE_NUM+1;

			}
			/*本节点收数据帧的时隙*/
			else
			{
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_NET;
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_3;
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = u16loop%8+1;

			}

		}
		/*跟踪帧的时隙*/
		else if ((55 < (u16loop/8)%60)&&((u16loop/8)%60 <= 58))
		{
		    /*本节点发跟踪帧的时隙*/
		    if ((g_u8MyNodeId - 1) == (u16loop/8)/60)
		    {
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_NET;
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_4;
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = C_HL_MAX_NODE_NUM+1;
		    }
			/*本节点收跟踪帧的时隙*/
			else
			{
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_NET;
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_2;
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;

			}
		}
		/*跟踪反馈帧的时隙*/
		else 
		{
		    /*本节点在跟踪反馈帧收其他节点的反馈*/
		    if ((g_u8MyNodeId - 1) == (u16loop/8)/60)
		    {
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_NET;
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_0;
				g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = u16loop%8+1;                
			}
			else
			{
			    /*在自己ID-1等于时隙号时发送跟踪反馈帧，目的地址是当前时帧对应的发跟踪帧的节点*/
			    if ((g_u8MyNodeId - 1) == u16loop%8)
			    {
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_NET;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_1;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = (u16loop/8)/60+1;	

				}
				/*在自己ID-1不等于时隙号时不收不发*/
				else
				{
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotState = ENUM_SLOT_STATE_NET;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].enumSlotFlag = ENUM_SLOT_FLAG_6;
					g_struMacSlotTable.astruMacTsInfoCur[u16loop].u16DstId = u16loop/60+1;

				}
			}
          
		}

			
	}
    #endif
	return;

}

//void MacInitGlobalPara()
//{
//    u8 u8i = 0;
//	u8 u8EntityIndex = 0;
//	u16 u16loop = 0;
//	/*初始化波束管理全局变量*/
//    for(u8i = 0;u8i < C_HL_MAX_NODE_NUM+1;u8i++)
//    {
//		g_struMacWaveBeamNeighberTable[u8i].bNeighber = FALSE;
//        g_struMacWaveBeamNeighberTable[u8i].bRcvSweep = FALSE;
//		g_struMacWaveBeamNeighberTable[u8i].bRcvTrack = FALSE;
//        g_struMacWaveBeamNeighberTable[u8i].bRcvFdbk = FALSE;
//		g_struMacWaveBeamNeighberTable[u8i].u8OptimalTxNo = U8_INVALID;
//		g_struMacWaveBeamNeighberTable[u8i].u8LinkStatus = C_ENUM_INVALID_STATUS;
//		g_struMacWaveBeamNeighberTable[u8i].u8LinkTtl = 0;
//		g_struMacWaveBeamNeighberTable[u8i].u8NodeNetState = 0;
//		g_struMacWaveBeamNeighberTable[u8i].u16Sn = 0;
//		memset(g_struMacWaveBeamNeighberTable[u8i].au8NeigerConnectStatus,0,9);
//		g_struMacWaveBeamNeighberTable[u8i].u8NeigerInfoTtl = 0;
//		g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.u8OptimalSrcTxNo = U8_INVALID;
//		g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.u8OptimalRxNo = U8_INVALID;
//		g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.s16RecvSignalSNR = S16_INVALID;
//		g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.s16RecvSweepSNR = S16_INVALID;
//
//		for(u16loop=0;u16loop < g_struMacWaveBeamNeighberTable[u8i].u16RecvWaveBeamTotalNum;u16loop++)
//		{
//            g_struMacWaveBeamNeighberTable[u8i].struRecvWaveBeam[u16loop].u8SrcTxNo = U8_INVALID;
//			g_struMacWaveBeamNeighberTable[u8i].struRecvWaveBeam[u16loop].u8SelfRxNo = U8_INVALID;
//			g_struMacWaveBeamNeighberTable[u8i].struRecvWaveBeam[u16loop].s16RecvSNR = S16_INVALID;
//		}
//		g_struMacWaveBeamNeighberTable[u8i].u16RecvWaveBeamTotalNum = 0;
//
//	}
//	/*将邻节点置标志TRUE*/
//	for (u8i = 0;u8i < 3;u8i++)
//	{
//        if (0 == neighber_node_id[u8i])
//        {
//            continue;
//		}
//		g_struMacWaveBeamNeighberTable[neighber_node_id[u8i]].bNeighber = TRUE;
//	}
//    /*初始化MAC接收实体*/
//	memset(&g_astruMacRxEntity[0],0,sizeof(STRU_MAC_RX_ENTITY)*C_MAC_MAX_ENTITY_NUM);
//	memset(&g_astruMacTxEntity[0],0,sizeof(STRU_MAC_TX_ENTITY)*C_MAC_MAX_ENTITY_NUM);
//	for (u8EntityIndex = 0;u8EntityIndex < C_MAC_MAX_ENTITY_NUM;u8EntityIndex++)
//	{
//		g_astruMacRxEntity[u8EntityIndex].u32EntityID = U32_INVALID;
//		g_astruMacTxEntity[u8EntityIndex].u32EntityID = U32_INVALID;
//
//	}
//    for(u8i = 0;u8i < C_HL_MAX_NODE_NUM;u8i++)
//    {
//		g_astruMacRelayDestIdInfo[u8i].u8RelayDestId = 0;
//        g_astruMacRelayDestIdInfo[u8i].u8Ttl = 0;
//	}
//
//	g_u8MacRelayDestIdNum = 1;
//
//	memset(g_au8NodeOnline,0,sizeof(g_au8NodeOnline));
//	memset(g_struRecvWaveBeam,0,3600*sizeof(STRUCT_RECV_WAVE_BEAM));
//	g_u32RecvWaveBeamNum = 0;
//	g_u32SweepNum = 0;
//	g_u32SweepFdbkNum = 0;
//	g_u32TrackNum = 0;
//	g_u32TrackFdbkNum = 0;
//
//
//
//
//
//
//	return;
//
//}


/*******************************************************************************
* 函数名称: Mac_ReturnWaveBeamNo
*
* 功能说明: Mac根据当前超帧、时帧、时隙和微时隙所对应的入网状态或数传状态,
* 参数说明：入参是对方节点ID或本节点ID，当前微时隙是入网状态还是数传状态，收发标志位，超帧号，时帧号，时隙号，微时隙号
出参是收发波束编号

* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230601    liujisheng      创建基础版本
* 002   20240827    ZRS			定向组网协议版本
*******************************************************************************/
u8 Mac_ReturnWaveBeamNo(u8 u8NodeId,u8 u8SlotState,u8 u8Frameflag,u16 u16SuperFrame,u16 u16Frame,u16 u16Tsn,u16 u16MicroTsn)
{
    u8  u8TxNodeId = 0;
	u8  u8RxNodeId = 0;
	u8  u8TempWaveBeamNo = 0;
	u8  u8NodeID = 0;
	u8  best_TxWaveBeamN0 = 0;
	//STRU_MAC_TS_INFO *pstruMacTsInfo = NULL;
	ENUM_SLOT_STATE enumSlotState = ENUM_SLOT_FLAG_INVALID;
	enumSlotState = u8SlotState;
    //if (ENUM_SLOT_STATE_SCN == enumSlotState)
	{
	    switch(u8Frameflag)
	    {
            case ENUM_SLOT_FLAG_6:
            {
            	//每个时帧进行判断
                return g_aau8MacScnSendSweepWaveBeamNo[u16Tsn][u16MicroTsn];
			}
			case ENUM_SLOT_FLAG_7:
			{
				//(T%60)%19+1
			    return ((u16Frame%C_HL_NODE_FRAME_NUM)%C_SCN_RX_MAX_WAVEBEAM_NUM+1);
			}
			case ENUM_SLOT_FLAG_8:
			{
			    u8NodeID = (u16Frame/60)+1;
			    /*此处有问题，在首次收到扫描帧时，不能确定自己到对方方向的最优波束编号，目前没有明确的方案应该反馈哪个波束编号*/
			    if (U8_INVALID == g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo)
			    {
			    	//从最优接受波束计算最优发送波束
			        g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo = (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo)*63/57;
                    //return (g_struMacWaveBeamNeighberTable[u8NodeId].struMacRxWaveBeamInfo.u8OptimalRxNo);
				}
			    return (g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo);
			}
			case ENUM_SLOT_FLAG_9:
			{
			    return g_aau8MacScnRecvSweepFdbkWaveBeamNo[u16Tsn][u16MicroTsn];
			}
            case ENUM_SLOT_FLAG_5:
            {
                u8NodeID = u8NodeId;
                if (U8_INVALID == g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo)
                {
//                    AOM_DebugInfo("optimalTxNo err!u8NodeId=%d,enumSlotState=%d,u8OptimalTxNo=%d\n",u8NodeID,enumSlotState,g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo);
				}
                return (g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo);
			}
			case ENUM_SLOT_FLAG_3:
			{
				if(my_state_para.system_type == systype_direc)
				{
					u8NodeID = u8NodeId;
				}
				else
				{

				}

				if (u8NodeID > C_HL_MAX_NODE_NUM)
				{
//                    AOM_DebugInfo("Mac_ReturnWaveBeamNo:u8NodeId err!u8NodeId=%d\n",u8NodeID);
					return U8_INVALID;
				}
                if (U8_INVALID == g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo)
                {
//                     AOM_DebugInfo("optimalRxNo err!u8NodeId=%d,enumSlotState=%d,u8OptimalRxNo=%d\n",u8NodeID,enumSlotState,g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo);
				}
			    return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo);
			}
			case ENUM_SLOT_FLAG_4:
			{
				//跟踪帧
				//确定目的节点
//				if(my_state_para.system_type == systype_direc)
//				{
//					u8NodeID = u8NodeId;
//				}
//				else
//				{
//
//				}
//
//				if(g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo > 1)
//				{
//					if((u16MicroTsn == 0) || (u16MicroTsn == 3))
//					{
//						return(g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo - 1);
//					}
//					else if ((u16MicroTsn == 1) || (u16MicroTsn == 4))
//					{
//						return(g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo);
//					}
//					else if ((u16MicroTsn == 2) || (u16MicroTsn == 5))
//					{
//						return(g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo + 1);
//					}
//					else
//					{
//
//					}
//
//				}
//				else if(g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo  == 1)
//				{
//					if((u16MicroTsn == 0) || (u16MicroTsn == 3))
//					{
//						return(g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo);
//					}
//					else if ((u16MicroTsn == 1) || (u16MicroTsn == 4))
//					{
//						return(g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo);
//					}
//					else if ((u16MicroTsn == 2) || (u16MicroTsn == 5))
//					{
//						return(g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo + 1);
//					}
//					else
//					{
//
//					}
//				}
//
//				else
//				{
//
//				}
//				return(g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo);
				return (g_aau8MacNetSendTrackWaveBeamNo[u16Tsn][u16MicroTsn]);
			}
			case ENUM_SLOT_FLAG_2:
			{
				//跟踪帧接收
				u8NodeID = u8NodeId;
			    if (58 == u16Frame%C_HL_NODE_FRAME_NUM)
			    {
			    	if(g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo > 1)
			    	{
			    		if((u16Tsn == 0) || (u16Tsn == 1) || ((u16Tsn == 2) && (u16MicroTsn < 5)))
			    		{
							return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo - 1);
			    		}
			    		else if (((u16Tsn == 2) && (u16MicroTsn > 4)) || (u16Tsn == 3) || (u16Tsn == 4) || ((u16Tsn == 5) && (u16MicroTsn < 2)))
			    		{
							return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo );
			    		}
			    		else if (((u16Tsn == 5) && (u16MicroTsn > 1)) || (u16Tsn == 6) || (u16Tsn == 7))
			    		{
							return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo + 1);
			    		}
			    		else
			    		{

			    		}

			    	}
			    	else if (1 == g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo)
			        {
			    		if((u16Tsn == 0) || (u16Tsn == 1) || ((u16Tsn == 2) && (u16MicroTsn < 5)))
			    		{
							return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo);
			    		}
			    		else if (((u16Tsn == 2) && (u16MicroTsn > 4)) || (u16Tsn == 3) || (u16Tsn == 4) || ((u16Tsn == 5) && (u16MicroTsn < 2)))
			    		{
							return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo);
			    		}
			    		else if (((u16Tsn == 5) && (u16MicroTsn > 1)) || (u16Tsn == 6) || (u16Tsn == 7))
			    		{
							return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo + 1);
			    		}
			    		else
			    		{

			    		}

					}
					else
					{

					}

				}
			    break;

			}
			/*跟踪反馈帧的发送在时隙号等于本节点ID才发送，而且找的目的节点是当前哪个节点在用，然后反馈最优发射波束编号*/
			case ENUM_SLOT_FLAG_1:
			{
				//跟踪反馈帧
				u8NodeID = u8NodeId;
				return(g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo);
			}
			/*跟踪反馈帧的接收节点由时隙号对应，8个微时隙的波束编号分别为最佳接收波束号-4、最佳接收波束号-3、最佳接收波束号-2、最佳接收波束号-1、
			最佳接收波束号、最佳接收波束号+1、最佳接收波束号+2、最佳接收波束号+3*/
			case ENUM_SLOT_FLAG_0:
			{
				u8NodeID = u8NodeId;

				 if (59 == u16Frame%C_HL_NODE_FRAME_NUM)
				{
					 if(u16MicroTsn == 0)
					 {
						 if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo  > 4)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 4);
						 }
						 else if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo   == 4)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 3);
						 }
						 else if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo   == 3)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 2);
						 }
						 else if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo   == 2)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 1);
						 }
						 else if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo   == 1)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo);
						 }
						 else
						 {
							 return 255;
						 }

					 }
					 else if(u16MicroTsn == 1)
					 {
						 if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo  > 3)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 3);
						 }
						 else if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo   == 3)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 2);
						 }
						 else if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo   == 2)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 1);
						 }
						 else if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo   == 1)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 0);
						 }
						 else
						 {
							 return 255;
						 }



					 }
					 else if(u16MicroTsn == 2)
					 {
						 if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo  > 2)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 2);
						 }
						 else if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo   == 2)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 1);
						 }
						 else if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo   == 1)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 0);
						 }
						 else
						 {
							 return 255;
						 }

					 }
					 else if(u16MicroTsn == 3)
					 {
						 if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo  > 1)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 1);
						 }
						 else if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo   == 1)
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 0);
						 }
						 else
						 {
							 return 255;
						 }
					 }
					 else if(u16MicroTsn == 4)
					 {
						 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo - 0);
					 }
					 else if(u16MicroTsn == 5)
					 {
						 if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo + 1 > 21)
						 {
							 return 21;
						 }
						 else
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo + 1);
						 }
					 }
					 else if(u16MicroTsn == 6)
					 {
						 if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo + 2 > 21)
						 {
							 return 21;
						 }
						 else
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo + 2);
						 }

					 }
					 else if(u16MicroTsn == 7)
					 {
						 if(g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo + 3 > 21)
						 {
							 return 21;
						 }
						 else
						 {
							 return (g_struMacWaveBeamNeighberTable[u16Tsn+1].struMacRxWaveBeamInfo.u8OptimalRxNo + 2);
						 }

					 }
					 else
					 {
						 return 255;
					 }

//					if(g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo > 1)
//					{
//						if((u16Tsn == 0) || (u16Tsn == 3) || (u16Tsn == 6))
//						{
//							if((u16MicroTsn == 0) || (u16MicroTsn == 1) || (u16MicroTsn == 2))
//							{
//								return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo - 1);
//							}
//							else if((u16MicroTsn == 3) || (u16MicroTsn == 4) || (u16MicroTsn == 5))
//							{
//								return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo);
//							}
//							else
//							{
//
//							}
//						}
//						else if ((u16Tsn == 1) || (u16Tsn == 4) || (u16Tsn == 7))
//						{
//							if((u16MicroTsn == 0) || (u16MicroTsn == 1) || (u16MicroTsn == 2))
//							{
//								return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo + 1);
//							}
//							else if((u16MicroTsn == 3) || (u16MicroTsn == 4) || (u16MicroTsn == 5))
//							{
//								return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo - 1);
//							}
//							else
//							{
//
//							}
//						}
//						else if ((u16Tsn == 2) || (u16Tsn == 5))
//						{
//							if((u16MicroTsn == 0) || (u16MicroTsn == 1) || (u16MicroTsn == 2))
//							{
//								return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo);
//							}
//							else if((u16MicroTsn == 3) || (u16MicroTsn == 4) || (u16MicroTsn == 5))
//							{
//								return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo + 1);
//							}
//							else
//							{
//
//							}
//						}
//
//					}
//					else if (1 == g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo)
//					{
//						if((u16Tsn == 0) || (u16Tsn == 3) || (u16Tsn == 6))
//						{
//							if((u16MicroTsn == 0) || (u16MicroTsn == 1) || (u16MicroTsn == 2))
//							{
//								return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo);
//							}
//							else if((u16MicroTsn == 3) || (u16MicroTsn == 4) || (u16MicroTsn == 5))
//							{
//								return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo);
//							}
//							else
//							{
//
//							}
//						}
//						else if ((u16Tsn == 1) || (u16Tsn == 4) || (u16Tsn == 7))
//						{
//							if((u16MicroTsn == 0) || (u16MicroTsn == 1) || (u16MicroTsn == 2))
//							{
//								return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo + 1);
//							}
//							else if((u16MicroTsn == 3) || (u16MicroTsn == 4) || (u16MicroTsn == 5))
//							{
//								return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo);
//							}
//							else
//							{
//
//							}
//						}
//						else if ((u16Tsn == 2) || (u16Tsn == 5))
//						{
//							if((u16MicroTsn == 0) || (u16MicroTsn == 1) || (u16MicroTsn == 2))
//							{
//								return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo);
//							}
//							else if((u16MicroTsn == 3) || (u16MicroTsn == 4) || (u16MicroTsn == 5))
//							{
//								return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo + 1);
//							}
//							else
//							{
//
//							}
//						}
//
//					}
//					else
//					{
//
//					}

				}

				else
				{
					return 255;
				}

				 break;

			}
			case ENUM_SLOT_FLAG_10:
			{
				u8NodeID = u8NodeId;
				return (g_struMacWaveBeamNeighberTable[u8NodeID].struMacRxWaveBeamInfo.u8OptimalRxNo);
			}

			case ENUM_SLOT_FLAG_11:
			{
				u8NodeID = u8NodeId;
				return(g_struMacWaveBeamNeighberTable[u8NodeID].u8OptimalTxNo);
			}








			default:
			{
                break;
			}
		}

	}


	return U8_INVALID;
}

/*******************************************************************************
* 函数名称: MacRecordValidNodeNum
*
* 功能说明: Mac统计有效邻节点数(收到反馈帧的邻节点)，不包含自己
* 参数说明：入参是无，出参是收到反馈帧的邻节点个数
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230602    liujisheng      创建基础版本
*******************************************************************************/
//u8 MacRecordValidNodeNum()
//{
//    u8 u8i = 0;
//	u8 u8ValidNum = 0;
//    for (u8i = 1;u8i < C_HL_MAX_NODE_NUM+1;u8i++)
//    {
//        if (u8i == my_node_id)
//        {
//            continue;
//		}
//        //if ((TRUE == g_struMacWaveBeamNeighberTable[u8i].bNeighber)&&(TRUE == g_struMacWaveBeamNeighberTable[u8i].bRcvFdbk))
//		//if ((TRUE == g_struMacWaveBeamNeighberTable[u8i].bNeighber)&&(TRUE == g_struMacWaveBeamNeighberTable[u8i].bRcvSweep)&&(TRUE == g_struMacWaveBeamNeighberTable[u8i].bRcvFdbk))
//	    if ((TRUE == g_struMacWaveBeamNeighberTable[u8i].bNeighber)&&(C_ENUM_DOUBLE_LINK_STATUS == g_struMacWaveBeamNeighberTable[u8i].u8LinkStatus))
//		{
//            u8ValidNum++;
//		}
//	}
//
//	return u8ValidNum;
//
//}
/*******************************************************************************
* 函数名称: MacIfRecvSweepFrame
*
* 功能说明: Mac判断是否接收到节点的扫描帧
* 参数说明：入参是对方节点ID，出参是TRUE或FALSE

* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230612    liujisheng      创建基础版本
*******************************************************************************/
unsigned int MacIfRecvSweepFrame(u8 u8NodeId)
{
    if ((0 == u8NodeId)||(C_HL_MAX_NODE_NUM < u8NodeId))
    {
//        AOM_DebugInfo("MacIfRecvSweepFrame:nodeid[%d] err!\n",u8NodeId);
		return FALSE;
	}

	return g_struMacWaveBeamNeighberTable[u8NodeId].bRcvSweep;

}
/*******************************************************************************
* 函数名称: MacIfRecvTrackFrame
*
* 功能说明: Mac判断是否接收到节点的跟踪帧
* 参数说明：入参是对方节点ID，出参是TRUE或FALSE

* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230612    liujisheng      创建基础版本
*******************************************************************************/
unsigned int MacIfRecvTrackFrame(u8 u8NodeId)
{
    if ((0 == u8NodeId)||(C_HL_MAX_NODE_NUM < u8NodeId))
    {
//        AOM_DebugInfo("MacIfRecvTrackFrame:nodeid[%d] err!\n",u8NodeId);
		return FALSE;
	}

	return g_struMacWaveBeamNeighberTable[u8NodeId].bRcvTrack;

}
/*******************************************************************************
* 函数名称: MacIfRecvFdbkFrame
*
* 功能说明: Mac判断是否接收到反馈帧，入网超帧时为收到扫描反馈帧，数传超帧时为收到跟踪反馈帧
* 入参：对方节点ID
* 出参：返回TRUE OR FALSE
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230612    liujisheng      创建基础版本
*******************************************************************************/
unsigned int MacIfRecvFdbkFrame(u8 u8NodeId)
{
    if ((0 == u8NodeId)||(C_HL_MAX_NODE_NUM < u8NodeId))
    {
//        AOM_DebugInfo("MacIfRecvFdbkFrame:nodeid[%d] err!\n",u8NodeId);
		return FALSE;
	}

	return g_struMacWaveBeamNeighberTable[u8NodeId].bRcvFdbk;

}
/*******************************************************************************
* 函数名称: MacIfNeighberNodeOnline
*
* 功能说明: Mac判断邻节点是否在网
* 参数说明：入参是对方节点ID，出参是TRUE或FALSE

* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230621    liujisheng      创建基础版本
*******************************************************************************/
unsigned int MacIfNeighberNodeOnline(u8 u8NodeId)
{
    if (FALSE == g_struMacWaveBeamNeighberTable[u8NodeId].bNeighber)
    {
//        AOM_DebugInfo("MacIfNeighberNodeOnline:nodeid[%d] not neighber!\n",u8NodeId);
        return FALSE;
	}

	if (C_ENUM_DOUBLE_LINK_STATUS == g_struMacWaveBeamNeighberTable[u8NodeId].u8LinkStatus)
	{
        return TRUE;
	}
	else
	{
        return FALSE;
	}
    

}


/*******************************************************************************
* 函数名称: MacRestoryNeighberTableRecvFlag
*
* 功能说明: Mac在一个超帧结束后恢复邻节点的接收扫描帧、跟踪帧、反馈帧的标志
* 参数说明：入参是无，出参是无
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230612    liujisheng      创建基础版本
*******************************************************************************/
//void MacRestoryNeighberTableRecvFlag()
//{
//    u8 u8i = 0;
//
//    for (u8i = 1;u8i < C_HL_MAX_NODE_NUM+1;u8i++)
//    {
//        if (u8i == g_u8MyNodeId)
//        {
//            continue;
//		}
//
//		g_struMacWaveBeamNeighberTable[u8i].bRcvSweep = FALSE;
//		g_struMacWaveBeamNeighberTable[u8i].bRcvTrack = FALSE;
//		g_struMacWaveBeamNeighberTable[u8i].bRcvFdbk = FALSE;
//	}
//
//	return;
//
//}
/*******************************************************************************
* 函数名称: MacGetLostNeighberId
*
* 功能说明: MAC返回丢失的邻节点的个数和邻节点ID
* 参数说明：入参是无，出参是丢失的邻节点个数和丢失的邻节点ID列表

* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230614    liujisheng      创建基础版本
*******************************************************************************/
void MacGetLostNeighberId(u8 *pu8Num,u8 *pu8LostNeighberList)
{
    u8 u8i = 0;
	u8 u8Num = 0;

    for (u8i = 1;u8i < C_HL_MAX_NODE_NUM+1;u8i++)
    {
        //if ((TRUE == g_struMacWaveBeamNeighberTable[u8i].bNeighber)&&(FALSE == g_struMacWaveBeamNeighberTable[u8i].bRcvFdbk))
		if ((TRUE == g_struMacWaveBeamNeighberTable[u8i].bNeighber)&&(C_ENUM_DOUBLE_LINK_STATUS != g_struMacWaveBeamNeighberTable[u8i].u8LinkStatus))
        {
            pu8LostNeighberList[u8Num] = u8i;
            u8Num++;
		}
	}
    *pu8Num = u8Num;
	return;


}
/*******************************************************************************
* 函数名称: MacUpdateNeighberLinkStatusLife
*
* 功能说明: Mac更新邻节点的双向链路的生存期
* 参数说明：入参是对方节点ID，出参是TRUE或FALSE

* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230621    liujisheng      创建基础版本
*******************************************************************************/
//void MacUpdateNeighberLinkStatusLife()
//{
//    u8 u8i = 0;
//	u16 u16loop = 0;
//
//    for (u8i = 1;u8i < C_HL_MAX_NODE_NUM+1;u8i++)
//    {
//        if (C_ENUM_DOUBLE_LINK_STATUS == g_struMacWaveBeamNeighberTable[u8i].u8LinkStatus)
//        {
//            if (0 != g_struMacWaveBeamNeighberTable[u8i].u8LinkTtl)
//            {
//			    g_struMacWaveBeamNeighberTable[u8i].u8LinkTtl--;
//				if (0 == g_struMacWaveBeamNeighberTable[u8i].u8LinkTtl)
//				{
//                    g_struMacWaveBeamNeighberTable[u8i].bRcvSweep = FALSE;
//            		g_struMacWaveBeamNeighberTable[u8i].bRcvTrack = FALSE;
//                    g_struMacWaveBeamNeighberTable[u8i].bRcvFdbk = FALSE;
//            		//g_struMacWaveBeamNeighberTable[u8i].u8OptimalTxNo = U8_INVALID;
//            		g_struMacWaveBeamNeighberTable[u8i].u8LinkStatus = C_ENUM_INVALID_STATUS;
//            		g_struMacWaveBeamNeighberTable[u8i].u8LinkTtl = 0;
//					g_struMacWaveBeamNeighberTable[u8i].u8NodeNetState = 0;
//		            g_struMacWaveBeamNeighberTable[u8i].u16Sn = 0;
//		            memset(g_struMacWaveBeamNeighberTable[u8i].au8NeigerConnectStatus,0,9);
//					g_struMacWaveBeamNeighberTable[u8i].u8NeigerInfoTtl = 0;
//            		g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.u8OptimalSrcTxNo = U8_INVALID;
//            		g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.u8OptimalRxNo = U8_INVALID;
//            		g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.s16RecvSignalSNR = S16_INVALID;
//					g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.s16RecvSweepSNR = S16_INVALID;
//
//					for(u16loop=0;u16loop < g_struMacWaveBeamNeighberTable[u8i].u16RecvWaveBeamTotalNum;u16loop++)
//					{
//			            g_struMacWaveBeamNeighberTable[u8i].struRecvWaveBeam[u16loop].u8SrcTxNo = U8_INVALID;
//						g_struMacWaveBeamNeighberTable[u8i].struRecvWaveBeam[u16loop].u8SelfRxNo = U8_INVALID;
//						g_struMacWaveBeamNeighberTable[u8i].struRecvWaveBeam[u16loop].s16RecvSNR = S16_INVALID;
//					}
//					g_struMacWaveBeamNeighberTable[u8i].u16RecvWaveBeamTotalNum = 0;
//
//                    g_struMacWaveBeamNeighberTable[g_u8MyNodeId].au8NeigerConnectStatus[u8i] = 0;
//
//				}
//            }
//		}
//	}
//
//
//	return;
//}
/*******************************************************************************
* 函数名称: MacUpdateNeigherInfo
*
* 功能说明: Mac更新与邻节点的连接关系
* 参数说明：入参是对方节点ID，出参是TRUE或FALSE

* 修改历史
* 编号    日期          修改人              内容描述
* 001   20240417    liujisheng      创建基础版本
*******************************************************************************/
void MacUpdateNeigherInfo(u32 complex_number,u32 slot_number,u32 microslot_number)
{
    u8 u8i = 0;
	u8 u8j = 0;
	if ((479 == complex_number)&&(7 == slot_number)&&(0 == microslot_number))
	{
		if(my_state_para.system_type == 1)
		{
			for (u8i = 1;u8i < C_HL_MAX_NODE_NUM+1;u8i++)
			{
				if(u8i == my_node_id)
				{
					continue;
				}

				if (0 != g_struMacWaveBeamNeighberTable[u8i].u8NeigerInfoTtl)
				{
					g_struMacWaveBeamNeighberTable[u8i].u8NeigerInfoTtl--;
					if (0 == g_struMacWaveBeamNeighberTable[u8i].u8NeigerInfoTtl)
					{
						g_struMacWaveBeamNeighberTable[u8i].u16Sn = 0;
						memset(g_struMacWaveBeamNeighberTable[u8i].au8NeigerConnectStatus,0,9);

					}
				}

			}
		}
	}
	if ((479 == complex_number)&&(7 == slot_number)&&(1 == microslot_number))
	{    
		memset(g_struMacWaveBeamNeighberTable[my_node_id].au8NeigerConnectStatus,0,sizeof(g_struMacWaveBeamNeighberTable[g_u8MyNodeId].au8NeigerConnectStatus));
	    for (u8i = 1;u8i < C_HL_MAX_NODE_NUM+1;u8i++)
	    {
	        if(u8i == my_node_id)
	        {
	            continue;
			}
	        if(my_state_para.system_type == 1)
	        {
				if ((TRUE == g_struMacWaveBeamNeighberTable[u8i].bNeighber)&&(C_ENUM_DOUBLE_LINK_STATUS == g_struMacWaveBeamNeighberTable[u8i].u8LinkStatus)&&(TRUE == g_struMacWaveBeamNeighberTable[u8i].bRcvTrack))
				{
					g_struMacWaveBeamNeighberTable[my_node_id].au8NeigerConnectStatus[u8i]=2;
					g_u8UpdateSnFlag = 1;
				}
	        }
	        else
	        {
				if ((TRUE == g_struMacWaveBeamNeighberTable[u8i].bNeighber)&&(C_ENUM_DOUBLE_LINK_STATUS == g_struMacWaveBeamNeighberTable[u8i].u8LinkStatus))
				{
					g_struMacWaveBeamNeighberTable[my_node_id].au8NeigerConnectStatus[u8i]=2;
					g_u8UpdateSnFlag = 1;
				}
	        }
		}
		if(1 == g_u8UpdateSnFlag)
		{
	        g_struMacWaveBeamNeighberTable[my_node_id].u16Sn += 1;
		}
		
		
	    //g_struMacWaveBeamNeighberTable[g_u8MyNodeId].au8NeigerConnectStatus[4]=2;
	}

	if ((479 == complex_number)&&(7 == slot_number)&&(2 == microslot_number))
	{	
	    memset(g_au8NodeOnline,0,sizeof(g_au8NodeOnline));
		for (u8i = 1;u8i < C_HL_MAX_NODE_NUM+1;u8i++)
		{
		    if(0 == g_struMacWaveBeamNeighberTable[u8i].u8NeigerInfoTtl)
		    {
	            //continue;
			}
	        for(u8j = 1;u8j < C_HL_MAX_NODE_NUM+1;u8j++)
	        {
	            if(2 == g_struMacWaveBeamNeighberTable[u8i].au8NeigerConnectStatus[u8j])
	            {
	                g_au8NodeOnline[u8j]=2;
	                g_au8NodeOnline[u8i]=2;
				}
			}
		}
	}
	//g_au8NodeOnline[g_u8MyNodeId]=2;
	return;
}

/*******************************************************************************
* 函数名称: MacUpdateRelayDestIdInfoTtl
*
* 功能说明: Mac更新中继目的节点表
* 参数说明： 

* 修改历史
* 编号    日期             修改人     内容描述
* 001   20240326     liujisheng
*******************************************************************************/
void MacUpdateRelayDestIdInfoTtl()
{
    u8 u8i = 0;

    for (u8i = 1;u8i < g_u8MacRelayDestIdNum;u8i++)
    {
        if (0 != g_astruMacRelayDestIdInfo[u8i].u8Ttl)
        {
            g_astruMacRelayDestIdInfo[u8i].u8Ttl--;
			if(0 == g_astruMacRelayDestIdInfo[u8i].u8Ttl)
			{
			    g_astruMacRelayDestIdInfo[u8i].u8RelayDestId = 0;
                if (u8i == g_u8MacRelayDestIdNum - 1)
                {
                    g_u8MacRelayDestIdNum--;					
				}
				else
				{
                    memcpy(&(g_astruMacRelayDestIdInfo[u8i]), &(g_astruMacRelayDestIdInfo[u8i + 1]), 
						(g_u8MacRelayDestIdNum - 1 - u8i)*sizeof(STRU_MAC_RELAY_DESTID_INFO));
					g_u8MacRelayDestIdNum--;
				}                
			}
		}

	}


	return;
}


/*******************************************************************************
* 函数名称: MacRestoryNeighberRecvSignalStrength
*
* 功能说明: Mac在一个超帧结束后对于已经组网的邻节点需要恢复收到邻节点的信号能量，跟踪帧重新统计能量
* 参数说明：入参是无，出参是无
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20240515    liujisheng      创建基础版本
*******************************************************************************/
void MacRestoryNeighberRecvSignalStrength()
{
    u8 u8i = 0;
	u16 u16loop = 0;

    for (u8i = 1;u8i < C_HL_MAX_NODE_NUM+1;u8i++)
    {
        if (u8i == my_node_id)
        {
            continue;
		}
        if (C_ENUM_DOUBLE_LINK_STATUS == g_struMacWaveBeamNeighberTable[u8i].u8LinkStatus)
        {
            if (S16_INVALID == g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.s16RecvSweepSNR)
            {
                g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.s16RecvSweepSNR = g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.s16RecvSignalSNR;
			}
            if (1 == g_u8IndoorMode)
            {
                g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.s16RecvSignalSNR = S16_INVALID;
            }
			for(u16loop=0;u16loop < g_struMacWaveBeamNeighberTable[u8i].u16RecvWaveBeamTotalNum;u16loop++)
			{
				g_struMacWaveBeamNeighberTable[u8i].struRecvWaveBeam[u16loop].u8SrcTxNo = U8_INVALID;
				g_struMacWaveBeamNeighberTable[u8i].struRecvWaveBeam[u16loop].u8SelfRxNo = U8_INVALID;
				g_struMacWaveBeamNeighberTable[u8i].struRecvWaveBeam[u16loop].s16RecvSNR = S16_INVALID;
			}
            g_struMacWaveBeamNeighberTable[u8i].u16RecvWaveBeamTotalNum = 0;
		}
	}

	return;

}


/*******************************************************************************
* 函数名称: MacSelectBestWaveBeam
*
* 功能说明: Mac在入网超帧结束后选择最佳的发送和接收波束对
* 参数说明：入参是无，出参是无
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20240829    liujisheng      创建基础版本
*******************************************************************************/
void MacSelectBestWaveBeam(u8 superframe_type,u8 u8SrcId)
{
    s16 s16MaxSnr = 0;
	u16 u16loop = 0;
	u8 u8SrcTxNo = 0;
	u8 u8SelfRxNo = 0;

    if (1 == superframe_type)
    {
	    if (FALSE == g_struMacWaveBeamNeighberTable[u8SrcId].bRcvSweep)
	    {
	        return;
		}
	    u8_cnt++;
    }
	else if (2 == superframe_type)
    {
	    if (FALSE == g_struMacWaveBeamNeighberTable[u8SrcId].bRcvTrack)
	    {
	        return;
		}
		if (1 == g_u8IndoorMode)
		{
	        s16MaxSnr = g_struMacWaveBeamNeighberTable[u8SrcId].struMacRxWaveBeamInfo.s16RecvSignalSNR;
		}
    }		
	for(u16loop=0;u16loop < g_struMacWaveBeamNeighberTable[u8SrcId].u16RecvWaveBeamTotalNum;u16loop++)
	{
	    if (s16MaxSnr < g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16loop].s16RecvSNR)
	    {
            s16MaxSnr = g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16loop].s16RecvSNR;
			u8SrcTxNo = g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16loop].u8SrcTxNo;
			u8SelfRxNo = g_struMacWaveBeamNeighberTable[u8SrcId].struRecvWaveBeam[u16loop].u8SelfRxNo;
		}
	}

	if((0 == u8SrcTxNo)||(0 == u8SelfRxNo))
	{
		return;
	}
    g_struMacWaveBeamNeighberTable[u8SrcId].struMacRxWaveBeamInfo.u8OptimalSrcTxNo = u8SrcTxNo;
	g_struMacWaveBeamNeighberTable[u8SrcId].struMacRxWaveBeamInfo.u8OptimalRxNo = u8SelfRxNo;
	g_struMacWaveBeamNeighberTable[u8SrcId].struMacRxWaveBeamInfo.s16RecvSignalSNR = s16MaxSnr;

	return;

}

/*******************************************************************************
* 函数名称: Mac_SlotManage_GetSlotInfo
*
* 功能说明: Mac接收到网络控制帧时统计波束的能量，建立邻节点表
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/
STRU_MAC_TS_INFO *Mac_SlotManage_GetSlotInfo(u16 u16Frame,u16 u16Tsn,u16 u16MicroTsn)
{
    STRU_MAC_TS_INFO *pstruMacTsInfo = NULL;
	u16 u16MicroSlotIndex = (u16Frame<<6)+(u16Tsn<<3)+u16MicroTsn;

    if (u16MicroSlotIndex >= C_MAC_MAX_SLOT_NUM)
    {
        //AOM_DebugInfo("microslot calc err!u16Sfn=%d,u16Tsn=%d,u16MicroTsn=%d\n",u16Frame,u16Tsn,u16MicroTsn);
		return NULL;
	}

    pstruMacTsInfo = &g_struMacSlotTable.pstruMacTsInfo[u16MicroSlotIndex];
	return pstruMacTsInfo;

}
/*******************************************************************************
* 函数名称: Mac_GetCurSlotState
*
* 功能说明: Mac获取时隙状态，是入网状态还是数传状态
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230601    liujisheng      创建基础版本
*******************************************************************************/
s32 Mac_GetSlotState(u16 u16Frame,u16 u16Tsn,u16 u16MicroTsn)
{
	u16 u16MicroSlotIndex = (u16Frame<<6)+(u16Tsn<<3)+u16MicroTsn;

    if (u16MicroSlotIndex >= C_MAC_MAX_SLOT_NUM)
    {
        //AOM_DebugInfo("microslot calc err!u16Sfn=%d,u16Tsn=%d,u16MicroTsn=%d\n",u16Frame,u16Tsn,u16MicroTsn);
		return ENUM_SLOT_STATE_INVALID;
	}

	return 	g_struMacSlotTable.pstruMacTsInfo[u16MicroSlotIndex].u8SlotState;
}


/*******************************************************************************
* 函数名称: MAC_GetSfnTsnOfNextMicroSlot
*
* 功能说明: Mac根据当前的超帧号、时帧号、时隙号、微时隙号以及微时隙差值，计算空口的超帧号、时帧号等信息
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230807    liujisheng      创建基础版本
*******************************************************************************/

void MAC_GetSfnTsnOfNextMicroSlot(u8 u8NextNIndex, u16 *pu16NextSuperSfn, u16 *pu16NextSfn, u16 *pu16NextTsn, u16 *pu16NextMicroTsn)
{
#if 0
    u16 u16CurrentSuperSfn = 0;
	u16 u16CurrentSfn = 0;
	u16 u16CurrentTsn = 0;
	u16 u16CurrentMicroTsn = 0;
	
	SP_GetSfnTsn(&u16CurrentSuperSfn,&u16CurrentSfn,&u16CurrentTsn,&u16CurrentMicroTsn);
	*pu16NextSuperSfn = u16CurrentSuperSfn;
	*pu16NextSfn = u16CurrentSfn;
	*pu16NextTsn = u16CurrentTsn;
	*pu16NextMicroTsn = u16CurrentMicroTsn;

	*pu16NextMicroTsn = (u16CurrentMicroTsn + u8NextNIndex)%C_MICRO_TSN_MAX_NUM;
	if (*pu16NextMicroTsn < u16CurrentMicroTsn)
    {
        (*pu16NextTsn)++;
        *pu16NextTsn = (*pu16NextTsn)%C_TSN_MAX_NUM;
		if (0 == *pu16NextTsn)
	    {
            (*pu16NextSfn)++;
		    (*pu16NextSfn) %= C_FRAME_MAX_NUM; 
			if (0 == *pu16NextSfn)
		    {
	            (*pu16NextSuperSfn)++;
			    (*pu16NextSuperSfn) %= C_SUPER_FRAME_MAX_NUM; 
				
			}
		}
	}
#endif
    return;
}

/*******************************************************************************
* 函数名称: MacPrintNeighberTxRxWaveBeam
*
* 功能说明: Mac打印邻节点的收发波束号
* 参数说明：入参是对方节点ID，出参是TRUE或FALSE

* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230621    liujisheng      创建基础版本
*******************************************************************************/
void MacPrintNeighberTxRxWaveBeam()
{
    u8 u8i = 0;

    for (u8i = 1;u8i < C_HL_MAX_NODE_NUM+1;u8i++)
    {
	    if (TRUE == g_struMacWaveBeamNeighberTable[u8i].bNeighber)
	    {
//	        AOM_DebugInfo("MacPrintNeighberTxRxWaveBeam:nodeid[%d],RxNo=%d,txNo=%d,SrctxNo=%d\n",u8i,g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.u8OptimalRxNo,
//				g_struMacWaveBeamNeighberTable[u8i].u8OptimalTxNo,g_struMacWaveBeamNeighberTable[u8i].struMacRxWaveBeamInfo.u8OptimalSrcTxNo);
		}
    }
    
    return;
}
STRU_MAC_TX_ENTITY * Mac_getTxEntity(u8 u8PreId,u8 u8NextId)
{
    u32 u32EntityID = U32_INVALID;
	u8 u8loop = 0;
	u8 u8EntityIndex = 0;
	STRU_MAC_TX_ENTITY *pstruMacTxEntity = NULL;
	
	u32EntityID = MAC_SetEntityID(ENUM_SERVICE_DIRECTION_RX,u8PreId, u8NextId);
	if (U32_INVALID == u32EntityID)
	{
		return NULL;
	}
	for (u8loop = 0;u8loop < C_MAC_MAX_ENTITY_NUM;u8loop++)
	{
		if (u32EntityID == g_astruMacTxEntity[u8loop].u32EntityID)
		{
			u8EntityIndex = u8loop;
			g_astruMacTxEntity[u8loop].u8Ttl = 0;
			break;
		}
		if (ENTITY_IDLE == g_astruMacTxEntity[u8loop].u8Status)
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
			return NULL;
		}
		else
		{
			g_astruMacTxEntity[u8EntityIndex].u8Status = ENTITY_BUSY;
			g_astruMacTxEntity[u8EntityIndex].u8Ttl = 0;
			g_astruMacTxEntity[u8EntityIndex].u32EntityID = u32EntityID;
            g_astruMacTxEntity[u8EntityIndex].u16VtUs = 0;
		}
	}
	pstruMacTxEntity = &g_astruMacTxEntity[u8EntityIndex];

    return pstruMacTxEntity;
}
