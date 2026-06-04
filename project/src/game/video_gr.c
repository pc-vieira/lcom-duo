#include "video_gr.h"
#include "lab5/video.h"
#include <lcom/lcf.h>

int vg_draw_circle(uint16_t x, uint16_t y, uint16_t radius, uint32_t color) {
    int cx = radius;
    int cy = 0;
    int err = 0;

    while (cx >= cy) {
        // Draw horizontal lines between the edges to fill the circle
        vg_draw_hline(x - cx, y + cy, 2 * cx + 1, color);
        vg_draw_hline(x - cx, y - cy, 2 * cx + 1, color);
        vg_draw_hline(x - cy, y + cx, 2 * cy + 1, color);
        vg_draw_hline(x - cy, y - cx, 2 * cy + 1, color);

        if (err <= 0) {
            cy += 1;
            err += 2 * cy + 1;
        }

        if (err > 0) {
            cx -= 1;
            err -= 2 * cx + 1;
        }
    }
    
    return 0;
}

int vg_draw_xpm_direct(const char *xpm[], uint16_t x, uint16_t y) {
    xpm_image_t img;
    uint8_t *map = xpm_load((xpm_map_t)xpm, XPM_8_8_8_8, &img);
    if (map == NULL) return 1;

    uint32_t *colors = (uint32_t *)map;
    uint32_t trans_color = xpm_transparency_color(XPM_8_8_8_8);

    for (int i = 0; i < img.height; i++) {
        for (int j = 0; j < img.width; j++) {
            uint32_t color = colors[i * img.width + j];
            if (color != trans_color) {
                vg_draw_pixel(x + j, y + i, color);
            }
        }
    }

    free(map);
    return 0;
}

int vg_draw_xpm_scaled(const char *xpm[], uint16_t x, uint16_t y, uint8_t scale) {
    xpm_image_t img;
    uint8_t *map = xpm_load((xpm_map_t)xpm, XPM_8_8_8_8, &img);
    if (map == NULL) return 1;

    uint32_t *colors = (uint32_t *)map;
    uint32_t trans_color = xpm_transparency_color(XPM_8_8_8_8);

    for (int i = 0; i < img.height; i++) {
        for (int j = 0; j < img.width; j++) {
            uint32_t color = colors[i * img.width + j];
            if (color != trans_color) {
                for (int dy = 0; dy < scale; dy++) {
                    for (int dx = 0; dx < scale; dx++) {
                        vg_draw_pixel(x + j * scale + dx, y + i * scale + dy, color);
                    }
                }
            }
        }
    }

    free(map);
    return 0;
}

Sprite *create_sprite(const char *xpm[]) {
    Sprite *sprite = malloc(sizeof(Sprite));
    if (sprite == NULL) return NULL;
    
    xpm_image_t img;
    uint8_t *map = xpm_load((xpm_map_t)xpm, XPM_8_8_8_8, &img);
    if (map == NULL) {
        free(sprite);
        return NULL;
    }
    
    sprite->map = (uint32_t *)map;
    sprite->width = img.width;
    sprite->height = img.height;
    return sprite;
}

void destroy_sprite(Sprite *sprite) {
    if (sprite != NULL) {
        if (sprite->map != NULL) {
            free(sprite->map);
        }
        free(sprite);
    }
}

int vg_draw_sprite(Sprite *sprite, uint16_t x, uint16_t y) {
    if (sprite == NULL || sprite->map == NULL) return 1;

    uint32_t trans_color = xpm_transparency_color(XPM_8_8_8_8);

    for (int i = 0; i < sprite->height; i++) {
        for (int j = 0; j < sprite->width; j++) {
            uint32_t color = sprite->map[i * sprite->width + j];
            if (color != trans_color) {
                if (x + j < 800 && y + i < 600) {
                    vg_draw_pixel(x + j, y + i, color);
                }
            }
        }
    }
    return 0;
}

int vg_draw_sprite_scaled(Sprite *sprite, uint16_t x, uint16_t y, uint8_t scale) {
    if (sprite == NULL || sprite->map == NULL) return 1;

    uint32_t trans_color = xpm_transparency_color(XPM_8_8_8_8);

    for (int i = 0; i < sprite->height; i++) {
        for (int j = 0; j < sprite->width; j++) {
            uint32_t color = sprite->map[i * sprite->width + j];
            if (color != trans_color) {
                for (int dy = 0; dy < scale; dy++) {
                    for (int dx = 0; dx < scale; dx++) {
                        if (x + j * scale + dx < 800 && y + i * scale + dy < 600) {
                            vg_draw_pixel(x + j * scale + dx, y + i * scale + dy, color);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

int vg_draw_sprite_scaled_flipped(Sprite *sprite, uint16_t x, uint16_t y, uint8_t scale, bool flipped, bool gray) {
    if (sprite == NULL || sprite->map == NULL) return 1;

    uint32_t trans_color = xpm_transparency_color(XPM_8_8_8_8);

    for (int i = 0; i < sprite->height; i++) {
        for (int j = 0; j < sprite->width; j++) {
            uint32_t color = sprite->map[i * sprite->width + j];
            if (color != trans_color) {
                if (gray) {
                    uint8_t r = (color >> 16) & 0xFF;
                    uint8_t g = (color >> 8) & 0xFF;
                    uint8_t b = color & 0xFF;
                    uint8_t gray_val = (r * 299 + g * 587 + b * 114) / 1000;
                    color = (gray_val << 16) | (gray_val << 8) | gray_val;
                }
                int draw_j = flipped ? (sprite->width - 1 - j) : j;
                for (int dy = 0; dy < scale; dy++) {
                    for (int dx = 0; dx < scale; dx++) {
                        if (x + draw_j * scale + dx < 800 && y + i * scale + dy < 600) {
                            vg_draw_pixel(x + draw_j * scale + dx, y + i * scale + dy, color);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

