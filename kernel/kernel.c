#include "/home/franek/VSS/drivers/cpu/cpu.h"
#include "/home/franek/VSS/drivers/vga/vga.h"
#include "/home/franek/VSS/drivers/keyboard/keyboard.h"

void kernel_main(void)
{
	unsigned int basic_color = MAKE_COLOR(GREEN, BLACK);
	unsigned int vss_color   = MAKE_COLOR(MAGENTA, BLACK);
	vga_clear(basic_color);

	vga_print_color("Welcome to VSS!\n", vss_color);
	char key_buffer;
	
    while (1) {
		vga_print_color("VSS >>> ", basic_color);
    	vga_draw_cursor(basic_color);
    	
    	key_buffer = kb_getchar();
    	vga_putchar(key_buffer, basic_color);

    	vga_clear_cursor(basic_color);
    }
}
