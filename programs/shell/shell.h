#ifndef SHELL_H
#define SHELL_H

extern char buffer[256];
extern char prompt[3];
extern int new_line_terminal;
extern unsigned long i_buffer;

void shell_start();

#endif
