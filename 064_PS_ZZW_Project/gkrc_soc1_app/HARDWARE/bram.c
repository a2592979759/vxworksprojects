#include "bram.h"


void vBramWrite(unsigned int uwBramBase,unsigned int uwOffset, unsigned int uwValue)
{
	*((volatile unsigned int *)(uwBramBase + uwOffset * 4)) = uwValue;
}

unsigned int uwBramRead(unsigned int uwBramBase,unsigned int uwOffset)
{
	unsigned int uw_ret_value;
	uw_ret_value = *((volatile unsigned int *)(uwBramBase + uwOffset * 4));
	return uw_ret_value;
}

