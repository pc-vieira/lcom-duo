#ifndef _LCOM_GAME_VIDEO_GR_H_
#define _LCOM_GAME_VIDEO_GR_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint32_t *map;
    int width;
    int height;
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

Sprite *create_sprite(const char *xpm[]);
void destroy_sprite(Sprite *sprite);
int vg_draw_sprite(Sprite *sprite, uint16_t x, uint16_t y);
int vg_draw_sprite_scaled(Sprite *sprite, uint16_t x, uint16_t y, uint8_t scale);
int vg_draw_sprite_scaled_flipped(Sprite *sprite, uint16_t x, uint16_t y, uint8_t scale, bool flipped, bool gray);

#endif /* _LCOM_GAME_VIDEO_GR_H_ */
