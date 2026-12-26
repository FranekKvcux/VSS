#ifndef CPU_H
#define CPU_H

#include "../../lib/std/stdint.h"

void cpuid(
	uint32_t code,
	uint32_t *a,
	uint32_t *b,
	uint32_t *c,
	uint32_t *d
);

typedef struct {
	uint32_t base_mhz;
	uint32_t max_mhz;
	uint32_t bus_mhz;
} CpuFrequency;

char* cpu_vendor();

char *cpu_name();

CpuFrequency cpu_frequency();

#endif