/* prjConfig.c - dynamicaly generated configuration file */


/*
GENERATED: Wed Mar 16 12:11:58 +0900 2022
DO NOT EDIT - file is regenerated whenever the project changes.
This file contains the non-BSP system initialization code
for Create a bootable VxWorks image (custom configured).
*/


/* includes */

#include <vxWorks.h>
#include <config.h>
#include <../src/hwif/h/end/vxbZynq7kGemEnd.h>
#include <../src/hwif/h/mii/genericPhy.h>
#include <../src/hwif/h/mii/miiBus.h>
#include <applUtilLib.h>
#include <cacheLib.h>
#include <classLib.h>
#include <configNet.h>
#include <dosFsLib.h>
#include <drv/erf/erfLib.h>
#include <drv/manager/device.h>
#include <endLib.h>
#include <envLib.h>
#include <excLib.h>
#include <fioLib.h>
#include <fsEventUtilLib.h>
#include <fsMonitor.h>
#include <ftpLib.h>
#include <hashLib.h>
#include <hookLib.h>
#include <hostLib.h>
#include <hwif/vxbus/vxBus.h>
#include <hwif/vxbus/vxbPlbLib.h>
#include <hwif/vxbus/vxbSdLib.h>
#include <intLib.h>
#include <ioLib.h>
#include <iosLib.h>
#include <isrDeferLib.h>
#include <jobQueueLib.h>
#include <logLib.h>
#include <lstLib.h>
#include <m2IfLib.h>
#include <math.h>
#include <memLib.h>
#include <msgQLib.h>
#include <muxLib.h>
#include <net/mbuf.h>
#include <netBufLib.h>
#include <netDrv.h>
#include <netLib.h>
#include <objLib.h>
#include <private/eventDefsP.h>
#include <private/eventPointStubLibP.h>
#include <private/excLibP.h>
#include <private/fioLibP.h>
#include <private/ftpLibP.h>
#include <private/funcBindP.h>
#include <private/isrLibP.h>
#include <private/jobLibP.h>
#include <private/kernelBaseLibP.h>
#include <private/kernelLibP.h>
#include <private/offsetsP.h>
#include <private/poolLibP.h>
#include <private/qLibP.h>
#include <private/timerLibP.h>
#include <private/vxMemProbeLibP.h>
#include <private/workQLibP.h>
#include <rawFsLib.h>
#include <remLib.h>
#include <selectLib.h>
#include <semLib.h>
#include <sigLib.h>
#include <sigevent.h>
#include <stdio.h>
#include <string.h>
#include <sysLib.h>
#include <taskHookLib.h>
#include <taskLib.h>
#include <taskUtilLib.h>
#include <tffs/backgrnd.h>
#include <tffs/dosformt.h>
#include <tffs/fatlite.h>
#include <tffs/flbase.h>
#include <tffs/flbuffer.h>
#include <tffs/flcustom.h>
#include <tffs/flflash.h>
#include <tffs/flsocket.h>
#include <tffs/flsysfun.h>
#include <tffs/flsystem.h>
#include <tffs/fltl.h>
#include <tffs/pcic.h>
#include <tffs/reedsol.h>
#include <tffs/stdcomp.h>
#include <tffs/tffsDrv.h>
#include <tickLib.h>
#include <time.h>
#include <ttyLib.h>
#include <tyLib.h>
#include <usrConfig.h>
#include <usrLib.h>
#include <vxAtomicLib.h>
#include <vxBusLib.h>
#include <vxLib.h>
#include <vxWorks.h>
#include <vxbTimerLib.h>
#include <wdLib.h>


/* imports */

IMPORT char etext [];                   /* defined by loader */
IMPORT char end [];                     /* defined by loader */
IMPORT char edata [];                   /* defined by loader */

/* forward declarations */

IMPORT void vxbArmGenIntCtlrRegister (void);
IMPORT void armMpCoreTimerDrvRegister(void);
IMPORT void vxbMmcStorageRegister(void);
IMPORT void vxbSdStorageRegister(void);
IMPORT void vxbZynqSioRegister (void);
IMPORT void zynqSdhcRegister(void);
IMPORT void bootApp ();
IMPORT STATUS bootElfInit ();
IMPORT STATUS bootEndSupportInit ();
IMPORT STATUS bootAppExcInit ();
IMPORT STATUS bootFsLoadInit (); IMPORT STATUS bootFsDevCheckConfig (BOOL, UINT32, UINT32);
IMPORT STATUS bootFtpLoadInit ();
IMPORT STATUS bootAppInit (BOOL delayedInit, BOOL disableMmuBeforeEntry);
IMPORT STATUS bootAppMemInit (void *);
IMPORT STATUS bootNetLoadInit ();
IMPORT STATUS bootRshLoadInit ();
IMPORT STATUS bootAppShellInit ();
IMPORT STATUS bootTftpLoadInit ();
IMPORT void vxbDmaLibInit(void);
IMPORT void endEtherHdrInit (void);
IMPORT STATUS eventPointStubLibInit (void);
extern STATUS logInit (int, int, BOOL);
IMPORT STATUS hostnameSetup (char * );
IMPORT STATUS objInfoInit (void);
extern STATUS clockLibInit (void);
IMPORT void semBCreateLibInit (void);
IMPORT void semCCreateLibInit (void);
IMPORT void semMCreateLibInit (void);
extern int sigeventLibInit (void);
IMPORT void taskCreateLibInit (void);
IMPORT STATUS vxbDelayLibInit (void);
IMPORT STATUS vxbSysClkLibInit (void);
IMPORT void vxmux_mux_mblk_init (void);


