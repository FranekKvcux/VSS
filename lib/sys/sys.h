#ifndef SYS_H
#define SYS_H

#include "../std/stdint.h"

void sys_shutdown();

void sys_outb(uint16_t port, uint8_t value);

void sys_disable_int();

void  sys_enable_int();

uint8_t sys_inb(uint16_t port);

#endif
