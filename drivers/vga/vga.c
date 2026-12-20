#include "vga.h"

#include "../color.h"

int cursor_x = 0;
int cursor_y = 0;

void vga_putchar_at(char c, int x, int y, unsigned char color) {
    unsigned short *VGA = (unsigned short *)VGA_ADDRES;	
	VGA[y * VGA_WIDTH + x] = (unsigned char)c | ((unsigned char)color << 8);
}

void vga_clear(unsigned char color) {
    unsigned short *VGA = (unsigned short *)VGA_ADDRES;
	unsigned short blank = (unsigned short)(' ') | ((unsigned char)color << 8);
	for (int i = 0; i < VGA_HEIGHT * VGA_WIDTH; i++) {
		VGA[i] = blank;
	}
	cursor_x = 0;
	cursor_y = 0;
}

void vga_putchar(char c, unsigned char color) {
    if (c == '\n') {
		cursor_x = 0;
		cursor_y++;
	} else {
		vga_putchar_at(c, cursor_x, cursor_y, color);
		cursor_x++;
		if (cursor_x >= VGA_WIDTH) {
			cursor_x = 0;
			cursor_y++;
		}
	}

	if (cursor_y >= VGA_HEIGHT) {
		cursor_y = 0;
	}
}

void vga_print_color(const char *str, unsigned char color) {
    for (int i = 0; str[i] != '\0'; i++) {
		vga_putchar(str[i], color);
	}
}

void vga_print(const char *str) {
    vga_print_color(str, BASIC);
}

void vga_println(const char *str) {
	vga_print(str);
	vga_putchar('\n', BASIC);
}

void vga_println_color(const char *str, unsigned char color) {
	vga_print_color(str, color);
	vga_putchar('\n', color);
}