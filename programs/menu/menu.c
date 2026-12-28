#include "../menu/menu.h"
#include "../shell/shell.h"

#include "../../drivers/vga/vga.h"
#include "../../drivers/cpu/cpu.h"
#include "../../lib/std/othstd.h"
#include "../../drivers/keyboard/keyboard.h"
#include "../../lib/sys/sys.h"
#include "../../drivers/rtc/rtc.h"
#include "../../lib/std/stdio.h"
#include "../../lib/std/string.h"

#include "../../config/info.h"
#include "../../config/settings.h"

#define COUNT_OPTIONS	4

static void menu_print_two_digits(uint32_t value) {
	vga_setcolor(BASIC);
	vga_putchar('0' + value / 10);
	vga_putchar('0' + value % 10);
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

	if (strncmp(time_format, "12h", 3)) {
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
	vga_setcolor(BASIC);
	vga_clear();

	menu_print_two_digits(hour);
	vga_putchar(':');
	menu_print_two_digits(rtc->minute);
	vga_putchar(':');
	menu_print_two_digits(rtc->second);
	vga_println(period);

	menu_print_two_digits(day);
	vga_putchar('.');
	menu_print_two_digits(month);
	vga_putchar('.');
	vga_println(year);

	vga_setcolor(INFO);
	vga_print("\n[ESC]");
	vga_setcolor(BASIC);
	vga_println(" Return");
}

void menu_print_hardware() {	
	vga_setcolor(BASIC);
	vga_clear();

	vga_setcolor(INFO);
	printf("OS > ");
	vga_setcolor(BASIC);
	printf("%s %s %s\n", OS_NAME, OS_VERSION, OS_ARCH);

	vga_setcolor(INFO);
	printf("SHELL > ");
	vga_setcolor(BASIC);
	printf("%s %s\n", SHELL_NAME, SHELL_VERSION);
	
	vga_setcolor(INFO);
	vga_print("CPU Name > ");
	vga_setcolor(BASIC);
	printf("%s\n", cpu_name());

	vga_setcolor(INFO);
	printf("\n[ESC]");
	vga_setcolor(BASIC);
	printf(" Return\n");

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
			vga_setcolor(INV_BASIC);
			printf("> Time Format          [%s]\n", time_format);
		} else {
			vga_setcolor(BASIC);
			printf("  Time Format          [%s]\n", time_format);
		}

		if (settings_selected == 1) {
			vga_setcolor(INV_BASIC);
			printf("> Time UTC offset      [%d]\n", time_utc_offset);
		} else {
			vga_setcolor(BASIC);
			printf("  Time UTC offset      [%d]\n", time_utc_offset);
		}

		vga_setcolor(INFO);
		printf("\n[ESC]");
		vga_setcolor(BASIC);
		printf(" Return\n");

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
				if (strncmp(time_format, "24h", 3)) {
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
		vga_setcolor(INV_BASIC);
		printf("> %s\n", str);
	} else {
		vga_setcolor(BASIC);
		printf("  %s\n", str);
	}
}

void menu_start() {
	unsigned int selected = 0;

	char c = 0;
	
	vga_cursor_disable();
	vga_setcolor(BASIC);
	vga_clear();
	while (1) {
		vga_setcolor(BASIC);
		vga_clear();

		printf("VSS - Very Simple System\n");
		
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
				vga_setcolor(BASIC);
				printf("\nThank you for using VSS\n");
				printf("You can now safely poweroff your computer.\n");
				sys_shutdown();
			}
		}
	}
}
