#ifndef _CRC_H
#define _CRC_H

#define CRC_TABLE_LEN	256

unsigned int crc32_check(unsigned char *buf, unsigned short  len);

unsigned short crc16_check(unsigned char *data, unsigned short len);

#endif
