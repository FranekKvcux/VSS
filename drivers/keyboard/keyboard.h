#ifndef KEYBOARD_H
#define KEYBOARD_H

#include "/home/franek/VSS/drivers/std/stdint.h"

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

#define KEY_NONE 	0x0
#define KEY_UP		'\x1'
#define KEY_DOWN	'\x2'
#define KEY_RIGHT	'\x3'
#define KEY_LEFT	'\x4'
#define KEY_ESC		'\x5'

char kb_get_extendet(unsigned char scancode, int *extendet) {
	if (scancode == 0x48) {				// UP
		*extendet = 0;
		return KEY_UP;
	}
	else if (scancode == 0x50) {		// DOWN
		*extendet = 0;
		return KEY_DOWN;
	}
	else if (scancode == 0x4D) {		// RIGHT
		*extendet = 0;
		return KEY_RIGHT;
	}
	else if (scancode == 0x4B) {		// LEFT
		*extendet = 0;
		return KEY_LEFT;
	}
	else if (scancode == 0x01) {
		*extendet = 0;
		return KEY_ESC;
	} else {
		*extendet = 0;
		return KEY_NONE;
	}
}

int extendet = 0;

char kb_getchar() {	
	while (1) {
		unsigned char status = kb_inb(KEYBOARD_STATUS_PORT);
		if (!(status & 0x01)) continue;
	
		unsigned char scancode = kb_inb(KEYBOARD_DATA_PORT);

		if (extendet) {
			return kb_get_extendet(scancode, &extendet);
		}

		if (scancode == 0xE0) {
			extendet = 1;
		}
		
		if (scancode >= sizeof(scancode_map)) continue;
		if (scancode & 0x80) continue;
		if (scancode == 0) continue;

		char c = scancode_map[scancode];

		return c;
	}
}

#endif
