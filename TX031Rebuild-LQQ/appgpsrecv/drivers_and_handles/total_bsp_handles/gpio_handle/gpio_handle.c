#include "gpio_handle.h"
#include  "main.h"
void gpioDriverInitial();
void setGpioLevel(unsigned int port,unsigned int Swi);
u32 getGpioLevel(unsigned int port);
void setGpioModeAndDir(unsigned int port ,unsigned int level);
void gpio_istances_init_all();

extern void setDirectionPin(u32 pin, u32 direction);
extern void setOutputEnablePin(u32 pin, u32 opEnable);
extern void writePin(u32 pin, u32 data);

sGpio_info_table_t g_psGpio_info_table[MAX_GPIO_INFO_TABLE_LEN];

#ifdef FMQL_BOARD
		
#else		
#ifdef UN_EXTERN
sGpio_com_handle_t g_sGpio_handle_instance = {
		.gpio_get_high_low = getGpioLevel,
		.gpio_set_high_low = setGpioLevel,
		.gpio_set_mode     = setGpioModeAndDir,
};
#else
sGpio_com_handle_t g_sGpio_handle_instance = {
		.gpio_set_high_low = writePin,
		.gpio_set_mode     = setDirectionPin,
};
#endif
#endif


void gpio_num58_istance_init()
{

#ifdef UN_EXTERN
	g_sGpio_handle_instance.gpio_set_mode(GPIO_NUMBER_58,eGpio_output);
	g_sGpio_handle_instance.gpio_set_high_low(GPIO_NUMBER_58,eGpio_output_low);
#else
	g_sGpio_handle_instance.gpio_set_mode(GPIO_NUMBER_58,eGpio_output);
	setOutputEnablePin(GPIO_NUMBER_58, 1);
	g_sGpio_handle_instance.gpio_set_high_low(GPIO_NUMBER_58,eGpio_output_low);
#endif

	g_sGpio_instances_init.gpio_instances_num++;
	g_sGpio_instances_init.gpio_info_table[GPIO_NUMBER_58 - GPIO_NUMBER_54].gpio_num = GPIO_NUMBER_58;
	g_sGpio_instances_init.gpio_info_table[GPIO_NUMBER_58 - GPIO_NUMBER_54].eGpio_is_init = eGpio_inited;
}


sGpio_instances_init_t  g_sGpio_instances_init ={
		.gpio_instances_num  = 0,
		.gpio_driver_init    = gpioDriverInitial,
		.gpio_istances_init  = gpio_istances_init_all,
		.gpio_info_table      = g_psGpio_info_table,
};

void gpio_istances_init_all()
{
	g_sGpio_instances_init.gpio_driver_init();
	gpio_num58_istance_init();
		
}
