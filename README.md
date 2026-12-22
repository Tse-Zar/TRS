<<<<<<< HEAD
# TRS - Tsezar Reaible System

Microkernel system for x86_64 architecture

![X86_64](https://shields.io)
![C](https://shields.io)
![Assembler](https://shields.io)

About system

Engineering project aimed at developing a stable microkernel/hybrid operating system based on the x86_64 architecture. Languages used: C - main language and NASM - working with hardware capabilities x86_64. Development start - September 3, 2026

## Current system screen

$ [0.1.4] (system.png)
=======
<div align="center">
  <div align="center">
  <img src="banner.svg" width="880" alt="TRS — Tsezar Reliable System">
</div>

*Безопасность · скорость · удобство · понятность · кастомизация*

Операционная система для x86-64 с загрузкой через UEFI:
freestanding-ядро на C и NASM, терминал, драйвер FAT32
и загрузчик приложений формата `.pro`.

[![Build](https://img.shields.io/github/actions/workflow/status/Tse-Zar/TRS/build.yml?style=flat-square&label=build&labelColor=0d1117)](https://github.com/Tse-Zar/TRS/actions/workflows/build.yml)
[![Version](https://img.shields.io/badge/version-v0.4.9-d4af37?style=flat-square&labelColor=0d1117)](https://github.com/Tse-Zar/TRS/releases)
![Arch](https://img.shields.io/badge/arch-x86--64-d4af37?style=flat-square&labelColor=0d1117)
![Boot](https://img.shields.io/badge/boot-UEFI-d4af37?style=flat-square&labelColor=0d1117)
![FS](https://img.shields.io/badge/fs-FAT32-d4af37?style=flat-square&labelColor=0d1117)

[Возможности](#возможности) · [Быстрый старт](#быстрый-старт) · [Архитектура](#архитектура) · [Приложения](#приложения) · [Стек](#стек) · [Лицензии](#лицензии)

<img src="system.png" alt="Экран загрузки TRS" width="820">

</div>

---

## Возможности

- **UEFI-загрузка** — собственный загрузчик на GNU-EFI: higher-half ядро, NX, свои PML4 и стек
- **Память** — PMM/VMM: битмап 4K-страниц, построенный по карте памяти UEFI
- **Файлы** — GPT + FAT32, ATA PIO (LBA28), в рантайме смонтирована в `/dsk`
- **Графика и ввод** — GOP-фреймбуфер, PSF2-шрифт Terminus, двойная буферизация, PS/2-клавиатура
- **Приложения** — формат `.pro`: отдельные страницы, свой стек 64 КиБ, 15 системных вызовов (`int 0x77`)
- **Dump / revive** — снимок процесса в `/dsk/dump/*.dmp` и восстановление из дампа
- **Своя libc** — string, stdio, stdlib, dirent, syscall, mutex, PCG32

## Сборка и запуск:

```bash
make        # build/trs.img — GPT + FAT32 ESP со всеми компонентами
make run    # QEMU + OVMF
```

> `gnu-efi` нужен только загрузчику: цели `kernel`, `term` и `univ` собираются без него.

<details>
<summary><b>Все цели сборки</b></summary>

| Цель | Результат |
| --- | --- |
| `make` | `build/trs.img` — загрузочный образ |
| `make boot` | `build/BOOTX64.EFI` — UEFI-загрузчик |
| `make kernel` | `build/kernel.bin` — плоский бинарник ядра |
| `make term` | `build/term.pro` — терминал |
| `make univ` | `build/univ.pro` — демо-приложение |
| `make disk` | GPT-образ 64 МиБ с FAT32 ESP |
| `make run` | запуск в QEMU |
| `make debug` | QEMU с GDB-стабом (`-s -S`) |
| `make log` | QEMU с логами в `qemu.log` и `serial.log` |
| `make clean` | удалить `build/` |

</details>

<details>
<summary><b>Запуск в VirtualBox</b></summary>

```bash
qemu-img convert -f raw -O vdi build/trs.img build/trs.vdi
```

Создайте VM типа *Other / Other (64-bit)*, включите EFI, подключите полученный VDI
и выделите не менее 512 МиБ памяти.

</details>

## Архитектура

<details>
<summary><b>Процесс загрузки</b></summary>

1. UEFI запускает `\EFI\BOOT\BOOTX64.EFI` с ESP.
2. Загрузчик открывает `\space\sys\kern\kernel.bin` через Simple File System
   и проверяет заголовок (magic `0x5452534B`).
3. По заголовку определяются размер образа, число страниц и смещение точки входа.
4. Строятся таблицы PML4, ядро отображается в старшую половину, включается NX.
5. Из карты памяти UEFI формируется битмап занятых страниц.
6. Заполняется `boot_info_t`, выбирается максимальный режим GOP,
   выполняются выход из Boot Services и переход на трамплин.
7. Трамплин переключает CR3 и стек, вызывает `kmain`.

</details>

### Подсистемы ядра

| Подсистема | Файлы | Назначение |
| --- | --- | --- |
| GDT / TSS | `kernel/cpu/gdt.c` | сегменты ядра и ring 3, TSS, стек двойной ошибки |
| IDT | `kernel/cpu/idt.c` | исключения и прерывания |
| PIC | `kernel/cpu/pic.c` | переназначение IRQ |
| PIT | `kernel/cpu/timer.c` | системный тик, `SYS_GET_TICKS` |
| Клавиатура | `kernel/driver/keyboard.c` | PS/2, IRQ1, поток символов |
| Диски | `kernel/driver/disk.c` | ATA PIO, LBA28, polled-режим |
| GPT | `kernel/driver/gpt.c` | поиск ESP |
| FAT32 | `kernel/driver/fat32.c` | монтирование и файловые операции |
| Вывод | `kernel/driver/image.c` | GOP-фреймбуфер, PSF2, двойная буферизация |
| PMM / VMM | `kernel/memory_paging.c` | битмап 4K-страниц, PML4, NX |
| Syscalls | `kernel/sys.c` | 15 вызовов через `int 0x77` |
| Приложения | `kernel/app.c` | образы `.pro`, отдельный стек |
| Dump / revive | `kernel/dump.c` | снимок процесса в `/dsk/dump/*.dmp` |

<details>
<summary><b>Адресное пространство</b></summary>

| Виртуальный адрес | Назначение |
| --- | --- |
| `0xFFFFFFFF80000000` | ядро |
| `0xFFFFFFFF60000000` | фреймбуфер |
| `0xFFFFFFFFF0000000` | стек ядра |
| `0xFFFFFFFFF8000000` | `boot_info_t` |
| `0xFFFFFFFFF8100000` | битмап физических страниц |
| `0xFFFFFFFFF9000000` | карта памяти UEFI |

</details>

## Приложения

Приложения собираются как статические PIE и упаковываются `objcopy` в плоский образ
с заголовком: magic `0x54525350`, размер, смещение точки входа, имя. Ядро загружает
образ в отдельные страницы с собственным стеком 64 КиБ; всё взаимодействие с ядром —
через системные вызовы.

| Приложение | Исходники | Описание |
| --- | --- | --- |
| `term.pro` | `terminal/` | терминал: `help` `view` `pwd` `clr` `wh` `cd` `revive` |
| `univ.pro` | `base/univ/` | демо-экосистема «волки — овцы — трава» |

`revive` восстанавливает процесс из дампа в `/dsk/dump`.

## Диск

`make disk` создаёт GPT-образ 64 МиБ с FAT32 ESP:

```text
trs.img
├── EFI/BOOT/BOOTX64.EFI
├── space
│   ├── sys
│   │   ├── kern/kernel.bin
│   │   └── term.pro
│   └── user/univ.pro
├── dump/
└── sand/
```

В рантайме FAT32 смонтирована в `/dsk`.

## Стек

| Уровень | Технологии |
| --- | --- |
| Языки | C (freestanding), NASM |
| Загрузчик | GNU-EFI, PE32+ |
| Сборка | GNU Make, ld, objcopy, linker-скрипты |
| Библиотека | собственная libc: string, stdio, stdlib, dirent, syscall, mutex, PCG |
| Файловая система | FAT32, GPT |
| Графика | GOP, PSF2, шрифт Terminus |
| Эмуляция | QEMU + OVMF, VirtualBox (VDI) |
| CI | GitHub Actions: образ, артефакты raw/VDI, релизы по тегам |

## Структура репозитория

```text
.
├── bootloader/uefi/   UEFI-загрузчик: boot.c, tramp.asm, bootinfo.h
├── kernel/            ядро: entry.asm, cpu/, driver/, память, syscalls, app loader, dump
├── terminal/          терминал → term.pro
├── base/univ/         демо-приложение → univ.pro
├── libc/              freestanding libc, PCG
├── trfs/fat32/        драйвер FAT32
├── ter-v32b.psf       шрифт Terminus
└── Makefile           сборка образа, запуск, отладка
```

## Лицензии

| Компонент | Путь | Лицензия | Автор |
| --- | --- | --- | --- |
| PCG Random Number Generation | `libc/pcg` | Apache License 2.0 | Melissa O'Neill, 2014 |
| FAT32 | `trfs/fat32` | BSD 3-Clause | Bjørn Brodtkorb, 2025 |

Полные тексты: [`libc/pcg/LICENSE`](libc/pcg/LICENSE) · [`trfs/fat32/LICENCE`](trfs/fat32/LICENCE)

---

<div align="center">

**TRS** · Tsezar Reliable System

<sub>[Tse-Zar](https://github.com/Tse-Zar) · TS3-Z4R</sub>

</div>
>>>>>>> master
