#include "../../lib/std/stdint.h"
#include "cpu.h"

static void cpu_copy_register(char *dst, uint32_t value) {
	dst[0] = (char)(value & 0xFF);
	dst[1] = (char)((value >> 8) & 0xFF);
	dst[2] = (char)((value >> 16) & 0xFF);
	dst[3] = (char)((value >> 24) & 0xFF);
}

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
    uint32_t a, b, c, d;
	static char vendor[13];

	cpuid(0, &a, &b, &c, &d);

	cpu_copy_register(&vendor[0], b);
	cpu_copy_register(&vendor[4], d);
	cpu_copy_register(&vendor[8], c);

	vendor[12] = '\0';

	return vendor;
}

char* cpu_name() {
	uint32_t a, b, c, d;
	static char name[49];
	uint32_t max_leaf;

	cpuid(0x80000000, &max_leaf, &b, &c, &d);
	if (max_leaf < 0x80000004) {
		static const char unknown[] = "Unknown CPU";
		for (uint32_t i = 0; i < sizeof(unknown); i++) {
			name[i] = unknown[i];
		}
		return name;
	}

	for (uint32_t i = 0; i < 3; i++) {
		cpuid(0x80000002 + i, &a, &b, &c, &d);

		cpu_copy_register(&name[i * 16], a);
		cpu_copy_register(&name[i * 16 + 4], b);
		cpu_copy_register(&name[i * 16 + 8], c);
		cpu_copy_register(&name[i * 16 + 12], d);
	}
	name[48] = '\0';
	return name;
}

CpuFrequency cpu_frequency() {
    uint32_t a, b, c, d;
	uint32_t max_leaf;
	CpuFrequency freq;
	freq.base_mhz = 0;
	freq.max_mhz = 0;
	freq.bus_mhz = 0;

	cpuid(0, &max_leaf, &b, &c, &d);
	if (max_leaf < 0x16) {
		return freq;
	}

	cpuid(0x16, &a, &b, &c, &d);
	freq.base_mhz = a;
	freq.max_mhz  = b;
	freq.bus_mhz  = c;

	return freq;
}