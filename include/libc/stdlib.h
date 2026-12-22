#ifndef STDLIB_H
#define STDLIB_H

#include <mem.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* --- pseudo-rand --- */
#include <pcg.h>

/* --- process --- */
int process_start(const char* name);
unsigned long long get_ticks(void);
int dump_it(void);
int revive_it(const char* name);

#endif // STDLIB_H
