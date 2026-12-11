#ifndef _AUTO_TEST_H
#define _AUTO_TEST_H



#define MATLABMSGNUM 512
#define MATLABMSGLEN 1024

void matlabAuto(void);
unsigned short Crc16_info(char *buf,int msgLen);
void matlabSockTask(void);
void matlabRecvTask(int sockfd);
void matlabSendTask(int sockfd);
void dataAnalysis(void);
void threadSet(char *data);
extern unsigned short matlab_sendDlyCtrl;
extern unsigned int random_sendDlyCtrl;



#endif
