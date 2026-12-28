#include "interrupts.h"
#include "idt.h"
#include "isr.h"

void interrupts_main(void) {
    idt_init();
    
}