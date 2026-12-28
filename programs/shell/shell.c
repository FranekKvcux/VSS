#include "../../drivers/cpu/cpu.h"
#include "../../drivers/vga/vga.h"
#include "../../lib/std/string.h"
#include "../../drivers/keyboard/keyboard.h"
#include "../../lib/std/stdio.h"
#include "commands.h"

#include "../shell/shell.h"
#include "../menu/menu.h"

char buffer[256];
char prompt[3] = "$ ";
int new_line_terminal = 0;
unsigned long i_buffer = 0;
bool ctrl_c_int;

void shell_start() {
	vga_setcolor(BASIC);
	vga_clear();

	vga_print("Welcome to VSS!\n");

	vga_setcolor(PROMPT);
	vga_print(prompt);
	vga_cursor_enable(14, 15);
	
    while (1) {
		// terminal (command line) logic
		if (ctrl_c_int) {
			setcolor(BASIC);
			printf("\n^C\n");
			i_buffer = 0;
			new_line_terminal = 0;
			ctrl_c_int = 0;
			mmemset(buffer, 0, sizeof(buffer));
			vga_setcolor(PROMPT);
			vga_print(prompt);
		}

    	if (new_line_terminal) {
			// hello (debug)
			if (strcmp(buffer, "hello")) {
				cmd_hello();
						
			// shutdown
			} else if (strcmp(buffer, "shutdown")) {
				vga_cursor_disable();
				cmd_shutdown();
			
			// clear
			} else if (strcmp(buffer, "clear")) {
				cmd_clear();
				continue;

			// exit
			} else if (strcmp(buffer, "exit")) {
				vga_setcolor(BASIC);
				vga_clear();
				menu_start();
				break;
			
			} else if (strcmp(buffer, "iotest")) {
				char c = 'h';
				uint32_t u = 3122;
				int32_t d  = -2134;
				char *s = "Hello!";
				printf("\nSTR=%s   CHAR=%c   UINT=%u   INT=%d   HEXx=%X   HEXX=%x\n", s, c, u, d, u, u);
			
			} else if (strncmp(buffer, "echo ", 5)) {
				cmd_echo(&buffer[5]);
				
			} else if (strcmp(buffer, "help")) {
				cmd_help();

			} else if (strcmp(buffer, "kpanic")) {
				cmd_kpanic();
			
			// when user only presses enter ('\n')
			} else if (strcmp(buffer, "")) {
				vga_setcolor(BASIC);
				vga_putchar('\n');
				vga_log("Nothing was entered", 0x2);

			// error handler
			} else {
				vga_setcolor(BASIC);
				vga_putchar('\n');
				vga_log("Unknown command", 0x2);
			}

			vga_setcolor(PROMPT);
			vga_print(prompt);
			new_line_terminal = 0;
			i_buffer = 0;
			mmemset(buffer, 0, sizeof(buffer));
		}

		// typing logic
		vga_cursor_update(cursor_x, cursor_y);
 		char c = kb_getchar();

		if (c == 'c' && (rctrl_pressed || lctrl_pressed)) {
			ctrl_c_int = true;
			new_line_terminal = 1;
			continue;
		}

		if (c == KEY_ESC) {
			vga_setcolor(BASIC);
			vga_clear();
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
			vga_setcolor(BASIC);
			vga_putchar(' ');
			cursor_x--;
    		continue;
    	}

    	if (i_buffer >= sizeof(buffer) - 1) {
    		continue;
    	}
    	
		vga_setcolor(BASIC);
    	buffer[i_buffer++] = c;
    	vga_putchar(c);
    }
	vga_cursor_disable();
	return;
}
