#include "controls.h"

void update_p1_controls(InputState *in, uint8_t scancode) {
    switch (scancode) {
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
        default:
            break;
    }
}

void update_p2_controls(InputState *in, struct packet *pp) {
    if (pp->lb || pp->delta_x < 0) {
        in->p2_move_left = true;
    } else {
        in->p2_move_left = false;
    }

    if (pp->rb || pp->delta_x > 0) {
        in->p2_move_right = true;
    } else {
        in->p2_move_right = false;
    }

    if (pp->mb) {
        in->p2_jump = true;
    } else {
        in->p2_jump = false;
    }
}
