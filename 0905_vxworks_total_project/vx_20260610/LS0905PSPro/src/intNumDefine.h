#ifndef INTNUMDEFINE_H_
#define INTNUMDEFINE_H_

//#define GIC_DEV_ID 		XPAR_PS7_SCUGIC_0_DEVICE_ID
//#define GIC_BASEADDR 	XPAR_PS7_SCUGIC_0_DIST_BASEADDR

#define INTR_PORI 32 //F2P中断优先级
#define TRIG_TYPE 3  //F2P中断触发类型 2'b01 高电平触发，2'b11 = 3为上升沿触发
//赛灵思
//#define DMA0_SEND_INTERRUPT_NUMBER 	57				/*DMA0中断,用于与PL交互bit文件,暂时未用*/
//#define SLOT_ISR_NUM				61				/*in0  PL时隙中断*/
//#define MSG_ISR_NUM					62				/*in1  PL消息上报中断*/



//复旦微
#define SLOT_ISR_NUM				57				/*in0  PL时隙中断*/
#define MSG_ISR_NUM					58				/*in1  PL消息上报中断*/


//仅限031使用，041未使用
//#define FIBER_ISR_NUM    			64   			/*光纤中断,PL指示PS读*/
//#define RUFIBER_ISR_NUM_QD    		84   			/*远程升级接收中断号,前端使用84 */
//#define REMOTESWI_SWITCH_ISR_NUM	85				/*远程开关机中断1,机箱后面开关*/
//#define RUFIBER_ISR_NUM_ZJ    		86   			/*远程升级接收中断号,主机使用86 */
//#define REMOTESWI_FIBER_ISR_NUM		86				/*远程开关机中断2,光纤建链中断*/

//#define IRQ_DMA_NUM 	57	//DMA，暂时未用
//#define IRQ_SLOT_NUM 	58  //时隙中断
//#define IRQ_tIME_NUM 	59	//时间设置(秒中断)
//#define IRQ_TOD_NUM 	60	//TOD时间上报
//#define IRQ_S1VER_NUM 	61	//SOC1版本信息上报

#endif /* INTNUMDEFINE_H_ */
