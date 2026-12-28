#include "../programs/menu/menu.h"
#include "../drivers/keyboard/keyboard.h"
#include "../drivers/vga/vga.h"
#include "../lib/std/stdio.h"
#include <stdnoreturn.h>

#define KPANIC(msg) kpanic(msg, __FILE__, __LINE__)

__attribute__((noreturn))
void kpanic(const char *str, const char *file, uint32_t line) {
	vga_cursor_disable();
	asm volatile("cli");

	vga_setcolor(MAKE_COLOR(WHITE, RED));
	vga_clear();

	printf("KERNEL PANIC");
	printf("\n%s", str);
	printf("\nLocation: %s on %u line", file, line);
	printf("\n You must reboot your computer", str);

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
