#ifndef _LCOM_MODEL_H_
#define _LCOM_MODEL_H_

#include <lcom/lcf.h>
#include <stdint.h>
#include <stdbool.h>

#define GRAVITY 1

// Represents a circular player character
typedef struct {
    int x;          // Center X position
    int y;          // Center Y position
    int vx;         // Velocity X
    int vy;         // Velocity Y
    int radius;     // Collision radius
    uint32_t color; // Player color
    bool dead;      // True if player died (hit water/lava/acid)
} Player;

// Represents an Axis-Aligned Bounding Box for platforms and walls
typedef struct {
    int x;       // Top-left X
    int y;       // Top-left Y
    int width;   // Width
    int height;  // Height
} AABB;

// Represents hazard types
typedef enum {
    HAZARD_LAVA,
    HAZARD_WATER,
    HAZARD_ACID
} HazardType;

// Represents a hazardous pool or object
typedef struct {
    AABB bounds;
    HazardType type;
} Hazard;

// Represents a collectible key (circle/radius overlap check)
typedef struct {
    int x;
    int y;
    int radius;
    uint32_t color;
    bool collected;
} Key;

// Represents a pressure plate/button on the floor
typedef struct {
    AABB bounds;
    bool pressed;
    uint32_t color;
} PressurePlate;

// Represents a gate/door that can be opened
typedef struct {
    AABB bounds;
    bool open;
    uint32_t color;
    int trigger_plate_idx;  // Index of the plate that opens it (-1 if opened by keys)
    int trigger_plate_idx2; // Index of a second plate that opens it (-1 if none)
} Door;

// Represents the current state of user inputs (Keyboard and Mouse)
// This decouples hardware interrupts from the physics engine
typedef struct {
    // Player 1 (Keyboard: A, D, W)
    bool p1_move_left;
    bool p1_move_right;
    bool p1_jump;

    // Player 2 (Mouse: L-Click, R-Click, M-Click)
    bool p2_move_left;
    bool p2_move_right;
    bool p2_jump;
} InputState;

#endif // _LCOM_MODEL_H_
