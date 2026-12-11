#ifndef _AUTO_TEST_H
#define _AUTO_TEST_H

#include <semLib.h>

#define MATLABMSGNUM 512
#define MATLABMSGLEN 1024

void matlabDataRecvTask(void);
void matlabAuto(void);
unsigned short Crc16_info(char *buf,int msgLen);
void matlabSockTask(void);
void matlabRecvTask(int sockfd);
void matlabSendTask(int sockfd);
void matlabAckTask();
void dataAnalysis(void);
void paraSet(char *data);
void slotParaSet(unsigned char *data);
void stateDataAck(void);
void sendDataSet(char *data);
void rebootSet(char data);
void recvDataAck(void);
void versionData(void);
unsigned short  hex2decfunc(unsigned short hexdata);
void setLandingMode(int type);
void otherparasend(unsigned char *ptr,unsigned int length);
void matlabPauseSwitch(unsigned int Switch);
void matlabPauseAck();
extern SEM_ID semPower;
extern unsigned int g_u32_PowerOpenClose;
extern SEM_ID recvMatlab;
extern SEM_ID dataLinkRecv;		//MATLAB??·￠êy?Y?óê?D?o?
extern unsigned int auto_recv;
extern unsigned int PsVersionBCD;
extern unsigned int PlVersionBCD;
extern unsigned int FpgaF1VersionBCD;
extern unsigned int QDPsVersionBCD;
extern unsigned int QDPlVersionBCD;
extern unsigned int QDFpgaF1VersionBCD;
extern unsigned int QDFpgaF3VersionBCD;
extern unsigned int matlab_duifa;  //MATLABêy?Yê?·￠·?ê?
extern unsigned int send_start_flag;
extern unsigned int cntPack_max;
extern unsigned int mat_send_buf[4096];
extern unsigned char QD_V7_OK;
extern unsigned char QD_K7_OK;
extern unsigned char ZJ_V7_OK;
extern unsigned char XD_OK;
extern unsigned short matlab_pause_num;  /*matlab下发脉冲数量*/
extern unsigned short matlab_pause_num_flag_send;
extern unsigned short matlab_pause_num_flag_recv;
extern unsigned short matlab_pause_ack_cnt;  		/*给matlab回包10次*/
extern unsigned short matlab_pause_cnt;
extern unsigned short matlab_sendDlyCtrl;
extern unsigned int random_sendDlyCtrl;

#endif