/* BSP_STUBS */

#include <sysTffs.c>


/* configlettes */

#include <sysComms.c>
#include <edrStub.c>
#include <hwif/hwMemAlloc.uc>
#include <hwif/vxbSd.bc>
#include <hwif/vxbVerChk.uc>
#include <ipcom_config.c>
#include <ipcom_ipd_config.c>
#include <ipnet_config.c>
#include <iptcp_config.c>
#include <net/coreip/usrBootLine.c>
#include <net/coreip/usrMux.c>
#include <net/coreip/usrNetBoot.c>
#include <net/coreip/usrNetBootConfig.c>
#include <net/coreip/usrNetDaemon.c>
#include <net/coreip/usrNetEndLib.c>
#include <net/coreip/usrNetRemoteCfg.c>
#include <sysClkInit.c>
#include <usrBootHwInit.c>
#include <usrCache.c>
#include <usrCoprocs.c>
#include <usrDosfs.c>
#include <usrFtp.c>
#include <usrIsrDefer.c>
#include <usrKernel.c>
#include <usrKernelStack.c>
#include <usrMiiCfg.c>
#include <usrNetApplUtil.c>
#include <usrNetHostTblCfg.c>
#include <usrSdMmc.c>
#include <usrSemLib.c>
#include <usrSerial.c>
#include <usrStartup.c>
#include <usrSysHwInit2.c>
#include <usrTffs.c>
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
    objInfoInit ();                     /* object management routines that requires lookup in a list of objects, such as the objNameToId() routine. */
    objLibInit ((OBJ_ALLOC_FUNC)FUNCPTR_OBJ_MEMALLOC_RTN, (OBJ_FREE_FUNC)FUNCPTR_OBJ_MEMFREE_RTN, OBJ_MEM_POOL_ID, OBJ_LIBRARY_OPTIONS); /* object management */
    vxMemProbeInit ();                  /* Initialize vxMemProbe exception handler support */
    classListLibInit ();                /* object class list management */
    semLibInit ();                      /* semaphore support infrastructure */
                                        /* mutex semaphores */
                                        /* mutex semaphore creation routine */
    classLibInit ();                    /* object class management */
    kernelBaseInit ();                  /* required component DO NOT REMOVE. */
    taskCreateHookInit ();              /* user callouts on task creation/deletion */
    usrKernelInit (VX_GLOBAL_NO_STACK_FILL); /* context switch and interrupt handling (DO NOT REMOVE). */
    }



/******************************************************************************
*
* usrShowInit - enable object show routines
*/

void usrShowInit (void)
    {
    taskShowInit ();                    /* task show routine */
    semShowInit ();                     /* semaphore show routine */
    }



/******************************************************************************
*
* usrBootAppInit - The Boot App initialization sequence
*/

void usrBootAppInit (void)
    {
    bootAppInit (FALSE, BOOT_DISABLE_MMU_BEFORE_ENTRY); /* Initialize boot devices on bootrom initialization */
    bootElfInit();                      /* loader for ELF formatted boot files */
    bootAppExcInit ();                  /* Exception Handling for Boot Application */
    bootAppShellInit ();                /* User Input processing for Boot Application */
    bootAppMemInit ((void *)LOCAL_MEM_LOCAL_ADRS); /* Memory Commands for Boot Application Shell */
    bootFsLoadInit (); bootFsDevCheckConfig (BOOT_FS_DEV_MOUNT_CHECK, BOOT_FS_CHECK_ATTEMPTS, BOOT_FS_ATTEMPT_DELAY); /* Support for booting from a filesystem */
    bootNetLoadInit ();                 /* Support for booting over a network connection */
    bootTftpLoadInit ();                /* File loading using TFTP for Boot Application */
    bootFtpLoadInit ();                 /* File loading using FTP for Boot Application */
    bootRshLoadInit ();                 /* File loading using RSH for Boot Application */
    bootEndSupportInit ();              /* Support using END device for Booting Application */
    }



/******************************************************************************
*
* usrToolsInit - software development tools
*/

