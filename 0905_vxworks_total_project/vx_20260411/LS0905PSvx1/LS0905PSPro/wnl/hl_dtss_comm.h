
/******************************** 头文件保护开头 *****************************/

#ifndef HL_DTSS_COMM_H
#define HL_DTSS_COMM_H
/********************************* 头文件包含 ********************************/
//#include <memory.h>
//#include <malloc.h>
//#include "sp_api.h"
/******************************** 宏和常量定义 *******************************/
/* defines */
#ifdef __cplusplus
extern "C" {
#endif

/*  common define   */

/*  define true and false */
#define DTSS_TRUE   1
#define DTSS_FALSE  0


/* dt standard module return value define */
#define DTSS_SUCCESS         0
#define DTSS_FAILED         -1



#ifndef DTSS_OK
    #define DTSS_OK          0
#endif

#ifndef DTSS_ERROR
   #define DTSS_ERROR       (-1)
#endif

//typedef	char    INT8;
typedef	short   INT16;
typedef	int     INT32;

typedef	unsigned char   UINT8;
typedef	unsigned short  UINT16;
//typedef	unsigned int    UINT32;

typedef	char	CHAR;
typedef	short   SHORT;
//typedef	long    LONG;

typedef	unsigned char	UCHAR;
typedef unsigned short	USHORT;
typedef	unsigned int	UINT;
//typedef unsigned long	ULONG;

//typedef void  VOID;

//typedef	int     BOOL;
typedef	int     STATUS;

#ifndef NULL
#define NULL    0
#endif

#ifndef cpss_mem_memcpy
#define cpss_mem_memcpy memcpy
#endif
#ifndef cpss_mem_memset
#define cpss_mem_memset memset
#endif
#ifndef cpss_mem_memcmp
#define cpss_mem_memcmp memcmp
#endif
#ifndef cpss_mem_malloc
#define cpss_mem_malloc malloc
#endif
#ifndef cpss_mem_free
#define cpss_mem_free  free
#endif

#ifdef __cplusplus
}
#endif


#endif   /* HL_DTSS_COMM_H */