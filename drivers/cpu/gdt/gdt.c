#include "gdt.h"

gdt_table_t gdt;
gdtr_t gdtr;

void gdt_set_entry(uint8_t _index, uint32_t _base,
                   uint32_t _limit, uint8_t _access,
                   uint8_t _granularity) {

    gdt_entry_t *entry = &gdt.entries[_index];

    entry->base_low = _base & 0xFFFF;
    entry->base_middle = (_base >> 16) & 0xFF;
    entry->base_high = (_base >> 24) & 0xFF;

    entry->limit_low = _limit & 0xFFFF;

    entry->access = _access;
    entry->granularity = (_granularity & 0xF0) |
                         ((_limit >> 16) & 0x0F);
}

void gdt_init(void) {
    gdt_set_entry(0, 0, 0, 0, 0);
    gdt_set_entry(1, 0, 0xFFFFF, 0x9A, 0xC0);
    gdt_set_entry(2, 0, 0xFFFFF, 0x92, 0xC0);
    gdtr.limit = (GDT_ENTRIES * 8) - 1;
    gdtr.base = (uint32_t)&gdt;

    gdt_flush((uint32_t)&gdtr);
}

uint16_t gdt_get_limit(void) {
    uint16_t limit;

    asm volatile("sgdt %0" : "=m"(gdtr));

    limit = gdtr.limit;
    return limit;
}

uint16_t gdt_get_cs(void) {
    uint16_t selector;
    asm volatile("mov %%cs, %0" : "=r"(selector));
    return selector;
}

uint16_t gdt_get_ds(void) {
    uint16_t selector;
    asm volatile("mov %%ds, %0" : "=r"(selector));
    return selector;
}