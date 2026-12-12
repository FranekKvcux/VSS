#ifndef VGA_H
#define VGA_H

#define VGA_ADDRES 0xB8000
#define VGA_HEIGHT 25
#define VGA_WIDTH 80

#define MAKE_COLOR(fg, bg) (bg << 4 | fg)

#define BLACK         0x0
#define BLUE          0x1
#define GREEN         0x2
#define CYAN          0x3
#define RED           0x4
#define MAGENTA       0x5
#define BROWN         0x6
#define LIGHT_GRAY    0x7
#define DARK_GRAY     0x8
#define LIGHT_BLUE    0x9
#define LIGHT_GREEN   0xA 
#define LIGHT_CYAN    0xB
#define LIGHT_RED     0xC
#define LIGHT_MAGENTA 0xD
#define YELLOW        0xE
#define WHITE         0xF

int cursor_x = 0;
int cursor_y = 0;

static inline void vga_outb(unsigned short port, unsigned char value) {
	asm volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

void vga_update_cursor(void) {
	unsigned short pos = cursor_y * VGA_WIDTH + cursor_x;

	vga_outb(0x3D4, 0x0F);
	vga_outb(0x3D5, pos & 0xFF);
	vga_outb(0x3D4, 0xE);
	vga_outb(0x3D5, pos >> 8);
}

void vga_putchar_at(char c, int x, int y, unsigned char color) {
    unsigned short *VGA = (unsigned short *)VGA_ADDRES;	
	VGA[y * VGA_WIDTH + x] = (unsigned char)c | ((unsigned char)color << 8);
}

void vga_clear(unsigned char color) {
	unsigned short *VGA = (unsigned short *)VGA_ADDRES;
	unsigned char blank = (unsigned char)(' ') | ((unsigned char)color << 8);
	for (int i = 0; i <= VGA_HEIGHT * VGA_WIDTH; i++) {
		VGA[i] = blank;
	}
	vga_update_cursor();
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

	vga_update_cursor();
}

void vga_print_color(const char *str, unsigned char color) {
	for (int i = 0; str[i] != '\0'; i++) {
		vga_putchar(str[i], color);
	}
}

void vga_print(const char *str) {
	vga_print_color(str, MAKE_COLOR(WHITE, BLACK));
}

void vga_println(const char *str) {
	vga_print(str);
	vga_putchar('\n', MAKE_COLOR(WHITE, BLACK));
}

void vga_println_color(const char *str, unsigned char color) {
	vga_print_color(str, color);
	vga_putchar('\n', color);
}

#endif
