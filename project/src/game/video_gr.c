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