void usrToolsInit (void)
    {
    eventPointStubLibInit ();           /* stub eventpoint implementation */
    usrShowInit ();                     /* enable object show routines */
    usrBootAppInit ();                  /* The Boot App initialization sequence */
    }



/******************************************************************************
*
* usrKernelCreateInit - object creation routines
*/

void usrKernelCreateInit (void)
    {
    semDeleteLibInit ();                /* semaphore deletion routines */
    taskCreateLibInit ();               /* Capability to dynamically instantiate and delete tasks */
    msgQCreateLibInit ();               /* message queue creation and deletion library */
    wdCreateLibInit ();                 /* watchdog timers creation and deletion library */
    }



/******************************************************************************
*
* usrKernelCoreInit - core kernel facilities
*/

void usrKernelCoreInit (void)
    {
                                        /* binary semaphores */
                                        /* counting semaphores */
                                        /* reader/writer semaphores */
    msgQLibInit ();                     /* message queues */
    wdLibInit ();                       /* watchdog timers */
    }



/******************************************************************************
*
* usrKernelExtraInit - extended kernel facilities
*/

void usrKernelExtraInit (void)
    {
    hashLibInit ();                     /* hash library */
    sigInit (POSIX_SIGNAL_MODE);        /* signals */
    sigeventLibInit ();                 /* Kernel signal event support. Required for SIGEV_THREAD support in RTP. */
    clockLibInit ();                    /* POSIX clocks */
    timerLibInit ();                    /* POSIX timers */
    }



/******************************************************************************
*
* usrIosCoreInit - core I/O system
*/

void usrIosCoreInit (void)
    {
    iosInit (NUM_DRIVERS, NUM_FILES, "/null"); /* Basic IO system component */
    iosPathLibInit ();                  /* File System IO component */
    iosRmvLibInit ();                   /* Removable IO component */
    iosPxLibInit (IOS_POSIX_PSE52_MODE); /* POSIX IO component */
    iosRtpLibInit ();                   /* RTP IO component */
                                        /* Miscellaneous IO component */
    selectInit (NUM_FILES);             /* select */
    usrIsrDeferInit ();                 /* ISR deferral facility */
    tyLibInit (TYLIB_XOFF_PCNT, TYLIB_XON_PCNT, TYLIB_WRT_THRESHLD); /* Allows communication between processes */
    ttyDrv ();                          /* terminal driver */
    usrSerialInit ();                   /* SIO component */
    coprocLibInit();                    /* generalized coprocessor support */
    }



/******************************************************************************
*
* usrIosExtraInit - extended I/O system
*/

void usrIosExtraInit (void)
    {
    jobTaskLibInit (JOB_TASK_STACK_SIZE); /* task level work deferral */
    excInit (MAX_ISR_JOBS);             /* interrupt-level job facility */
    erfLibInit (ERF_MAX_USR_CATEGORIES, ERF_MAX_USR_TYPES); /* Event Reporting Framework */
    logInit (consoleFd, MAX_LOG_MSGS, LOG_MSG_UNBREAKABLE_TASK_NO_WAIT); /* message logging */
    stdioInit ();                       /* buffered IO library */
    fioLibInit ();                      /* formatting for printf, scanf, etc. */
    floatInit ();                       /* allow printf and others to format floats correctly */
    devInit (DEVICE_MANAGER_MAX_NUM_DEVICES); /* Device Manager */
    xbdInit ();                         /* Extended Block Device */
    fsMonitorInit ();                   /* File System Monitor */
    fsEventUtilLibInit ();              /* File System Event Utilities */
    usrDosfsInit (DOSFS_DEFAULT_MAX_FILES, DOSFS_DEFAULT_CREATE_OPTIONS); /* MS-DOS-Compatible File System: dosFs main module */
    dosFsShowInit();                    /* Show routines for Dos FS */
    rawFsInit (NUM_RAWFS_FILES);        /* Raw block device file system interface */
    tffsDrv ();                         /* Allows a DOS file system to placed in Flash memory */
    usrTffsConfig (TFFS_DRIVE_NUMBER, TFFS_REMOVABLE, TFFS_MOUNT_POINT ); /* DosFS filesystem mounted on TFFS at boot time */
    usrBootLineParse (BOOT_LINE_ADRS);  /* parse some boot device configuration info */
    }



/******************************************************************************
*
* usrNetHostInit - 
*/

void usrNetHostInit (void)
    {
    usrNetHostTblSetup ();              /* host table support */
    hostnameSetup (pTgtName);           /* assign local hostname to target */
    }



/******************************************************************************
*
* usrNetRemoteInit - 
*/

void usrNetRemoteInit (void)
    {
    remLibInit(RSH_STDERR_SETUP_TIMEOUT); /* Remote Command Library */
    usrFtpInit();                       /* File Transfer Protocol (FTP) library */
                                        /* Allows access to file system on boot host */
    usrNetRemoteCreate ();              /* Allows access to file system on boot host */
    }



