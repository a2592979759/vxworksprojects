/* prjConfig.c - dynamicaly generated configuration file */


/*
GENERATED: Tue Apr 09 10:12:13 +0900 2024
DO NOT EDIT - file is regenerated whenever the project changes.
This file contains the non-BSP system initialization code
for Create a bootable VxWorks image (custom configured).
*/


/* includes */

#include <vxWorks.h>
#include <config.h>
#include <cacheLib.h>
#include <classLib.h>
#include <excLib.h>
#include <fioLib.h>
#include <hwif/vxbus/vxBus.h>
#include <hwif/vxbus/vxbPlbLib.h>
#include <intLib.h>
#include <isrDeferLib.h>
#include <lstLib.h>
#include <memLib.h>
#include <objLib.h>
#include <private/cpcLibP.h>
#include <private/eventDefsP.h>
#include <private/eventPointStubLibP.h>
#include <private/excLibP.h>
#include <private/isrLibP.h>
#include <private/kernelLibP.h>
#include <private/offsetsP.h>
#include <private/qLibP.h>
#include <private/vmLibP.h>
#include <private/workQLibP.h>
#include <rebootLib.h>
#include <semLib.h>
#include <string.h>
#include <sysLib.h>
#include <taskLib.h>
#include <tickLib.h>
#include <usrConfig.h>
#include <vmLib.h>
#include <vxAtomicLib.h>
#include <vxBusLib.h>
#include <vxWorks.h>
#include <vxbTimerLib.h>


/* imports */

IMPORT char etext [];                   /* defined by loader */
IMPORT char end [];                     /* defined by loader */
IMPORT char edata [];                   /* defined by loader */

/* forward declarations */

IMPORT void vxbArmGenIntCtlrRegister (void);
IMPORT void armMpCoreTimerDrvRegister(void);
IMPORT void vxbZynqSioRegister (void);
IMPORT void vxbZynqTimerDrvRegister(void);
IMPORT STATUS eventPointStubLibInit (void);
IMPORT void semBCreateLibInit (void);
IMPORT void taskCreateLibInit (void);
IMPORT STATUS vxbDelayLibInit (void);
IMPORT STATUS vxbSysClkLibInit (void);
IMPORT STATUS vxIpiLibInit (void);


/* BSP_STUBS */



/* configlettes */

#include <sysComms.c>
#include <edrStub.c>
#include <hwif/hwMemAlloc.uc>
#include <hwif/vxbVerChk.uc>
#include <sysClkInit.c>
#include <usrBootHwInit.c>
#include <usrCache.c>
#include <usrIsrDefer.c>
#include <usrKernel.c>
#include <usrKernelStack.c>
#include <usrMmuInit.c>
#include <usrSemLib.c>
#include <usrSmp.c>
#include <usrStartup.c>
#include <usrSysHwInit2.c>
#include <usrVxbSioChanUtil.c>
#include <usrVxbTimerSys.c>


/******************************************************************************
*
* usrInit - pre-kernel initialization
*/

void usrInit (int startType)
    {
    sysStart (startType);               /* clear BSS and set up the vector table base address. */
    usrBootHwInit ();                   /* call usrBootHwInit() routine */
    cacheLibInit (USER_I_CACHE_MODE, USER_D_CACHE_MODE); /* include cache support */
    excVecInit ();                      /* exception handling */
    sysHwInit ();                       /* call the BSPs sysHwInit routine during system startup */
    usrCacheEnable ();                  /* optionally enable caches */
    objLibInit ((OBJ_ALLOC_FUNC)FUNCPTR_OBJ_MEMALLOC_RTN, (OBJ_FREE_FUNC)FUNCPTR_OBJ_MEMFREE_RTN, OBJ_MEM_POOL_ID, OBJ_LIBRARY_OPTIONS); /* object management */
    semLibInit ();                      /* semaphore support infrastructure */
                                        /* mutex semaphores */
    classLibInit ();                    /* object class management */
    usrKernelInit (VX_GLOBAL_NO_STACK_FILL); /* context switch and interrupt handling (DO NOT REMOVE). */
    }



/******************************************************************************
*
* usrToolsInit - software development tools
*/

