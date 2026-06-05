/**
 * @file model.h
 * @brief Definition of game structures and constants.
 */

#ifndef _LCOM_MODEL_H_
#define _LCOM_MODEL_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include <stdbool.h>

#define GRAVITY 1

/**
 * @brief Represents a circular player character.
 */
typedef struct {
    int x;          /*!< Center X position */
    int y;          /*!< Center Y position */
    int vx;         /*!< Velocity X */
    int vy;         /*!< Velocity Y */
    int radius;     /*!< Collision radius */
    uint32_t color; /*!< Player color */
    bool dead;      /*!< True if player died (hit water/lava/acid) */
} Player;

/**
 * @brief Represents an Axis-Aligned Bounding Box (AABB) for platforms and walls.
 */
typedef struct {
    int x;       /*!< Top-left X */
    int y;       /*!< Top-left Y */
    int width;   /*!< Width */
    int height;  /*!< Height */
} AABB;

/**
 * @brief Represents hazard types.
 */
typedef enum {
    HAZARD_LAVA,   /*!< Lava hazard (instantly kills Fireboy or Watergirl if they step on it, except Fireboy who can walk on it) */
    HAZARD_WATER,  /*!< Water hazard (instantly kills Fireboy or Watergirl, except Watergirl who can walk on it) */
    HAZARD_ACID    /*!< Acid hazard (kills both players) */
} HazardType;

/**
 * @brief Represents a hazardous pool or object.
 */
typedef struct {
    AABB bounds;     /*!< Bounding box of the hazard */
    HazardType type; /*!< Type of the hazard */
} Hazard;

/**
 * @brief Represents a collectible key.
 */
typedef struct {
    int x;           /*!< X position of key center */
    int y;           /*!< Y position of key center */
    int radius;      /*!< Radius for collection collision detection */
    uint32_t color;  /*!< Color representing which player can collect it */
    bool collected;  /*!< True if key has been collected */
} Key;

/**
 * @brief Represents a pressure plate / button on the floor.
 */
typedef struct {
    AABB bounds;     /*!< Bounding box of the plate */
    bool pressed;    /*!< True if a player is standing on it */
    uint32_t color;  /*!< Color of the plate */
} PressurePlate;

/**
 * @brief Represents a gate or door that can be opened.
 */
typedef struct {
    AABB bounds;            /*!< Bounding box of the door */
    bool open;              /*!< True if the door is open */
    uint32_t color;         /*!< Color of the door */
    int trigger_plate_idx;  /*!< Index of the plate that opens it (-1 if opened by keys) */
    int trigger_plate_idx2; /*!< Index of a second plate that opens it (-1 if none) */
} Door;

/**
 * @brief Represents the current state of user inputs (Keyboard and Mouse).
 * Decouples hardware interrupts from the physics engine.
 */
typedef struct {
    // Player 1 (Keyboard: A, D, W)
    bool p1_move_left;  /*!< True if Player 1 should move left */
    bool p1_move_right; /*!< True if Player 1 should move right */
    bool p1_jump;       /*!< True if Player 1 should jump */

    // Player 2 (Mouse: L-Click, R-Click, M-Click)
    bool p2_move_left;  /*!< True if Player 2 should move left */
    bool p2_move_right; /*!< True if Player 2 should move right */
    bool p2_jump;       /*!< True if Player 2 should jump */
} InputState;

#endif // _LCOM_MODEL_H_
