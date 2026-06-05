/**
 * @file state.h
 * @brief Game state machine and screen management.
 */

#ifndef _LCOM_STATE_H_
#define _LCOM_STATE_H_

#include <lcom/lcf.h>
#include <stdbool.h>
#include <stdint.h>
#include "model.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

/**
 * @brief Enumeration of game states.
 */
typedef enum {
    STATE_MENU,            /*!< Main Menu screen */
    STATE_LEVEL_SELECT,    /*!< Level Selection screen */
    STATE_GAMEPLAY,        /*!< Active Gameplay state */
    STATE_LEVEL_COMPLETE,  /*!< Level Completed screen */
    STATE_PAUSE,           /*!< Pause menu screen */
    STATE_GAME_OVER,       /*!< Game Over / Death screen */
    STATE_LEADERBOARD      /*!< Leaderboard screen */
} GameState;

/**
 * @brief Simple structure for a rectangular UI button.
 */
typedef struct {
    int x;                 /*!< Top-left X coordinate */
    int y;                 /*!< Top-left Y coordinate */
    int width;             /*!< Button width */
    int height;            /*!< Button height */
    uint32_t base_color;   /*!< Button color in default state */
    uint32_t hover_color;  /*!< Button color when hovered by cursor */
} Button;

/**
 * @brief Cursor structure for mouse positioning.
 */
typedef struct {
    int x;                 /*!< Cursor X coordinate */
    int y;                 /*!< Cursor Y coordinate */
    uint32_t color;        /*!< Cursor color */
} Cursor;

/**
 * @brief Initializes game state, buttons, players, and cursor
 */
void init_game_state();

/**
 * @brief Cleans up game state, freeing any cached sprites
 */
void cleanup_game_state();

/**
 * @brief Loads a specific level layout
 * 
 * @param level_num The number of the level to load (1 or 2)
 */
void load_level(int level_num);

/**
 * @brief Resets the current level's dynamic entities (players, keys, doors)
 */
void reset_current_level(bool reset_timer);

/**
 * @brief Updates the game state logic on every timer tick
 * 
 * @param in Pointer to the current InputState
 */
void update_game_state_tick(InputState *in);

/**
 * @brief Processes mouse movement and clicks in the menu state
 * 
 * @param pp Pointer to the parsed mouse packet
 */
void update_game_state_mouse(struct packet *pp);

/**
 * @brief Draws the elements of the current state on the double buffer
 */
void draw_current_state();

/**
 * @brief Gets the current active GameState
 * 
 * @return The current GameState
 */
GameState get_current_state();

/**
 * @brief Sets the active GameState
 * 
 * @param state The new GameState to set
 */
void set_current_state(GameState state);

/**
 * @brief Checks if the game main loop should keep running
 * 
 * @return true if running, false if exited
 */
bool is_game_running();

/**
 * @brief Handles keyboard input when in menus/game over screen
 * 
 * @param scancode The make code of the key pressed
 */
void handle_menu_kbd(uint16_t scancode);

#endif // _LCOM_STATE_H_
