#include <stdio.h>
#include "onlineLoadZ7.h"
#include "interruptGic.h"
#include "AXI_GPIO.h"
#include "usrcommon.h"
#include "AXI_IIC.h"
#include "AXI_SPI.h"
#include <semLib.h>
#include <taskLib.h>

extern uint8_t WriteBuffer[8][2];
int axi_iic_eeprom_example_complete()
{
	uint8_t Write_Data[SEND_PACK_SIZE];
	uint8_t Read_Data[SEND_PACK_SIZE];
	uint16_t i;
	uint16_t Error_Cnt=0;

	AXI_IIC_Init(&AXI_IIC0,XPAR_AXI_IIC_0_DEVICE_ID);	//初始化设备Iic，时钟频率为100kHz

	//将数据0~31放入数组Write_Data里
	for(i=0;i<SEND_PACK_SIZE;i++)
	{
		Write_Data[i]=i;
	}

	//将0~31写入EEPROM的第一页0~31地址里
	AXI_IIC_SeqWrite_Reg(&AXI_IIC0,0x50,REG16, 0x00,Write_Data,SEND_PACK_SIZE);

	taskDelay(1);

	//读取EEPROM的第一页0~31地址里的数据，存放在Read_Data数组里
	AXI_IIC_SeqRead_Reg(&AXI_IIC0, 0x50,REG16, 0x00,Read_Data,SEND_PACK_SIZE);

	//对比Write_Data与Read_Data是否一致
	for(i=0;i<SEND_PACK_SIZE;i++)
	{
		if(Write_Data[i] != Read_Data[i])
		{
			Error_Cnt++;//记录错误数据个数
		}
	}

	printf("Error = %d !\n",Error_Cnt);//打印错误数据的个数，全对则为0，代表试验成功
	if(Error_Cnt == 0)
		printf("Write EEPROM successful !!!\n");
	else
		printf("Write EEPROM failed !!!\n");

	return 0;
}
int axi_gpio_example_test_complete() {
	uint32_t State;
	AXI_GPIO_Init(&AXI_GPIO0, XPAR_AXI_GPIO_0_DEVICE_ID);
	AXI_GPIO_Set_Channel(&AXI_GPIO0, XGPIO_IR_CH1_MASK, 0xFF, 0);
	while (1) {
		State = XGpio_DiscreteRead(&AXI_GPIO0, XGPIO_IR_CH1_MASK);
		AXI_GPIO_Set_Channel(&AXI_GPIO0, XGPIO_IR_CH2_MASK, 0, State); 
	}
	return 0;
}

int zynq_aix_spi_example_complete()
{
	//数码管位选
	uint8_t Sel_Num = 0;

	//初始化通用中断控制器
//	ScuGic_Init();

	//初始化AXI_SPI0，设为主机模式
	AXI_SPI_Init(&AXI_SPI0, XPAR_SPI_0_DEVICE_ID, XSP_MASTER_OPTION);

	//初始化私有定时器中断，定时间隔1ms
//	ScuTimer_Int_Init(1000);

	while(1) {
	
		//刷新间隔由私有定时器中断控制，中断服务函数在ISR.c中
		//清除数码管刷新标志

		//SPI传输，控制第Sel_Num位数码管显示数字
		AXI_SPI_Transfer(&AXI_SPI0, 0, NULL, WriteBuffer[Sel_Num], 2);
		
		//位选循环(0~7)
		if(Sel_Num >= 7)
			Sel_Num = 0;
		else
			Sel_Num++;

	}

	return 0;
}
typedef struct{
	unsigned int test1;
	unsigned int test2;
	unsigned int test3;
	unsigned int test4;
	unsigned int test5;
	unsigned int test6;
}sTest_debug_var_t;
sTest_debug_var_t g_sTest_debug_var;
SEM_ID g_sem_test_recv;
void test_recv_task()
{
	while(1)
	{
	    semTake(g_sem_test_recv, WAIT_FOREVER);		
		printf("test_recv_task1\n");
		printf("test_recv_task2\n");
		printf("test_recv_task3\n");
		printf("test_recv_task4\n");
		g_sTest_debug_var.test1 = 7;
		g_sTest_debug_var.test2 = 7;
		g_sTest_debug_var.test3 = 7;
		g_sTest_debug_var.test4 = 7;
		g_sTest_debug_var.test5 = 7;
		g_sTest_debug_var.test6 = 7;
	}

}
int main(void)
{
	int status = XST_FAILURE;
	printf("app Start\n");
	g_sem_test_recv = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
	taskSpawn("test_recv_task", 130, 0, 0x40000, (FUNCPTR)test_recv_task , 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
	printf("APPVersion:%s %s\r\n",__DATE__,__TIME__);
	/*system safe delay*/
	taskDelay(5);
	status = xLoadOfZ7Handle();
	if(status != XST_SUCCESS)
	{
		printf("online Load Failure\r\n");
	}
	else
	{
		printf("online Load Successful\r\n");
	}
	status = gpioDriverInitial();
	setGpioModeAndDir(47,0);
	
	if(status != XST_SUCCESS)
	{
		printf("gpioDriverInitial Failure\r\n");
	}
	else
	{
		printf("gpioDriverInitial Successful\r\n");
	}


	taskDelay(2);
	PLIsr0Init();
	PLIsr1Init();
	PLIsr2Init();
	PLIsr3Init();
	PLIsr4Init();
	PLIsr5Init();
	while(1)
	{
		semGive(g_sem_test_recv);
		printf("test over1\n");
		printf("test over2\n");
		printf("test over3\n");
		printf("test over4\n");
		g_sTest_debug_var.test1 = 1;
		g_sTest_debug_var.test2 = 2;
		g_sTest_debug_var.test3 = 3;
		g_sTest_debug_var.test4 = 4;
		g_sTest_debug_var.test5 = 5;
		g_sTest_debug_var.test6 = 6;
	}

	
	return 0;
}

