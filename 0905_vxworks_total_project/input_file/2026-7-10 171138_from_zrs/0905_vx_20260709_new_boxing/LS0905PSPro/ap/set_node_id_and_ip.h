#ifndef _SET_NODE_ID_AND_IP_H
#define _SET_NODE_ID_AND_IP_H
#define IPADDRLEN  19
#define MACADDRLEN 30
#define NODEIDLEN  15
#define POWER_CORRECTION_PATH  "/tffs0/PowerCorrectionFile.txt"
#define MAX_CURRECTION_NUM  200
typedef struct power_correction{
	unsigned int power_correction_buf[MAX_CURRECTION_NUM];
	unsigned int power_correction_actual_len;
}sPower_correction_t;
void read_and_set_ipaddr();

#endif
