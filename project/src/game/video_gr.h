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

#endif /* _LCOM_GAME_VIDEO_GR_H_ */
