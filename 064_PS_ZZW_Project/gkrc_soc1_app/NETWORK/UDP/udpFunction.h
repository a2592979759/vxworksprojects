#ifndef _UDPFUNCTION_H
#define _UDPFUNCTION_H

#include <in.h>
#include <stdio.h>
#include <stdLib.h>
#include <string.h>
#include <semLib.h>
#include <taskLib.h>
#include <sockLib.h>
#include <msgQLib.h>


#define UDP_MSG_NUM 512
#define UDP_MSG_LEN 1024

void vUdp_task_init(void);

#endif
