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

static void update_single_player(Player *p, bool move_left, bool move_right, bool jump, 
                                 AABB *levels, int num_levels, 
                                 Door *doors, int num_doors) {
    if (p->dead) {
        p->vx = 0;
        p->vy = 0;
        return;
    }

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
    if (!is_grounded) {
        for (int i = 0; i < num_doors; i++) {
            if (!doors[i].open && check_circle_aabb(p, &doors[i].bounds)) {
                is_grounded = true;
                break;
            }
        }
    }
    p->y -= 1;

    // Jump
    if (jump && is_grounded) {
        p->vy = JUMP_VELOCITY;
    }

    // Apply X Velocity
    p->x += p->vx;
    // Resolve X Collisions with levels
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
    // Resolve X Collisions with closed doors
    for (int i = 0; i < num_doors; i++) {
        if (!doors[i].open && check_circle_aabb(p, &doors[i].bounds)) {
            if (p->vx > 0) { // moving right
                p->x = doors[i].bounds.x - p->radius;
            } else if (p->vx < 0) { // moving left
                p->x = doors[i].bounds.x + doors[i].bounds.width + p->radius;
            }
            p->vx = 0;
        }
    }

    // Apply Y Velocity and Gravity
    p->vy += GRAVITY;
    p->y += p->vy;
    // Resolve Y Collisions with levels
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
    // Resolve Y Collisions with closed doors
    for (int i = 0; i < num_doors; i++) {
        if (!doors[i].open && check_circle_aabb(p, &doors[i].bounds)) {
            if (p->vy > 0) { // falling down
                p->y = doors[i].bounds.y - p->radius;
            } else if (p->vy < 0) { // moving up
                p->y = doors[i].bounds.y + doors[i].bounds.height + p->radius;
            }
            p->vy = 0;
        }
    }
}

void update_physics(Player *p1, Player *p2, 
                    AABB *levels, int num_levels, 
                    Door *doors, int num_doors,
                    PressurePlate *plates, int num_plates,
                    Key *keys, int num_keys,
                    Hazard *hazards, int num_hazards,
                    InputState *in) {
    // 1. Update players positions and resolve solid collisions
    update_single_player(p1, in->p1_move_left, in->p1_move_right, in->p1_jump, levels, num_levels, doors, num_doors);
    update_single_player(p2, in->p2_move_left, in->p2_move_right, in->p2_jump, levels, num_levels, doors, num_doors);

    // 2. Check key pickups (circle-to-circle collision, only for alive players)
    for (int i = 0; i < num_keys; i++) {
        if (!keys[i].collected) {
            bool p1_pickup = false;
            if (!p1->dead) {
                int dx1 = p1->x - keys[i].x;
                int dy1 = p1->y - keys[i].y;
                int dist_sq1 = dx1 * dx1 + dy1 * dy1;
                int radius_sum1 = p1->radius + keys[i].radius;
                if (dist_sq1 < radius_sum1 * radius_sum1) {
                    p1_pickup = true;
                }
            }

            bool p2_pickup = false;
            if (!p2->dead) {
                int dx2 = p2->x - keys[i].x;
                int dy2 = p2->y - keys[i].y;
                int dist_sq2 = dx2 * dx2 + dy2 * dy2;
                int radius_sum2 = p2->radius + keys[i].radius;
                if (dist_sq2 < radius_sum2 * radius_sum2) {
                    p2_pickup = true;
                }
            }

            if (p1_pickup || p2_pickup) {
                keys[i].collected = true;
            }
        }
    }

    // 3. Update pressure plate states (pressed only if either ALIVE player is on top)
    for (int i = 0; i < num_plates; i++) {
        bool p1_press = !p1->dead && check_circle_aabb(p1, &plates[i].bounds);
        bool p2_press = !p2->dead && check_circle_aabb(p2, &plates[i].bounds);
        plates[i].pressed = p1_press || p2_press;
    }

    // 4. Update doors state (either pressure-plate driven or all-keys driven)
    bool all_keys_collected = true;
    for (int i = 0; i < num_keys; i++) {
        if (!keys[i].collected) {
            all_keys_collected = false;
            break;
        }
    }

    for (int i = 0; i < num_doors; i++) {
        if (doors[i].trigger_plate_idx == -1) {
            doors[i].open = all_keys_collected;
        } else {
            bool should_open = false;
            if (doors[i].trigger_plate_idx >= 0 && doors[i].trigger_plate_idx < num_plates) {
                if (plates[doors[i].trigger_plate_idx].pressed) should_open = true;
            }
            if (doors[i].trigger_plate_idx2 >= 0 && doors[i].trigger_plate_idx2 < num_plates) {
                if (plates[doors[i].trigger_plate_idx2].pressed) should_open = true;
            }
            doors[i].open = should_open;
        }
    }

    // 5. Check hazard fatal collisions (only check if players aren't already dead)
    for (int i = 0; i < num_hazards; i++) {
        // Player 1 (Blue) dies on Lava and Acid
        if (!p1->dead && check_circle_aabb(p1, &hazards[i].bounds)) {
            if (hazards[i].type == HAZARD_LAVA || hazards[i].type == HAZARD_ACID) {
                p1->dead = true;
            }
        }
        // Player 2 (Red) dies on Water and Acid
        if (!p2->dead && check_circle_aabb(p2, &hazards[i].bounds)) {
            if (hazards[i].type == HAZARD_WATER || hazards[i].type == HAZARD_ACID) {
                p2->dead = true;
            }
        }
    }
}
