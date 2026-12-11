
#ifndef _FMSH_PS_PARAMETERS_H_
#define _FMSH_PS_PARAMETERS_H_

/***************************** Include Files *********************************/

#ifdef __cplusplus
extern "C" {
#endif

/************************** Constant Definitions *****************************/
/*
 * This block contains constant declarations for the peripherals
 * within the hardblock. These have been put for bacwards compatibilty
 */
#define FPS_DDR3MEM_BASEADDR         (0x00100000)
#define FPS_GIC_BASEADDR             (0xF8900000)
// AHB
#define FPS_AHB2APB0_BASEADDR        (0xE0000000)
#define FPS_AHB2APB1_BASEADDR        (0xE0020000)
#define FPS_CSU_BASEADDR             (0xE0040000)
#define FPS_SMC_CTL_BASEADDR         (0xE0041000)
#define FPS_SMC_NORSRAM0_BASEADDR    (0xE2000000)
#define FPS_SMC_NORSRAM1_BASEADDR    (0xE4000000)
#define FPS_QSPI0_D_BASEADDR         (0xE8000000)
#define FPS_QSPI1_D_BASEADDR         (0xE9000000)
#define FPS_NFC_S_BASEADDR           (0xE0042000)
#define FPS_SDMMC0_BASEADDR          (0xE0043000)
#define FPS_SDMMC1_BASEADDR          (0xE0044000)
#define FPS_USB0_BASEADDR            (0xE0045000)
#define FPS_USB1_BASEADDR            (0xE0046000)
#define FPS_GMAC0_BASEADDR           (0xE0047000)
#define FPS_GMAC1_BASEADDR           (0xE0049000)
#define FPS_DMA_BASEADDR             (0xE004B000)
#define FPS_AHB_SRAM_BASEADDR        (0xE1FE0000)
// APB0
#define FPS_QSPI0_BASEADDR           (0xE0000000)
#define FPS_SPI0_BASEADDR            (0xE0001000)
#define FPS_I2C0_BASEADDR            (0xE0002000)
#define FPS_GPIO_BASEADDR            (0xE0003000)
#define FPS_UART0_BASEADDR           (0xE0004000)
#define FPS_CAN0_BASEADDR            (0xE0005000)
#define FPS_CAN1_BASEADDR            (0xE0006000)
#define FPS_TIMER0_BASEADDR          (0xE0007000)
#define FPS_GTC_BASEADDR             (0xE0008000)
#define FPS_PRCG_BASEADDR            (0xE0009000)
// APB1
#define FPS_QSPI1_BASEADDR           (0xE0020000)
#define FPS_SPI1_BASEADDR            (0xE0021000)
#define FPS_I2C1_BASEADDR            (0xE0022000)
#define FPS_UART1_BASEADDR           (0xE0023000)
#define FPS_TIMER1_BASEADDR          (0xE0024000)
#define FPS_WDT_BASEADDR             (0xE0025000)
#define FPS_SLCR_BASEADDR            (0xE0026000)
#define FPS_DDR3_CTL_BASEADDR        (0xE0027000)

//GPIO
/* Definitions for driver GPIOPS */
#define GPIOPS_NUM_INSTANCES 4

/* Definitions for peripheral GPIO */
#define GPIOPS_BANKA_DEVICE_ID          0
#define GPIOPS_BANKA_BASEADDR           FPS_GPIO_BASEADDR

#define GPIOPS_BANKB_DEVICE_ID          1
#define GPIOPS_BANKB_BASEADDR           (FPS_GPIO_BASEADDR+0x100)

#define GPIOPS_BANKC_DEVICE_ID          2
#define GPIOPS_BANKC_BASEADDR           (FPS_GPIO_BASEADDR+0x200)

#define GPIOPS_BANKD_DEVICE_ID          3
#define GPIOPS_BANKD_BASEADDR           (FPS_GPIO_BASEADDR+0x400)


/******************************************************************/

/* FMSH FAT File System Library (FmshFFs) User Settings */
#define FILE_SYSTEM_INTERFACE_SD

/* Canonical definitions for peripheral SDMMC */
#define FPAR_SDMMCPS_HAS_CD      1
#define FPAR_SDMMCPS_HAS_WP      1
#define FPAR_SDMMCPS_CLOCK_HZ    40000000

/**************************** Type Definitions *******************************/

/***************** Macros (Inline Functions) Definitions *********************/

/************************** Function Prototypes ******************************/

#ifdef __cplusplus
}
#endif

#endif /* protection macro */

