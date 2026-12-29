#ifndef GDT_H
#define GDT_H

#include <stdint.h>

#define GDT_ENTRIES 3

typedef struct {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_middle;
    uint8_t access;
    uint8_t granularity;
    uint8_t base_high;
} __attribute__((packed)) gdt_entry_t;

typedef struct {
    gdt_entry_t entries[GDT_ENTRIES];
} __attribute__((packed)) gdt_table_t;

typedef struct {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed)) gdtr_t;

_Static_assert(sizeof(gdt_entry_t) == 8, "GDT entry must be 8 bytes");
_Static_assert(sizeof(gdtr_t) == 6, "GDTR must be 6 bytes");

extern gdtr_t gdtr;
extern gdt_table_t gdt;

void gdt_set_entry(uint8_t index, uint32_t base,
                   uint32_t limit, uint8_t access,
                   uint8_t granularity);

void gdt_init(void);

void gdt_flush(uint32_t gdtr_ptr);

uint16_t gdt_get_limit(void);
uint16_t gdt_get_cs(void);
uint16_t gdt_get_ds(void);

#endif