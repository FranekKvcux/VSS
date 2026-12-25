#include "sys.h"

#include "/home/franek/VSS/drivers/std/stdint.h"

void sys_shutdown() {
    asm volatile("cli");
	for (;;) {
		asm volatile("hlt");
	}
}

void sys_outb(uint16_t port, uint8_t value) {
    asm volatile("outb %b0, %w1" : : "a"(value), "Nd"(port) : "memory");
}

void sys_disable_int() {
    asm volatile("cli");
}

void sys_enable_int() {
    asm volatile("sti");
}

uint8_t sys_inb(uint16_t port) {
    uint8_t result;
	asm volatile(
		"inb %1, %0"
		: "=a"(result)
		: "Nd"(port)
	);
	return result;
}