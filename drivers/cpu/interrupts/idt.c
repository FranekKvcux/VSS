#include "idt.h"
#include "isr.h"

idt_table_t idt;
idtr_t idtr;

extern void isr0(void);

void idt_set_gate(uint8_t _vector, uint32_t _handler, uint16_t _selector, uint8_t _type_attr) {
    idt_entry_t *entry = &idt.table[_vector];
    entry->offset_high = _handler >> 16;
    entry->offset_low = _handler & 0xFFFF;
    entry->selector = _selector;
    entry->zero = 0;
    entry->type_atr = _type_attr; 
}

void idt_init() {
    idtr.base = 0;
    idtr.limit = 0;
    for (int i = 0; i < 256; i++) {
        idt_entry_t *entry = &idt.table[i];
        entry->offset_high = 0;
        entry->offset_low = 0;
        entry->selector = 0;
        entry->type_atr = 0;
        entry->zero = 0;
    }
    idtr.base = (uint32_t)&idt;
    idtr.limit = 2047;

    idt_set_gate(0, (uint32_t)isr0, 0x08, 0x8E);    // DE

    asm volatile("lidt %0" : : "m"(idtr));
}