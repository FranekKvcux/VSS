#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>

void kpanic(const char *str, const char *file, uint32_t line);
void kernel_main();

#endif