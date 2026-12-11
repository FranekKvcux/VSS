#include "/home/franek/VSS/drivers/cpu/cpu.h"
#include "/home/franek/VSS/drivers/vga/vga.h"
#include "/home/franek/VSS/drivers/keyboard/keyboard.h"

#define BG    BLACK

#define BASIC MAKE_COLOR(WHITE, BG)
#define VSS   MAKE_COLOR(LIGHT_CYAN, BG)
#define ERROR MAKE_COLOR(RED, BG)
#define INFO  MAKE_COLOR(LIGHT_GREEN, BG)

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

	vga_print(" CPU Company:      ");
	vga_println_color(cpu_vendor(), INFO);
	
	vga_print(" Max clock speed:  ");
	vga_print_color(freq_max, INFO);
	vga_println_color(" mHz", INFO);

	vga_print(" Base clock speed: ");
	vga_print_color(freq_base, INFO);
	vga_println_color(" mHz", INFO);

	vga_print(" Bus clock speed:  ");
	vga_print_color(freq_bus, INFO);
	vga_println_color(" mHz", INFO);
	
	char key_buffer;
	
    while (1) {
		vga_print_color("VSS >>> ", BASIC);
    	vga_draw_cursor(BASIC);
    	
    	key_buffer = kb_getchar();
    	vga_putchar(key_buffer, BASIC);

    	vga_clear_cursor(BASIC);
    }
}
