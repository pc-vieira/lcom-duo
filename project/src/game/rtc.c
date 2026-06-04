#include "rtc.h"
#include <minix/syslib.h>
#include <minix/sysutil.h>

#define RTC_ADDR_REG 0x70
#define RTC_DATA_REG 0x71

#define RTC_REG_SEC   0x00
#define RTC_REG_MIN   0x02
#define RTC_REG_HOUR  0x04
#define RTC_REG_DAY   0x07
#define RTC_REG_MONTH 0x08
#define RTC_REG_YEAR  0x09

#define RTC_REG_A 0x0A
#define RTC_REG_B 0x0B

#define RTC_UIP_MSK (1 << 7)
#define RTC_DM_MSK (1 << 2)

static uint8_t rtc_read_reg(uint8_t reg) {
    uint32_t data = 0;
    sys_outb(RTC_ADDR_REG, reg);
    sys_inb(RTC_DATA_REG, &data);
    return (uint8_t)data;
}

static int bcd_to_bin(uint8_t bcd) { 
    return (bcd & 0x0F) + ((bcd >> 4) * 10); 
}

int rtc_read_time(rtc_time_t *time) {
    if (time == NULL) return -1;

    // Wait until there is no update in progress
    int max_tries = 100;
    while ((rtc_read_reg(RTC_REG_A) & RTC_UIP_MSK) && max_tries > 0) {
        tickdelay(micros_to_ticks(1000)); // sleep 1ms
        max_tries--;
    }

    uint8_t sec = rtc_read_reg(RTC_REG_SEC);
    uint8_t min = rtc_read_reg(RTC_REG_MIN);
    uint8_t hour = rtc_read_reg(RTC_REG_HOUR);
    uint8_t day = rtc_read_reg(RTC_REG_DAY);
    uint8_t month = rtc_read_reg(RTC_REG_MONTH);
    uint8_t year = rtc_read_reg(RTC_REG_YEAR);

    // Convert from BCD if necessary
    if (!(rtc_read_reg(RTC_REG_B) & RTC_DM_MSK)) {
        sec = bcd_to_bin(sec);
        min = bcd_to_bin(min);
        hour = bcd_to_bin(hour);
        day = bcd_to_bin(day);
        month = bcd_to_bin(month);
        year = bcd_to_bin(year);
    }

    time->sec = sec;
    time->min = min;
    time->hour = hour;
    time->day = day;
    time->month = month;
    time->year = year;

    return 0;
}
