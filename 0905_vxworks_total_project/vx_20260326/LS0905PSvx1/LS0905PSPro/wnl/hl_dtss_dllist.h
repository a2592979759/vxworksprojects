/******************************************************************************* 
*  COPYRIGHT DT-LINKTECH CO.,LTD	                        
******************************************************************************** 
* 文件名:   dtss_Dllist.h                                                            
* 功能:     该文件是双向链表功能头文件.                                            
*           双向链表主要用来进行数据的存储访问，
*           用户使用双向链表时需给出指向双向链表的指针;
*           当需要向双向链表里加入节点时还需给出节点的指针。                                       
*                                                                                
* 双向链表实现:                                                                    
*           包括如下的几个函数 
*           包括如下的几个函数 
*           链表读操作：
*           dtss_dllist_addtohead:  此函数功能为在双向链表中插入新的节点到头部。 
*           dtss_dllist_addtotail:  此函数功能为在双向链表中插入新的节点到尾部。   
*           dtss_dllist_addtoprev: 此函数功能为在双向链表中插入新的节点到旧节点前。
*           dtss_dllist_addtonext: 此函数功能为在双向链表中插入新的节点到旧节点后。
*           dtss_dllist_delet：此函数功能为在双向链表中删除给定的节点。
*           
*           对链表节点的读操作用宏定义实现,宏定义见头文件：
*           pDllist是双向链表指针,pDllistNode双向链表节点。
*           dtss_dllist_head(pDllist)   
*           dtss_dllist_tail(pDllist)   
*           dtss_dllist_next(pDllistNode)   
*           dtss_dllist_prev(pDllistNode)   
*           dtss_dllist_isempty(pDllist)
*
* 版本:                                                                           
* 编写日期: （15/11/2005）                                                                 
* 说明:                                             
*                                                                                
* 修改历史:                                                                      
*  <date>          <Updated  by>          <Reason Id>          <Multi  Text>        
                      
*******************************************************************************/ 
/******************************** 头文件保护开头 *****************************/

#ifndef HL_DTSS_DLLIST_H
#define HL_DTSS_DLLIST_H
/********************************* 头文件包含 ********************************/
/******************************** 宏和常量定义 *******************************/

#include "hl_dtss_comm.h"

/* defines */
#ifdef __cplusplus
extern "C" {
#endif
    
#define DLLIST_TRUE       DTSS_TRUE         /* for booleans */
#define DLLIST_FALSE      DTSS_FALSE         /* for booleans */
    
#define DLLIST_OK         DTSS_OK         /* ok */
#define DLLIST_ERROR      DTSS_ERROR         /* failed, general */

typedef struct DTSS_DLLIST_STRUCT DTSS_DLLIST_T;      /* double link list struct */
typedef struct DTSS_DLLIST_NODE   DTSS_DLLIST_NODE_T;   /* double link list node struct */

struct DTSS_DLLIST_NODE                /* node in double link list */
{
    DTSS_DLLIST_NODE_T *pstNext;       /* pstNext node in list */
    DTSS_DLLIST_NODE_T *pstPrev;       /* pstPrev node in list */
};

struct DTSS_DLLIST_STRUCT
{
    DTSS_DLLIST_NODE_T *pstHead;       /* first node in list */
    DTSS_DLLIST_NODE_T *pstTail;       /* last node in list */
    INT32 u32Count;     /* number of nodes */
    
};
/*double link init*/
INT32 dtss_dllist_init
(
    DTSS_DLLIST_T  **pstDLList          /* double link list pointer*/
);

/*double link list write functions begin*/
INT32 dtss_dllist_addtohead
(
    DTSS_DLLIST_T  *pstDLList,         /* double link list point*/
    DTSS_DLLIST_NODE_T  *pstNewNode    /* node to add */
);

INT32 dtss_dllist_addtotail
(
    DTSS_DLLIST_T  *pstDLList,         /* double link list point*/
    DTSS_DLLIST_NODE_T  *pstNewNode    /* node to add */
);

INT32 dtss_dllist_addtoprev
(
    DTSS_DLLIST_T       *pstDLList,    /* double link list point*/
    DTSS_DLLIST_NODE_T  *pstOldNode,   /* Given old NODE    */
    DTSS_DLLIST_NODE_T  *pstNewNode    /* new NODE to add */
);

INT32 dtss_dllist_addtonext
(
    DTSS_DLLIST_T  *pstDLList,         /* double link list point*/
    DTSS_DLLIST_NODE_T  *pstOldNode,   /* Given old NODE  */
    DTSS_DLLIST_NODE_T  *pstNewNode    /* new NODE to add */
);

INT32 dtss_dllist_delet
(
    DTSS_DLLIST_T  *pstDLList,         /* double link list point*/
    DTSS_DLLIST_NODE_T  *pstDelNode    /* node to be del*/
);

INT32 dtss_dllist_count
(
    DTSS_DLLIST_T *pstDLList
);

INT32 dtss_dllist_destroy
(
    DTSS_DLLIST_T  **pstDLList          /* double link list pointer*/
);


/*double link list write functions end*/

/*double link list read  functions begin*/
#define dtss_dllist_head(l)       (((DTSS_DLLIST_T*)(l))->pstHead)
#define dtss_dllist_tail(l)       (((DTSS_DLLIST_T*)(l))->pstTail)
#define dtss_dllist_next(n)       (((DTSS_DLLIST_NODE_T*)(n))->pstNext)
#define dtss_dllist_prev(n)       (((DTSS_DLLIST_NODE_T*)(n))->pstPrev)
#define dtss_dllist_isempty(l)    (((((DTSS_DLLIST_T*)(l))->pstHead == NULL) &&(((DTSS_DLLIST_T*)(l))->pstTail == NULL))?DTSS_TRUE:DTSS_FALSE )
/*double link list read  functions end*/
#ifdef __cplusplus
}
#endif
#endif /* HL_DTSS_DLLIST_H */

/********************************************************************30**
 
  
*********************************************************************31*/

/********************************************************************40**
  
        Notes:
  
*********************************************************************41*/

/********************************************************************50**

*********************************************************************51*/

  
/********************************************************************60**
  
        Revision history:
  
*********************************************************************61*/
  
/********************************************************************70**

  version                       description
----------- ----- ----  ------------------------------------------------

*********************************************************************71*/
