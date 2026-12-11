#ifndef _DEBUGSYSLOG_H
#define _DEBUGSYSLOG_H

#define INT_SLOT_DEBUG		if (Debug_IntSlotFlag)		logMsg
#define MAC_DEUBG			if (Debug_MACFlag)			logMsg
#define TDS_DEBUG			if (Debug_TDSFlag)			logMsg


#define FIBER_DEBUG  if (Debug_FiberFlag) logMsg
#define MAC_DEBUG    if (Debug_MacFlag)   logMsg
#define NET_DEBUG    if (Debug_NetFlag)   logMsg
#define SLOT_DEBUG   if (Debug_SlotFlag)  logMsg
#define V10_DEBUG    if (Debug_V10Flag)    logMsg

#define TDSDATA_DEBUG		if (Debug_TDSDataFlag)		logMsg
#define PARA_DEBUG    if (Debug_ParaFlag)    logMsg

#define INT_SLOT_DBG    if (Debug_IntSlotFlag)    logMsg
#define INT_FIBER_DBG   if (Debug_IntFiberFlag)   logMsg

#define NET_PARA_DBG   if (Debug_NetParaFlag)   logMsg

#define DEBUG_MODE
#define DEBUG_SMALL_PS2PL


enum {
    DEBUG_DATA_SRC_0,
    DEBUG_DATA_SRC_1,
    DEBUG_DATA_SRC_SEQ,
    DEBUG_DATA_SRC_RANDOM,
    DEBUG_DATA_SRC_INC      //递增模式
};

extern unsigned int freqShift;

extern unsigned int fhchange;
extern unsigned int rtspeed;
extern unsigned int here;

extern unsigned int testDataSrc;

extern unsigned char randomDataSrc[5000];
extern unsigned char seqDataSrc[5000];

/*******************调试打印开关定义*******************/
/*******************调试打印开关定义*******************/
extern unsigned int Debug_IntSlotFlag;   /* 时隙中断调试打印开关 */
extern unsigned int Debug_MACFlag;	/* MAC层调试打印开关  */
extern unsigned int Debug_TDSFlag;		/* 网口数据调试打印开关 */


extern unsigned int Debug_FiberFlag;    /* 光纤收发调试打印开关 */
extern unsigned int Debug_MacFlag;    /* Mac层控制调试打印开关 */
extern unsigned int Debug_NetFlag;    /* 网络控制调试打印开关 */
extern unsigned int Debug_SlotFlag;    /* 时隙控制处理调试打印开关 */
extern unsigned int Debug_RTFlag;    /* Mac层数据收发调试打印开关 */
extern unsigned int Debug_V10Flag;    /* 1.0波形相关打印开关 */

extern unsigned int Debug_TDSDataFlag;	/* 网口数据收发调试打印开关 */
extern unsigned int Debug_ParaFlag;    /* 光纤下参打印开关 */

extern unsigned int Debug_NetParaFlag;    /* 无线参数分发 */



/*******************网口数据收发统计*******************/
extern unsigned int Debug_recvDataLinkDataNum;//网口收到数据链消息数
extern unsigned int Debug_recvAudioDataNum;//网口收到话音消息数
extern unsigned int Debug_recvDataReferNum;//网口收到数据查询消息数
extern unsigned int Debug_recvPlantGuideNum;//网口收到平台导航消息数
extern unsigned int Debug_recvTestDataNum;//网口收到测试数据消息数

extern unsigned int Debug_sendEquipStatue;//网口上报端机状态数
extern unsigned int Debug_sendDataLinkDataNum;//网口上报数据链消息数
extern unsigned int Debug_sendAudioDataNum;//网口上报话音消息数
extern unsigned int Debug_sendDataReferNum;//网口上报数据查询消息数
extern unsigned int Debug_sendPlantGuideNum;//网口上报消息发送情况消息数
extern unsigned int Debug_sendCommunicationQualityNum;//网口上报站点通信质量消息数
extern unsigned int Debug_sendNetManageDataNum;//网口上报网络管理数据消息数
extern unsigned int Debug_sendCtrlSurvNum;//网口上报指令传输过程监视消息数
extern unsigned int Debug_sendTestDataNum;//网口上报测试数据消息数

/*******************数据错误统计*******************/
extern unsigned int Debug_sendTestDataQueue_ErrorNum;//测试数据发送到队列错误数


