#include "keyboard.h"
#include "../../arch/x86/io.h"

int extendet;

bool rshift_pressed;
bool lshift_pressed;

bool rctrl_pressed;
bool lctrl_pressed;

char scancode_map[58];
char scancode_shift_map[58];

void kb_init() {
	const char initial_scancode_map[] = {
		0,   0,  '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', KEY_BACKSPACE,
		'\t','q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', KEY_ENTER,
		0,   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
		0,   '\\','z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
		0, 0,  ' '
	};
	const char initial_scancode_shift_map[] = {
		0,   0,  '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', KEY_BACKSPACE,
		'\t','Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', KEY_ENTER,
		0,   'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '\"', '~',
		0,   '|','Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
		0, 0,  ' '
	};

	for (int i = 0; i < sizeof(scancode_map); i++) {
		scancode_map[i] = initial_scancode_map[i];
		scancode_shift_map[i] = initial_scancode_shift_map[i];
	}

	rshift_pressed = false;
	lshift_pressed = false;

	rctrl_pressed = false;
	lctrl_pressed = false;

	extendet = 0;
}

char kb_get_extendet(unsigned char scancode, int *extendet) {
	*extendet = 0;
    if (scancode == 0x48) {
		return KEY_UP;
	}
	else if (scancode == 0x50) {
		return KEY_DOWN;
	}
	else if (scancode == 0x4D) {
		return KEY_RIGHT;
	}
	else if (scancode == 0x4B) {
		return KEY_LEFT;
	}
	else if (scancode == 0x01) {
		return KEY_ESC;
	}
	else if (scancode == 0x1D) {		// MakeRCTRL
		rctrl_pressed = true;
		return KEY_NONE;
	}
	else if (scancode == 0x9D) {		// BrakeRCTRL
		rctrl_pressed = false;
		return KEY_NONE; 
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
	unsigned char status = inb(KEYBOARD_STATUS_PORT);
	if (!(status & 0x01)) return KEY_NONE;

	unsigned char scancode = inb(KEYBOARD_DATA_PORT);

	if (extendet) {
		return kb_get_extendet(scancode, &extendet);
	}

	if (scancode == 0xE0) {
		extendet = 1;
		return KEY_NONE;
	}

	if (scancode == 0xAA) {		// BRAKE LEFT SHIFT
		lshift_pressed = false;
		return KEY_NONE;
	}
	if (scancode == 0x2A) {		// MAKE LEFT SHIFT
		lshift_pressed = true;
		return KEY_NONE;
	}

	if (scancode == 0xB6) {		// BRAKE RIGHT SHIFT
		rshift_pressed = false;
		return KEY_NONE;
	}
	if (scancode == 0x36) {		// MAKE RIGHT SHIFT
		rshift_pressed = true;
		return KEY_NONE;
	}

	if (scancode == 0x1D) {		// MAKE LEFT CTRL
		lctrl_pressed = true;
		return KEY_NONE;
	}
	if (scancode == 0x9D) {		// BRAKE LEFT CTRL
		lctrl_pressed = false;
		return KEY_NONE;
	}


	if (scancode == 0x01) return KEY_ESC;
	if (scancode == 0) return KEY_NONE;

	if (scancode & 0x80) return KEY_NONE;
	if (scancode >= sizeof(scancode_map)) return KEY_NONE;

	return (lshift_pressed || rshift_pressed)
		? scancode_shift_map[scancode]
		: scancode_map[scancode];
}
