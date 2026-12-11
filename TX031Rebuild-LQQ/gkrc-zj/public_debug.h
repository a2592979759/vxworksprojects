#ifndef PUBLIC_DEBUG_H
#define PUBLIC_DEBUG_H

int printf_debug(char *format, ...);
int logMsg_debug(char *fmt,int *arg1,int *arg2,int *arg3,int *arg4,int *arg5,int *arg6);
int printf_data(char *buf,int len);
int logMsg_data(char *buf,int len);
int check_dataType_len();

#endif
