#include "keyboard.h"
#include "../../lib/sys/sys.h"

static int extendet = 0;

char kb_get_extendet(unsigned char scancode, int *extendet) {
	*extendet = 0;
    if (scancode == 0x48) {				// UP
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
	else if (scancode == 0x01) {
		return KEY_ESC;
	}
	else if (scancode == 0x1D) {		// MakeRCTRL
		return KEY_MRCTRL;
	}
	else if (scancode == 0x9D) {		// BrakeRCTRL
		return KEY_BRCTRL; 
	}
	else {
		return KEY_NONE;
	}
}

char kb_getchar() {
    while (1) {
		char c = kb_try_getchar();
		if (c != KEY_NONE) return c;
	}
}

char kb_try_getchar() {
	unsigned char status = sys_inb(KEYBOARD_STATUS_PORT);
	if (!(status & 0x01)) return KEY_NONE;

	unsigned char scancode = sys_inb(KEYBOARD_DATA_PORT);

	if (extendet) {
		return kb_get_extendet(scancode, &extendet);
	}

	if (scancode == 0xE0) {
		extendet = 1;
		return KEY_NONE;
	}

	if (scancode == 0x01) return KEY_ESC;
	if (scancode >= sizeof(scancode_map)) return KEY_NONE;
	if (scancode & 0x80) return KEY_NONE;
	if (scancode == 0) return KEY_NONE;

	if (scancode == 0x1D) return KEY_MLCTRL;
	if (scancode == 0x2A) return KEY_MLSHIFT;
	if (scancode == 0x36) return KEY_MRSHIFT;

	if (scancode == 0x9D) return KEY_BLCTRL;
	if (scancode == 0xAA) return KEY_BLSHIFT;
	if (scancode == 0xB6) return KEY_BRSHIFT;

	return scancode_map[scancode];
}
