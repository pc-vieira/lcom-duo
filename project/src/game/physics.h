/**
 * @file physics.h
 * @brief Physics and collision handling logic.
 */

#ifndef _LCOM_PHYSICS_H_
#define _LCOM_PHYSICS_H_

#include "model.h"

#define WALK_SPEED 4
#define JUMP_VELOCITY -13

/**
 * @brief Updates players positions and velocities based on input and physics
 * 
 * @param p1 Pointer to Player 1
 * @param p2 Pointer to Player 2
 * @param levels Array of AABBs representing platforms/walls
 * @param num_levels Number of AABBs in the array
 * @param doors Array of doors to handle collision/opening
 * @param num_doors Number of doors in the array
 * @param plates Array of pressure plates
 * @param num_plates Number of pressure plates in the array
 * @param keys Array of keys to handle collection
 * @param num_keys Number of keys in the array
 * @param hazards Array of hazards (water, lava, acid)
 * @param num_hazards Number of hazards in the array
 * @param in Pointer to current InputState
 */
void update_physics(Player *p1, Player *p2, 
                    AABB *levels, int num_levels, 
                    Door *doors, int num_doors,
                    PressurePlate *plates, int num_plates,
                    Key *keys, int num_keys,
                    Hazard *hazards, int num_hazards,
                    InputState *in);

#endif // _LCOM_PHYSICS_H_
