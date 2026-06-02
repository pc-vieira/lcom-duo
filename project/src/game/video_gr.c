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

