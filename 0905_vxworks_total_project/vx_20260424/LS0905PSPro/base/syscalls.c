// 文件：syscalls.c
#include <sys/time.h>

int _gettimeofday(struct timeval *tv, void *tzvp) {
    if (tv) {
        tv->tv_sec = 0;   // 返回1970-01-01 00:00:00
        tv->tv_usec = 0;
    }
    return 0; // 总是成功
}
