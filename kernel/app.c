#include <app.h>
#include <fat32.h>
#include <image.h>
#include <keyboard.h>
#include <memory_paging.h>
#include <stream.h>
#include <string.h>

extern void callapp(void* entry, void* slack_top);

static proc_t procs[8];
static int    current = -1;

#include <string.h>

const char* get_filename(const char* path) {
	if(!path)
		return NULL;

	const char* slash = strrchr(path, '/');

	return slash ? (slash + 1) : path;
}

int startapp(const char* path) {
	if((unsigned long long)(current + 1) > sizeof(procs) / sizeof(procs[0]))
		return 0;
	File file;
	int  bytes = 0;

	if(!path || !*path)
		return 1231;

	int rc = fat_file_open(&file, path, FAT_READ);
	if(rc != FAT_ERR_NONE || file.size == 0)
		return -1;

	unsigned long long img_pages = (file.size + PAGE_SIZE - 1) / PAGE_SIZE;
	if(img_pages == 0)
		img_pages = 1;

	if(img_pages + APP_BSS_SLACK >= MAX_PAGES_FOR_APP) {
		fat_file_close(&file);
		return -1;
	}

	unsigned long long loaded_addr = (unsigned long long)alloc_pages(
	    (img_pages + (unsigned long long)APP_BSS_SLACK));
	if(!loaded_addr) {
		fat_file_close(&file);
		return -3;
	}

	unsigned long long app_stack = (unsigned long long)alloc_pages(
	    (unsigned long long)APP_STACK_SIZE / (unsigned long long)PAGE_SIZE);
	if(!app_stack) {
		for(unsigned long long p = 0; p < APP_STACK_SIZE / PAGE_SIZE; ++p) {
			free_page((void*)(loaded_addr + p * PAGE_SIZE));
		}
		fat_file_close(&file);
		return -4;
	}

	memset((void*)loaded_addr, 0, (img_pages + APP_BSS_SLACK) * PAGE_SIZE);
	memset((void*)app_stack, 0, APP_STACK_SIZE);

	for(unsigned long long i = 0; i < img_pages; i++) {
		make_page_executable(loaded_addr + (i * PAGE_SIZE));
	}

	rc = fat_file_read(&file, (int*)loaded_addr, file.size, &bytes);
	fat_file_close(&file);
	if(rc != FAT_ERR_NONE || (unsigned int)bytes != file.size) {
		for(unsigned long long i = 0; i < img_pages + APP_BSS_SLACK; ++i) {
			free_page((void*)(loaded_addr + (i * PAGE_SIZE)));
		}
		for(unsigned long long i = 0; i < APP_STACK_SIZE / PAGE_SIZE; ++i) {
			free_page((void*)(app_stack + (i * PAGE_SIZE)));
		}

		return 123;
	}

	proc_t* proc = &procs[++current];
	proc->img_base = loaded_addr;
	proc->img_pages = img_pages;
	proc->stack_base = app_stack;
	proc->stack_pages = APP_STACK_SIZE / PAGE_SIZE;
	const char* fname = get_filename(path);
	if(fname) {
		strcpy(proc->name, fname);
		proc->name[sizeof(proc->name) - 1] = '\0';
	} else {
		proc->name[0] = '\0';
	}

	callapp((void*)loaded_addr, (void*)(app_stack + APP_STACK_SIZE));

	for(unsigned long long i = 0; i < img_pages + APP_BSS_SLACK; ++i) {
		free_page((void*)(loaded_addr + (i * PAGE_SIZE)));
	}
	for(unsigned long long i = 0; i < APP_STACK_SIZE / PAGE_SIZE; ++i) {
		free_page((void*)(app_stack + (i * PAGE_SIZE)));
	}

    current--;
	return 0;
}

proc_t* proc_current(void) {
	if(current < 0)
		return NULL;

	return &procs[current];
}

proc_t* proc_push(const char* name, unsigned long long img_base, unsigned long long img_pages, unsigned long long stack_base, unsigned long long stack_pages) {
	if(current + 1 >= (int)(sizeof(procs) / sizeof(procs[0])))
		return NULL;

	proc_t* proc = &procs[++current];
	proc->used = 1;
	proc->img_base = img_base;
	proc->img_pages = img_pages;
	proc->stack_base = stack_base;
	proc->stack_pages = stack_pages;
	proc->name[0] = '\0';

	if(name) {
		unsigned int i = 0;
		while(name[i] && i < PRO_NAME_MAX) {
			proc->name[i] = name[i];
			i++;
		}

		proc->name[i] = '\0';
	}

	return proc;
}

void proc_pop(void) {
	if(current < 0) {
		return;
	}

	procs[current].used = 0;
	current--;
}
