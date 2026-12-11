#ifndef __INCSoftCrch
#define __INCSoftCrch
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CRC_TABLE_LEN	256

unsigned int crc32_check(unsigned char *buf, unsigned short  len);

unsigned short crc16_check(unsigned char *data, unsigned short len);

unsigned char crc8_check(unsigned char *data, unsigned short len);

#endif    
