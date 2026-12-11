#include "bsp_instance_handles.h"
void drivers_istances_init_all();
sDrivers_istances_init_t g_sDrivers_istances_init ={
		.drivers_istances_init = drivers_istances_init_all,
		
};

void drivers_istances_init_all()
{
	g_sGpio_instances_init.gpio_istances_init();
	g_sIrq_instances_init.irq_istances_init();
}
