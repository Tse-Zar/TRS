#include <app.h>
#include <dump.h>
#include <fat32.h>
#include <gdt.h>
#include <memory_paging.h>
#include <string.h>

extern void dump_rest(_regs_t* frame);
extern void dump_return_stub(void);

static void dump_base_name(const char* src, char* dst, unsigned int cap) {
	unsigned int n = 0;
	const char*  base = src;
	for(const char* p = src; *p; ++p) {
		if(*p == '/')
			base = p + 1;
	}

	while(base[n] && base[n] != '.' && n + 1 < cap) {
		dst[n] = base[n];
		n++;
	}
	dst[n] = '\0';
}

static int dump_path(char* out, unsigned int cap, const char* name) {
	const char*  prefix = "/dsk/dump/";
	unsigned int n = 0;

	while(prefix[n] && n + 1 < cap) {
		out[n] = prefix[n];
		n++;
	}
	unsigned int name_off = n;
	dump_base_name(name, out + n, cap - n);
	if(out[name_off] == '\0')
		return -1;

	n = strlen(out);
	const char* ext = ".dmp";
	while(*ext) {
		if(n + 1 > cap)
			return -1;

		out[n++] = *ext++;
	}
	out[n] = '\0';
	return 0;
}

int dump_current(_regs_t* reg) {
	proc_t* proc = proc_current();
	if(!proc || !reg || !proc->name[0])
		return -1;

	dump_t h;
	memset(&h, 0, sizeof(h));
	h.header_size = sizeof(dump_t);
	h.img_pages = (unsigned int)(proc->img_pages + APP_BSS_SLACK);
	h.stack_pages = (unsigned int)proc->stack_pages;
	h.file_pages = (unsigned int)proc->img_pages;
	h.img_base = proc->img_base;
	h.stack_base = proc->stack_base;
	h.frame_off = sizeof(dump_t);
	h.frame_size = sizeof(_regs_t);
	h.rsp_at_dump = (unsigned long long)&reg->rsp;
	h.rip = reg->rip;
	h.rflags = reg->rflags;
	h.cs = reg->cs;
	dump_base_name(proc->name, h.name, sizeof(h.name));

	_regs_t frame = *reg;
	frame.rsp = h.rsp_at_dump;
	frame.ss = GDT_KERNEL_DATA;
	frame.rax = 0;

	char path[64];
	if(dump_path(path, sizeof(path), h.name) != 0)
		return -1;

	File f;
	int  rc = fat_file_open(&f, path, FAT_WRITE | FAT_CREATE | FAT_TRUNC);
	if(rc != FAT_ERR_NONE)
		return rc;

	int bytes = 0;
	fat_file_write(&f, &h, sizeof(h), &bytes);
	fat_file_write(&f, &frame, sizeof(frame), &bytes);
	fat_file_write(&f, (const char*)h.img_base, (int)(h.img_pages * PAGE_SIZE), &bytes);
	fat_file_write(&f, (const void*)h.stack_base, (int)(h.stack_pages * PAGE_SIZE), &bytes);

	return fat_file_close(&f);
}

int revive_dump(const char* name) {
	if(!name || !*name)
		return -1;

	char path[64];
	if(dump_path(path, sizeof(path), name) != 0)
		return -1;

	File f;
	int  rc = fat_file_open(&f, path, FAT_READ);
	if(rc != FAT_ERR_NONE)
		return rc;

	dump_t  h;
	_regs_t frame;
	int     bytes = 0;
	rc = fat_file_read(&f, &h, sizeof(h), &bytes);
	h.name[PRO_NAME_MAX] = '\0';
	if(rc != FAT_ERR_NONE || bytes != sizeof(h) || h.header_size != sizeof(dump_t)) {
		fat_file_close(&f);
		return -2;
	}

	rc = fat_file_read(&f, &frame, sizeof(frame), &bytes);
	if(rc != FAT_ERR_NONE || bytes != (int)sizeof(frame)) {
		fat_file_close(&f);
		return -2;
	}

	unsigned long long addr = (unsigned long long)alloc_pages_at(h.img_base, h.img_pages);
	rc = fat_file_read(&f, (void*)addr, h.img_pages * PAGE_SIZE, &bytes);
	if(rc != FAT_ERR_NONE || bytes != h.img_pages * PAGE_SIZE) {
		fat_file_close(&f);
		for(unsigned long long p = 0; p < h.img_pages; ++p) {
			free_page((void*)(addr + p * PAGE_SIZE));
		}

		return -3;
	}

	for(unsigned long long p = 0; p < h.file_pages; ++p) {
		make_page_executable(addr + p * PAGE_SIZE);
	}

	unsigned long long stack = (unsigned long long)alloc_pages_at(h.stack_base, h.stack_pages);
	rc = fat_file_read(&f, (void*)stack, h.stack_pages * PAGE_SIZE, &bytes);
	if(rc != FAT_ERR_NONE || bytes != h.stack_pages * PAGE_SIZE) {
		for(unsigned long long p = 0; p < h.stack_pages; ++p) {
			free_page((void*)(stack + p * PAGE_SIZE));
		}
	}

	fat_file_close(&f);

	unsigned long long top = stack + h.stack_pages * PAGE_SIZE;
	*(unsigned long long*)(top - 8) = (unsigned long long)dump_return_stub;
	*(unsigned long long*)(top - 16) = (unsigned long long)dump_return_stub;

	proc_t* proc = proc_push(h.name, h.img_base, h.file_pages, h.stack_base, h.stack_pages);
	if(!proc) {
		for(unsigned long long p = 0; p < h.stack_pages; ++p) {
			free_page((void*)(stack + p * PAGE_SIZE));
		}
		for(unsigned long long p = 0; p < h.img_pages; ++p) {
			free_page((void*)(addr + p * PAGE_SIZE));
		}

		return -124;
	}

	frame.rsp = h.rsp_at_dump;
	frame.ss = GDT_KERNEL_DATA;

	dump_rest(&frame);
	proc_pop();
	for(unsigned long long p = 0; p < h.stack_pages; ++p) {
		free_page((void*)(stack + p * PAGE_SIZE));
	}
	for(unsigned long long p = 0; p < h.img_pages; ++p) {
		free_page((void*)(addr + p * PAGE_SIZE));
	}

	return 0;
}
