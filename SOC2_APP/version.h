#ifndef _VERSION_H_
#define _VERSION_H_



#include "globals.h"



/*
 *获取PS——APP的时间信息
 */
void getAppVersion(void);

/*
 *获取FPGA的时间信息
 */
void getFPGAVersion(const char *file_path);



#endif //_VERSION_H_
