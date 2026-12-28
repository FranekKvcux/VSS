#ifndef STRING_H
#define STRING_H

typedef char * String;

int strcmp(const char *s1, const char *s2);

int strncmp(const char *s1, const char *s2, int n);

int strlen(const char *str);

void mmemset(char *buffer, char c, int size);

#endif