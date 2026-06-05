/**
 * @file video_gr.h
 * @brief Graphics functions and Sprite definition for video rendering.
 */

#ifndef _LCOM_GAME_VIDEO_GR_H_
#define _LCOM_GAME_VIDEO_GR_H_

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Represents an image/sprite loaded from an XPM.
 */
typedef struct {
    uint32_t *map;  /*!< Array of pixels in 32-bit direct color format */
    int width;      /*!< Width of the sprite in pixels */
    int height;     /*!< Height of the sprite in pixels */
} Sprite;

/**
 * @brief Draws a filled circle using the Midpoint Circle Algorithm
 * 
 * @param x Center X coordinate
 * @param y Center Y coordinate
 * @param radius Radius of the circle
 * @param color Color to fill the circle with
 * @return 0 upon success, non-zero otherwise
 */
int vg_draw_circle(uint16_t x, uint16_t y, uint16_t radius, uint32_t color);

/**
 * @brief Draws an XPM sprite in direct color mode (XPM_8888) with transparency
 * 
 * @param xpm Array of strings representing the XPM
 * @param x Top-left X coordinate
 * @param y Top-left Y coordinate
 * @return 0 upon success, non-zero otherwise
 */
int vg_draw_xpm_direct(const char *xpm[], uint16_t x, uint16_t y);

/**
 * @brief Draws an XPM sprite in direct color mode (XPM_8_8_8_8) scaled by a factor
 * 
 * @param xpm Array of strings representing the XPM
 * @param x Top-left X coordinate
 * @param y Top-left Y coordinate
 * @param scale Integer scale factor
 * @return 0 upon success, non-zero otherwise
 */
int vg_draw_xpm_scaled(const char *xpm[], uint16_t x, uint16_t y, uint8_t scale);

/**
 * @brief Creates a Sprite struct from an XPM definition.
 * 
 * @param xpm Array of strings representing the XPM image
 * @return Pointer to the allocated Sprite struct, or NULL on failure
 */
Sprite *create_sprite(const char *xpm[]);

/**
 * @brief Frees the memory allocated for a Sprite struct.
 * 
 * @param sprite Pointer to the Sprite to destroy
 */
void destroy_sprite(Sprite *sprite);

/**
 * @brief Draws a Sprite to the double buffer at (x, y) with transparency handling.
 * 
 * @param sprite Pointer to the Sprite to draw
 * @param x Top-left X coordinate
 * @param y Top-left Y coordinate
 * @return 0 upon success, non-zero otherwise
 */
int vg_draw_sprite(Sprite *sprite, uint16_t x, uint16_t y);

/**
 * @brief Draws a scaled Sprite to the double buffer at (x, y).
 * 
 * @param sprite Pointer to the Sprite to draw
 * @param x Top-left X coordinate
 * @param y Top-left Y coordinate
 * @param scale Factor to scale the sprite by
 * @return 0 upon success, non-zero otherwise
 */
int vg_draw_sprite_scaled(Sprite *sprite, uint16_t x, uint16_t y, uint8_t scale);

/**
 * @brief Draws a Sprite with options to flip horizontally or render in grayscale.
 * 
 * @param sprite Pointer to the Sprite to draw
 * @param x Top-left X coordinate
 * @param y Top-left Y coordinate
 * @param scale Factor to scale the sprite by
 * @param flipped True to flip the sprite horizontally
 * @param gray True to render the sprite in grayscale
 * @return 0 upon success, non-zero otherwise
 */
int vg_draw_sprite_scaled_flipped(Sprite *sprite, uint16_t x, uint16_t y, uint8_t scale, bool flipped, bool gray);

#endif /* _LCOM_GAME_VIDEO_GR_H_ */
