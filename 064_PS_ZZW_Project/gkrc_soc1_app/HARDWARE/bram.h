#ifndef __INCbramh
#define __INCbramh

#ifdef __cplusplus
extern "C" {
#endif

void vBramWrite(unsigned int uwBramBase,unsigned int uwOffset, unsigned int uwValue);
unsigned int uwBramRead(unsigned int uwBramBase,unsigned int uwOffset);

#endif //_BRAM_H_

