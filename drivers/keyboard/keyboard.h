#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "/home/franek/VSS/drivers/stdint/stdint.h"

#define KEYBOARD_DATA_PORT 0x60
#define KEYBOARD_STATUS_PORT 0x64

static char scancode_map[] = {
    0,   0,  '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t','q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0,   '\\','z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0,  ' '
};

static inline uint8_t kb_inb(uint16_t port) {
	uint8_t result;
	asm volatile(
		"inb %1, %0"
		: "=a"(result)
		: "Nd"(port)
	);
	return result;
}

char kb_getchar() {
	unsigned char status = kb_inb(KEYBOARD_STATUS_PORT);
	while (1) {
		if (!(status & 0x01)) continue;
	
		unsigned char scancode = kb_inb(KEYBOARD_STATUS_PORT);

		if (scancode >= sizeof(scancode_map)) continue;
		if (scancode & 0x80) continue;
		if (scancode == 0) continue;

		char c = scancode_map[scancode];

		return c;
	}
}

#endif
