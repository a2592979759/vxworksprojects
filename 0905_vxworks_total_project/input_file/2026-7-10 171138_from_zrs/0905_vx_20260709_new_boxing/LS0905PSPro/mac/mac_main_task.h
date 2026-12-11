#ifndef MAC_TASK_H
#define MAC_TASK_H


void MAC_Main(u8 msg_id);
void mac_shoudong_quit();
void Mac_UpdateTsInfoBaseOnResTable(u16 u16Tsn);

void hm_downlink();
void hm_voice_down();
void hm_voice_up();
u16 get_cluster_head();
#endif /*MAC_TASK_H*/
