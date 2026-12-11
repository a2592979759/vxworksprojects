#ifndef _BSP_INSTANCE_HANDLES_H_
#define _BSP_INSTANCE_HANDLES_H_
#include "irq_handle.h"
#include "gpio_handle.h"

typedef struct drivers_istances_init{
	void (*drivers_istances_init)();
}sDrivers_istances_init_t;
extern sDrivers_istances_init_t g_sDrivers_istances_init;
#endif
