#include "stdio.h"
#include "string.h"
#include "../../drivers/color.h"
#include "../../drivers/vga/vga.h"
#include <stdarg.h>

void print_uint(uint32_t num, int base, int upper) {
    char buffer[32];
    int i = 0;
    const char *digits = "0123456789ABCDEF";
    if (!upper) {
        digits = "0123456789abcdef";
    }

    if (base < 2 || base > 16) {
        return;
    }

    if (num == 0) {
        vga_putchar('0', BASIC);
        return;
    }

    while (num > 0) {
        buffer[i++] = digits[num % base];
        num /= base;
    }

    while (i > 0) {
        i--;
        vga_putchar(buffer[i], BASIC);
    }
}

void print_int(int32_t num) {
    if (num < 0) {
        vga_putchar('-', BASIC);
        print_uint((uint32_t)(-(num - 1)) + 1, 10, 0);
    } else {
        print_uint((uint32_t)num, 10, 0);
    }
}

void printf(const char* str, ...) {
    va_list args;
    va_start(args, str);
    int percent_format = 0;
    int i = 0;
    while (i < strlen(str)) {
        if (percent_format) {
            switch (str[i]) {
                case '%': {
                    vga_putchar('%', BASIC);
                    break;
                }
                case 'c': {
                    char c = (char)va_arg(args, int);
                    vga_putchar(c, BASIC);
                    break;
                }
                case 'u': {
                    uint32_t num = (uint32_t)va_arg(args, uint32_t);
                    print_uint(num, 10, 0);
                    break;
                }
                case 'd': {
                    int32_t num = (int32_t)va_arg(args, int32_t);
                    print_int(num);
                    break;
                }
                case 'i': {
                    int32_t num = (int32_t)va_arg(args, int32_t);
                    print_int(num);
                    break;
                }
                case 's': {
                    char *str = (char *)va_arg(args, char *);
                    vga_print_color(str, BASIC);
                    break;
                }
                case 'o': {
                    uint32_t num = (uint32_t)va_arg(args, uint32_t);
                    print_uint(num, 8, 0);
                    break;
                }
                case 'x': {
                    uint32_t num = (uint32_t)va_arg(args, uint32_t);
                    print_uint(num, 16, 0);
                    break;
                }
                case 'X': {
                    uint32_t num = (uint32_t)va_arg(args, uint32_t);
                    print_uint(num, 16, 1);
                    break;
                }
                default: {
                    vga_putchar('%', BASIC);
                    vga_putchar(str[i], BASIC);
                    break;
                }
            }
            percent_format = 0;
            i++;
            continue;
        }
        
        if (str[i] == '%') {
            percent_format = 1;
            i++;
            continue;
        }
        vga_putchar(str[i], BASIC);
        i++;
    }
    va_end(args);
}