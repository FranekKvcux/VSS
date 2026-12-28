#ifndef VGA_H
#define VGA_H

#include <stdint.h>

#define VGA_ADDRES 0xB8000
#define VGA_HEIGHT 25
#define VGA_WIDTH 80

#define MAKE_COLOR(fg, bg) ((bg << 4) | fg)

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

extern unsigned char color;

extern int cursor_x;
extern int cursor_y;
extern unsigned short *VGA;

#define BASIC		MAKE_COLOR(WHITE, BLACK)
#define INV_BASIC	MAKE_COLOR(BLACK, WHITE)
#define INFO		MAKE_COLOR(LIGHT_GREEN, BLACK)
#define PROMPT      MAKE_COLOR(LIGHT_MAGENTA, BLACK)

void vga_init();

void vga_setcolor(unsigned char clr);

#define setcolor(clr) vga_setcolor(clr)

void vga_putchar_at(char c, int x, int y);

void vga_clear();

void vga_putchar(char c);

void vga_print(const char *str);

void vga_println(const char *str);

void vga_log(const char *str, int flag);

void vga_cursor_enable(uint8_t cursor_start, uint8_t cursor_end);

void vga_cursor_disable(void);

void vga_cursor_update(int x, int y);

#endif
