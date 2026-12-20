#ifndef OTHSTD_H
#define OTHSTD_H

#include "stdint.h"

int mstrcmp(char *s1, char *s2);

int mstrncmp(char *s1, char *s2, int n);

void mmemset(char *buffer, char c, int size);

void uint32_to_str(uint32_t num, char *buf);

#endif
