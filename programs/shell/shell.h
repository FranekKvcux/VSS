#ifndef SHELL_H
#define SHELL_H

#include <stdbool.h>

extern char buffer[256];
extern char prompt[3];
extern int new_line_terminal;
extern unsigned long i_buffer;
extern bool ctrl_c_int;

void shell_start();

#endif
