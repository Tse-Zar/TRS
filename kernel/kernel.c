/*
    ======================================
    = TSEZAR TSEZAR TSEZAR TSEZAR TSEZAR =
    ======================================
    = Tsezar Reliable System   - Kernel  =
    = -------------------------- v 0.0.4 =
    ======================================
*/

#include <app.h>
#include <bootinfo.h>
#include <colors.h>
#include <disk.h>
#include <fat32.h>
#include <gdt.h>
#include <gpt.h>
#include <idt.h>
#include <image.h>
#include <keyboard.h>
#include <memory_paging.h>
#include <panic.h>
#include <pic.h>
#include <stream.h>
#include <string.h>
#include <sys.h>
#include <timer.h>
#include <version.h>
#include <process.h>

static boot_info_t _boot;
static void kernel_idle(void) {
    while(true) {
	__asm__ volatile("sti; hlt");
    }
}

#define YES                                   \
	do {                                      \
		dsp_set_color(_OliveBright, _TermBG); \
		dsp_set_cursor(25, -1);               \
		dsp_print("[+]\n");                   \
		dsp_set_color(_PhosphorP1, _TermBG);  \
	} while(0)

#define NO                                  \
	do {                                    \
		dsp_set_color(_GasPlasma, _TermBG); \
		dsp_set_cursor(25, -1);             \
		dsp_print("[-]\n");                 \
		__asm__ volatile("cli; hlt");       \
	} while(0)

void kmain(boot_info_t* bi) {
	if(bi->magic != BOOTINFO_MAGIC)
		kpanic("Incorrect boot info.", __FILE__, __LINE__);
	memcpy(&_boot, bi, sizeof(boot_info_t));

	/* --- inits --- */
	gdt_init();
	pic_remap(IRQ_BASE);
	idt_init();
	pmm_init(&_boot);
	vmm_init();

	__asm__ volatile("sti");

	dsp_init(_boot.fb);
	dsp_print("Display initialized. ");
	YES;
	dsp_print("GDT initialized. ");
	YES;
	dsp_print("IDT initialized. ");
	YES;
	dsp_print("PIC remapped. ");
	YES;
	dsp_print("Memory initialized. ");
	YES;

	timer_init();
	dsp_print("Timer initialized. ");
	YES;

	kb_init();
	dsp_print("Keyboard initialized. ");
	YES;

	int dsk_count = disk_init();
	dsp_print("Disk initialized. ");
	if(dsk_count <= 0) {
		NO;
	}
	YES;

	syscall_init();
	dsp_print("Syscall initialized. ");
	YES;

	dsp_set_color(_PhosphorP1, _TermBG);
	int ferr = fat32_init(0);
	dsp_print("FAT32 initialized. ");
	if(ferr != FAT_ERR_NONE) {
		NO;
	}
	YES;
	dsp_print("\n");

	dsp_print("System info:\n");
	dsp_print("------------\n");
	dsp_print("Disks count: ");
	dsp_print_dec(dsk_count);
	dsp_print("\n");
	DirInfo info;
	if(fat_stat("/dsk/space/sys/kern/kernel.bin", &info) == FAT_ERR_NONE) {
		dsp_print("kernel.bin size: ");
		dsp_print_dec((int)info.size);
		dsp_print("\n");
	} else {
		kpanic("NO DISK", __FILE__, __LINE__);
	}

	dsp_print("usable pages: ");
	dsp_print_dec(pmm_usable_pages());
	dsp_print("\n");
	dsp_print("used pages: ");
	dsp_print_dec(pmm_used_pages());
	dsp_print("\n");
	dsp_print("\n");
	dsp_print("TRS OS v" __TRS_VERSION "\n");
	dsp_print("==============\n\n");

	dsp_set_color(_Amber, _TermBG);
	dsp_clear();

	if(startproc("/dsk/space/sys/term.pro") != 0)
		kpanic("No terminal.", __FILE__, __LINE__);

	kernel_idle();
}
