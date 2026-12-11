#ifndef _COMMON_ALLFILE_H_
#define _COMMON_ALLFILE_H_
extern unsigned int g_uw_zhuojian_switch;
extern unsigned int ZJ_sync_bit_8[336];
extern unsigned int ZJ_sync_bit_9[336];
extern unsigned int ZJ_pilot_bit_8[48];
extern unsigned int ZJ_pilot_bit_9[48];
extern unsigned int zj_sync_bit_16[160];
extern unsigned int zj_sync_bit_14[368];
extern unsigned int zj_pilot_bit_16[48];
extern unsigned int zj_pilot_bit_14[36];

extern unsigned int zj_sync_bit_8_9_int[22];
extern unsigned int zj_pilot_bit_8_9_int[4];
extern unsigned int zj_sync_bit_8_send[11];
extern unsigned int zj_pilot_bit_8_send[2];
extern unsigned int zj_sync_bit_9_send[11];
extern unsigned int zj_pilot_bit_9_send[2];

extern unsigned int zj_sync_bit_16_send[5];
extern unsigned int zj_pilot_bit_16_send[2];   
extern unsigned int zj_sync_bit_14_send[12];
extern unsigned int zj_pilot_bit_14_send[2];
extern unsigned int zj_sync_bit_16_send_int[5];
extern unsigned int zj_sync_bit_14_send_int[12];
extern unsigned int zj_sync_bit_14_total_int[165];
extern unsigned int zj_pilot_bit_16_send_int[2];
extern unsigned int zj_pilot_bit_14_send_int[2];
void testFun_zj_sync_bit();
void testFun_zj_pilot_bit();
void SyncAndPilot_Send_Init_8_9();
#endif
