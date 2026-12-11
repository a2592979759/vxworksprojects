#include "fmql_gpio.h"

/*
* The configuration table for devices
*/

FGpioPs_Config FGpioPs_ConfigTable[] =
{
    {
        GPIOPS_BANKA_DEVICE_ID,
        GPIOPS_BANKA_BASEADDR
    },
    {
        GPIOPS_BANKB_DEVICE_ID,
        GPIOPS_BANKB_BASEADDR
    },
    {
        GPIOPS_BANKC_DEVICE_ID,
        GPIOPS_BANKC_BASEADDR
    },
    {
        GPIOPS_BANKD_DEVICE_ID,
        GPIOPS_BANKD_BASEADDR
    }
};

/**
*
* Looks up the device configuration based on the unique device ID. The table
* contains the configuration info for each device in the system.
*
* @param DeviceId contains the ID of the device
*
* @return
*
* A pointer to the configuration structure or NULL if the specified device
* is not in the system.
*
* @note
*
* None.
*
******************************************************************************/
FGpioPs_Config *FGpioPs_LookupConfig(u16 DeviceId)
{
    FGpioPs_Config *CfgPtr = NULL;

    int i;

    for (i = 0; i < GPIOPS_NUM_INSTANCES; i++)
    {
        if (FGpioPs_ConfigTable[i].DeviceId == DeviceId)
        {
            CfgPtr = &FGpioPs_ConfigTable[i];
            break;
        }
    }
    return CfgPtr;
}

void init_gpio(FGpioPs_T *gpios, enum gpio_num gpioX, enum FGpioPs_bank gpio_bankX, enum FGpioPs_direction direction)
{
	FGpioPs_init(gpios, FGpioPs_LookupConfig(gpio_bankX));

	if(direction == Gpio_output)
		FGpioPs_setDirection(gpios, (FGpioPs_getDirection(gpios) | gpioX));
	else if(direction == Gpio_input)
		FGpioPs_setDirection(gpios, FGpioPs_getDirection(gpios) & (~gpioX));
}

void set_gpio(FGpioPs_T *gpios, enum gpio_num gpioX)
{
//    FGpioPs_writeData(gpios, gpioX);
    FGpioPs_writeBit(gpios, Gpio_high, gpioX); 
    return;
}

void clear_gpio(FGpioPs_T *gpios, enum gpio_num gpioX)
{
	FGpioPs_writeBit(gpios, Gpio_low, gpioX); 

	return;
}

int findBitPosition(u32 num)
{
	int pos = 0;
	if(num == 0)return -1;
	while((num & 1) == 0)
	{
		num >>= 1;
		pos++;
	}
	return pos;
}
int get_gpio(FGpioPs_T *gpios, enum gpio_num gpioX)
{
	u32 readback;
	int status;
	u32 tempData;

	readback = FGpioPs_getExtPort(gpios);//获取数据寄存器的地址中的数据  32位
//	logMsg("readback:%d\n", readback, 2, 3, 4, 5, 6);
//	status = readback & gpioX;//(readback >> gpioX) & 0x1
	tempData = findBitPosition(gpioX);//GPIO N 获取该bank中具体要读的比特位
//	logMsg("pos:%d\n", tempData, 2, 3, 4, 5, 6);
	status = (readback >> tempData) & 0x1;
//	logMsg("status:\n", status, 2, 3, 4, 5, 6);
	return status;
}

int get_gpio_bit(FGpioPs_T *gpios, enum FGpioPs_bit gpio_bit)
{
	return FGpioPs_getBit(gpios, gpio_bit);
}
