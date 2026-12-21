#include "../menu/menu.h"
#include "../shell/shell.h"

#include "/home/franek/VSS/drivers/vga/vga.h"
#include "/home/franek/VSS/drivers/cpu/cpu.h"
#include "/home/franek/VSS/drivers/std/othstd.h"
#include "/home/franek/VSS/drivers/keyboard/keyboard.h"
#include "/home/franek/VSS/drivers/sys/sys.h"
#include "/home/franek/VSS/drivers/rtc/rtc.h"
#include "/home/franek/VSS/drivers/std/othstd.h"
#include "/home/franek/VSS/drivers/color.h"

#include "/home/franek/VSS/info.h"

void menu_print_hardware() {
	char freq_max[12];
	char freq_base[12]; 
	
	CpuFrequency freq = cpu_frequency();

	uint32_to_str(freq.max_mhz, freq_max);
	uint32_to_str(freq.base_mhz, freq_base);	

	vga_clear(BASIC);

	vga_print_color("OS > ", INFO);
	vga_print_color(OS_NAME, BASIC);
	vga_putchar(' ', BASIC);
	vga_println_color(OS_VERSION, BASIC);
	
	vga_print_color("CPU Company Name > ", INFO);
	vga_println_color(cpu_vendor(), BASIC);

	vga_print_color("Base clock speed > ", INFO);
	vga_print_color(freq_base, BASIC);
	vga_println_color(" mHz", BASIC);
	
	
	vga_print_color("Max clock speed > ", INFO);
	vga_print_color(freq_max, BASIC);
	vga_println_color(" mHz", BASIC);


	vga_print_color("\n[ESC]", INFO);
	vga_println_color(" Return", BASIC);

	char c = kb_getchar();
	if (c == KEY_ESC) {
		return;
	}
}

void menu_print_time() {
	RTC_time RTC;

	rtc_read(&RTC);

	char hour[2];
	char minute[2];
	char day[2];
	char month[2];
	char year[2];
	
	uint32_to_str(RTC.hour, hour);
	uint32_to_str(RTC.minute, minute);
	uint32_to_str(RTC.day, day);
	uint32_to_str(RTC.month, month);
	uint32_to_str(RTC.year, year);

	vga_clear(BASIC);

	vga_print_color(hour, BASIC);
	vga_putchar(':', BASIC);
	vga_println_color(minute, BASIC);

	vga_print_color(day, BASIC);
	vga_putchar('.', BASIC);
	vga_print_color(month, BASIC);
	vga_putchar('.', BASIC);
	vga_println_color(year, BASIC);

	vga_print_color("\n[ESC]", INFO);
	vga_println_color(" Return", BASIC);

	char c = kb_getchar();
	if (c == KEY_ESC) {
		return;
	}
}

void menu_if_selected_print(unsigned int n, char *str, unsigned int selected) {
	if (selected == n) {
		vga_print_color("> ", INV_BASIC);
		vga_println_color(str, INV_BASIC);
	} else {
		vga_print_color("  ", BASIC);
		vga_println_color(str, BASIC);
	}
}

void menu_start() {
	unsigned int selected = 0;

	char c = 0;
	
	vga_clear(BASIC);
	while (1) {
		vga_clear(BASIC);

		vga_println_color("VSS - Very Simple System", BASIC);
		
		menu_if_selected_print(0, "SHELL", selected);
		menu_if_selected_print(1, "HARDWARE", selected);
		menu_if_selected_print(2, "TIME", selected);
		menu_if_selected_print(3, "POWEROFF", selected);

		c = kb_getchar();
		
		if (c == '\x1') {
			if (selected > 0) {
				selected--;
			}
		}

		if (c == '\x2') {
			if (selected < COUNT_OPTIONS) {
				selected++;
			}
		}

		if (c == '\n') {
			if (selected == 0) {					// SHELL
				shell_start();
				continue;
			}
			if (selected == 1) {					// HARDWARE
				menu_print_hardware();
				continue;
			}
			if (selected == 2) {					// TIME
				menu_print_time();
				continue;
			}
			
			if (selected == COUNT_OPTIONS) {		// POWEROFF
				sys_poweroff();
			}
		}
	}
}
