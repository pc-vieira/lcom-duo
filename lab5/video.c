#include "video.h"
#include "vbe.h"
#include <machine/int86.h>

static uint8_t *video_mem; /* frame-buffer VM address */
static unsigned bytes_per_pixel; /* Number of VRAM bytes per pixel */
static unsigned h_res; /* Horizontal resolution in pixels */
static unsigned v_res; /* Vertical resolution in pixels */

int (map_vram)(uint16_t mode) {
    vbe_mode_info_t vmi;

    // 1. Get VBE Mode Information
    if (vbe_get_mode_info(mode, &vmi) != 0) {
        printf("map_vram: vbe_get_mode_info failed\n");
        return 1;
    }

    // 2. Set static variables based on mode info
    h_res = vmi.XResolution;
    v_res = vmi.YResolution;
    bytes_per_pixel = (vmi.BitsPerPixel + 7) / 8; // Round up to nearest byte

    // 3. Grant memory mapping permissions
    struct minix_mem_range mr;
    unsigned int vram_base = vmi.PhysBasePtr;
    unsigned int vram_size = h_res * v_res * bytes_per_pixel;

    mr.mr_base = (phys_bytes) vram_base;
    mr.mr_limit = mr.mr_base + vram_size;

    int r;
    if (OK != (r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr)))
       panic("sys_privctl (ADD_MEM) failed: %d\n", r);

    // 4. Map the memory
    video_mem = vm_map_phys(SELF, (void *)mr.mr_base, vram_size);

    if (video_mem == MAP_FAILED)
       panic("couldn't map video memory");

    return 0;
}

int (set_vbe_mode)(uint16_t mode) {
    reg86_t r86;
    
    // Zero the structure to unset bit 15 of BX (ensuring display memory is cleared)
    memset(&r86, 0, sizeof(r86)); 
    
    r86.intno = BIOS_VIDEO_SERV; // 0x10
    r86.ah = VBE_CALL;           // 0x4F
    r86.al = SET_VBE_MODE;       // 0x02
    
    // Pass mode in BX, with bit 14 set to use the linear frame buffer model
    r86.bx = mode | LINEAR_FB_BIT; 
    
    // Invoke the BIOS service
    if (sys_int86(&r86) != OK) {
        printf("set_vbe_mode: sys_int86() failed\n");
        return 1;
    }
    
    // Check for VBE function call success
    if (r86.al != 0x4F || r86.ah != 0x00) {
        printf("set_vbe_mode: VBE call failed (AH: 0x%02x, AL: 0x%02x)\n", r86.ah, r86.al);
        return 1;
    }

    return 0;
}

int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color) {
    // 1. Verify screen boundaries to avoid Segmentation Faults
    if (x >= h_res || y >= v_res) return 1;

    // 2. Calculate pixel offset in VRAM
    unsigned int offset = (y * h_res + x) * bytes_per_pixel;

    // 3. Write color bytes to memory (compatible with 1, 2, 3 or 4 bytes per pixel)
    // memcpy is safe here because x86 is Little-Endian
    memcpy(&video_mem[offset], &color, bytes_per_pixel);

    return 0;
}

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
    for (unsigned i = 0; i < len; i++) {
        vg_draw_pixel(x + i, y, color);
    }
    return 0;
}

int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
    for (unsigned i = 0; i < height; i++) {
        vg_draw_hline(x, y + i, width, color);
    }
    return 0;
}

int (vg_draw_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {
    xpm_image_t img;
    uint8_t *map = xpm_load(xpm, XPM_INDEXED, &img);
    if (map == NULL) return 1;

    for (int i = 0; i < img.height; i++) {
        for (int j = 0; j < img.width; j++) {
            vg_draw_pixel(x + j, y + i, map[i * img.width + j]);
        }
    }
    return 0;
}
