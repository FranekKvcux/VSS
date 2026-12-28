#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdbool.h>

#define KEYBOARD_DATA_PORT 0x60
#define KEYBOARD_STATUS_PORT 0x64

#define KEY_NONE 	0x0
#define KEY_UP		'\x1'
#define KEY_DOWN	'\x2'
#define KEY_RIGHT	'\x3'
#define KEY_LEFT	'\x4'
#define KEY_ESC		'\x5'
#define KEY_ENTER	'\n'
#define KEY_BACKSPACE	'\b'

#define KEY_MLCTRL	'\x6'
#define KEY_MRCTRL	'\x7'
#define KEY_MLSHIFT	'\x8'
#define KEY_MRSHIFT	'\x9'

#define KEY_BLCTRL	'\xA'
#define KEY_BRCTRL	'\xB'
#define KEY_BLSHIFT	'\xC'
#define KEY_BRSHIFT	'\xD'

extern int extendet;

extern bool rshift_pressed;
extern bool lshift_pressed;

extern bool rctrl_pressed;
extern bool lctrl_pressed;

extern char scancode_map[58];
extern char scancode_shift_map[58];

void kb_init();

char kb_get_extendet(unsigned char scancode, int *extendet);

char kb_getchar();
char kb_try_getchar();

#endif
