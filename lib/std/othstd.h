#ifndef OTHSTD_H
#define OTHSTD_H

#include "stdint.h"

int mstrcmp(const char *s1, const char *s2);

int mstrncmp(const char *s1, const char *s2, int n);

void mmemset(char *buffer, char c, int size);

void uint8_to_str(uint8_t num, char *buf);
void uint16_to_str(uint16_t num, char *buf);
void uint32_to_str(uint32_t num, char *buf);
void uint64_to_str(uint64_t num, char *buf);

void int8_to_str(int8_t num, char *buf);
void int16_to_str(int16_t num, char *buf);
void int32_to_str(int32_t num, char *buf);
void int64_to_str(int64_t num, char *buf);

/* Parsers return 1 on success and 0 on invalid input or overflow. */
int str_to_uint8(const char *str, uint8_t *value);
int str_to_uint16(const char *str, uint16_t *value);
int str_to_uint32(const char *str, uint32_t *value);
int str_to_uint64(const char *str, uint64_t *value);

int str_to_int8(const char *str, int8_t *value);
int str_to_int16(const char *str, int16_t *value);
int str_to_int32(const char *str, int32_t *value);
int str_to_int64(const char *str, int64_t *value);

#endif
