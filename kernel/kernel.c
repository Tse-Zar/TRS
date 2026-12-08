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

boot_info_t _boot;

#define YES                                                                    \
  dsp_set_color(_Peach, _Crust);                                               \
  dsp_print("[+]\n");

static const char *statue[24] = {
    "    %%%",       "   =====",      "  &%&%%%&",    "  %& < <% ",
    "   &\\__/",     "    \\ |____",  "   .', ,  ()", "  / -.  _)| ",
    " |_(_.    |",   " '-'\\  )  |",  " trs )    |",  "    /  .  ).",
    "   /    _. |",  " /'---':.-'|",  "(__.' /    /", " \\   ( /  /",
    "  \\ /  _  | ", "   \\  |  '|",  "   | . \\  |", "   |(     | ",
    "   |  \\ \\ |", "    \\  )\\ |", "   __)/ / \\", "--\"--(_.Ooo'----"};

#define PRINT_STATUE                                                           \
  dsp_set_color(_Red, _Crust);                                                 \
  if (i < 24)                                                                  \
    dsp_print(statue[i++]);                                                    \
  dsp_set_cursor(30, 0);                                                       \
  dsp_set_color(_Sapphire, _Crust);

#define DBG_PORT 0x3F8
static void dbg(char c) {
  __asm__ volatile("outb %0, %1" ::"a"(c), "d"((unsigned short)DBG_PORT));
}
void kmain(boot_info_t *bi) {
  dbg('K');
  memcpy(&_boot, bi, sizeof(boot_info_t));

  /* --- inits --- */
  gdt_init();
  pic_remap(IRQ_BASE);
  idt_init();
  pmm_init(&_boot);
  vmm_init();

  int i = 0;
  dsp_init(_boot.fb);
  PRINT_STATUE
  dsp_set_color(_Sapphire, _Crust);
  dsp_print("Display initialized. ");
  YES

      PRINT_STATUE dsp_print("GDT initialized. ");
  YES

      PRINT_STATUE dsp_print("IDT initialized. ");
  YES

      PRINT_STATUE dsp_print("PIC remaped. ");
  YES

      PRINT_STATUE dsp_print("Memory initialized. ");
  YES

    timer_init();
  PRINT_STATUE
  dsp_print("Timer initialized");
  YES

      PRINT_STATUE
      kb_init();
  dsp_print("Keyboard intialized. ");
  YES

      PRINT_STATUE int dsk_count = disk_init();
  dsp_print("Disk initialized. ");
  YES PRINT_STATUE dsp_print("Disks count: ");
  dsp_print_dec(dsk_count);
  dsp_print("\n");

  PRINT_STATUE
  syscall_init();
  dsp_print("Syscall initialized. ");
  YES

      PRINT_STATUE dsp_print("\n");
  PRINT_STATUE
  dsp_set_color(_Lavender, _Crust);
  dsp_print("System info:\n");
  PRINT_STATUE
  dsp_set_color(_Lavender, _Crust);
  dsp_print("----");
  int ferr = fat32_init(0);
  dsp_print("\n");
  PRINT_STATUE
  dsp_set_color(_Lavender, _Crust);
  dsp_print("FAT32 init: ");
  dsp_print(ferr ? fat_get_error(ferr) : "");
  YES

      if (ferr == FAT_ERR_NONE) {
    DirInfo info;
    if (fat_stat("/dsk/space/sys/kern/kernel.bin", &info) == FAT_ERR_NONE) {
      PRINT_STATUE
      dsp_set_color(_Lavender, _Crust);
      dsp_print("kernel.bin size: ");
      dsp_print_dec((int)info.size);
      dsp_print("\n");
      PRINT_STATUE
    } else {
      kpanic("NO DISK", __FILE__, __LINE__);
    }
  }
  dsp_print("\n");
  PRINT_STATUE
  dsp_set_color(_Lavender, _Crust);
  dsp_print("usable pages: ");
  dsp_print_dec(pmm_usable_pages());
  dsp_print("\n");
  PRINT_STATUE
  dsp_set_color(_Lavender, _Crust);
  dsp_print("used pages: ");
  dsp_print_dec(pmm_used_pages());

  dsp_print("\n");
  PRINT_STATUE
  dsp_set_color(_Lavender, _Crust);
  dsp_print("\n");
  PRINT_STATUE
  dsp_set_color(_Lavender, _Crust);
  dsp_print("TRS OS v" __TRS_VERSION "\n");
  PRINT_STATUE
  dsp_set_color(_Lavender, _Crust);
  dsp_print("==============\n\n");

  dsp_set_color(_Yantar, _Crust);
  dsp_print("> [SYSTEM] ready.\n\n");

  __asm__ volatile("sti");

  dsp_set_color(_Red, _Crust);

  dsp_set_color(_Yantar, _Crust);
  dsp_print("START TERMINAL..\n");
  dsp_print("Press any key for work!");

  stream_t *kb = kbd_get_stream();
  char c = 0;
  while (1) {
    if (stream_try_read(kb, &c, 1))
      break;
    __asm__ volatile("pause");
  }

  dsp_set_color(_Yantar, _TermBG);
  dsp_clear();

  start_proc("/dsk/space/sys/term.pro");

  while (1) {
    __asm__ volatile("sti; hlt");
  }
}
