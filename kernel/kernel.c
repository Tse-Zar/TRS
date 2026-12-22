/*
    ======================================
    = TSEZAR TSEZAR TSEZAR TSEZAR TSEZAR =
    ======================================
    = Tsezar Reliable System   - Kernel  =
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

boot_info_t _boot;

#define YES                                   \
	do {                                      \
		dsp_set_color(_OliveBright, _TermBG); \
		dsp_set_cursor(44, 0);                \
		dsp_print("[+]\n");                   \
	} while(0)

#define NO                                  \
	do {                                    \
		dsp_set_color(_GasPlasma, _TermBG); \
		dsp_set_cursor(44, 0);              \
		dsp_print("[-]\n");                 \
	} while(0)

#define PRINT_STATUE                             \
	do {                                         \
		dsp_set_color(_Green, _TermBG);          \
		if(part_of_statue < 24)                  \
			dsp_print(statue[part_of_statue++]); \
		dsp_set_cursor(20, 0);                   \
		dsp_set_color(_PhosphorP1, _TermBG);     \
	} while(0)

static const char* statue[24] = {
    "    %%%", "   =====", "  &%&%%%&", "  %& < <% ",
    "   &\\__/", "    \\ |____", "   .', ,  ()", "  / -.  _)| ",
    " |_(_.    |", " '-'\\  )  |", " trs )    |", "    /  .  ).",
    "   /    _. |", " /'---':.-'|", "(__.' /    /", " \\   ( /  /",
    "  \\ /  _  | ", "   \\  |  '|", "   | . \\  |", "   |(     | ",
    "   |  \\ \\ |", "    \\  )\\ |", "   __)/ / \\", "--\"--(_.Ooo'----"};

#define DBG_PORT 0x3F8U
static void dbg(char c) {
	__asm__ volatile("outb %0, %1" ::"a"(c), "d"((ushort)DBG_PORT));
}

static void kernel_idle(void) {
	while(1)
		__asm__ volatile("sti; hlt");
}

void kmain(boot_info_t* bi) {
	dbg('K');
	memcpy(&_boot, bi, sizeof(boot_info_t));

	/* --- pre-work inits --- */
	gdt_init();
	pic_remap(IRQ_BASE);
	idt_init();
	timer_init();
	pmm_init(&_boot);
	__asm__ volatile("sti");

	int part_of_statue = 0;

	/* --- display init ---
	 * use GOP(UEFI) framebuffer & backbuffer
	 * flip after every dsp_print & dsp_print_dec
	 * now flip all buffer maybe can flip only the modified ones
	 */
	dsp_init(_boot.fb);
	PRINT_STATUE;
	dsp_set_color(_PhosphorP1, _TermBG);
	dsp_print("Display initialized. ");
	YES;

	PRINT_STATUE;
	dsp_print("GDT initialized. ");
	YES;

	PRINT_STATUE;
	dsp_print("IDT initialized. ");
	YES;

	PRINT_STATUE;
	dsp_print("PIC remapped. ");
	YES;

	PRINT_STATUE;
	dsp_print("Memory initialized. ");
	YES;

	PRINT_STATUE;
	dsp_print("Timer initialized. ");
	YES;

	PRINT_STATUE;
	kb_init();
	dsp_print("Keyboard initialized. ");
	YES;

	PRINT_STATUE;
	int dsk_count = disk_init();
	dsp_print("Disk initialized. ");
	YES;

	PRINT_STATUE;
	syscall_init();
	dsp_print("Syscall initialized. ");
	YES;
	PRINT_STATUE;
	dsp_set_color(_PhosphorP1, _TermBG);
	int ferr = fat32_init(0);
	dsp_print("FAT32 initialized. ");
	if(ferr != FAT_ERR_NONE) {
		NO;
	} else {
		YES;
	}

	PRINT_STATUE;
	dsp_print("\n");
	PRINT_STATUE;
	dsp_print("System info:\n");
	PRINT_STATUE;
	dsp_set_color(_PhosphorP1, _TermBG);
	dsp_print("----\n");

	PRINT_STATUE;
	dsp_print("Disks count: ");
	dsp_print_dec(dsk_count);
	dsp_print("\n");

	if(ferr == FAT_ERR_NONE) {
		DirInfo info;
		if(fat_stat("/dsk/space/sys/kern/kernel.bin", &info) == FAT_ERR_NONE) {
			PRINT_STATUE;
			dsp_set_color(_PhosphorP1, _TermBG);
			dsp_print("kernel.bin size: ");
			dsp_print_dec((int)info.size);
			dsp_print("\n");
		} else {
			kpanic("NO DISK", __FILE__, __LINE__);
		}
	}

	PRINT_STATUE;
	dsp_set_color(_PhosphorP1, _TermBG);
	dsp_print("usable pages: ");
	dsp_print_dec(pmm_usable_pages());
	dsp_print("\n");
	PRINT_STATUE;
	dsp_set_color(_PhosphorP1, _TermBG);
	dsp_print("used pages: ");
	dsp_print_dec(pmm_used_pages());
	dsp_print("\n");
	PRINT_STATUE;
	dsp_set_color(_PhosphorP1, _TermBG);
	dsp_print("\n");
	PRINT_STATUE;
	dsp_set_color(_PhosphorP1, _TermBG);
	dsp_print("TRS OS v" __TRS_VERSION "\n");
	PRINT_STATUE;
	dsp_set_color(_PhosphorP1, _TermBG);
	dsp_print("==============\n\n");

	// thread_create((ullong)kernel_idle, 0, 0, 0);

	start_proc("/dsk/space/sys/term.pro");
	// sched_start();
	dsp_set_color(_Amber, _TermBG);
	dsp_print("> [SYSTEM] ready.\n\n");

	dsp_set_color(_Amber, _TermBG);
	dsp_print("START TERMINAL..\n");
	dsp_print("Press any key for work!");

	stream_t* kb = kbd_get_stream();
	char      c = 0;
	while(1) {
		if(stream_try_read(kb, &c, 1))
			break;
		__asm__ volatile("pause");
	}

	dsp_set_color(_Amber, _TermBG);
	dsp_clear();

	if(start_proc("/dsk/space/sys/term.pro") != 0)
		kpanic("No terminal.", __FILE__, __LINE__);

	kpanic("Kernel returned", __FILE__, __LINE__);
}
