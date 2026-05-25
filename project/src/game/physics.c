#include "physics.h"

// Helper function to check Circle-AABB collision
static bool check_circle_aabb(Player *p, AABB *aabb) {
    int closestX = p->x;
    if (closestX < aabb->x) closestX = aabb->x;
    else if (closestX > aabb->x + aabb->width) closestX = aabb->x + aabb->width;

    int closestY = p->y;
    if (closestY < aabb->y) closestY = aabb->y;
    else if (closestY > aabb->y + aabb->height) closestY = aabb->y + aabb->height;

    int distanceX = p->x - closestX;
    int distanceY = p->y - closestY;

    return (distanceX * distanceX + distanceY * distanceY) < (p->radius * p->radius);
}

static void update_single_player(Player *p, bool move_left, bool move_right, bool jump, AABB *levels, int num_levels) {
    // Horizontal Movement
    if (move_left && !move_right) {
        p->vx = -WALK_SPEED;
    } else if (move_right && !move_left) {
        p->vx = WALK_SPEED;
    } else {
        p->vx = 0;
    }

    // Check Grounded State
    bool is_grounded = false;
    p->y += 1;
    for (int i = 0; i < num_levels; i++) {
        if (check_circle_aabb(p, &levels[i])) {
            is_grounded = true;
            break;
        }
    }
    p->y -= 1;

    // Jump
    if (jump && is_grounded) {
        p->vy = JUMP_VELOCITY;
    }

    // Apply X Velocity
    p->x += p->vx;
    // Resolve X Collisions
    for (int i = 0; i < num_levels; i++) {
        if (check_circle_aabb(p, &levels[i])) {
            if (p->vx > 0) { // moving right
                p->x = levels[i].x - p->radius;
            } else if (p->vx < 0) { // moving left
                p->x = levels[i].x + levels[i].width + p->radius;
            }
            p->vx = 0;
        }
    }

    // Apply Y Velocity and Gravity
    p->vy += GRAVITY;
    p->y += p->vy;
    // Resolve Y Collisions
    for (int i = 0; i < num_levels; i++) {
        if (check_circle_aabb(p, &levels[i])) {
            if (p->vy > 0) { // falling down
                p->y = levels[i].y - p->radius;
            } else if (p->vy < 0) { // moving up
                p->y = levels[i].y + levels[i].height + p->radius;
            }
            p->vy = 0;
        }
    }
}

void update_physics(Player *p1, Player *p2, AABB *levels, int num_levels, InputState *in) {
    update_single_player(p1, in->p1_move_left, in->p1_move_right, in->p1_jump, levels, num_levels);
    update_single_player(p2, in->p2_move_left, in->p2_move_right, in->p2_jump, levels, num_levels);
}
