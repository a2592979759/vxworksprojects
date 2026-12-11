#include "irq_handle.h"
#include "irq_num_define.h"
#include "intLib.h"
#include "logLib.h"
#include "xil_types.h"
#include "interrupt.h"
#include "main.h"
#include "xil_io.h"
unsigned int intCountNumber = 0;

extern void setPriorityTriggerType(u32 int_Id,u8 priority, u8 trigger);
extern int g_IntrFlag;
extern volatile u32 intrr_type;
extern volatile u32 micro_intrr_flag;
void intr_init_all();
void irq_slot_intr_instance_init();


sIrq_info_table_t g_psIrq_info_table[MAX_IRQ_INFO_TABLE_LEN];

void intr_slot_from_pl_handler()
{
	intCountNumber++;
	g_IntrFlag = 1;

 	u32 read_data;
	u32 read_data1;
	read_data  = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR +  0x1000);
	read_data1 = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR +  0x1020);
	if (1 == read_data)
	{
		intrr_type = 1;
		micro_intrr_flag = 1;
		Xil_Out32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+ 0x1000, 0);
	}
	if (2 == read_data1)
	{
		intrr_type = 2;
		micro_intrr_flag = 2;
	}
}

#ifdef FMQL_BOARD
unsigned int g_irq_priority = 120;
#else
unsigned int g_irq_priority = 0xA0;
#endif
sIrq_com_handle_t g_sIrq_handle_instance = {
#ifdef FMQL_BOARD
		.set_priority_trigger = vx_FGicPs_Set_PrioTrigType,
#else		
#ifdef UN_EXTERN
		.set_priority_trigger = set_priority_trigger_self
#else
		.set_priority_trigger = setPriorityTriggerType,
#endif
#endif
};


/*instance slot interrupt*/
void irq_slot_instance_init()
{
	int ret;
	g_sIrq_handle_instance.set_priority_trigger(SLOT_ISR_NUM,g_irq_priority,TRIG_RIS_EDGE);
	ret = intConnect((VOIDFUNCPTR *)SLOT_ISR_NUM, intr_slot_from_pl_handler, 0);
	if(ret == -1)
	{
		logMsg("intConnect error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	ret = intEnable(SLOT_ISR_NUM);
	if(ret == -1)
	{
		logMsg("intEnable error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	g_sIrq_instances_init.irq_instances_num++;
	g_sIrq_instances_init.irq_info_table[SLOT_ISR_NUM - INT_LVL_PL_0].irq_num = SLOT_ISR_NUM;
	g_sIrq_instances_init.irq_info_table[SLOT_ISR_NUM - INT_LVL_PL_0].eIrq_is_init = eIrq_inited;
}

sIrq_instances_init_t g_sIrq_instances_init = {
		.irq_instances_num = 0,
		.irq_istances_init = intr_init_all,
		.irq_info_table    = g_psIrq_info_table,
};

void intr_init_all()
{
	printf("intr_init function\n");
	irq_slot_instance_init();
	
	
	return ;
}

