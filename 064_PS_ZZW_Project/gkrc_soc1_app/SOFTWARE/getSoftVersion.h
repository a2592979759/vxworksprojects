#ifndef __INCgetSoftVersionh
#define __INCgetSoftVersionh
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

void vGet_ps_version(void);
void vGet_FPGA_version(const char *filePath);

#endif    
