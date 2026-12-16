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

#define KEY_NONE 	'\x0'
#define KEY_UP		'\x1'
#define KEY_DOWN	'\x2'
#define KEY_RIGHT	'\x3'
#define KEY_LEFT	'\x4'

int key_extended = 0;
char c;



char kb_getchar() {	
	while (1) {
		unsigned char status = kb_inb(KEYBOARD_STATUS_PORT);
		if (!(status & 0x01)) continue;
	
		unsigned char scancode = kb_inb(KEYBOARD_DATA_PORT);

		if (scancode == 0xE0) {
			return kb_getkey(scancode);
		}
		
		if (scancode >= sizeof(scancode_map)) continue;
		if (scancode & 0x80) continue;
		if (scancode == 0) continue;

		c = scancode_map[scancode];

		return c;
	}
}

char kb_getkey(unsigned char scancode) {
	if (scancode == 0x0) { 				// NONE
		return KEY_NONE;
	}
	else if (scancode == 0x48) {		// UP
		return KEY_UP;
	}
	else if (scancode == 0x50) {		// DOWN
		return KEY_DOWN;
	}
	else if (scancode == 0x4D) {		// RIGHT
		return KEY_RIGHT;
	}
	else if (scancode == 0x4B) {		// LEFT
		return KEY_LEFT;
	}
}

#endif
