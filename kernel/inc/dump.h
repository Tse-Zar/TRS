#ifndef DUMP_H
#define DUMP_H

#include <app.h>
#include <idt.h>

typedef struct {
	unsigned int       header_size;
	unsigned int       img_pages;
	unsigned int       stack_pages;
	unsigned int       file_pages;
	unsigned long long img_base;
	unsigned long long stack_base;
	unsigned long long frame_off;
	unsigned long long frame_size;
	unsigned long long rsp_at_dump;
	unsigned long long rip;
	unsigned long long rflags;
	unsigned long long cs;
	char               name[PRO_NAME_MAX + 1];
} dump_t;

int dump_current(_regs_t* reg);
int restrict_dump(const char* name);

#endif // DUMP_H
