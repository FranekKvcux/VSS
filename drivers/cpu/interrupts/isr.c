#include "../../vga/vga.h"

void isr_handler() {
    vga_log("Division by zero", 0x3);
    for (;;) {
        asm volatile("cli ; hlt");
    }
}