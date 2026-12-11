/******************************************************************************* 
*  COPYRIGHT DT-LINKTECH CO.,LTD	                        
******************************************************************************** 
* 文件名:   dtss_Dllist.c                                                            
* 功能:     该文件是双向链表功能实现文件.                                            
*           双向链表主要用来进行数据的存储访问，
*           用户使用双向链表时需给出指向双向链表的指针;
*           当需要向双向链表里加入节点时还需给出节点的指针。                                       
*                                                                                
* 双向链表实现:                                                                    
*           包括如下的几个函数 
*           链表写操作：
*           dtss_dllist_addtohead:  此函数功能为在双向链表中插入新的节点到头部。 
*           dtss_dllist_addtotail:  此函数功能为在双向链表中插入新的节点到尾部。   
*           dtss_dllist_addtoprev: 此函数功能为在双向链表中插入新的节点到老节点前。
*           dtss_dllist_addtonext: 此函数功能为在双向链表中插入新的节点到老节点尾。
*           dtss_dllist_delet：此函数功能为在双向链表中删除给定的节点。
*           dtss_dllist_count: 此函数功能为在双向链表中已插入的节点个数。
*           
*           对链表节点的读操作用宏定义实现,宏定义见头文件：
*           l是链表指针。
*           DTSS_DLLIST_HEAD(l) 
*           DTSS_DLLIST_TAIL(l)
*           DTSS_DLLIST_NEXT(l)
*           DTSS_DLLIST_PREV(l)
*           DTSS_DLLIST_LEN(l)    
* 版本:                                                                           
* 编写日期: （15/11/2013）                                                                 
* 说明:                                             
*                                                                                
* 修改历史:                                                                      
                 
                                                                                 
*******************************************************************************/ 
/******************************* 包含文件声明 ********************************/
#include "hl_dtss_comm.h"    
#include "hl_dtss_dllist.h"       /* dtss double link list functions */
#include "sys_type_def.h"    
//#include "sp_vos.h"

/******************************* 局部函数原型声明 ****************************/

/* local defines */

#if 0
/* local externs */
INT32 dtss_dllist_init
(
    DTSS_DLLIST_T  **pstDLList          /* double link list pointer*/
);

INT32 dtss_dllist_destroy
(
    DTSS_DLLIST_T  **pstDLList          /* double link list pointer*/
);
INT32 dtss_dllist_addtohead
(
    DTSS_DLLIST_T  *pstDLList,          /* double link list pointer*/
    DTSS_DLLIST_NODE_T  *pstNewNode     /* node to add */
);

INT32 dtss_dllist_addtotail
(
    DTSS_DLLIST_T  *pstDLList,          /* double link list pointer*/
    DTSS_DLLIST_NODE_T  *pstNewNode     /* node to add */
);

INT32 dtss_dllist_addtoprev
(
    DTSS_DLLIST_T       *pstDLList,     /* double link list pointer*/
    DTSS_DLLIST_NODE_T  *pstNewNode,    /* new NODE to add */
    DTSS_DLLIST_NODE_T  *pstOldNode     /* Prv NODE */
);

INT32 dtss_dllist_addtonext
(
    DTSS_DLLIST_T  *pstDLList,          /* double link list pointer*/
    DTSS_DLLIST_NODE_T   *pstOldNode,   /* old node  */
    DTSS_DLLIST_NODE_T  *pstNewNode     /* new NODE to add */
);

INT32 dtss_dllist_delet
(
    DTSS_DLLIST_T  *pstDLList,          /* double link list pointer*/
    DTSS_DLLIST_NODE_T  *pstDelNode     /* node to be del*/
);
#endif

/* forward references */

/* functions in other modules */

/* variable declarations */

/* variable declarations */

/*
*  support functions
*/

