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
} Player;

// Represents an Axis-Aligned Bounding Box for platforms and walls
typedef struct {
    int x;       // Top-left X
    int y;       // Top-left Y
    int width;   // Width
    int height;  // Height
} AABB;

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
