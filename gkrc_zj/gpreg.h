#ifndef _GPREG_H_
#define _GPREG_H_

#define GP_BASE							(0x7AA00000)

#define CLK_POWER_SR					(0x00000000)
#define AD_PLL							(0x00000001)
#define DA_PLL							(0x00000002)
#define POWER_STATUS					(0x00000004)


#define Z7_TEMP_SR						(0x0000000C)
#define Z7_F1_AURORA_SR					(0x00000001)
#define Z7_F2_AURORA_SR					(0x00000002)
#define Z7_F3_AURORA_SR					(0x00000004)
#define FIBER_LINK_SR					(0x00000008)
#define Z7_TEMP							(0x000FFFF0)


#define BD_INIT_CR						(0x00000020)
#define BD_POWER_CR						(0x00000001)
#define BD_CLK_SEL_CR					(0x00000002)
#define BD_PLL_CR						(0x00000004)


#define FPGA_BIT_LOAD_CR				(0x00000040)
#define FPGA_SEL						(0x00000003)
#define FPGA_EN							(0x00000001)
#define FPGA_DISEN						(0x00000000)


#define SELECT_MAP_PACKET_OFFSET		(0x00000044)	//SelectMap加载过大文件下发分包数目

/* function extern */
float Z7TempGet();
void FpgaSelectmpSel(unsigned int fpgaSel);
void FpgaSelectmpLow();
void BoardInit();
void SelectMapPacket(unsigned short packCount, unsigned short packNumber);

#endif
