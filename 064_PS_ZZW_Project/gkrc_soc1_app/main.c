#include <stdio.h>
#include <unistd.h>
#include "loadFPGA.h"
#include "interruptGic.h"
#include "usrcommon.h"
#include "gpioDriver.h"
#include "getSoftVersion.h"
#include "main.h"
#include "ap_getcmd.h"
#include "task_init.h"
#include "mac_main_task.h"



#define PL_FPGA_FILE_PATH   "/mmc0:0/TX064_S2_TOP.bit"

extern unsigned int g_uwKey_flag;
extern unsigned int g_debug_number;
extern unsigned int g_debug_number2;
extern u8 intrr_type;
extern u8 micro_intrr_flag;

void vHardware_init(void)
{
	int status = XST_FAILURE;
	logMsg("hardware init\r\n",1, 2, 3, 4, 5, 6);
	if (access(PL_FPGA_FILE_PATH, F_OK) != 0)	 
	{
		logMsg("%s not exist.\r\n", PL_FPGA_FILE_PATH, 2, 3, 4, 5, 6);
    } 
	pl_config_bit(PL_FPGA_FILE_PATH);
	
#if 0
	loadFPGA(0x01);
	taskDelay(sysClkRateGet() * 1);
	loadFPGA(0x02);
	taskDelay(sysClkRateGet() * 1);
	loadFPGA(0x03);
	taskDelay(sysClkRateGet() * 1);
	loadFPGA(0x04);
#endif
	
	taskDelay(sysClkRateGet() * 2);

	status = gpioDriverInitial();
	if(status != XST_SUCCESS)
	{
		logMsg("gpioDriverInitial Failure\r\n",1,2,3,4,5,6);
	}
	else
	{
		logMsg("gpioDriverInitial Successful\r\n",1,2,3,4,5,6);
	}
	setGpioModeAndDir(58,0);
	PLIsrInit();
}

void vSoft_version_init()
{
	vGet_ps_version();
	vGet_FPGA_version(PL_FPGA_FILE_PATH);
}

int main(void)
{
	
	logMsg("soc1 app Start\r\n",1, 2, 3, 4, 5, 6);
	/*system safe delay*/
	taskDelay(sysClkRateGet() * 3);
	vSoft_version_init();
	taskDelay(sysClkRateGet());
	vHardware_init();
#if ZZW_PARAMETER_SET
	ap_getParams();
	zzw_init();
#endif
	setGpioLevel(58, 1);
	setGpioLevel(58, 0);

#if ZZW_PARAMETER_SET
	while(1)
	{
		if (2 == micro_intrr_flag)
		{
			//÷–∂œ

			MAC_Main();
			micro_intrr_flag = 0;
		}
		else if (1 == micro_intrr_flag)
		{
			//shixi÷–∂œ

			setGpioLevel(58, 1);
			setGpioLevel(58, 0);
			micro_intrr_flag = 0;

			//3
			MAC_Main();
		}
		else
		{

		}
	}
#else
	while(1);
#endif
	return 0;
}
