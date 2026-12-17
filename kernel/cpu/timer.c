#include <idt.h>
#include <pic.h>
#include <timer.h>
#include <io.h>

#define PIT_HZ 1193182u

static volatile unsigned long long ticks_count;
static unsigned int                div = (PIT_HZ + 500) / 1000;

void timer_dispatcher(_regs_t* reg) {
	(void)reg;
	ticks_count++;
}

void timer_init(void) {
	ticks_count = 0;
	outb(0x43, 0x36);
	outb(0x40, div & 0xFF);
	outb(0x40, div >> 8);
	irq_install(0, timer_dispatcher);

	pic_unmask(0);
}

unsigned long long get_ticks(void) { return ticks_count; }
