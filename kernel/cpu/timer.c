#include <timer.h>
#include <idt.h>
#include <pic.h>

static unsigned long long tiks_count;

void timer_dispatcher(_regs_t* reg) {
    (void)reg;
    tiks_count++;
}

void timer_init(void) {
    tiks_count = 0;
    irq_install(0, timer_dispatcher);

    pic_unmask(0);
}

unsigned long long get_ticks(void) {
    return tiks_count;
}