/*******************链表数据统计数*******************/
extern unsigned int Debug_sendDataLinkListNum;//发送到数据链表消息数
extern unsigned int Debug_DataLinkListSendNum;//数据链表取出发送消息数
extern unsigned int Debug_sendDataLinkList_ErrorNum;//发送到数据链表失败消息数




/***************数据收发调试信息*****************/
extern unsigned int Debug_IntFiberFlag;

extern unsigned int DebugData_RecvFromFiberNum;                        
extern unsigned int DebugData_RecvFromFiberNumCrrt;

extern unsigned int DebugData_SendCommnQueueNum;
extern unsigned int DebugData_SendSpecfQueueNum;

extern unsigned int DebugData_CommnQueue_SendToPlNum;
extern unsigned int DebugData_SpecfQueue_SendToPlNum;
extern unsigned int DebugData_setTxPara2PlNum;

extern unsigned int DebugData_SendTimeOutNum;


extern unsigned int DebugData_RecvFromPlNum;
extern unsigned int DebugData_RecvRecvMsgQNum;
extern unsigned int DebugData_RecvDataMsgNum;
extern unsigned int DebugData_RecvAudioMsgNum;
extern unsigned int DebugData_RecvSyncMsgNum;
extern unsigned int DebugData_RecvNetmgMsgNum;

extern unsigned int DebugData_RecvCrcErrNum;

extern unsigned int DebugData_SendDataToFiberNum;


/***************队列收发错误信息计数*****************/
extern unsigned int DebugQueue_fiberRecvQueue_Send_ERR;
extern unsigned int DebugQueue_fiberRecvQueue_Recv_ERR;

extern unsigned int DebugQueue_dataSockRecv_Send_ERR;
extern unsigned int DebugQueue_dataSockRecv_Recv_ERR;

extern unsigned int DebugQueue_personDataQueue_Send_ERR;
extern unsigned int DebugQueue_personDataQueue_Recv_ERR;

extern unsigned int DebugQueue_dataLinkRecvMsgQ_Send_ERR;
extern unsigned int DebugQueue_dataLinkRecvMsgQ_Recv_ERR;

extern unsigned int DebugQueue_dataSockSend_Send_ERR;
extern unsigned int DebugQueue_dataSockSend_Recv_ERR;

/***************组网报文调试信息*****************/
extern unsigned int DebugNet_Send_HelloPktNum;   
extern unsigned int DebugNet_Send_SetNmsPktNum;
extern unsigned int DebugNet_Send_SetTbsPktNum;

extern unsigned int DebugNet_Send_SyncPktNum;
extern unsigned int DebugNet_Send_RttReqPktNum;
extern unsigned int DebugNet_Send_RttAckPktNum;

extern unsigned int DebugNet_Send_MinParaPktNum;
extern unsigned int DebugNet_Send_ParaSetPktNum;

extern unsigned int DebugNet_SendPl_PktNum;


extern unsigned int DebugNet_Recv_HelloPktNum;
extern unsigned int DebugNet_Recv_SetNmsPktNum;
extern unsigned int DebugNet_Recv_SetTbsPktNum;

extern unsigned int DebugNet_Recv_SyncPktNum;
extern unsigned int DebugNet_Recv_RttReqPktNum;
extern unsigned int DebugNet_Recv_RttAckPktNum;
extern unsigned int DebugNet_Recv_ParaSetPktNum;
extern unsigned int DebugNet_Recv_MinParaPktNum;


/***************话音收发调试信息*****************/

extern unsigned int DebugAudio_RecvFromFiberNum;                    /* 从光纤收到的待发送消息数 */            
extern unsigned int DebugAudio_RecvFromFiberNumCrrt;                /* 通过参数检查的待发送消息数 */

extern unsigned int DebugAudio_SendCommnQueueNum;                   /* 发送到通用队列的待发送消息数 */
extern unsigned int DebugAudio_SendSpecfQueueNum;                   /* 发送到专用队列的待发送消息数 */

extern unsigned int DebugAudio_CommnQueue_SendToPlNum;              /* 从通用队列中发送的消息数 */
extern unsigned int DebugAudio_SpecfQueue_SendToPlNum;              /* 从专用队列中发送的消息数 */
extern unsigned int DebugAudio_SendToPlNum;                         /* 发送到PL中的消息数 */

extern unsigned int DebugAudio_SendTimeOutNum;                      /* 通用队列中发送超时丢弃的消息数 */


