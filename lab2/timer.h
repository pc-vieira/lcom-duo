#ifndef _LCOM_TIMER_H_
#define _LCOM_TIMER_H_

#include <stdint.h>

// Getter function to safely read the timer counter from other files
uint32_t get_timer_counter();

#endif
