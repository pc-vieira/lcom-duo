#ifndef _LCOM_GAME_VIDEO_GR_H_
#define _LCOM_GAME_VIDEO_GR_H_

#include <stdint.h>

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

#endif /* _LCOM_GAME_VIDEO_GR_H_ */
