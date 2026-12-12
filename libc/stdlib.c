#include <stdint.h>
#include <stdlib.h>
#include <syscall.h>

int process_start(const char* name) {
	return (int)syscall1(SYS_START_PROC, (void*)name);
}

unsigned long long get_ticks(void) {
	return syscall1(SYS_GET_TICKS, NULL);
}

int dump_it(void) {
	return syscall1(SYS_DUMP, NULL);
}

int restrict_it(const char* name) {
	return (int)syscall1(SYS_RESTRICT, (void*)name);
}
