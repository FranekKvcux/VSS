#include "sys.h"

#include "../std/stdint.h"

void sys_shutdown() {
    asm volatile("cli");
	for (;;) {
		asm volatile("hlt");
	}
}

void sys_disable_int() {
    asm volatile("cli");
}

void sys_enable_int() {
    asm volatile("sti");
}