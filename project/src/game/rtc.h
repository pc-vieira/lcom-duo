#ifndef _LCOM_RTC_H_
#define _LCOM_RTC_H_

#include <stdint.h>

typedef struct {
    uint8_t sec;
    uint8_t min;
    uint8_t hour;
    uint8_t day;
    uint8_t month;
    uint8_t year;
} rtc_time_t;

/**
 * @brief Reads the current date and time from the RTC
 * @param time Pointer to rtc_time_t structure to fill
 * @return 0 on success, non-zero on failure
 */
int rtc_read_time(rtc_time_t *time);

#endif // _LCOM_RTC_H_
