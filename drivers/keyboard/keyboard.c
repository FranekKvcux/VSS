#include "keyboard.h"
#include "../sys/sys.h"

static int extendet = 0;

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

char kb_getchar() {
    while (1) {
		unsigned char status = sys_inb(KEYBOARD_STATUS_PORT);
		if (!(status & 0x01)) continue;
	
		unsigned char scancode = sys_inb(KEYBOARD_DATA_PORT);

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