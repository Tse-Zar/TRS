#ifndef STDIO_H
#define STDIO_H

typedef struct {
	const char* name;
} FILE;

void printf(const char* str);
unsigned int scanf(char* buf, unsigned long long len);
char getchar_raw(void);

void delay_ms(unsigned long long ms);

/* --- cli command --- */
void cli_clear(void);
void set_color(unsigned long long fg, unsigned long long bg);
void set_crsr(unsigned long long x, unsigned long long y);
void reset_crsr(void);
void flip(void);

/* --- file command --- */
FILE fopen(const char* name);

#endif // STDIO_H
