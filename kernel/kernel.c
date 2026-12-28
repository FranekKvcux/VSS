#include "../programs/menu/menu.h"
#include "../drivers/keyboard/keyboard.h"
#include "../drivers/vga/vga.h"
#include "../drivers/color.h"
#include "../lib/std/stdio.h"
#include "../lib/std/othstd.h"

void kpanic(const char *str) {
	asm volatile("cli");
	vga_clear(ERROR);
	vga_print_color("KERNEL PANIC", ERROR);
	vga_println_color(str, ERROR);
	for (;;) {
		asm volatile("hlt");
	}
}

void kernel_main(void) {
	vga_init();	
	printf("VGA initialized..\n");
	kb_init();
	printf("Keyboard initialized..\n");

	menu_start();
}
