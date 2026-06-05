/**
 * @file text_renderer.h
 * @brief Simple bitmap font text rendering utilities.
 */

#ifndef _LCOM_TEXT_RENDERER_H_
#define _LCOM_TEXT_RENDERER_H_

#include <stdint.h>

#define CHAR_WIDTH  6
#define CHAR_HEIGHT 8

/**
 * @brief Draws a single ASCII character at (x, y) using a bitmap font
 *
 * @param x     Top-left X coordinate
 * @param y     Top-left Y coordinate
 * @param c     ASCII character to draw
 * @param color Color of the character pixels
 */
void text_draw_char(int x, int y, char c, uint32_t color);

/**
 * @brief Draws a null-terminated string at (x, y)
 *
 * @param x     Top-left X coordinate of the first character
 * @param y     Top-left Y coordinate
 * @param str   The string to draw
 * @param color Color of the text
 */
void text_draw_string(int x, int y, const char *str, uint32_t color);

/**
 * @brief Draws a null-terminated string at (x, y) scaled by an integer factor
 *
 * @param x     Top-left X coordinate
 * @param y     Top-left Y coordinate
 * @param str   The string to draw
 * @param color Color of the text
 * @param scale The integer scale factor
 */
void text_draw_string_scaled(int x, int y, const char *str, uint32_t color, int scale);

/**
 * @brief Draws an unsigned integer at (x, y)
 *
 * @param x     Top-left X coordinate
 * @param y     Top-left Y coordinate
 * @param value The unsigned integer to draw
 * @param color Color of the text
 */
void text_draw_uint(int x, int y, unsigned int value, uint32_t color);

#endif // _LCOM_TEXT_RENDERER_H_
