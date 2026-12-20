#ifndef RTC_H
#define RTC_H

#include "../std/stdint.h"

#define RTC_INDEX 0x70
#define RTC_DATA  0x71

#define RTC_SECOND 	0x00
#define RTC_MINUTE 	0x02
#define RTC_HOUR	0x04
#define RTC_DAY		0x07
#define RTC_MONTH	0x08
#define RTC_YEAR	0x09

#define RTC_STSA	0x0A
#define RTC_STSB	0x0B

typedef struct {
	uint32_t second;
	uint32_t minute;
	uint32_t hour;
	uint32_t day;
	uint32_t month;
	uint32_t year;
} RTC_time;

static uint8_t rtc_get_reg(uint8_t reg);

static uint8_t rtc_bcd_to_bin(uint8_t value);

void rtc_read(RTC_time *time);

#endif
