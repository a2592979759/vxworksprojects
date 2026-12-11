/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: mac_com.h
*
* 功能说明: 平台公共函数
*
* 修改历史:
* 编号    日期          修改人               内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/

#ifndef MAC_COM_H
#define MAC_COM_H

#include "hl_com.h"



/*******************************宏定义****************************************/

#define C_MAC_MAX_ENTITY_NUM             (20)
#define ENTITY_IDLE                      (0)
#define ENTITY_BUSY                      (1)

#define C_MAC_DATA_PACKET_MAX_SN          (256)
#define C_MAC_MAX_SLOT_NUM                 (200)
#define C_MAC_FRAME_BIT_LEN              (7136)     /*7154-->7136*/
#define C_LINKSTATUS_TTL                 (3)

#define C_MAC_SLOT_NUM_PREPARE_DATA  (2)
#define C_MAX_DATA_TFI  (5)


#define C_MAC_BER_TEST_DATA_LEN  (782)

/*******************************结构体定义****************************************/
/*时隙状态枚举*/
typedef enum tag_ENUM_SLOT_STATE
{
    ENUM_SLOT_STATE_INIT = 0,         /*初始化状态*/
    ENUM_SLOT_STATE_SCN,             /*入网状态*/
	ENUM_SLOT_STATE_NET,             /*数传状态*/
	ENUM_SLOT_STATE_INVALID = 0xff
}ENUM_SLOT_STATE;

/*链路类型定义*/
typedef enum tag_ENUM_NEIGHBOUR_LINK_STATUS
{
    C_ENUM_INVALID_STATUS,                           /*与邻居节点无连接*/
    C_ENUM_SINGLE_LINK_STATUS,                   /*与邻居节点为单向链路*/
    C_ENUM_DOUBLE_LINK_STATUS,                 	 /*与邻居节点为双向链路*/
} ENUM_NEIGHBOUR_LINK_STATUS;








/*******************************全局变量声明和定义****************************************/

extern u8 g_u8MyNodeId;
extern STRU_MAC_TS_TABLE g_struMacSlotTable;

//extern u8    systype;  /*1:组网模式；2：点对点模式*/
extern u8 neighber_node_id[4];
extern u32    g_au32DpchTfiByte[];
extern u32    g_au32TestDpchTfiByte[];

extern u8 g_au8BertestData[C_MAC_BER_TEST_DATA_LEN];
extern u8 g_u8TestFlag;
extern u8 g_au8TestData[1000];
/*******************************函数声明****************************************/


extern STRU_MAC_TS_INFO *Mac_SlotManage_GetSlotInfo(u16 u16Tsn);
extern void RLC_InitConfig();
extern void Mac_UpdateTsInfoBaseOnResTable(u16 u16Tsn);
extern void Wnu_Init();





#endif /*MAC_COM_H*/
