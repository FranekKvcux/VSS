#include "../../drivers/cpu/cpu.h"
#include "../../drivers/vga/vga.h"
#include "../../lib/std/string.h"
#include "../../lib/std/othstd.h"
#include "../../drivers/keyboard/keyboard.h"
#include "../../drivers/color.h"
#include "../../lib/std/stdio.h"
#include "commands.h"

#include "../shell/shell.h"
#include "../menu/menu.h"

char buffer[256];
char prompt[3] = "$ ";
int new_line_terminal = 0;
unsigned long i_buffer = 0;

void shell_start() {
	char freq_max[12];
	char freq_base[12]; 
	char freq_bus[12];
	
	CpuFrequency freq = cpu_frequency();

	uint32_to_str(freq.max_mhz, freq_max);
	uint32_to_str(freq.base_mhz, freq_base);
	uint32_to_str(freq.bus_mhz, freq_bus);
	
	vga_clear(BASIC);

	vga_print_color("Welcome to VSS!\n", BASIC);

	vga_print_color(prompt, PROMPT);
	vga_cursor_enable(14, 15);
	
    while (1) {
		// terminal (command line) logic
    	if (new_line_terminal) {
			// hello (debug)
			if (mstrcmp(buffer, "hello")) {
				cmd_hello();
						
			// shutdown
			} else if (mstrcmp(buffer, "shutdown")) {
				vga_cursor_disable();
				cmd_shutdown();
			
			// clear
			} else if (mstrcmp(buffer, "clear")) {
				cmd_clear();
				continue;

			// exit
			} else if (mstrcmp(buffer, "exit")) {
				vga_clear(BASIC);
				menu_start();
				break;
			
			} else if (mstrcmp(buffer, "iotest")) {
				char c = 'h';
				uint32_t u = 3122;
				int32_t d  = -2134;
				char *s = "Hello!";
				printf("\nSTR=%s   CHAR=%c   UINT=%u   INT=%d   HEXx=%X   HEXX=%x\n", s, c, u, d, u, u);
				
			// when user only presses enter ('\n')
			} else if (mstrcmp(buffer, "")) {
				vga_putchar('\n', BASIC);
				vga_log("Nothing was entered", 0x2);

			// error handler
			} else {
				vga_putchar('\n', BASIC);
				vga_log("Unknown command", 0x2);
			}

			vga_print_color(prompt, PROMPT);
			new_line_terminal = 0;
			i_buffer = 0;
			mmemset(buffer, 0, sizeof(buffer));
		}

		// typing logic
		vga_cursor_update(cursor_x, cursor_y);
 		char c = kb_getchar();

		if (c == KEY_ESC) {
			vga_clear(BASIC);
			menu_start();
			break;
		}
    	
    	if (c == KEY_ENTER) {
    		buffer[i_buffer] = '\0';
    		new_line_terminal = 1;
    		continue;
    	} 

    	if (c == KEY_BACKSPACE) {
    		if (i_buffer > 0) {
    			i_buffer--;
    			buffer[i_buffer] = '\0';

    			if (cursor_x == 0) {
    				cursor_x = VGA_WIDTH - 1;
    				cursor_y = cursor_y ? cursor_y - 1 : 0;
    			} else {
    				cursor_x--;
    			}
    		}
    		continue;
    	}

    	if (i_buffer >= sizeof(buffer) - 1) {
    		continue;
    	}
    	
    	buffer[i_buffer++] = c;
    	vga_putchar(c, BASIC);
    }
	vga_cursor_disable();
	return;
}
