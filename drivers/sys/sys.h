#ifndef SYS_H
#define SYS_H

#include "/home/franek/VSS/drivers/std/stdint.h"

void sys_poweroff() {
	asm volatile(
		"outw %0, %1"
		:
		: "a"((uint16_t)0x2000),
		  "Nd"((uint16_t)0x604)
	);	
}

#endif
