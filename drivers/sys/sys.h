#ifndef SYS_H
#define SYS_H

#include "/home/franek/VSS/drivers/std/stdint.h"

static inline void sys_poweroff() {
	asm volatile(
		"outw %0, %1"
		:
		: "a"((uint16_t)0x2000),
		  "Nd"((uint16_t)0x604)
	);	
}

static inline void sys_outb(uint16_t port, uint8_t value) {
	asm volatile("outb %b0, %w1" : : "a"(value), "Nd"(port) : "memory");
}

static inline void sys_disable_int() {
	asm volatile("cli");
}

static inline void  sys_enable_int() {
	asm volatile("sti");
}

static inline uint8_t sys_inb(uint16_t port) {
	uint8_t result;
	asm volatile(
		"inb %1, %0"
		: "=a"(result)
		: "Nd"(port)
	);
	return result;
}

#endif
