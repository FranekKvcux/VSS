#include "othstd.h"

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

void uint8_to_str(uint8_t num, char *buf) {
    char temp[3];
    int i = 0;

    do {
        temp[i++] = (char)('0' + num % 10);
        num /= 10;
    } while (num != 0);

    while (i > 0) {
        *buf++ = temp[--i];
    }
    *buf = '\0';
}

void uint16_to_str(uint16_t num, char *buf) {
    char temp[5];
    int i = 0;

    do {
        temp[i++] = (char)('0' + num % 10);
        num /= 10;
    } while (num != 0);

    while (i > 0) {
        *buf++ = temp[--i];
    }
    *buf = '\0';
}

void uint32_to_str(uint32_t num, char *buf) {
    char temp[10];
    int i = 0;

    do {
        temp[i++] = (char)('0' + num % 10);
        num /= 10;
    } while (num != 0);

    while (i > 0) {
        *buf++ = temp[--i];
    }
    *buf = '\0';
}

void uint64_to_str(uint64_t num, char *buf) {
    char temp[20];
    int i = 0;

    do {
        uint64_t quotient = 0;
        uint64_t bit = 0x8000000000000000ULL;
        uint8_t remainder = 0;

        for (int j = 0; j < 64; j++) {
            remainder = (uint8_t)((remainder << 1) | ((num & bit) != 0));
            quotient <<= 1;
            if (remainder >= 10) {
                remainder -= 10;
                quotient |= 1;
            }
            bit >>= 1;
        }

        temp[i++] = (char)('0' + remainder);
        num = quotient;
    } while (num != 0);

    while (i > 0) {
        *buf++ = temp[--i];
    }
    *buf = '\0';
}

void int8_to_str(int8_t num, char *buf) {
    uint32_t magnitude = (uint32_t)num;
    char temp[3];
    int i = 0;

    if (num < 0) {
        *buf++ = '-';
        magnitude = 0 - magnitude;
    }
    do {
        temp[i++] = (char)('0' + magnitude % 10);
        magnitude /= 10;
    } while (magnitude != 0);

    while (i > 0) {
        *buf++ = temp[--i];
    }
    *buf = '\0';
}

void int16_to_str(int16_t num, char *buf) {
    uint32_t magnitude = (uint32_t)num;
    char temp[5];
    int i = 0;

    if (num < 0) {
        *buf++ = '-';
        magnitude = 0 - magnitude;
    }
    do {
        temp[i++] = (char)('0' + magnitude % 10);
        magnitude /= 10;
    } while (magnitude != 0);

    while (i > 0) {
        *buf++ = temp[--i];
    }
    *buf = '\0';
}

void int32_to_str(int32_t num, char *buf) {
    uint32_t magnitude = (uint32_t)num;
    char temp[10];
    int i = 0;

    if (num < 0) {
        *buf++ = '-';
        magnitude = 0 - magnitude;
    }
    do {
        temp[i++] = (char)('0' + magnitude % 10);
        magnitude /= 10;
    } while (magnitude != 0);

    while (i > 0) {
        *buf++ = temp[--i];
    }
    *buf = '\0';
}

void int64_to_str(int64_t num, char *buf) {
    uint64_t magnitude = (uint64_t)num;
    char temp[20];
    int i = 0;

    if (num < 0) {
        *buf++ = '-';
        magnitude = 0 - magnitude;
    }
    do {
        uint64_t quotient = 0;
        uint64_t bit = 0x8000000000000000ULL;
        uint8_t remainder = 0;

        for (int j = 0; j < 64; j++) {
            remainder = (uint8_t)((remainder << 1) | ((magnitude & bit) != 0));
            quotient <<= 1;
            if (remainder >= 10) {
                remainder -= 10;
                quotient |= 1;
            }
            bit >>= 1;
        }

        temp[i++] = (char)('0' + remainder);
        magnitude = quotient;
    } while (magnitude != 0);

    while (i > 0) {
        *buf++ = temp[--i];
    }
    *buf = '\0';
}

int str_to_uint8(const char *str, uint8_t *value) {
    uint16_t parsed = 0;
    if (str == 0 || value == 0 || *str == '\0') return 0;
    if (*str == '+') str++;
    if (*str == '\0') return 0;

    while (*str != '\0') {
        uint8_t digit;
        if (*str < '0' || *str > '9') return 0;
        digit = (uint8_t)(*str - '0');
        if (parsed > 25 || (parsed == 25 && digit > 5)) return 0;
        parsed = (uint16_t)(parsed * 10 + digit);
        str++;
    }
    *value = (uint8_t)parsed;
    return 1;
}

