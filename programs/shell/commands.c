#include "commands.h"
#include "../../drivers/color.h"
#include "../../drivers/vga/vga.h"
#include "../../lib/std/othstd.h"
#include "../../lib/sys/sys.h"
#include "shell.h"

void cmd_hello() {
    vga_println_color("\nHello World!", BASIC);
}

void cmd_shutdown() {
    vga_println_color("\nThank you for using VSS", BASIC);
    vga_println_color("You can now safely poweroff your computer.", BASIC);
    sys_shutdown();
}

void cmd_clear() {
    vga_clear(BASIC);
    vga_print_color(prompt, PROMPT);
    new_line_terminal = 0;
    i_buffer = 0;
    mmemset(buffer, 0, sizeof(buffer));
}