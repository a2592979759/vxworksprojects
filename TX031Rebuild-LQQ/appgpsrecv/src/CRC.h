/*
 * CRC.h
 *
 *  Created on: 2023Äê9ÔÂ12ÈÕ
 *      Author: Renee1
 */

#ifndef SRC_CRC_H_
#define SRC_CRC_H_
#include "stdint.h"
#include "main.h"

int crc();
uint16_t crc_ccitt(uint8_t *data, int len);
uint32_t PY_CRC_32_M(uint8_t *data, uint32_t len);





#endif /* SRC_CRC_H_ */
