#include "video.h"
#include "vbe.h"
#include <machine/int86.h>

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
