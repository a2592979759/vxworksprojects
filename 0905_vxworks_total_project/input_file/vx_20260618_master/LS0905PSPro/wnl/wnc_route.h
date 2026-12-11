/***************************************
******湖南国科锐承电子科技有限公司******
*功能：定义MAC公共结构体
*创建/修改时间   创建者     
* 20230526       liujisheng    
***************************************/
#ifndef WNC_ROUTE_H
#define WNC_ROUTE_H

#include "hl_com.h"

/*本地路由相关信息*/
typedef struct tag_STRU_LOCAL_ROUTE_LIST_INFO
{
    u16 u16DstId;        /*目的节点ID*/
	u16 u16NextSkipId;   /*下一跳节点ID*/
	u8  u8SkipNum;      /*到目的节点的跳数*/
	u8  u8RouteLife;     /*路由生存期*/
	u8  au8Reserved[2];  /*预留*/
}STRU_LOCAL_ROUTE_LIST_INFO;

typedef struct tag_STRU_LINK_NODE
{
    STRU_LOCAL_ROUTE_LIST_INFO struLocalRouteInfo;
	struct tag_STRU_LINK_NODE *pNext;
}STRU_LINK_NODE;


































#endif /*WNC_ROUTE_H*/