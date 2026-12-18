#include "/home/franek/VSS/programs/menu/menu.h"
#include "/home/franek/VSS/drivers/vga/vga.h"
#include "/home/franek/VSS/drivers/cpu/cpu.h"
#include "/home/franek/VSS/drivers/std/stdint.h"
#include "/home/franek/VSS/drivers/std/othstd.h"
#include "/home/franek/VSS/drivers/keyboard/keyboard.h"
#include "/home/franek/VSS/programs/shell/shell.h"
#include "/home/franek/VSS/drivers/sys/sys.h"

#include "/home/franek/VSS/drivers/color.h"

void menu_print_hardware() {
	char freq_max[12];
	char freq_base[12]; 
	char freq_bus[12];
	
	CpuFrequency freq = cpu_frequency();

	uint32_to_str(freq.max_mhz, freq_max);
	uint32_to_str(freq.base_mhz, freq_base);
	uint32_to_str(freq.bus_mhz, freq_bus);	

	vga_clear(BASIC);
	
	vga_print_color("Company Name > ", BASIC);
	vga_println_color(cpu_vendor(), INFO);

	vga_print_color("Max clock speed > ", BASIC);
	vga_print_color(freq_max, INFO);
	vga_println_color("mHz", BASIC);



	vga_print_color("\n[ESC] Return", BASIC);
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
	
	int menu_on = 1;
	int hardware_on = 0;

	char c = 0;
	
	vga_clear(BASIC);
	while (1) {
		while (menu_on) {
			vga_clear(BASIC);

			vga_println_color("VSS - Very Simple System", BASIC);
			
			menu_if_selected_print(0, "SHELL", selected);
			menu_if_selected_print(1, "HARDWARE", selected);
			menu_if_selected_print(2, "POWEROFF", selected);

			c = kb_getchar();
			
			if (c == '\x1') {
				if (selected > 0) {
					selected--;
				}
			}

			if (c == '\x2') {
				if (selected < COUNT_OPTIONS - 1) {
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
					menu_on = 0;
					hardware_on = 1;
				}
				if (selected == COUNT_OPTIONS - 1) {		// POWEROFF
					sys_poweroff();
				}
			}
		}
		c = kb_getchar();
		if (hardware_on && c == KEY_ESC) {
			menu_on = 1;
			hardware_on = 0;
		}
	}
}
