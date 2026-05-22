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

/**
 * @brief Updates the input state for Player 1 based on keyboard scancodes
 * 
 * @param in Pointer to the InputState struct to update
 * @param scancode The latest scancode read from KBC
 */
void update_p1_controls(InputState *in, uint8_t scancode);

/**
 * @brief Updates the input state for Player 2 based on mouse packets
 * 
 * @param in Pointer to the InputState struct to update
 * @param pp Pointer to the parsed mouse packet
 */
void update_p2_controls(InputState *in, struct packet *pp);

#endif // _LCOM_CONTROLS_H_
