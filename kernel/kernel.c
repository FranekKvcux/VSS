#include "../programs/menu/menu.h"
#include "../drivers/keyboard/keyboard.h"
#include "../drivers/vga/vga.h"
#include "../lib/std/stdio.h"
#include "../drivers/cpu/gdt/gdt.h"

#define KPANIC(msg) kpanic(msg, __FILE__, __LINE__)

#define good_cs 0x8
#define good_gdt_limit (GDT_ENTRIES * 8) - 1
#define good_ds 0x10

_Noreturn void kpanic(const char *str, const char *file, uint32_t line) {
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

	gdt_init();
	printf("GDT initialized..\n\n");

	printf("GDT limit: %u", gdt_get_limit());
	if (gdt_get_limit() == good_gdt_limit) {
		printf("              [OK]\n");
	} else {
		KPANIC("GDT limit is not good.");
	}

	printf("CS: 0x%X", gdt_get_cs());
	if (gdt_get_cs() == good_cs) {
		printf("                    [OK]\n");
	} else {
		KPANIC("GDT cs is not good.");
	}

	printf("DS: 0x%X", gdt_get_ds());
	if (gdt_get_ds() == good_ds) {
		printf("                   [OK]\n");
	} else {
		KPANIC("GDT ds is not good.");
	}

	kb_init();
	printf("\nKeyboard initialized..\n");

	for (;;) {
		asm volatile("hlt");
	}

	menu_start();
}