int str_to_uint16(const char *str, uint16_t *value) {
    uint32_t parsed = 0;
    if (str == 0 || value == 0 || *str == '\0') return 0;
    if (*str == '+') str++;
    if (*str == '\0') return 0;

    while (*str != '\0') {
        uint8_t digit;
        if (*str < '0' || *str > '9') return 0;
        digit = (uint8_t)(*str - '0');
        if (parsed > 6553 || (parsed == 6553 && digit > 5)) return 0;
        parsed = parsed * 10 + digit;
        str++;
    }
    *value = (uint16_t)parsed;
    return 1;
}

int str_to_uint32(const char *str, uint32_t *value) {
    uint32_t parsed = 0;
    if (str == 0 || value == 0 || *str == '\0') return 0;
    if (*str == '+') str++;
    if (*str == '\0') return 0;

    while (*str != '\0') {
        uint8_t digit;
        if (*str < '0' || *str > '9') return 0;
        digit = (uint8_t)(*str - '0');
        if (parsed > 429496729 || (parsed == 429496729 && digit > 5)) return 0;
        parsed = parsed * 10 + digit;
        str++;
    }
    *value = parsed;
    return 1;
}

int str_to_uint64(const char *str, uint64_t *value) {
    uint64_t parsed = 0;
    if (str == 0 || value == 0 || *str == '\0') return 0;
    if (*str == '+') str++;
    if (*str == '\0') return 0;

    while (*str != '\0') {
        uint8_t digit;
        if (*str < '0' || *str > '9') return 0;
        digit = (uint8_t)(*str - '0');
        if (parsed > 1844674407370955161ULL ||
            (parsed == 1844674407370955161ULL && digit > 5)) return 0;
        parsed = parsed * 10 + digit;
        str++;
    }
    *value = parsed;
    return 1;
}

int str_to_int8(const char *str, int8_t *value) {
    uint16_t parsed = 0;
    int negative = 0;
    if (str == 0 || value == 0 || *str == '\0') return 0;
    if (*str == '-' || *str == '+') {
        negative = *str == '-';
        str++;
    }
    if (*str == '\0') return 0;

    while (*str != '\0') {
        uint8_t digit;
        if (*str < '0' || *str > '9') return 0;
        digit = (uint8_t)(*str - '0');
        if (parsed > 12 || (parsed == 12 && digit > (negative ? 8 : 7))) return 0;
        parsed = (uint16_t)(parsed * 10 + digit);
        str++;
    }
    *value = negative ? (int8_t)(-(int16_t)parsed) : (int8_t)parsed;
    return 1;
}

int str_to_int16(const char *str, int16_t *value) {
    uint32_t parsed = 0;
    int negative = 0;
    if (str == 0 || value == 0 || *str == '\0') return 0;
    if (*str == '-' || *str == '+') {
        negative = *str == '-';
        str++;
    }
    if (*str == '\0') return 0;

    while (*str != '\0') {
        uint8_t digit;
        if (*str < '0' || *str > '9') return 0;
        digit = (uint8_t)(*str - '0');
        if (parsed > 3276 || (parsed == 3276 && digit > (negative ? 8 : 7))) return 0;
        parsed = parsed * 10 + digit;
        str++;
    }
    *value = negative ? (int16_t)(-(int32_t)parsed) : (int16_t)parsed;
    return 1;
}

int str_to_int32(const char *str, int32_t *value) {
    uint32_t parsed = 0;
    int negative = 0;
    if (str == 0 || value == 0 || *str == '\0') return 0;
    if (*str == '-' || *str == '+') {
        negative = *str == '-';
        str++;
    }
    if (*str == '\0') return 0;

    while (*str != '\0') {
        uint8_t digit;
        if (*str < '0' || *str > '9') return 0;
        digit = (uint8_t)(*str - '0');
        if (parsed > 214748364 || (parsed == 214748364 && digit > (negative ? 8 : 7))) return 0;
        parsed = parsed * 10 + digit;
        str++;
    }
    *value = negative ? (int32_t)(-(int64_t)parsed) : (int32_t)parsed;
    return 1;
}

int str_to_int64(const char *str, int64_t *value) {
    uint64_t parsed = 0;
    int negative = 0;
    if (str == 0 || value == 0 || *str == '\0') return 0;
    if (*str == '-' || *str == '+') {
        negative = *str == '-';
        str++;
    }
    if (*str == '\0') return 0;

    while (*str != '\0') {
        uint8_t digit;
        if (*str < '0' || *str > '9') return 0;
        digit = (uint8_t)(*str - '0');
        if (parsed > 922337203685477580ULL ||
            (parsed == 922337203685477580ULL && digit > (negative ? 8 : 7))) return 0;
        parsed = parsed * 10 + digit;
        str++;
    }
    if (negative && parsed != 0) {
        *value = -(int64_t)(parsed - 1) - 1;
    } else {
        *value = (int64_t)parsed;
    }
    return 1;
}
