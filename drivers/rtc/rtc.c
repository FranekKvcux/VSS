#include "rtc.h"

#include "../sys/sys.h"
#include "/home/franek/VSS/drivers/std/stdint.h"

static uint8_t rtc_get_reg(uint8_t reg) {
    sys_outb(RTC_INDEX, reg);
	return sys_inb(RTC_DATA);
}

static uint8_t rtc_bcd_to_bin(uint8_t value) {
    return (value & 0x0F) + ((value >> 4) * 10);
}

void rtc_read(RTC_time *time) {
    uint8_t status_b;

	while (rtc_get_reg(RTC_STSA) & 0x80) {
		time->second	= rtc_get_reg(RTC_SECOND);
		time->minute	= rtc_get_reg(RTC_MINUTE);
		time->hour		= rtc_get_reg(RTC_HOUR);

		time->day		= rtc_get_reg(RTC_DAY);
		time->month		= rtc_get_reg(RTC_MONTH);
		time->year		= rtc_get_reg(RTC_YEAR);

		status_b 		= rtc_get_reg(RTC_STSB);

		if (!(status_b & 0x04)) {
			time->second	= rtc_bcd_to_bin(time->second);
			time->minute	= rtc_bcd_to_bin(time->minute);
			time->hour		= rtc_bcd_to_bin(time->hour);

			time->day		= rtc_bcd_to_bin(time->day);
			time->month		= rtc_bcd_to_bin(time->month);
			time->year		= rtc_bcd_to_bin(time->year);
		}
		time->year += 2000;
	}

}