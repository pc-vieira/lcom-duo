#ifndef _LCOM_UTILS_H_
#define _LCOM_UTILS_H_

#include <stdint.h>

// Getter function to safely read the sys_inb counter from other files
uint32_t get_sys_inb_counter();

#endif
