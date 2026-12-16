#ifndef OTHSTD_H
#define OTHSTD_H

#include "/home/franek/VSS/drivers/std/stdint.h"

int mstrcmp(char *s1, char *s2) {
	int i = 0;
	if (sizeof(s1) != sizeof(s2)) return 0;
	while (1) {
		if (s1[i] != s2[i]) return 0;
		if (s1[i] == '\0') break;
	}
	return 1;
}

int mstrncmp(char *s1, char *s2, int n) {
	int i = 0;
	while (1) {
		if (s1[i] != s2[i]) return 0;
		if (i == n-1) {
			return 1;
		}

		i++;
	}
	return 1;
}

void mmemset(char *buffer, char c, int size) {
	for (int i = 0; i != size; i++) {
		buffer[i] = c;
	}
}

void uint32_to_str(uint32_t num, char *buf) {
    char temp[10]; 
    int i = 0;

    if (num == 0) {
        buf[0] = '0';
        buf[1] = '\0';
        return;
    }

    while (num > 0) {
        temp[i++] = (num % 10) + '0';
        num /= 10;
    }

    int j = 0;
    while (i > 0) {
        buf[j++] = temp[--i];
    }

    buf[j] = '\0';
}

#endif
