#ifndef MAC_TASK_H
#define MAC_TASK_H


void MAC_Main(u8 msg_id);

void Mac_UpdateTsInfoBaseOnResTable(u16 u16Tsn);

void hm_downlink();
void hm_voice_down();
void hm_voice_up();
#endif /*MAC_TASK_H*/