/******************************************************************************     
* 函数名称: dtss_dllist_init                                                   
* 功    能: 双向链表初始化                                                           
* 函数类型:                                                                         
* 参    数:                                                                         
* 参数名称:      类型                   输入/输出             描述                         
* pstDLList,   DTSS_DLLIST_T**          输入/输出       指向将要初始化的双向链表结构体指针的指针                 
* 函数返回:    C_SYS_OK(C_SYS_ERR)                                  
* 说    明:                                                                         
******************************************************************************/  
INT32 dtss_dllist_init
(
    DTSS_DLLIST_T  **pstDLList          /* double link list pointer*/
)
{
    /*为双向链表结构体申请内存空间*/
	(*pstDLList) = (DTSS_DLLIST_T *)malloc(sizeof(DTSS_DLLIST_T));
    if ((*pstDLList) == NULL)
    {
        return C_SYS_ERR; 
    }
	
    // SP_BasePrint("[%s:%d] dtss_dllist_init  Malloc size = [%d]  address = [%x]\n", __FILE__, __LINE__, sizeof(DTSS_DLLIST_T),(*pstDLList));  
	
    (*pstDLList)->pstHead = NULL;   /* initialize head */
    (*pstDLList)->pstTail = NULL;   /* initialize tail */
    (*pstDLList)->u32Count = 0;
    
    return C_SYS_OK; 
}

/******************************************************************************     
* 函数名称: dtss_dllist_destroy                                                   
* 功    能: 释放双向链表结构体申请的内存空间                                                          
* 函数类型:                                                                         
* 参    数:                                                                         
* 参数名称:      类型                   输入/输出             描述                         
* pstDLList,   DTSS_DLLIST_T**          输入/输出       指向将要释放的双向链表结构体指针的指针                 
* 函数返回:    C_SYS_OK(C_SYS_ERR)                                  
* 说    明:                                                                         
******************************************************************************/  
INT32 dtss_dllist_destroy
(
    DTSS_DLLIST_T  **pstDLList          /* double link list pointer*/
)
{
    if(NULL != (*pstDLList))
    {
        (*pstDLList)->pstHead = NULL;
        (*pstDLList)->pstTail = NULL;
        (*pstDLList)->u32Count = 0;

        free((*pstDLList));
		
        // SP_BasePrint("[%s:%d] dtss_dllist_destroy    address = [%x]\n", __FILE__, __LINE__, (*pstDLList));  
        (*pstDLList) = NULL;
        return C_SYS_OK;
    }
    else
    {
        return C_SYS_ERR;
    }
}

/******************************************************************************     
* 函数名称: dtss_dllist_addtotail                                                   
* 功    能: 增加一个节点到双向链表的尾部                                                           
* 函数类型:                                                                         
* 参    数:                                                                         
* 参数名称:      类型                   输入/输出      描述                         
* pstDLList,   DTSS_DLLIST_T*            输入          双向链表指针                   
* pstNewNode   DTSS_DLLIST_NODE_T*       输入          新节点                   
* 函数返回:    C_SYS_OK(C_SYS_ERR)                                     
* 说    明:                                                                         
******************************************************************************/  
INT32 dtss_dllist_addtotail
(
    DTSS_DLLIST_T       *pstDLList,     /* double link list pointer*/
    DTSS_DLLIST_NODE_T  *pstNewNode     /* node to add */
)
{
    if ((pstDLList == NULL)
        ||(pstNewNode == NULL))
        return C_SYS_ERR; 

    /*链表中结点数加1 */
    pstDLList->u32Count++;

    /*清空插入结点指向前后结点的指针*/
    pstNewNode->pstNext = NULL;
    pstNewNode->pstPrev = NULL;

    /*将双向链表的原有尾指针赋值将要插入结点的前结点指针 */
    pstNewNode->pstPrev = pstDLList->pstTail;

    /*双向链表结构体中尾结点指针更新 */
    pstDLList->pstTail =  pstNewNode;

    /*链表尾指针是NULL,说明是空链表 */
    if (NULL == pstNewNode->pstPrev)
    {
        pstDLList->pstHead = pstNewNode;
        return C_SYS_OK; 
    }

    pstNewNode->pstPrev->pstNext = pstNewNode;
    return C_SYS_OK; 
} /* end of dtss_dllist_addtotail */

