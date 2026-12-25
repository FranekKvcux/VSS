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
#include "/home/franek/VSS/settings.h"

#define COUNT_OPTIONS	4

static void menu_print_two_digits(uint32_t value) {
	vga_putchar('0' + value / 10, BASIC);
	vga_putchar('0' + value % 10, BASIC);
}

static uint32_t menu_days_in_month(uint32_t year, uint32_t month) {
	static const uint8_t days[] = {
		31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
	};

	if (month == 2 && (year % 4 == 0) &&
	    (year % 100 != 0 || year % 400 == 0)) {
		return 29;
	}

	return days[month - 1];
}

static void menu_draw_time(RTC_time *rtc) {
	char year[11];
	int32_t hour = (int32_t)rtc->hour + (int32_t)time_utc_offset;
	uint32_t day = rtc->day;
	uint32_t month = rtc->month;
	uint32_t year_value = rtc->year;
	char *period = "";

	while (hour < 0) {
		hour += 24;
		if (day == 1) {
			if (month == 1) {
				month = 12;
				year_value--;
			} else {
				month--;
			}
			day = menu_days_in_month(year_value, month);
		} else {
			day--;
		}
	}
	while (hour >= 24) {
		hour -= 24;
		if (day == menu_days_in_month(year_value, month)) {
			day = 1;
			if (month == 12) {
				month = 1;
				year_value++;
			} else {
				month++;
			}
		} else {
			day++;
		}
	}

	if (mstrncmp(time_format, "12h", 3)) {
		if (hour >= 12) {
			period = " PM";
			if (hour > 12) {
				hour -= 12;
			}
		} else {
			period = " AM";
			if (hour == 0) {
				hour = 12;
			}
		}
	}

	uint32_to_str(year_value, year);
	vga_clear(BASIC);

	menu_print_two_digits(hour);
	vga_putchar(':', BASIC);
	menu_print_two_digits(rtc->minute);
	vga_putchar(':', BASIC);
	menu_print_two_digits(rtc->second);
	vga_println_color(period, BASIC);

	menu_print_two_digits(day);
	vga_putchar('.', BASIC);
	menu_print_two_digits(month);
	vga_putchar('.', BASIC);
	vga_println_color(year, BASIC);

	vga_print_color("\n[ESC]", INFO);
	vga_println_color(" Return", BASIC);
}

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

	vga_print_color("SHELL > ", INFO);
	vga_print_color(SHELL_NAME, BASIC);
	vga_putchar(' ', BASIC);
	vga_println_color(SHELL_VERSION, BASIC);
	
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

	while (1) {
		if (kb_try_getchar() == KEY_ESC) return;
	}
}

void menu_print_time() {
	RTC_time RTC;
	RTC_time previous;

	rtc_read(&RTC);
	menu_draw_time(&RTC);
	previous = RTC;

	while (1) {
		char c = kb_try_getchar();
		if (c == KEY_ESC) return;

		rtc_read(&RTC);
		if (RTC.second != previous.second ||
		    RTC.minute != previous.minute ||
		    RTC.hour != previous.hour ||
		    RTC.day != previous.day ||
		    RTC.month != previous.month ||
		    RTC.year != previous.year) {
			menu_draw_time(&RTC);
			previous = RTC;
		}
	}
}

void menu_print_settings() {
	int settings_selected = 0;
	int settings_count_options = 1; // minus 1

	while (1) {
		vga_clear(BASIC);
		if (settings_selected == 0) {
			vga_print_color("> Time Format          [", INV_BASIC);
			vga_print_color(time_format, INV_BASIC);
			vga_println_color("]", INV_BASIC);
		} else {
			vga_print_color("  Time Format          [", BASIC);
			vga_print_color(time_format, BASIC);
			vga_println_color("]", BASIC);
		}

		if (settings_selected == 1) {
			char utc_buf[5];
			int8_to_str(time_utc_offset, utc_buf);
			vga_print_color("> Time UTC offset      [", INV_BASIC);
			vga_print_color(utc_buf, INV_BASIC);
			vga_println_color("]", INV_BASIC);
		} else {
			char utc_buf[5];
			int8_to_str(time_utc_offset, utc_buf);
			vga_print_color("  Time UTC offset      [", BASIC);
			vga_print_color(utc_buf, BASIC);
			vga_println_color("]", BASIC);
		}

		vga_print_color("\n[ESC]", INFO);
		vga_println_color(" Return", BASIC);

		char c = kb_getchar();
		if (c == KEY_UP) {
			if (settings_selected > 0) {
				settings_selected--;
			}
		}
		if (c == KEY_DOWN) {
			if (settings_selected < settings_count_options) {
				settings_selected++;
			}
		}
		if (settings_selected == 0) {
			if (c == KEY_RIGHT || c == KEY_LEFT) {
				if (mstrncmp(time_format, "24h", 3)) {
					time_format = "12h";
				} else {
					time_format = "24h";
				}
			}
		}
		if (settings_selected == 1) {
			if (c == KEY_RIGHT && time_utc_offset < 14) {
				time_utc_offset++;
			}
			if (c == KEY_LEFT && time_utc_offset > -12) {
				time_utc_offset--;
			}
		}
		if (c == KEY_ESC) return;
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
		menu_if_selected_print(3, "SETTINGS", selected);
		menu_if_selected_print(4, "SHUTDOWN", selected);

		c = kb_getchar();
		
		if (c == KEY_UP) {
			if (selected > 0) {
				selected--;
			}
		}

		if (c == KEY_DOWN) {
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

			if (selected == COUNT_OPTIONS -1) {		// SETTINGS
				menu_print_settings();
				continue;
			}
			
			if (selected == COUNT_OPTIONS) {		// SHUTDOWN
				vga_println_color("Thank you for using VSS", BASIC);
				vga_println_color("You can now safely poweroff your computer.", BASIC);
				sys_shutdown();
			}
		}
	}
}