void usrToolsInit (void)
    {
    eventPointStubLibInit ();           /* stub eventpoint implementation */
    }



/******************************************************************************
*
* usrKernelCreateInit - object creation routines
*/

void usrKernelCreateInit (void)
    {
    semDeleteLibInit ();                /* semaphore deletion routines */
    taskCreateLibInit ();               /* Capability to dynamically instantiate and delete tasks */
    }



/******************************************************************************
*
* usrKernelCoreInit - core kernel facilities
*/

void usrKernelCoreInit (void)
    {
                                        /* binary semaphores */
                                        /* reader/writer semaphores */
    }



/******************************************************************************
*
* usrIosCoreInit - core I/O system
*/

void usrIosCoreInit (void)
    {
    usrIsrDeferInit ();                 /* ISR deferral facility */
    }



/******************************************************************************
*
* usrIosExtraInit - extended I/O system
*/

void usrIosExtraInit (void)
    {
    excInit (MAX_ISR_JOBS);             /* interrupt-level job facility */
    }



/******************************************************************************
*
* usrRoot - entry point for post-kernel initialization
*/

void usrRoot (char *pMemPoolStart, unsigned memPoolSize)
    {
    usrKernelCoreInit ();               /* core kernel facilities */
    memPartLibInit (pMemPoolStart, memPoolSize); /* core memory partition manager */
                                        /* basic MMU component */
    usrMmuInit ((VIRT_ADDR) pMemPoolStart, memPoolSize); /* MMU global map support */
    usrKernelCreateInit ();             /* object creation routines */
    edrStubInit ();                     /* protected error log stub initialization */
    kernelIdleTaskActivate();           /* Add Idle Tasks Support (SMP Only) */
    usrSysHwInit2();                    /* call the usrSysHwInit2 routine during system startup */
    sysClkInit ();                      /* System clock component */
    vxIpiLibInit ();                    /* Inter Processor Interrupts for SMP and AMP */
    cpcInit ();                         /* CPUs Cross-Processor Call (SMP Only) */
    usrIosCoreInit ();                  /* core I/O system */
    usrIosExtraInit ();                 /* extended I/O system */
    usrSmpInit ();                      /* Enable multi-processor capability of the kernel */
    usrToolsInit ();                    /* software development tools */
    usrAppInit ();                      /* call usrAppInit() (in your usrAppInit.c project file) after startup. */
    }



/******************************************************************************
*
* hardWareInterFaceBusInit - bus-subsystem initialization
*/

void hardWareInterFaceBusInit (void)
    {
    vxbLibInit();                       /* vxBus Library Initialization */
    plbRegister();                      /* Processor Local Bus */
    vxbZynqSioRegister();               /* Zynq-7000 SIO support */
    vxbArmGenIntCtlrRegister();         /* ARM Generic Interrupt Controller driver */
    armMpCoreTimerDrvRegister();        /* ARM MPCore timer driver */
    vxbZynqTimerDrvRegister();          /* XILINX ZYNQ7K timer driver */
    }



/******************************************************************************
*
* hardWareInterFaceInit - Hardware Interface Initialization
*/

void hardWareInterFaceInit (void)
    {
    hwMemLibInit(); hwMemPoolCreate(&hwMemPool[0], HWMEM_POOL_SIZE); /* Init pre-kernel memory allocation globally */
                                        /* Pre-Kernel Memory Allocation */
    usrVxbTimerSysInit();               /* vxBus Timer Support */
    hardWareInterFaceBusInit();         /* vxBus subsystem */
    vxbInit();                          /* vxBus Library Activation */
    vxbSysClkLibInit();                 /* vxBus Sys Clk Support */
    vxbDelayLibInit();                  /* vxBus Delay Timer Support */
    }



/******************************************************************************
*
* vxbDevInit - Device initialization post kernel
*/

STATUS vxbDevInit (void)
    {
    return(vxbDevInitInternal ());      /* vxbus device initialization */
    }



/******************************************************************************
*
* vxbDevConnect - vxBus Device Connect post kernel
*/

STATUS vxbDevConnect (void)
    {
    return (vxbDevConnectInternal ());  /* vxbus device connection */
    }