/******************************************************************************     
* 函数名称: dtss_dllist_addtohead                                                 
* 功    能: 增加一个节点到双向链表的头部                                                           
* 函数类型:                                                                         
* 参    数:                                                                         
* 参数名称:      类型                   输入/输出      描述                         
* pstDLList,   DTSS_DLLIST_T*            输入          双向链表指针                
* pstNewNode   DTSS_DLLIST_NODE_T*       输入          新节点                   
* 函数返回:    C_SYS_OK(C_SYS_ERR)                                     
* 说    明:                                                                         
******************************************************************************/  
INT32 dtss_dllist_addtohead
(
    DTSS_DLLIST_T  *pstDLList,     /* double link list pointer*/
    DTSS_DLLIST_NODE_T  *pstNewNode     /* node to add */
)
{
    if ((pstDLList == NULL)
        ||(pstNewNode == NULL))
        return C_SYS_ERR; 

    /*链表中结点数加1 */
    pstDLList->u32Count++;

    /*清空插入结点指向前后结点的指针*/
    pstNewNode->pstPrev = NULL;
    pstNewNode->pstNext = NULL;

    /*将双向链表的原有头指针赋值给将要插入结点的后结点指针 */
    pstNewNode->pstNext = pstDLList->pstHead;

    /*双向链表结构体中头结点指针更新 */
    pstDLList->pstHead = pstNewNode;

    /*链表头指针是NULL,说明是空链表 */
    if (NULL == pstNewNode->pstNext)
    {
        pstDLList->pstTail = pstNewNode;
        return C_SYS_OK; 
    }
    pstNewNode->pstNext->pstPrev = pstNewNode;
    return C_SYS_OK; 
} /* end of dtss_dllist_addtohead */

/******************************************************************************     
* 函数名称: dtss_dllist_addtoprev                                                 
* 功    能: 增加一个节点到双向链表的一个老节点前                                                           
* 函数类型:                                                                         
* 参    数:                                                                         
* 参数名称:      类型                   输入/输出      描述                         
* pstDLList,   DTSS_DLLIST_T*            输入          双向链表指针                
* pstNewNode   DTSS_DLLIST_NODE_T*       输入          新节点   
* pstOldNode   DTSS_DLLIST_NODE_T*       输入          前节点
* 函数返回:    C_SYS_OK(C_SYS_ERR)                                     
* 说    明:                                                                         
******************************************************************************/  
INT32 dtss_dllist_addtoprev
(
    DTSS_DLLIST_T       *pstDLList,     /* double link list pointer*/
    DTSS_DLLIST_NODE_T  *pstOldNode,    /* old NODE    */
    DTSS_DLLIST_NODE_T  *pstNewNode     /* new NODE to add */
)
{
    if ((pstDLList == NULL)
        ||(pstNewNode == NULL)
        ||(pstOldNode == NULL))
        return C_SYS_ERR; 

    /*链表中结点数加1 */
    pstDLList->u32Count++;

    /*清空插入结点指向前后结点的指针 */
    pstNewNode->pstNext = NULL;
    pstNewNode->pstPrev = NULL;

    pstNewNode->pstNext = pstOldNode;
    pstNewNode->pstPrev = pstOldNode->pstPrev;

    if (pstNewNode->pstPrev != NULL)
    {
        pstNewNode->pstPrev->pstNext = pstNewNode;
    }

    pstNewNode->pstNext->pstPrev = pstNewNode;

    if (pstDLList->pstHead == pstOldNode)
    {
        pstDLList->pstHead = pstNewNode;
    }

    return C_SYS_OK;
}

