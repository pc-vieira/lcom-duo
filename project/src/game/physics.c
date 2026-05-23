#include "physics.h"

void update_physics(Player *p1, Player *p2, InputState *in) {
    // ---- Player 1 Physics ----
    
    // Horizontal Movement
    if (in->p1_move_left && !in->p1_move_right) {
        p1->vx = -WALK_SPEED;
    } else if (in->p1_move_right && !in->p1_move_left) {
        p1->vx = WALK_SPEED;
    } else {
        p1->vx = 0;
    }

    // Jump (can only jump if exactly on or below the temporary floor)
    if (in->p1_jump && (p1->y + p1->radius >= FLOOR_Y)) {
        p1->vy = JUMP_VELOCITY;
    }

    // Apply Velocity and Gravity
    p1->x += p1->vx;
    p1->vy += GRAVITY;
    p1->y += p1->vy;

    // Floor Collision
    if (p1->y + p1->radius > FLOOR_Y) {
        p1->y = FLOOR_Y - p1->radius;
        p1->vy = 0;
    }

    // ---- Player 2 Physics ----
    
    // Horizontal Movement
    if (in->p2_move_left && !in->p2_move_right) {
        p2->vx = -WALK_SPEED;
    } else if (in->p2_move_right && !in->p2_move_left) {
        p2->vx = WALK_SPEED;
    } else {
        p2->vx = 0;
    }

    // Jump
    if (in->p2_jump && (p2->y + p2->radius >= FLOOR_Y)) {
        p2->vy = JUMP_VELOCITY;
    }

    // Apply Velocity and Gravity
    p2->x += p2->vx;
    p2->vy += GRAVITY;
    p2->y += p2->vy;

    // Floor Collision
    if (p2->y + p2->radius > FLOOR_Y) {
        p2->y = FLOOR_Y - p2->radius;
        p2->vy = 0;
    }
}
