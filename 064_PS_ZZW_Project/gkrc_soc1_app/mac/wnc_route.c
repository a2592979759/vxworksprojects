/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: wnc_route.c
*
* 功能说明: (源文件的描述)
*
* 修改历史: 
* 编号    日期          修改人              内容描述
* 001   20230601    liujisheng      创建基础版本
*******************************************************************************/

#include "wnc_route.h"
#include "main.h"
#include "mac_com.h"
/********************************全局变量定义**********************************************/
STRU_LINK_NODE *g_pstruNetMasterRouteList = NULL;

u8 g_aau8StaticRouteTableNode1[8][3]={{1,0,0},{2,4,2},{3,4,5},{4,4,1},{5,4,4},{6,4,2},{7,4,3},{8,4,3}};
u8 g_aau8StaticRouteTableNode2[8][3]={{1,4,2},{2,0,0},{3,4,5},{4,4,1},{5,4,4},{6,4,2},{7,4,3},{8,4,3}};
u8 g_aau8StaticRouteTableNode3[8][3]={{1,5,5},{2,5,5},{3,0,0},{4,5,4},{5,5,1},{6,5,3},{7,5,2},{8,5,3}};
u8 g_aau8StaticRouteTableNode4[8][3]={{1,1,1},{2,2,1},{3,6,4},{4,0,0},{5,6,3},{6,6,1},{7,6,2},{8,6,2}};
u8 g_aau8StaticRouteTableNode5[8][3]={{1,7,4},{2,7,4},{3,3,1},{4,7,3},{5,0,0},{6,7,2},{7,7,1},{8,7,2}};
u8 g_aau8StaticRouteTableNode6[8][3]={{1,4,2},{2,4,2},{3,7,3},{4,4,1},{5,7,2},{6,0,0},{7,7,1},{8,8,1}};
u8 g_aau8StaticRouteTableNode7[8][3]={{1,6,3},{2,6,3},{3,5,2},{4,6,2},{5,5,1},{6,6,1},{7,0,0},{8,8,1}};
u8 g_aau8StaticRouteTableNode8[8][3]={{1,6,3},{2,6,3},{3,7,3},{4,6,2},{5,7,2},{6,6,1},{7,7,1},{8,0,0}};

STRU_LOCAL_ROUTE_LIST_INFO g_struLocalRouteInfo[9]={0};






/********************************函数定义************************************/
/*******************************************************************************
* 函数名称: Wnc_RouteInit
*
* 功能说明: 路由模块初始化
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230601    liujisheng      创建基础版本
*******************************************************************************/
void Wnc_RouteInit()
{
    s32 s32Return = 0;

	memset(&g_struLocalRouteInfo[0],0,9*sizeof(STRU_LOCAL_ROUTE_LIST_INFO));
    return;
}

