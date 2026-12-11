#ifndef CPU_H
#define CPU_H

void cpuid(
	unsigned int code,
	unsigned int *a,
	unsigned int *b,
	unsigned int *c,
	unsigned int *d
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

#endif
