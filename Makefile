ASM = nasm
CC = gcc
LD = ld

BUILD = build
ISO_DIR = $(BUILD)/iso

KERNEL = $(BUILD)/kernel.elf
ISO = $(BUILD)/vss.iso
BOOT_OBJECT = $(BUILD)/boot.o
C_OBJECTS = \
	$(BUILD)/arch/x86/io.o \
	$(BUILD)/config/settings.o \
	$(BUILD)/kernel/kernel.o \
	$(BUILD)/programs/menu/menu.o \
	$(BUILD)/programs/shell/shell.o \
	$(BUILD)/programs/shell/commands.o \
	$(BUILD)/drivers/cpu/cpu.o \
	$(BUILD)/drivers/keyboard/keyboard.o \
	$(BUILD)/drivers/rtc/rtc.o \
	$(BUILD)/drivers/vga/vga.o \
	$(BUILD)/lib/std/othstd.o \
	$(BUILD)/lib/sys/sys.o \
	$(BUILD)/lib/std/string.o \
	$(BUILD)/lib/std/stdio.o \
	$(BUILD)/drivers/cpu/interrupts/interrupts.o \
	$(BUILD)/drivers/cpu/interrupts/idt.o \
	$(BUILD)/drivers/cpu/interrupts/isr.o 

CFLAGS = -m32 -ffreestanding -fno-pie -fno-pic \
         -fno-stack-protector -fno-asynchronous-unwind-tables \
         -fno-unwind-tables -O0 -MMD -MP

LDFLAGS = -m elf_i386 -T linker.ld -nostdlib

.PHONY: all clean run iso check

all: iso

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/boot.o: kernel/boot.asm | $(BUILD)
	$(ASM) -f elf32 $< -o $@

$(BUILD)/%.o: %.c | $(BUILD)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(KERNEL): $(BOOT_OBJECT) $(C_OBJECTS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(BOOT_OBJECT) $(C_OBJECTS)

check: $(KERNEL)
	grub-file --is-x86-multiboot $(KERNEL)

iso: $(KERNEL) check
	mkdir -p $(ISO_DIR)/boot/grub
	cp $(KERNEL) $(ISO_DIR)/boot/kernel.elf
	cp boot/grub/grub.cfg $(ISO_DIR)/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO) $(ISO_DIR)

run: iso
	@qemu-system-i386 -cdrom $(ISO) -m 32M

clean:
	@rm -rf $(BUILD)
	@echo "Removed build folder"

-include $(C_OBJECTS:.o=.d)
