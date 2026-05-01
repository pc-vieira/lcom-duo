// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <lcom/lab5.h>

#include <stdint.h>
#include <stdio.h>

// Any header files included below this line should have been created by you
#include "video.h"
#include "../lab3/kbd.h"
#include "../lab3/i8042.h"

int main(int argc, char *argv[]) {
    // sets the language of LCF messages (can be either EN-US or PT-PT)
    lcf_set_language("EN-US");

    // enables to log function invocations that are being "wrapped" by LCF
    // [comment this out if you don't want/need it]
    lcf_trace_calls("/home/lcom/labs/lab5/trace.txt");

    // enables to save the output of printf function calls on a file
    // [comment this out if you don't want/need it]
    lcf_log_output("/home/lcom/labs/lab5/output.txt");

    // handles control over to LCF
    // [LCF handles command line arguments and invokes the right function]
    if (lcf_start(argc, argv))
        return 1;

    // LCF clean up tasks
    // [must be the last statement before return]
    lcf_cleanup();

    return 0;
}

int(video_test_init)(uint16_t mode, uint8_t delay) {
    if (set_vbe_mode(mode) != 0) return 1;
    sleep(delay);
    if (vg_exit() != 0) return 1;
    return 0;
}

int(video_test_rectangle)(uint16_t mode, uint16_t x, uint16_t y,
                          uint16_t width, uint16_t height, uint32_t color) {
    // 1. Map VRAM
    if (map_vram(mode) != 0) return 1;

    // 2. Change Video Mode
    if (set_vbe_mode(mode) != 0) return 1;

    // 3. Draw the rectangle
    if (vg_draw_rectangle(x, y, width, height, color) != 0) return 1;

    // 4. Keyboard Interrupt Loop (wait for ESC)
    uint8_t bit_no;
    if (kbd_subscribe_int(&bit_no) != 0) return 1;
    
    uint32_t irq_set = BIT(bit_no);
    int ipc_status, r;
    message msg;

    while (get_scancode() != ESC_BREAK) {
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) continue;
        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    if (msg.m_notify.interrupts & irq_set) {
                        kbc_ih();
                    }
                    break;
            }
        }
    }

    // 5. Clean up
    if (kbd_unsubscribe_int() != 0) return 1;
    if (vg_exit() != 0) return 1;

    return 0;
}

int(video_test_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {
    // 1. Map VRAM (hardcoded mode 0x105)
    if (map_vram(0x105) != 0) return 1;

    // 2. Change Video Mode
    if (set_vbe_mode(0x105) != 0) return 1;

    // 3. Draw the XPM texture
    if (vg_draw_xpm(xpm, x, y) != 0) return 1;

    // 4. Keyboard Interrupt Loop (wait for ESC)
    uint8_t bit_no;
    if (kbd_subscribe_int(&bit_no) != 0) return 1;
    
    uint32_t irq_set = BIT(bit_no);
    int ipc_status, r;
    message msg;

    while (get_scancode() != ESC_BREAK) {
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) continue;
        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    if (msg.m_notify.interrupts & irq_set) {
                        kbc_ih();
                    }
                    break;
            }
        }
    }

    // 5. Clean up
    if (kbd_unsubscribe_int() != 0) return 1;
    if (vg_exit() != 0) return 1;

    return 0;
}
