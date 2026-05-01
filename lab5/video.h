#ifndef _LCOM_VIDEO_H_
#define _LCOM_VIDEO_H_

#include <lcom/lcf.h>
#include <stdint.h>

/**
 * @brief Sets the VBE video mode
 * 
 * @param mode VBE mode to set
 * @return Return 0 upon success and non-zero otherwise
 */
int (set_vbe_mode)(uint16_t mode);

/**
 * @brief Maps VRAM to the process's virtual memory
 * 
 * @param mode VBE mode to get information from
 * @return Return 0 upon success and non-zero otherwise
 */
int (map_vram)(uint16_t mode);

#endif // _LCOM_VIDEO_H_
