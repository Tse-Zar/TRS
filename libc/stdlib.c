#include <stdlib.h>
#include <syscall.h>
#include <stdint.h>

int process_start(const char *name) {
    return (int)syscall1(SYS_START_PROC, (void*)name);
}

unsigned long long get_ticks(void) {
    return syscall1(SYS_GET_TICKS, NULL);
}