/*******************************************************************************
* 函数名称: Wnc_RouteAdd
*
* 功能说明: 路由表添加
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230601    liujisheng      创建基础版本
*******************************************************************************/
s16 Wnc_RouteAdd(u16 u16DstId)
{
    STRU_LINK_NODE *pstruTempNode = NULL;    /*创建临时的主链路节点指针*/
    STRU_LINK_NODE *pstruLinkList = NULL;   /*链表*/
	u8 u8i = 0;
	u16 u16DestId = 0;

	pstruLinkList = g_pstruNetMasterRouteList;

	if (1 == my_node_id)
    {
        for (u8i = 0;u8i < 8;u8i++)
        {
            if (my_node_id == g_aau8StaticRouteTableNode1[u8i][0])
            {
                continue;
			}

            u16DestId = g_aau8StaticRouteTableNode1[u8i][0];
			g_struLocalRouteInfo[u16DestId].u16DstId=u16DestId;
			g_struLocalRouteInfo[u16DestId].u16NextSkipId = g_aau8StaticRouteTableNode1[u8i][1];
			g_struLocalRouteInfo[u16DestId].u8SkipNum = g_aau8StaticRouteTableNode1[u8i][2];
			
		}
	}
	else if (2 == my_node_id)
    {
        for (u8i = 0;u8i < 8;u8i++)
        {
            if (my_node_id == g_aau8StaticRouteTableNode2[u8i][0])
            {
                continue;
			}
			#if 0
            pstruTempNode = (STRU_LINK_NODE *)malloc(sizeof(STRU_LINK_NODE));
			memset(pstruTempNode,0,sizeof(STRU_LINK_NODE));
			pstruTempNode->struLocalRouteInfo.u16DstId = g_aau8StaticRouteTableNode2[u8i][0];
			pstruTempNode->struLocalRouteInfo.u16NextSkipId = g_aau8StaticRouteTableNode2[u8i][1];
			pstruTempNode->struLocalRouteInfo.u8SkipNum = g_aau8StaticRouteTableNode2[u8i][2];
			pstruTempNode->pNext = NULL;
            pstruLinkList->pNext = pstruTempNode;
			pstruLinkList = pstruTempNode;
            #endif
            u16DestId = g_aau8StaticRouteTableNode2[u8i][0];
			g_struLocalRouteInfo[u16DestId].u16DstId=u16DestId;
			g_struLocalRouteInfo[u16DestId].u16NextSkipId = g_aau8StaticRouteTableNode2[u8i][1];
			g_struLocalRouteInfo[u16DestId].u8SkipNum = g_aau8StaticRouteTableNode2[u8i][2];			
		}
	}
	else if (3 == my_node_id)
    {
        for (u8i = 0;u8i < 8;u8i++)
        {
            if (my_node_id == g_aau8StaticRouteTableNode3[u8i][0])
            {
                continue;
			}
			#if 0
            pstruTempNode = (STRU_LINK_NODE *)malloc(sizeof(STRU_LINK_NODE));
			memset(pstruTempNode,0,sizeof(STRU_LINK_NODE));
			pstruTempNode->struLocalRouteInfo.u16DstId = g_aau8StaticRouteTableNode3[u8i][0];
			pstruTempNode->struLocalRouteInfo.u16NextSkipId = g_aau8StaticRouteTableNode3[u8i][1];
			pstruTempNode->struLocalRouteInfo.u8SkipNum = g_aau8StaticRouteTableNode3[u8i][2];
			pstruTempNode->pNext = NULL;
            pstruLinkList->pNext = pstruTempNode;
			pstruLinkList = pstruTempNode;
			#endif
            u16DestId = g_aau8StaticRouteTableNode3[u8i][0];
			g_struLocalRouteInfo[u16DestId].u16DstId=u16DestId;
			g_struLocalRouteInfo[u16DestId].u16NextSkipId = g_aau8StaticRouteTableNode3[u8i][1];
			g_struLocalRouteInfo[u16DestId].u8SkipNum = g_aau8StaticRouteTableNode3[u8i][2];

			
		}
	}
	else if (4 == my_node_id)
    {
        for (u8i = 0;u8i < 8;u8i++)
        {
            if (g_u8MyNodeId == g_aau8StaticRouteTableNode4[u8i][0])
            {
                continue;
			}
			#if 0
            pstruTempNode = (STRU_LINK_NODE *)malloc(sizeof(STRU_LINK_NODE));
			memset(pstruTempNode,0,sizeof(STRU_LINK_NODE));
			pstruTempNode->struLocalRouteInfo.u16DstId = g_aau8StaticRouteTableNode4[u8i][0];
			pstruTempNode->struLocalRouteInfo.u16NextSkipId = g_aau8StaticRouteTableNode4[u8i][1];
			pstruTempNode->struLocalRouteInfo.u8SkipNum = g_aau8StaticRouteTableNode4[u8i][2];
			pstruTempNode->pNext = NULL;
            pstruLinkList->pNext = pstruTempNode;
			pstruLinkList = pstruTempNode;
            #endif
            u16DestId = g_aau8StaticRouteTableNode4[u8i][0];
			g_struLocalRouteInfo[u16DestId].u16DstId=u16DestId;
			g_struLocalRouteInfo[u16DestId].u16NextSkipId = g_aau8StaticRouteTableNode4[u8i][1];
			g_struLocalRouteInfo[u16DestId].u8SkipNum = g_aau8StaticRouteTableNode4[u8i][2];			
		}
	}
	else if (5 == my_node_id)
    {
        for (u8i = 0;u8i < 8;u8i++)
        {
            if (g_u8MyNodeId == g_aau8StaticRouteTableNode5[u8i][0])
            {
                continue;
			}
			#if 0
            pstruTempNode = (STRU_LINK_NODE *)malloc(sizeof(STRU_LINK_NODE));
			memset(pstruTempNode,0,sizeof(STRU_LINK_NODE));
			pstruTempNode->struLocalRouteInfo.u16DstId = g_aau8StaticRouteTableNode5[u8i][0];
			pstruTempNode->struLocalRouteInfo.u16NextSkipId = g_aau8StaticRouteTableNode5[u8i][1];
			pstruTempNode->struLocalRouteInfo.u8SkipNum = g_aau8StaticRouteTableNode5[u8i][2];
			pstruTempNode->pNext = NULL;
            pstruLinkList->pNext = pstruTempNode;
			pstruLinkList = pstruTempNode;
            #endif
            u16DestId = g_aau8StaticRouteTableNode5[u8i][0];
			g_struLocalRouteInfo[u16DestId].u16DstId=u16DestId;
			g_struLocalRouteInfo[u16DestId].u16NextSkipId = g_aau8StaticRouteTableNode5[u8i][1];
			g_struLocalRouteInfo[u16DestId].u8SkipNum = g_aau8StaticRouteTableNode5[u8i][2];			
		}
	}
	else if (6 == my_node_id)
    {
        for (u8i = 0;u8i < 8;u8i++)
        {
            if (g_u8MyNodeId == g_aau8StaticRouteTableNode6[u8i][0])
            {
                continue;
			}
			#if 0
            pstruTempNode = (STRU_LINK_NODE *)malloc(sizeof(STRU_LINK_NODE));
			memset(pstruTempNode,0,sizeof(STRU_LINK_NODE));
			pstruTempNode->struLocalRouteInfo.u16DstId = g_aau8StaticRouteTableNode6[u8i][0];
			pstruTempNode->struLocalRouteInfo.u16NextSkipId = g_aau8StaticRouteTableNode6[u8i][1];
			pstruTempNode->struLocalRouteInfo.u8SkipNum = g_aau8StaticRouteTableNode6[u8i][2];
			pstruTempNode->pNext = NULL;
            pstruLinkList->pNext = pstruTempNode;
			pstruLinkList = pstruTempNode;
            #endif
            u16DestId = g_aau8StaticRouteTableNode6[u8i][0];
			g_struLocalRouteInfo[u16DestId].u16DstId=u16DestId;
			g_struLocalRouteInfo[u16DestId].u16NextSkipId = g_aau8StaticRouteTableNode6[u8i][1];
			g_struLocalRouteInfo[u16DestId].u8SkipNum = g_aau8StaticRouteTableNode6[u8i][2];			
		}
	}
	else if (7 == my_node_id)
    {
        for (u8i = 0;u8i < 8;u8i++)
        {
            if (my_node_id == g_aau8StaticRouteTableNode7[u8i][0])
            {
                continue;
			}
			#if 0
            pstruTempNode = (STRU_LINK_NODE *)malloc(sizeof(STRU_LINK_NODE));
			memset(pstruTempNode,0,sizeof(STRU_LINK_NODE));
			pstruTempNode->struLocalRouteInfo.u16DstId = g_aau8StaticRouteTableNode7[u8i][0];
			pstruTempNode->struLocalRouteInfo.u16NextSkipId = g_aau8StaticRouteTableNode7[u8i][1];
			pstruTempNode->struLocalRouteInfo.u8SkipNum = g_aau8StaticRouteTableNode7[u8i][2];
			pstruTempNode->pNext = NULL;
            pstruLinkList->pNext = pstruTempNode;
			pstruLinkList = pstruTempNode;
            #endif
            u16DestId = g_aau8StaticRouteTableNode7[u8i][0];
			g_struLocalRouteInfo[u16DestId].u16DstId=u16DestId;
			g_struLocalRouteInfo[u16DestId].u16NextSkipId = g_aau8StaticRouteTableNode7[u8i][1];
			g_struLocalRouteInfo[u16DestId].u8SkipNum = g_aau8StaticRouteTableNode7[u8i][2];			
		}
	}
	else if (8 == my_node_id)
    {
        for (u8i = 0;u8i < 8;u8i++)
        {
            if (my_node_id == g_aau8StaticRouteTableNode8[u8i][0])
            {
                continue;
			}
			#if 0
            pstruTempNode = (STRU_LINK_NODE *)malloc(sizeof(STRU_LINK_NODE));
			memset(pstruTempNode,0,sizeof(STRU_LINK_NODE));
			pstruTempNode->struLocalRouteInfo.u16DstId = g_aau8StaticRouteTableNode8[u8i][0];
			pstruTempNode->struLocalRouteInfo.u16NextSkipId = g_aau8StaticRouteTableNode8[u8i][1];
			pstruTempNode->struLocalRouteInfo.u8SkipNum = g_aau8StaticRouteTableNode8[u8i][2];
			pstruTempNode->pNext = NULL;
            pstruLinkList->pNext = pstruTempNode;
			pstruLinkList = pstruTempNode;
            #endif
            u16DestId = g_aau8StaticRouteTableNode8[u8i][0];
			g_struLocalRouteInfo[u16DestId].u16DstId=u16DestId;
			g_struLocalRouteInfo[u16DestId].u16NextSkipId = g_aau8StaticRouteTableNode8[u8i][1];
			g_struLocalRouteInfo[u16DestId].u8SkipNum = g_aau8StaticRouteTableNode8[u8i][2];			
		}
	}
#if 0
    /*打印路由表信息*/
	pstruLinkList = g_pstruNetMasterRouteList;
	while (pstruLinkList->pNext)
	{
		pstruLinkList = pstruLinkList->pNext;
			
	}
#endif
    return C_SYS_OK;
}
/*******************************************************************************
* 函数名称: Wnc_RouteDel
*
* 功能说明: 删除目的节点的路由以及与该节点是1跳时且经过该节点的多跳路由
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230601    liujisheng      创建基础版本
*******************************************************************************/
s16 Wnc_RouteDel(u16 u16DstId)
{
    u16 u16Skip = 0;/*到达目的节点跳数*/
	STRU_LINK_NODE *pstruLinkList = NULL;   /*链表*/
	STRU_LINK_NODE *pTempNext = NULL;   /*临时指针*/
	STRU_LINK_NODE *pstruMasterLinkList = NULL; 
	STRU_LINK_NODE *pstruLinkInfo= NULL;

	if((0 == u16DstId)||(u16DstId > C_HL_MAX_NODE_NUM))
	{

		return C_SYS_ERR;

	}
	/*获取到达目的节点跳数*/
	pstruLinkInfo = WNC_GetDstIdRouteInfo(u16DstId);
	if(pstruLinkInfo != NULL)
	{
		u16Skip = pstruLinkInfo->struLocalRouteInfo.u8SkipNum;
	}
	else
	{
		return C_SYS_ERR;
	}
	
    pstruLinkList = g_pstruNetMasterRouteList;

	while (NULL != pstruLinkList->pNext)
	{
		/*删除该节点以及当该节点为1跳邻居时经过该节点的多跳节点*/
		if ((u16DstId == pstruLinkList->pNext->struLocalRouteInfo.u16DstId)||((u16DstId == pstruLinkList->pNext->struLocalRouteInfo.u16NextSkipId)&&(u16Skip == 1)))
		{
			pTempNext = pstruLinkList->pNext;
			pstruLinkList->pNext = pstruLinkList->pNext->pNext;
            if (NULL != pTempNext)
            {
			    free(pTempNext);
				pTempNext = NULL;
            }
			
		}
		else
		{
			pstruLinkList = pstruLinkList->pNext;

		}
	}
	return C_SYS_OK; 

}

