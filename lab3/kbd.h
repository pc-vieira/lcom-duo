#ifndef _KBD_H_
#define _KBD_H_

#include <stdint.h>
#include <stdbool.h>

// Keyboard interrupt subscription functions
int (kbd_subscribe_int)(uint8_t *bit_no);
int (kbd_unsubscribe_int)();

// Keyboard interrupt handler
void (kbc_ih)();

// Getters to enforce encapsulation (avoids using extern variables)
uint8_t get_scancode();
bool get_ih_error();

#endif

