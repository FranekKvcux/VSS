#ifndef STDIO_H
#define STDIO_H

#include <stdint.h>

void print_uint(uint32_t num, int base, int upper);

void print_int(int32_t num);

void printf(const char* str, ...);

#endif