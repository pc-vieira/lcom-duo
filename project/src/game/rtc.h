/**
 * @file rtc.h
 * @brief Real-Time Clock (RTC) driver interface.
 */

#ifndef _LCOM_RTC_H_
#define _LCOM_RTC_H_

#include <stdint.h>

/**
 * @brief Structure to represent RTC date and time.
 */
typedef struct {
    uint8_t sec;   /*!< Seconds [0-59] */
    uint8_t min;   /*!< Minutes [0-59] */
    uint8_t hour;  /*!< Hours [0-23] */
    uint8_t day;   /*!< Day of the month [1-31] */
    uint8_t month; /*!< Month of the year [1-12] */
    uint8_t year;  /*!< Year (offset or actual value depending on RTC mode) */
} rtc_time_t;

/**
 * @brief Reads the current date and time from the RTC
 * @param time Pointer to rtc_time_t structure to fill
 * @return 0 on success, non-zero on failure
 */
int rtc_read_time(rtc_time_t *time);

#endif // _LCOM_RTC_H_
