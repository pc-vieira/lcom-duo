#ifndef _LCOM_VIDEO_H_
#define _LCOM_VIDEO_H_

#include <lcom/lcf.h>
#include <stdint.h>


int (set_vbe_mode)(uint16_t mode);

int (map_vram)(uint16_t mode);

int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color);

#endif // _LCOM_VIDEO_H_
