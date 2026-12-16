ASM = nasm
CC = gcc
LD = ld

BUILD = build
ISO_DIR = $(BUILD)/iso

KERNEL = $(BUILD)/kernel.elf
ISO = $(BUILD)/vss.iso

CFLAGS = -m32 -ffreestanding -fno-pie -fno-pic \
         -fno-stack-protector -fno-asynchronous-unwind-tables \
         -fno-unwind-tables -O0

LDFLAGS = -m elf_i386 -T linker.ld -nostdlib

.PHONY: all clean run iso check

all: iso

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/boot.o: kernel/boot.asm | $(BUILD)
	$(ASM) -f elf32 $< -o $@

$(BUILD)/kernel.o: kernel/kernel.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(KERNEL): $(BUILD)/boot.o $(BUILD)/kernel.o linker.ld
	$(LD) $(LDFLAGS) -o $@ $(BUILD)/boot.o $(BUILD)/kernel.o

check: $(KERNEL)
	grub-file --is-x86-multiboot $(KERNEL)

iso: $(KERNEL) check
	mkdir -p $(ISO_DIR)/boot/grub
	cp $(KERNEL) $(ISO_DIR)/boot/kernel.elf
	cp boot/grub/grub.cfg $(ISO_DIR)/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO) $(ISO_DIR)

run: iso
	qemu-system-i386 -cdrom $(ISO) -m 32M

clean:
	rm -rf $(BUILD)

all:
	make clean
	make run
