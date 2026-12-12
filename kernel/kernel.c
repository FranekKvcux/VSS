#include "/home/franek/VSS/drivers/cpu/cpu.h"
#include "/home/franek/VSS/drivers/vga/vga.h"
#include "/home/franek/VSS/drivers/keyboard/keyboard.h"

#define BG     BLACK

#define BASIC  MAKE_COLOR(WHITE, BG)
#define VSS    MAKE_COLOR(LIGHT_CYAN, BG)
#define ERROR  MAKE_COLOR(RED, BG)
#define INFO   MAKE_COLOR(LIGHT_GREEN, BG)
#define PROMPT MAKE_COLOR(YELLOW, BG)

int mstrcmp(char *s1, char *s2) {
	int i = 0;
	if (sizeof(s1) != sizeof(s2)) return 0;
	while (1) {
		if (s1[i] != s2[i]) return 0;
		if (s1[i] == '\0') break;
	}
	return 1;
}

int mstrncmp(char *s1, char *s2, int n) {
	int i = 0;
	while (1) {
		if (s1[i] != s2[i]) return 0;
		if (i == n-1) {
			return 1;
		}

		i++;
	}
	return 1;
}

void mmemset(char *buffer, char c, int size) {
	for (int i = 0; i != size; i++) {
		buffer[i] = c;
	}
}

void uint32_to_str(uint32_t num, char *buf) {
    char temp[10]; 
    int i = 0;

    if (num == 0) {
        buf[0] = '0';
        buf[1] = '\0';
        return;
    }

    while (num > 0) {
        temp[i++] = (num % 10) + '0';
        num /= 10;
    }

    int j = 0;
    while (i > 0) {
        buf[j++] = temp[--i];
    }

    buf[j] = '\0';
}

void kernel_main(void)
{	
	char freq_max[12];
	char freq_base[12]; 
	char freq_bus[12];
	
	CpuFrequency freq = cpu_frequency();

	uint32_to_str(freq.max_mhz, freq_max);
	uint32_to_str(freq.base_mhz, freq_base);
	uint32_to_str(freq.bus_mhz, freq_bus);
	
	vga_clear(BASIC);

	vga_print_color("Welcome to VSS!\n", VSS);
	
	char buffer[256];

	int new_line_terminal = 1;
	int i_buffer = 0;
	
    while (1) {
		// terminal (command line) logic
    	if (new_line_terminal) {
			// hello (debug)
			if (mstrncmp(buffer, "hello", 5)) {
				vga_print("\nHello World!");
			
			// cpuinfo
			} else if (mstrncmp(buffer, "cpuinfo", 7)) {
				vga_print("\n CPU Company:      ");
				vga_println_color(cpu_vendor(), INFO);
	
				vga_print(" Max clock speed:  ");
				vga_print_color(freq_max, INFO);
				vga_println_color(" mHz", INFO);

				vga_print(" Base clock speed: ");
				vga_print_color(freq_base, INFO);
				vga_println_color(" mHz", INFO);

				vga_print(" Bus clock speed:  ");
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
			
			// when user only presses enter ('\n')
			} else if (mstrcmp(buffer, "")) {
				// empty

			// error handler
			} else {
				vga_print_color("\nERROR: Unknown command", ERROR);
			}

			
			vga_print_color("\nVSS >>>", PROMPT);
			new_line_terminal = 0;
			i_buffer = 0;
			mmemset(buffer, 0, sizeof(buffer));
		}

		// typing logic
 		char c = kb_getchar();
 		
    	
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
