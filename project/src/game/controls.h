#ifndef _LCOM_CONTROLS_H_
#define _LCOM_CONTROLS_H_

#include "model.h"

// Keyboard Make and Break Scancodes for A, D, W
#define KBD_A_MAKE   0x1E
#define KBD_A_BREAK  0x9E
#define KBD_D_MAKE   0x20
#define KBD_D_BREAK  0xA0
#define KBD_W_MAKE   0x11
#define KBD_W_BREAK  0x91

// Keyboard Make and Break Scancodes for Arrows (Up, Left, Right)
#define KBD_UP_MAKE     0xE048
#define KBD_UP_BREAK    0xE0C8
#define KBD_LEFT_MAKE   0xE04B
#define KBD_LEFT_BREAK  0xE0CB
#define KBD_RIGHT_MAKE  0xE04D
#define KBD_RIGHT_BREAK 0xE0CD

/**
 * @brief Updates the input state for players based on keyboard scancodes
 * 
 * @param in Pointer to the InputState struct to update
 * @param scancode The latest full scancode (1 or 2 bytes) read from KBC
 */
void update_kbd_controls(InputState *in, uint16_t scancode);

/**
 * @brief Updates the input state for Player 2 based on mouse packets
 * 
 * @param in Pointer to the InputState struct to update
 * @param pp Pointer to the parsed mouse packet
 */
void update_mouse_controls(InputState *in, struct packet *pp);

#endif // _LCOM_CONTROLS_H_
