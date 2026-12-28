#ifndef IDT_H
#define IDT_H

#include <stdint.h>

typedef struct {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t zero;
    uint8_t type_atr;
    uint16_t offset_high;
} idt_entry_t;

typedef struct {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed)) idtr_t;

typedef struct {
    idt_entry_t table[256];
} idt_table_t;

_Static_assert(sizeof(idt_entry_t) == 8, "Invalid IDT entry");
_Static_assert(sizeof(idtr_t) == 6, "Invalid IDTR");
_Static_assert(sizeof(idt_table_t) == 2048, "Invalid IDT");

extern idt_table_t idt;
extern idtr_t idtr;

void idt_init();
void idt_set_gate(uint8_t _vector, uint32_t _handler, uint16_t _selector, uint8_t _type_attr);

extern void isr0(void);

#endif