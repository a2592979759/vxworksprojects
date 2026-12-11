#ifndef __INCirq_handleh
#define __INCirq_handleh
#include "xil_zynq_gic.h"
#define INT_LVL_PL_0				(61)
#define INT_LVL_PL_1				(62)
#define INT_LVL_PL_2				(63)
#define INT_LVL_PL_3				(64)
#define INT_LVL_PL_4				(65)
#define INT_LVL_PL_5				(66)
#define INT_LVL_PL_6				(67)
#define INT_LVL_PL_7				(68)
#define INT_LVL_PL_8				(84)
#define INT_LVL_PL_9				(85)
#define INT_LVL_PL_10				(86)
#define INT_LVL_PL_11				(87)
#define INT_LVL_PL_12				(88)
#define INT_LVL_PL_13				(89)
#define INT_LVL_PL_14				(90)
#define INT_LVL_PL_15				(91)

#define INT_VEC_PL_0                IVEC_TO_INUM(INT_LVL_PL_0)
#define INT_VEC_PL_1                IVEC_TO_INUM(INT_LVL_PL_1)
#define INT_VEC_PL_2                IVEC_TO_INUM(INT_LVL_PL_2)
#define INT_VEC_PL_3                IVEC_TO_INUM(INT_LVL_PL_3)
#define INT_VEC_PL_4                IVEC_TO_INUM(INT_LVL_PL_4)
#define INT_VEC_PL_5                IVEC_TO_INUM(INT_LVL_PL_5)
#define INT_VEC_PL_6                IVEC_TO_INUM(INT_LVL_PL_6)
#define INT_VEC_PL_7                IVEC_TO_INUM(INT_LVL_PL_7)
#define INT_VEC_PL_8                IVEC_TO_INUM(INT_LVL_PL_8)
#define INT_VEC_PL_9                IVEC_TO_INUM(INT_LVL_PL_9)
#define INT_VEC_PL_10               IVEC_TO_INUM(INT_LVL_PL_10)
#define INT_VEC_PL_11               IVEC_TO_INUM(INT_LVL_PL_11)
#define INT_VEC_PL_12               IVEC_TO_INUM(INT_LVL_PL_12)
#define INT_VEC_PL_13               IVEC_TO_INUM(INT_LVL_PL_13)
#define INT_VEC_PL_14               IVEC_TO_INUM(INT_LVL_PL_14)
#define INT_VEC_PL_15               IVEC_TO_INUM(INT_LVL_PL_15)

typedef struct irq_com_handle{
	void (*set_priority_trigger)(unsigned int ,unsigned char ,unsigned char );
}sIrq_com_handle_t;

/*bsp_instance_handlers*/

typedef enum{
	eIrq_not_inited = 0,
	eIrq_inited = 1,
}eIrq_is_init_t;

typedef struct irq_info_table{
	unsigned int irq_num;
	eIrq_is_init_t eIrq_is_init;
}sIrq_info_table_t;
#define MAX_IRQ_INFO_TABLE_LEN    16
typedef struct irq_instances_init{
	int irq_instances_num;
	sIrq_info_table_t *irq_info_table;
	void (*irq_istances_init)();
}sIrq_instances_init_t;

extern sIrq_com_handle_t g_sIrq_slot_intr_instance;
extern sIrq_instances_init_t g_sIrq_instances_init;

#endif
