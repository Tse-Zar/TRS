#include <stdio.h>
#include <syscall.h>
#include <stdarg.h>
#include <string.h>

void printf(const char* format, ...) {
    if(!strlen(format)) {
        return;
    }

    va_list args;
    va_start(args, format);

    char msg[101];
    ullong len = 0;
    while(*format) {
        while(*format != '%') {
            if(len < strlen(msg))
                msg[len++] = *format++;
            else {
                syscall1(SYS_WRITE, (void*)msg);
                len = 0;
            }
        }

        format++;
        switch (*format) {
            case 'd': {
                int n = va_arg(args, int);
                syscall1(SYS_WRITE, (void*)&n);
                break;
            }
        }
    }
}

uint scanf(char *buf, ullong len) {
    return syscall2(SYS_READ, buf, (void*)len);
}

void cli_clear(void) {
    syscall1(SYS_CLI_CLEAR, 0);
}

void set_color(ullong fg, ullong bg) {
    syscall2(SYS_SET_COL, fg ? (void*)fg : 0, bg ? (void*)bg : 0);
}

void set_crsr(ullong x, ullong y) {
    syscall2(SYS_SET_CRSR, x ? (void*)x : 0, y ? (void*)y : 0);
}

void delay_ms(ullong ms) {
    syscall1(SYS_DELAY, (void*)ms);
}

void flip(void) {
    syscall1(SYS_FRAME_FLIP, 0);
}