/******************************************************************************
*
* usrNetworkInit - Initialize the network subsystem
*/

void usrNetworkInit (void)
    {
    usrNetApplUtilInit ();              /* Stack and Application Logging Utility */
    usrNetBoot ();                      /* Copy boot parameters for futher use by network */
    netBufLibInitialize (NETBUF_LEADING_CLSPACE_DRV); /* Network Buffer Library */
    netBufPoolInit ();                  /* netBufLib Generic Pool */
    linkBufPoolInit ();                 /* Network Buffer Library */
    vxmux_null_buf_init ();             /* Minimal clusterless network pool implementation for IPCOM */
    jobQueueLibInit();                  /* jobQueueLib prioritized work deferral mechanism */
    usrNetDaemonInit(NET_JOB_NUM_CFG, NET_TASK_PRIORITY, NET_TASK_OPTIONS, NET_TASK_STACKSIZE); /* Network Daemon Support */
    usrNetmaskGet ();                   /* Extracts netmask value from address field */
    usrNetHostInit ();                  /* initialize host table */
    usrMuxConfigInit(); muxCommonInit(); /* MUX common support (all protocol and device styles) */
    muxLibInit();                       /* Support muxBind() protocols and their APIs */
    mux2LibInit();                      /* Support mux2Bind() protocols and their APIs */
    vxmux_mux_mblk_init ();             /* MUX private support for M_BLK/Ipcom_pkt conversion */
    mux2OverEndInit();                  /* Support mux2Bind() protocols over END-style devices */
    endEtherHdrInit ();                 /* M_BLK ethernet/802.3 header build and parse */
    endLibInit();                       /* Support for END-style network devices. */
    usrNetRemoteInit ();                /* initialize network remote I/O access */
    usrNetEndLibInit();                 /* Support for network devices using MUX/END interface. */
    ipcom_usr_create ();                /* IPCOM user side functions */
    ipcom_create ();                    /* VxWorks IPCOM */
    usrCheckNetBootConfig (pDevName, uNum, pAddrString, netmask, sysBootParams.gad); /* network boot device configuration with boot parameters */
    }



/******************************************************************************
*
* usrBootAppStart - Starts the Boot Application after initialization is complete
*/

void usrBootAppStart (void)
    {
    bootApp();                          /* Base component for creating boot applications */
    }



/******************************************************************************
*
* usrRoot - entry point for post-kernel initialization
*/

void usrRoot (char *pMemPoolStart, unsigned memPoolSize)
    {
    usrKernelCoreInit ();               /* core kernel facilities */
    poolLibInit();                      /* memory pools of fixed size items */
    memInit (pMemPoolStart, memPoolSize, MEM_PART_DEFAULT_OPTIONS); /* full featured memory allocator */
    memPartLibInit (pMemPoolStart, memPoolSize); /* core memory partition manager */
    usrKernelCreateInit ();             /* object creation routines */
    memInfoInit ();                     /* memory allocator info routines */
    envLibInit (ENV_VAR_USE_HOOKS);     /* unix compatible environment variables */
    edrStubInit ();                     /* protected error log stub initialization */
    usrSysHwInit2();                    /* call the usrSysHwInit2 routine during system startup */
    sysClkInit ();                      /* System clock component */
    usrIosCoreInit ();                  /* core I/O system */
    usrKernelExtraInit ();              /* extended kernel facilities */
    usrIosExtraInit ();                 /* extended I/O system */
    sockLibInit ();                     /* Socket API */
    usrNetworkInit ();                  /* Initialize the network subsystem */
    selTaskDeleteHookAdd ();            /* selectInit, part 2, install task delete hook */
    usrToolsInit ();                    /* software development tools */
    usrBootAppStart ();                 /* Starts the Boot Application after initialization is complete */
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
    sdRegister();                       /* SD Bus */
    miiBusRegister();                   /* MII bus controller for ethernet transceivers */
    genPhyRegister();                   /* Generic 10/100/1000 ethernet copper PHY driver */
    vxbZynqSioRegister();               /* Zynq-7000 SIO support */
    vxbArmGenIntCtlrRegister();         /* ARM Generic Interrupt Controller driver */
    armMpCoreTimerDrvRegister();        /* ARM MPCore timer driver */
    vxbMmcStorageRegister();            /* MMC card driver */
    vxbSdStorageRegister();             /* SD card driver */
    zynq7kGemRegister();                /* Xilinx Zynq-7000 GEM Enhanced Network Driver */
    zynqSdhcRegister(); usrSdMmcInit(); /* ZYNQ SDHC host controller driver */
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
    vxbDmaLibInit();                    /* vxBus Driver DMA System */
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

