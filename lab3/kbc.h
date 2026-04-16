#ifndef _KBC_H_
#define _KBC_H_
#include <stdint.h>

int (kbc_read_status)(uint8_t *status);
int (kbc_read_output)(uint8_t port, uint8_t *output);

int (kbc_write_command)(uint8_t port, uint8_t cmd);

#endif

