#include "rtc.h"

#include "../../lib/sys/sys.h"

static uint8_t rtc_get_reg(uint8_t reg) {
    sys_outb(RTC_INDEX, reg);
	return sys_inb(RTC_DATA);
}

static uint8_t rtc_bcd_to_bin(uint8_t value) {
    return (value & 0x0F) + ((value >> 4) * 10);
}

void rtc_read(RTC_time *time) {
    uint8_t second;
    uint8_t second_check;
    uint8_t minute;
    uint8_t hour;
    uint8_t day;
    uint8_t month;
    uint8_t year;
    uint8_t status_b;
    uint8_t is_pm;

    do {
        while (rtc_get_reg(RTC_STSA) & 0x80) {
        }

        second = rtc_get_reg(RTC_SECOND);
        minute = rtc_get_reg(RTC_MINUTE);
        hour = rtc_get_reg(RTC_HOUR);
        day = rtc_get_reg(RTC_DAY);
        month = rtc_get_reg(RTC_MONTH);
        year = rtc_get_reg(RTC_YEAR);
        status_b = rtc_get_reg(RTC_STSB);
        second_check = rtc_get_reg(RTC_SECOND);
    } while ((rtc_get_reg(RTC_STSA) & 0x80) || second != second_check);

    is_pm = hour & 0x80;
    if (!(status_b & 0x04)) {
        second = rtc_bcd_to_bin(second);
        minute = rtc_bcd_to_bin(minute);
        day = rtc_bcd_to_bin(day);
        month = rtc_bcd_to_bin(month);
        year = rtc_bcd_to_bin(year);
        hour = rtc_bcd_to_bin(hour & 0x7F);
    } else {
        hour &= 0x7F;
    }

    if (!(status_b & 0x02)) {
        hour %= 12;
        if (is_pm) {
            hour += 12;
        }
    }

    time->second = second;
    time->minute = minute;
    time->hour = hour;
    time->day = day;
    time->month = month;
    time->year = year + 2000;
}
