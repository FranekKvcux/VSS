#ifndef CPU_H
#define CPU_H

#include "/home/franek/VSS/drivers/stdint/stdint.h"

void cpuid(
	uint32_t code,
	uint32_t *a,
	uint32_t *b,
	uint32_t *c,
	uint32_t *d
	) {
	
	asm volatile(
		"cpuid"
		: "=a"(*a), "=b"(*b), "=c"(*c), "=d"(*d)
	    : "a"(code), "c"(0)
	);


}

char* cpu_vendor() {
	unsigned int a, b, c, d;
	static char vendor[13];

	cpuid(0, &a, &b, &c, &d);

	*(unsigned int*)&vendor[0] = b;
	*(unsigned int*)&vendor[4] = d;
	*(unsigned int*)&vendor[8] = c;

	vendor[12] = '\0';

	return vendor;
}

typedef struct {
	uint32_t base_mhz;
	uint32_t max_mhz;
	uint32_t bus_mhz;
} CpuFrequency;

CpuFrequency cpu_frequency() {
	uint32_t a, b, c, d;
	CpuFrequency freq;

	cpuid(0x16, &a, &b, &c, &d);

	freq.base_mhz = a;
	freq.max_mhz  = b;
	freq.bus_mhz  = c;

	return freq;
}

#endif
