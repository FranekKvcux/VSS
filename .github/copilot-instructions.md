# Copilot instructions for VSS

## Build and run

VSS is a 32-bit freestanding x86 kernel with no standard C library. It is built as an ELF and packaged as a bootable ISO.

- Build and package the ISO: `make iso`
- Verify the multiboot ELF: `make check`
- Build and run in QEMU: `make run`
- Clean and rebuild before running: `make clean && make all`
- Clean generated output: `make clean`

The Makefile currently uses `nasm`, i386 `gcc`/`ld`, `grub-file`, `grub-mkrescue`, and `qemu-system-i386`. All of these must be on `PATH`.

There is currently no test framework or test directory. There is therefore no single-test command; validate changes with `make check` and, when runtime behavior is affected, `make run` under QEMU.

At present, `make check` is not fully green: the menu compilation exposes a missing `uint32_t` definition in `drivers/cpu/cpu.h`, and the Makefile only links `boot.o`, `kernel.o`, and `menu.o` even though menu/shell code calls additional driver implementations. Before relying on a build, check and complete the relevant module dependencies in the Makefile and header implementations.

## Architecture

- `kernel/boot.asm` supplies the Multiboot header, 16 KiB bootstrap stack, and 32-bit `_start` entry point. `_start` disables interrupts, sets `esp`, and calls `kernel_main`.
- `kernel/kernel.c` is the thin kernel entry; it currently starts `menu_start()`.
- `programs/menu/` owns the top-level text-menu state machine and transitions to the shell, hardware view, time view, or poweroff.
- `programs/shell/` owns the interactive command loop. Commands currently include `hello`, `cpuinfo`, `shutdown`, `clear`, and `exit`.
- `drivers/vga/` provides the 80x25 text display through memory-mapped VGA text-buffer address `0xB8000`.
- `drivers/keyboard/` reads PS/2 status/data ports and translates scancodes to characters or control-key constants.
- `drivers/cpu/` wraps CPUID and CPU-frequency/vendor reporting.
- `drivers/rtc/` contains RTC register access and BCD conversion.
- `drivers/sys/` contains port I/O and interrupt/power-control helpers.
- `linker.ld` places the kernel at 1 MiB and defines multiboot, text, rodata, data, and bss sections.
- `boot/grub/grub.cfg` boots `build/vss.iso`'s `/boot/kernel.elf` through GRUB's Multiboot support.

The executable is a collection of freestanding C objects plus the NASM bootstrap object. Keep all entry symbols, sections, and linker names consistent with `kernel/boot.asm` and `linker.ld`.

## Repository conventions

- Compile C for i386 freestanding execution with `-m32 -ffreestanding -fno-pie -fno-pic -fno-stack-protector -fno-asynchronous-unwind-tables -fno-unwind-tables -O0`.
- Do not assume hosted libc headers or runtime support. Integer types and small string helpers come from `drivers/std/stdint.h` and `drivers/std/othstd.h`.
- Include types such as `uint32_t` explicitly in every header or implementation that uses them. Includes are currently mixed between repository-relative paths and absolute `/home/franek/VSS/...` paths; preserve relative includes when touching nearby code instead of adding new machine-specific absolute paths.
- Driver APIs use paired `.h`/`.c` files, but several headers or `.c` files are still in a header-only/modularization transition. `static inline` declarations do not define implementations, and variables placed at header scope do not belong as definitions in every translation unit.
- Use VGA text helpers (`vga_clear`, `vga_print_color`, `vga_println_color`, `vga_putchar`) and `drivers/color.h` color constants rather than writing directly to the VGA buffer outside `drivers/vga/`.
- Keyboard input uses `kb_getchar()` and the control constants `KEY_NONE`, `KEY_UP`, `KEY_DOWN`, `KEY_RIGHT`, `KEY_LEFT`, and `KEY_ESC`. Scancode and PS/2 port handling belongs in `drivers/keyboard/`.
- Use `sys_outb`/`sys_inb` for hardware port access and keep low-level inline assembly in `drivers/sys/` or the appropriate hardware driver.
- Keep custom utility names consistent with the existing API (`mstrcmp`, `mstrncmp`, `mmemset`, `uint32_to_str`) instead of introducing libc-dependent equivalents.
- When adding a `.c` implementation, add the corresponding object to `Makefile` and list its dependencies in the kernel link step; a source file that exists is not automatically included in the ISO.
