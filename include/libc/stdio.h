#ifndef STDIO_H
#define STDIO_H

#include <types.h>
#include <stdarg.h>

typedef struct {
	const char* name;
} FILE;

// void printf(const char* format, ...);
void printf(const char* str);
uint scanf(char* buf, ullong len);
char getchar_raw(void);

void delay_ms(ullong ms);

/* --- cli command --- */
void cli_clear(void);
void set_color(ullong fg, ullong bg);
void set_crsr(ullong x, ullong y);
void reset_crsr(void);
void flip(void);

/* --- file command --- */
FILE fopen(const char* name);

#endif // STDIO_H
