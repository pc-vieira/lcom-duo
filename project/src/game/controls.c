#include "controls.h"

void update_kbd_controls(InputState *in, uint16_t scancode) {
    switch (scancode) {
        // Player 1
        case KBD_A_MAKE:
            in->p1_move_left = true;
            break;
        case KBD_A_BREAK:
            in->p1_move_left = false;
            break;
        case KBD_D_MAKE:
            in->p1_move_right = true;
            break;
        case KBD_D_BREAK:
            in->p1_move_right = false;
            break;
        case KBD_W_MAKE:
            in->p1_jump = true;
            break;
        case KBD_W_BREAK:
            in->p1_jump = false;
            break;
            
        // Player 2
        case KBD_LEFT_MAKE:
            in->p2_move_left = true;
            break;
        case KBD_LEFT_BREAK:
            in->p2_move_left = false;
            break;
        case KBD_RIGHT_MAKE:
            in->p2_move_right = true;
            break;
        case KBD_RIGHT_BREAK:
            in->p2_move_right = false;
            break;
        case KBD_UP_MAKE:
            in->p2_jump = true;
            break;
        case KBD_UP_BREAK:
            in->p2_jump = false;
            break;
        default:
            break;
    }
}

void update_mouse_controls(InputState *in, struct packet *pp) {
    // Mouse no longer controls player 2 movement as per user request
    (void)in;
    (void)pp;
}
