#include "string.h"

int strcmp(const char *s1, const char *s2) {
    while (*s1 != '\0' && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *s1 == *s2;
}

int strncmp(const char *s1, const char *s2, int n) {
    int i = 0;
	while (1) {
		if (s1[i] != s2[i]) return 0;
		if (i == n-1) {
			return 1;
		}

		i++;
	}
}

int strlen(const char *str) {
    int i = 0;
    while (1) {
        if (str[i] == '\0') return i;
        i++;
    }
    
}

void mmemset(char *buffer, char c, int size) {
    for (int i = 0; i != size; i++) {
		buffer[i] = c;
	}
}