/*******************************************************************************
* 函数名称: WNC_GetDstIdRouteInfo
*
* 功能说明: 根据目的节点获取路由信息节点，没找到则返回NULL	
* 参数说明：入参是目的节点ID，出参是节点的路由信息或NULL
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230601    liujisheng      创建基础版本
*******************************************************************************/

STRU_LINK_NODE *WNC_GetDstIdRouteInfo(u16 u16DstId)
{
    STRU_LINK_NODE *pstruLinkList = NULL;   /*链表*/
	
    if (0 == u16DstId)
    {
        return NULL;
    }

    pstruLinkList = g_pstruNetMasterRouteList;

    if (pstruLinkList == NULL)
    {
        return NULL;
    }

    while (NULL != pstruLinkList->pNext)
    { 
        if (u16DstId == pstruLinkList->pNext->struLocalRouteInfo.u16DstId)
        {
            return pstruLinkList->pNext;  
        }
        pstruLinkList = pstruLinkList->pNext;
    }

    return NULL; /*遍历结束，未找到指定路由*/
}

/*******************************************************************************
* 函数名称: WNC_GetNextSkipIdAndSkipNum
*
* 功能说明: 根据目的节点ID查找下一跳节点和跳数，如果没找到，则下一跳节点ID和跳数都填为0
* 参数说明：入参是目的节点ID，出参是到目的节点的下一跳节点ID和跳数
* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230601    liujisheng      创建基础版本
*******************************************************************************/

s32 WNC_GetNextSkipIdAndSkipNum(u16 u16DstId,u16 *pu16NextSkipId,u8 *pu8SkipNum)
{
    STRU_LINK_NODE *pstruLinkList = NULL;   /*链表*/

	*pu16NextSkipId = 0;
	*pu8SkipNum = 0;
    if ((0 == u16DstId)||(C_HL_MAX_NODE_NUM < u16DstId))
    {
        return C_SYS_ERR;
    }
	*pu16NextSkipId = g_struLocalRouteInfo[u16DstId].u16NextSkipId;
	*pu8SkipNum = g_struLocalRouteInfo[u16DstId].u8SkipNum;

    return C_SYS_ERR; /*遍历结束，未找到指定路由*/
}

