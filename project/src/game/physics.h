#ifndef _LCOM_PHYSICS_H_
#define _LCOM_PHYSICS_H_

#include "model.h"

#define WALK_SPEED 5
#define JUMP_VELOCITY -15
#define FLOOR_Y 500

/**
 * @brief Updates players positions and velocities based on input and physics
 * 
 * @param p1 Pointer to Player 1
 * @param p2 Pointer to Player 2
 * @param in Pointer to current InputState
 */
void update_physics(Player *p1, Player *p2, InputState *in);

#endif // _LCOM_PHYSICS_H_
