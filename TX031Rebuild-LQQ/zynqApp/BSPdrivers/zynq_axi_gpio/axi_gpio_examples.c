#include "AXI_GPIO.h"
#include "xparameters.h"


int axi_gpio_example() {
	uint32_t State;
	AXI_GPIO_Init(&AXI_GPIO0, XPAR_AXI_GPIO_0_DEVICE_ID);
	AXI_GPIO_Set_Channel(&AXI_GPIO0, XGPIO_IR_CH1_MASK, 0xFF, 0);
	while (1) {
		State = XGpio_DiscreteRead(&AXI_GPIO0, XGPIO_IR_CH1_MASK);
		AXI_GPIO_Set_Channel(&AXI_GPIO0, XGPIO_IR_CH2_MASK, 0, State); 
	}
	return 0;
}
