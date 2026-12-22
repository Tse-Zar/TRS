#ifndef SYSCALLS_H
#define SYSCALLS_H

#include <types.h>

#define SYS_WRITE      1
#define SYS_READ       2
#define SYS_CLI_CLEAR  3
#define SYS_SET_COL    4
#define SYS_SET_CRSR   5
#define SYS_OPENDIR    6
#define SYS_CLOSEDIR   7
#define SYS_READDIR    8
#define SYS_DELAY      9
#define SYS_START_PROC 10
#define SYS_GET_TICKS  11
#define SYS_TRY_READ   12
#define SYS_DUMP       13
#define SYS_REVIVE     14
#define SYS_RESET_CRSR 15

unsigned int syscall1(int call, void* one);
unsigned int syscall2(int call, void* one, void* two);

#endif // SYSCALLS_H
