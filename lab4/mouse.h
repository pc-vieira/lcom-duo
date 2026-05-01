#ifndef _LCOM_MOUSE_H_
#define _LCOM_MOUSE_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include <stdbool.h>

// Function prototypes for mouse handling
int (mouse_write_command)(uint8_t command);
int (mouse_subscribe_int)(uint8_t *bit_no);
int (mouse_unsubscribe_int)();
void (mouse_ih)();
bool (mouse_process_byte)(uint8_t *bytes, uint8_t *index, uint8_t byte);

uint8_t (mouse_get_byte)();
bool (mouse_has_error)();

void (mouse_parse_packet)(uint8_t packet_bytes[3], struct packet *pp);

#endif
