#include "/home/franek/VSS/drivers/cpu/cpu.h"
#include "/home/franek/VSS/drivers/vga/vga.h"

void kernel_main(void)
{
	unsigned int basic_color = MAKE_COLOR(WHITE, BLACK);
	//unsigned int vss_color   = MAKE_COLOR(LIGHT_RED, BLACK);
	vga_clear(basic_color);

	vga_println("Welcome to VSS!");
	vga_println("VSS >>> ");
			
    while (1) {
    	asm volatile("hlt");
    }
}
