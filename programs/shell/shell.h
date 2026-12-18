#include "/home/franek/VSS/drivers/std/stdint.h"
#include "/home/franek/VSS/drivers/cpu/cpu.h"
#include "/home/franek/VSS/drivers/vga/vga.h"
#include "/home/franek/VSS/drivers/std/othstd.h"
#include "/home/franek/VSS/drivers/keyboard/keyboard.h"

#define BG     BLUE

#define BASIC  MAKE_COLOR(WHITE, BG)
#define ERROR  MAKE_COLOR(RED, BG)
#define INFO   MAKE_COLOR(LIGHT_GREEN, BG)
#define PROMPT MAKE_COLOR(YELLOW, BG)

void shell_start() {
	char freq_max[12];
	char freq_base[12]; 
	char freq_bus[12];
	
	CpuFrequency freq = cpu_frequency();

	uint32_to_str(freq.max_mhz, freq_max);
	uint32_to_str(freq.base_mhz, freq_base);
	uint32_to_str(freq.bus_mhz, freq_bus);

	char prompt[9] = "VSS >>> ";
	
	vga_clear(BASIC);

	vga_print_color("Welcome to VSS!\n", BASIC);
	
	char buffer[256];

	int new_line_terminal = 1;
	int i_buffer = 0;
	
    while (1) {
		// terminal (command line) logic
    	if (new_line_terminal) {
			// hello (debug)
			if (mstrncmp(buffer, "hello", 5)) {
				vga_print_color("\nHello World!", BASIC);
			
			// cpuinfo
			} else if (mstrncmp(buffer, "cpuinfo", 7)) {
				vga_print_color("\n CPU Company:      ", BASIC);
				vga_println_color(cpu_vendor(), INFO);
	
				vga_print_color(" Max clock speed:  ", BASIC);
				vga_print_color(freq_max, INFO);
				vga_println_color(" mHz", INFO);

				vga_print_color(" Base clock speed: ", BASIC);
				vga_print_color(freq_base, INFO);
				vga_println_color(" mHz", INFO);

				vga_print_color(" Bus clock speed:  ", BASIC);
				vga_print_color(freq_bus, INFO);
				vga_print_color(" mHz", INFO);
			
			// shutdown
			} else if (mstrncmp(buffer, "shutdown", 8)) {
				vga_println_color("Shutting down VSS...", BASIC);
				asm volatile(
					"outw %0, %1"
					:
					: "a"((uint16_t)0x2000),
					  "Nd"((uint16_t)0x604)
				);
			
			// clear
			} else if (mstrncmp(buffer, "clear", 5)) {
				vga_clear(BASIC);
				vga_print_color(prompt, PROMPT);
				new_line_terminal = 0;
				i_buffer = 0;
				mmemset(buffer, 0, sizeof(buffer));
				continue;
			
			// when user only presses enter ('\n')
			} else if (mstrcmp(buffer, "")) {
				// empty

			// error handler
			} else {
				vga_print_color("\nERROR: Unknown command", ERROR);
			}

			vga_putchar('\n', PROMPT);
			vga_print_color(prompt, PROMPT);
			new_line_terminal = 0;
			i_buffer = 0;
			mmemset(buffer, 0, sizeof(buffer));
		}

		// typing logic
 		char c = kb_getchar();
 		

		if (c == KEY_NONE) {
			continue;
		}

		if (c == KEY_UP) {
			continue;
		}

		if (c == KEY_DOWN) {
			continue;
		}

		if (c == KEY_RIGHT) {
			cursor_x++;
			i_buffer++;
			continue;
		}

		if (c == KEY_RIGHT) {
			cursor_x--;
			i_buffer--;
			continue;
		}
    	
    	if (c == '\n') {
    		buffer[i_buffer] = '\0';
    		new_line_terminal = 1;
    		continue;
    	} 

    	if (c == '\b') {
    		if (i_buffer > 0) {
    			i_buffer--;
    			buffer[i_buffer] = '\0';

    			if (cursor_x == 0) {
    				cursor_x = VGA_WIDTH;
    				cursor_y = cursor_y ? VGA_HEIGHT - 1 : cursor_y - 1;
    			} else {
    				cursor_x--;
    			}

    			vga_putchar_at(' ', cursor_x, cursor_y, BASIC);
    		}
    		continue;
    	}

    	if (i_buffer >= sizeof(buffer) - 1) {
    		continue;
    	}
    	
    	buffer[i_buffer++] = c;
    	vga_putchar(c, BASIC);
    }
}
