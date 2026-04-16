#ifndef _LCOM_MOUSE_H_
#define _LCOM_MOUSE_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include <stdbool.h>

// Protótipos
int (mouse_write_command)(uint8_t command);
int (mouse_subscribe_int)(uint8_t *bit_no);
int (mouse_unsubscribe_int)();
void (mouse_ih)();

// Declaração das variáveis para serem vistas por outros ficheiros
extern uint8_t mouse_byte;
extern bool mouse_ih_error;

#endif