extern unsigned int DebugAudio_RecvFromPlNum;                       /* 从PL中收到的消息数 */
extern unsigned int DebugAudio_RecvRecvMsgQNum;                     /* 从队列中收到的消息数 */
extern unsigned int DebugAudio_RecvDataMsgNum;                      /* 收到的数据类型消息数 */
extern unsigned int DebugAudio_RecvAudioMsgNum;                     /* 话音类型消息数 */
extern unsigned int DebugAudio_RecvSyncMsgNum;                      /* 入网类型消息数 */
extern unsigned int DebugAudio_RecvNetmgMsgNum;                     /* 网管类型消息数 */

extern unsigned int DebugAudio_RecvCrcErrNum;                       /* 接收消息CRC错误而丢弃的消息数 */

extern unsigned int DebugAudio_SendDataToFiberNum;                  /* 发送到光纤的话音类型消息数 */

extern unsigned int DebugOther_SendDataToFiberNum;                  /* 发送到光纤的命令类型消息数 */

/* 调试用跳频频率 */
extern unsigned int DefaultFreqTable_H[122];
extern unsigned int DefaultFreqTable_L[122];
extern unsigned int DefaultFreqTable_R[122];

/* 调试用接收阈值参数 */
extern unsigned int recvThreadPara1;
extern unsigned int recvThreadPara2;

extern unsigned int recvThreadPara3;
extern unsigned int recvThreadPara3_net;

extern unsigned int recvThreadPara4;
extern unsigned int recvThreadPara5;
extern unsigned int recvThreadPara6;
extern unsigned int recvThreadPara7;
extern unsigned int recvThreadPara8;
extern unsigned int recvThreadPara9;
extern unsigned int recvThreadPara10;
extern unsigned int recvThreadPara11;
extern unsigned int recvThreadPara12;
extern unsigned int recvThreadPara13;
extern unsigned int recvThreadPara14;
extern unsigned int recvThreadPara15;
extern unsigned int recvThreadPara16;
extern unsigned int recvThreadPara17;
extern unsigned int recvThreadPara18;
extern unsigned int recvThreadPara19;
extern unsigned int recvThreadPara20;
extern unsigned int recvThreadPara21;
extern unsigned int recvThreadPara22;

extern unsigned char g_uca_High_Hop_64K_SCData[128];
extern unsigned char g_uca_High_Hop_256K_SCData[506];
extern unsigned char g_uca_High_Fix_128K_SCData[254];
extern unsigned int  PN_syncBitSeq[384];
extern unsigned int  PN_pilotBitSeq[48];
extern  unsigned int uw_freq_point[241];
//extern  unsigned int uw_recv_time_delay[241];
//extern  unsigned int uw_send_time_delay[241];
//extern volatile const unsigned int uw_freq_point[241];
//extern volatile const unsigned int uw_time_delay[241];
//extern unsigned int uw_freq_num[241];
//extern unsigned int temp_freqcode[105];

extern unsigned int uw_send_time_delay_2P5M[241];
extern unsigned int uw_send_time_delay_5P6M[241];
extern unsigned int uw_send_time_delay_80K[241] ;
extern unsigned int uw_send_time_delay_1M[241]  ;
extern unsigned int uw_recv_time_delay_2P5M[241];
extern unsigned int uw_recv_time_delay_5P6M[241];
extern unsigned int uw_recv_time_delay_80K[241] ;
extern unsigned int uw_recv_time_delay_1M[241]  ;

extern unsigned int turbo_scrmbdat_64k[32];
extern unsigned int turbo_scrmbdat_128k[64];
extern unsigned int turbo_scrmbdat_256k[127];
extern unsigned int turbo_scrmbdat_512k[253];
extern unsigned int turbo_scrmbdat_1024k[505];
extern unsigned int Turbo_CTC_scrmbdat_5p3k[17];
extern unsigned int Turbo_CTC_scrmbdat_12k[30];
extern unsigned int Turbo_CTC_scrmbdat_18k[44];
extern unsigned int Turbo_CTC_scrmbdat_36k[90];
extern unsigned int Turbo_CTC_scrmbdat_128k_hop[192];
extern unsigned int Turbo_CTC_scrmbdat_128k_fix[64];
extern unsigned int Turbo_CTC_scrmbdat_256k_fix[127];
extern unsigned int voice_scrmbdat_16[64];
void debugInfoInit();

#endif
