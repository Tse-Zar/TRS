#ifndef STDLIB_H
#define STDLIB_H

#include <std.h>
#include <mem.h>
#include <string.h>
#include <stdint.h>

/* --- pseudo-rand --- */
#include "../pcg/pcg.h"

/* --- process --- */
int process_start(const char* name);
unsigned long long get_ticks(void);

#endif //STDLIB_H
