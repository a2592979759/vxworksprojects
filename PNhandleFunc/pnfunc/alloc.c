#include <stdio.h>
#include "alloc.h"

void *alloc(int size)
{
	void *new_mem;
	new_mem = malloc(size);
	if(new_mem == NULL)
	{
		perror("out of memory!\n");
		exit(1);
	}
	else
	{
		printf("malloc ok\n");
	}
	return new_mem;
}

void testalloc()
{
	int *new_memory;
	new_memory = MALLOC(25,int);
}
