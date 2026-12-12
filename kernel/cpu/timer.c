#include <idt.h>
#include <pic.h>
#include <timer.h>

static volatile unsigned long long ticks_count;

void timer_dispatcher(_regs_t* reg) {
	(void)reg;
	ticks_count++;
}

void timer_init(void) {
	ticks_count = 0;
	irq_install(0, timer_dispatcher);

	pic_unmask(0);
}

unsigned long long get_ticks(void) { return ticks_count; }
