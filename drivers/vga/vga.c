#include "vga.h"

#include "../../arch/x86/io.h"
#include "../rtc/rtc.h"
#include "../color.h"
#include "../../lib/std/othstd.h"

int cursor_x;
int cursor_y;
unsigned short *VGA;

void vga_init() {
	cursor_x = 0;
	cursor_y = 0;
	VGA = (unsigned short *)VGA_ADDRES;
	for (int i = 0; i < VGA_HEIGHT * VGA_WIDTH; i++) {
		VGA[i] = (unsigned short)(' ') | ((unsigned char) BASIC << 8);
	}
}

void vga_putchar_at(char c, int x, int y, unsigned char color) {
	VGA[y * VGA_WIDTH + x] = (unsigned char)c | ((unsigned char)color << 8);
}

void vga_clear(unsigned char color) {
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

void vga_log(const char *str, int flag) {
	RTC_time rtc;

	unsigned char color;
	
	if (flag == 0x0) {
		color = MAKE_COLOR(WHITE, BG);
	} else if (flag == 0x1) {
		color = MAKE_COLOR(LIGHT_GREEN, BG);
	} else if (flag == 0x2) {
		color = MAKE_COLOR(YELLOW, BG);
	} else if (flag == 0x3) {
		color = MAKE_COLOR(RED, BG);
	} else if (flag == 0x4) {
		color = MAKE_COLOR(LIGHT_GRAY, BG);
	} else {
		color = MAKE_COLOR(WHITE, BG);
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
	
	vga_putchar('[', color);
	vga_print_color(hour, color);
	vga_putchar(':', color);
	vga_print_color(minute, color);
	vga_putchar(':', color);
	vga_print_color(second, color);

	vga_putchar(' ', color);

	vga_print_color(day, color);
	vga_putchar('.', color);
	vga_print_color(month, color);
	vga_putchar('.', color);
	vga_print_color(year, color);
	vga_putchar(']', color);

	vga_putchar(' ', color);
	vga_putchar('[', color);

	/* 
	FLAGS:
	 - 0x0 - INFO		(white)
	 - 0x1 - SUCCESS	(green)
	 - 0x2 - WARN		(yellow)
	 - 0x3 - ERROR		(red)
	 - 0x4 - DEBUG		(grey)
	*/
	if (flag == 0x0) {
		vga_print_color("INFO", color);
	} else if (flag == 0x1) {
		vga_print_color("SUCCESS", color);
	} else if (flag == 0x2) {
		vga_print_color("WARN", color);
	} else if (flag == 0x3) {
		vga_print_color("ERROR", color);
	} else if (flag == 0x4) {
		vga_print_color("DEBUG", color);
	}

	vga_putchar(']', color);
	vga_putchar(' ', color);
	
	vga_println_color(str, color);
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