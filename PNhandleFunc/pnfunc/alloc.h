#ifndef _ALLOC_H_
#define _ALLOC_H_
#include <stdlib.h>

#define MALLOC(num,type)  (type*)alloc((num) * sizeof(type))
extern void *alloc(int size);
#endif
