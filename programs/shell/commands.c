#include "commands.h"
#include "../../drivers/vga/vga.h"
#include "../../lib/std/string.h"
#include "../../lib/std/othstd.h"
#include "../../lib/sys/sys.h"
#include "../../lib/std/stdio.h"
#include "shell.h"
#include "../../kernel/kernel.h"

void cmd_hello() {
    setcolor(BASIC);
    printf("\nHello, World!\n");
}

void cmd_shutdown() {
    setcolor(BASIC);
    printf("\nThank you for using VSS\n");
    printf("You can now safely poweroff your computer.\n");
    sys_shutdown();
}

void cmd_clear() {
    setcolor(BASIC);
    vga_clear();
    setcolor(PROMPT);
    printf("%s", prompt);
    new_line_terminal = 0;
    i_buffer = 0;
    mmemset(buffer, 0, sizeof(buffer));
}

void cmd_echo(char *str) {
    setcolor(BASIC);
    printf("\n%s\n", str);
}

void cmd_help() {
    setcolor(INFO);
    printf("\nVSS-SHELL COMMANDS:\n");
    setcolor(BASIC);
    printf(" - help         - writes this commands page\n");
    printf(" - hello        - writes 'Hello, World!' to the shell\n");
    printf(" - clear        - clears screen\n");
    printf(" - echo <text>  - prints <text> to the shell\n");
    printf(" - shutdown     - stops kernel\n");
    printf(" - kpanic       - calls kernel_panic functions (DANGEROUS)\n");
}

void cmd_kpanic() {
    kpanic("Called by 'kpanic' in shell.", __FILE__, __LINE__);
}