/******************************************************************************     
* 函数名称: dtss_dllist_addtonext                                                 
* 功    能: 增加一个节点到双向链表的老节点后                                                           
* 函数类型:                                                                         
* 参    数:                                                                         
* 参数名称:      类型                   输入/输出      描述                         
* pstDLList,   DTSS_DLLIST_T*            输入          双向链表指针                
* pstOldNode   DTSS_DLLIST_NODE_T*       输入          老节点   
* pstNewNode   DTSS_DLLIST_NODE_T*       输入          新节点
* 函数返回:    C_SYS_OK(C_SYS_ERR)                                     
* 说    明:                                                                         
******************************************************************************/  
INT32 dtss_dllist_addtonext
(
    DTSS_DLLIST_T  *pstDLList,         /* double link list pointer*/
    DTSS_DLLIST_NODE_T  *pstOldNode,   /* old node  */
    DTSS_DLLIST_NODE_T  *pstNewNode    /* new NODE to add */
)
{
    if ((pstDLList == NULL)
        ||(pstNewNode == NULL))
        return C_SYS_ERR; 

    /*链表中结点数加1 */
    pstDLList->u32Count++;

    /*清空插入结点指向前后结点的指针 */
    pstNewNode->pstNext = NULL;
    pstNewNode->pstPrev = NULL;

    pstNewNode->pstPrev = pstOldNode;
    pstNewNode->pstNext = pstOldNode->pstNext;

    pstNewNode->pstPrev->pstNext = pstNewNode;
    if (pstNewNode->pstNext != NULL)
    {
        pstNewNode->pstNext->pstPrev = pstNewNode;
    }

    if (pstDLList->pstTail == pstOldNode)
    {
        pstDLList->pstTail = pstNewNode;
    }

    return C_SYS_OK;
}

/******************************************************************************     
* 函数名称: dtss_dllist_del                                               
* 功    能: 删除表中的一个节点                                                           
* 函数类型:                                                                         
* 参    数:                                                                         
* 参数名称:      类型                   输入/输出      描述                         
* pstDLList,   DTSS_DLLIST_T*            输入          双向链表指针                
* pstDelNode   DTSS_DLLIST_NODE_T*       输入          将删除节点   
* 函数返回:    C_SYS_OK(C_SYS_ERR)                                     
* 说    明:                                                                         
******************************************************************************/  
INT32 dtss_dllist_delet
(
    DTSS_DLLIST_T  *pstDLList,     /* double link list pointer*/
    DTSS_DLLIST_NODE_T  *pstDelNode     /* node to be del*/
)
{
    if ((pstDLList == NULL)
        ||(pstDelNode == NULL))
        return C_SYS_ERR; 

    /*1、如果给定双向链表只有一个结点*/
    if ( pstDLList->pstHead == pstDLList->pstTail)
    {
        pstDLList->pstHead =  pstDLList->pstTail = NULL;
        pstDLList->u32Count = 0;
        return C_SYS_OK;
    }

    /*双向链表中结点数目减1*/
    pstDLList->u32Count--;

    /*2、如果要删除的结点是头结点*/
    if (pstDLList->pstHead == pstDelNode)
    {
        if (pstDelNode->pstNext != NULL)
            pstDelNode->pstNext->pstPrev = NULL;

        pstDLList->pstHead = pstDelNode->pstNext;
        pstDelNode->pstNext = pstDelNode->pstPrev = NULL;
        return C_SYS_OK;
    }

    /*3、如果要删除的结点是尾结点*/
    if (pstDLList->pstTail == pstDelNode)
    {
        if (pstDelNode->pstPrev != NULL)
            pstDelNode->pstPrev->pstNext = NULL;

        pstDLList->pstTail = pstDelNode->pstPrev;
        pstDelNode->pstNext = pstDelNode->pstPrev = NULL;
        return C_SYS_OK;
    }

    /*4、修改删除结点前后结点所指的结点*/
    pstDelNode->pstPrev->pstNext = pstDelNode->pstNext;
    pstDelNode->pstNext->pstPrev = pstDelNode->pstPrev;

    /*5、清空删除结点指向前后结点的指针*/
    pstDelNode->pstNext = pstDelNode->pstPrev = NULL;

    return C_SYS_OK;
}/*end of dtss_dllist_delet*/

/**************************************end of dtss_dllist.c*********************************/
