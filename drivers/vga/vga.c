#include "vga.h"

#include "../../arch/x86/io.h"
#include "../rtc/rtc.h"
#include "../../lib/std/othstd.h"

int cursor_x;
int cursor_y;
unsigned short *VGA;
unsigned char color;

void vga_init() {
	cursor_x = 0;
	cursor_y = 0;
	color = MAKE_COLOR(WHITE, BLACK);
	VGA = (unsigned short *)VGA_ADDRES;
	for (int i = 0; i < VGA_HEIGHT * VGA_WIDTH; i++) {
		VGA[i] = (unsigned short)(' ') | ((unsigned char) color << 8);
	}
}

void vga_setcolor(unsigned char clr) {
	color = clr;
}

void vga_putchar_at(char c, int x, int y) {
	VGA[y * VGA_WIDTH + x] = (unsigned char)c | ((unsigned char)color << 8);
}

void vga_clear() {
	unsigned short blank = (unsigned short)(' ') | ((unsigned char)color << 8);
	for (int i = 0; i < VGA_HEIGHT * VGA_WIDTH; i++) {
		VGA[i] = blank;
	}
	cursor_x = 0;
	cursor_y = 0;
}

void vga_putchar(char c) {
    if (c == '\n') {
		cursor_x = 0;
		cursor_y++;
	} else {
		vga_putchar_at(c, cursor_x, cursor_y);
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

void vga_print(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
		vga_putchar(str[i]);
	}
}

void vga_println(const char *str) {
	vga_print(str);
	vga_putchar('\n');
}


void vga_log(const char *str, int flag) {
	RTC_time rtc;
	
	unsigned char clr;
	if (flag == 0x0) {
		clr = MAKE_COLOR(WHITE, color >> 4);
	} else if (flag == 0x1) {
		clr = MAKE_COLOR(LIGHT_GREEN, color >> 4);
	} else if (flag == 0x2) {
		clr = MAKE_COLOR(YELLOW, color >> 4);
	} else if (flag == 0x3) {
		clr = MAKE_COLOR(RED, color >> 4);
	} else if (flag == 0x4) {
		clr = MAKE_COLOR(LIGHT_GRAY, color >> 4);
	} else {
		clr = MAKE_COLOR(WHITE, color >> 4);
	}

	rtc_read(&rtc);
	char second[4];
	char minute[4];
	char hour[4];
	char day[4];
	char month[4];
	char year[5];

	uint32_to_str(rtc.second, second);
	uint32_to_str(rtc.minute, minute);
	uint32_to_str(rtc.hour, hour);
	uint32_to_str(rtc.day, day);
	uint32_to_str(rtc.month, month);
	uint32_to_str(rtc.year, year);
	
	vga_setcolor(clr);

	vga_putchar('[');
	vga_print(hour);
	vga_putchar(':');
	vga_print(minute);
	vga_putchar(':');
	vga_print(second);

	vga_putchar(' ');

	vga_print(day);
	vga_putchar('.');
	vga_print(month);
	vga_putchar('.');
	vga_print(year);
	vga_putchar(']');

	vga_putchar(' ');
	vga_putchar('[');

	/* 
	FLAGS:
	 - 0x0 - INFO		(white)
	 - 0x1 - SUCCESS	(green)
	 - 0x2 - WARN		(yellow)
	 - 0x3 - ERROR		(red)
	 - 0x4 - DEBUG		(grey)
	*/
	if (flag == 0x0) {
		vga_print("INFO");
	} else if (flag == 0x1) {
		vga_print("SUCCESS");
	} else if (flag == 0x2) {
		vga_print("WARN");
	} else if (flag == 0x3) {
		vga_print("ERROR");
	} else if (flag == 0x4) {
		vga_print("DEBUG");
	}

	vga_putchar(']');
	vga_putchar(' ');
	
	vga_println(str);
}

void vga_cursor_enable(uint8_t cursor_start, uint8_t cursor_end) {
	outb(0x3D4, 0x0A);
	outb(0x3D5, (inb(0x3D5) & 0xC0) | (cursor_start & 0x1F));

	outb(0x3D4, 0x0B);
	outb(0x3D5, (inb(0x3D5) & 0xE0) | (cursor_end & 0x1F));
}

void vga_cursor_disable(void) {
	outb(0x3D4, 0x0A);
	outb(0x3D5, inb(0x3D5) | 0x20);
}

void vga_cursor_update(int x, int y) {
	uint16_t pos = y * VGA_WIDTH + x;

    outb(0x3D4, 0x0F);
    outb(0x3D5, (uint8_t)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}