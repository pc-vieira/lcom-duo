/**
 * @file main.c
 * @brief Main entry point of the game application, sets up device subscriptions and the main loop.
 */

#include <lcom/lcf.h>
#include <lcom/timer.h>
#include <stdint.h>
#include <stdio.h>

#include "lab2/timer.h"
#include "lab3/kbc.h"
#include "lab3/kbd.h"
#include "lab4/i8042.h"
#include "lab4/mouse.h"
#include "lab5/vbe.h"
#include "lab5/video.h"
#include "game/model.h"
#include "game/video_gr.h"
#include "game/controls.h"
#include "game/physics.h"
#include "game/state.h"

/**
 * @brief LCF main function. Calls lcf_start().
 */
int main(int argc, char *argv[]) {
  lcf_set_language("EN-US");
  lcf_trace_calls("/home/lcom/labs/project/trace.txt");
  lcf_log_output("/home/lcom/labs/project/output.txt");

  if (lcf_start(argc, argv))
    return 1;

  lcf_cleanup();
  return 0;
}

/**
 * @brief Main execution loop of the game. Subscribes to interrupts and dispatches events.
 * 
 * @param argc Argument count
 * @param argv Argument vector
 * @return int 0 on success, non-zero on error
 */
int(proj_main_loop)(int argc, char *argv[]) {
  uint8_t timer_bit_no = 0;
  uint8_t kbd_bit_no = 1;
  uint8_t mouse_bit_no = 12;

  // Initialize mouse with data reporting
  if (mouse_write_command(MOUSE_EN_DATA_REPORT) != 0) {
    printf("Failed to enable mouse data reporting\n");
    return 1;
  }

  // Subscribe devices
  if (timer_subscribe_int(&timer_bit_no) != 0)
    return 1;
  if (kbd_subscribe_int(&kbd_bit_no) != 0)
    return 1;
  if (mouse_subscribe_int(&mouse_bit_no) != 0)
    return 1;

  // Initialize graphics mode
  if (map_vram(0x115) != 0)
    return 1;
  if (set_vbe_mode(0x115) != 0)
    return 1;

  uint32_t timer_irq_set = BIT(timer_bit_no);
  uint32_t kbd_irq_set = BIT(kbd_bit_no);
  uint32_t mouse_irq_set = BIT(mouse_bit_no);

  int ipc_status;
  message msg;
  bool running = true;

  uint8_t mouse_bytes[3];
  uint8_t mouse_idx = 0;

  // Initialize state
  init_game_state();

  InputState input = {
    .p1_move_left = false, .p1_move_right = false, .p1_jump = false,
    .p2_move_left = false, .p2_move_right = false, .p2_jump = false
  };

  while (running && is_game_running()) {
    if (driver_receive(ANY, &msg, &ipc_status) != 0) {
      printf("driver_receive failed with: %d", ipc_status);
      continue;
    }

    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
      case HARDWARE:
        if (msg.m_notify.interrupts & timer_irq_set) {
          timer_int_handler();

          if (get_current_state() != STATE_GAMEPLAY) {
            input.p1_move_left = false;
            input.p1_move_right = false;
            input.p1_jump = false;
            input.p2_move_left = false;
            input.p2_move_right = false;
            input.p2_jump = false;
          }

          update_game_state_tick(&input);

          clear_buffer();
          draw_current_state();
          swap_buffers();
        }

        if (msg.m_notify.interrupts & kbd_irq_set) {
          kbc_ih();
          if (!get_ih_error()) {
            uint8_t scancode = get_scancode();
            static bool two_byte = false;
            uint16_t full_scancode = 0;

            if (scancode == 0xE0) {
                two_byte = true;
                continue; // Wait for the next byte
            }

            if (two_byte) {
                full_scancode = (0xE0 << 8) | scancode;
                two_byte = false;
            } else {
                full_scancode = scancode;
            }

            if (full_scancode == 0x81) { // ESC break code
              if (get_current_state() == STATE_GAMEPLAY) {
                set_current_state(STATE_PAUSE);
              } else if (get_current_state() == STATE_PAUSE) {
                set_current_state(STATE_GAMEPLAY);
              } else if (get_current_state() == STATE_MENU) {
                running = false;
              } else {
                set_current_state(STATE_MENU);
              }
            } else if (full_scancode == 0x13 && get_current_state() == STATE_GAMEPLAY) { // R make code in gameplay
              reset_current_level(false);
            } else {
              if (get_current_state() == STATE_GAMEPLAY) {
                update_kbd_controls(&input, full_scancode);
              } else {
                handle_menu_kbd(full_scancode);
              }
            }
          }
        }

        if (msg.m_notify.interrupts & mouse_irq_set) {
          uint8_t status_reg;
          while (kbc_read_status(&status_reg) == 0 && (status_reg & 0x01) && (status_reg & 0x20)) {
            mouse_ih();
            if (!mouse_has_error()) {
              uint8_t byte = mouse_get_byte();
              if (mouse_process_byte(mouse_bytes, &mouse_idx, byte)) {
                struct packet pp;
                mouse_parse_packet(mouse_bytes, &pp);
                
                if (get_current_state() == STATE_MENU || get_current_state() == STATE_LEVEL_SELECT || get_current_state() == STATE_GAME_OVER || get_current_state() == STATE_LEVEL_COMPLETE || get_current_state() == STATE_PAUSE || get_current_state() == STATE_LEADERBOARD) {
                  update_game_state_mouse(&pp);
                } else if (get_current_state() == STATE_GAMEPLAY) {
                  update_mouse_controls(&input, &pp);
                }
              }
            }
          }
        }
        break;
      default:
        break;
      }
    }
  }

  // 1. Disable mouse data reporting FIRST
  mouse_write_command(MOUSE_DIS_DATA_REPORT);

  // 2. Flush KBC OUT_BUF to prevent MINIX terminal hang
  uint8_t stat, junk;
  while (kbc_read_status(&stat) == 0 && (stat & 0x01)) {
      kbc_read_output(0x60, &junk);
      tickdelay(micros_to_ticks(10000));
  }

  // 3. Unsubscribe devices (ignore errors to ensure we reach vg_exit)
  timer_unsubscribe_int();
  kbd_unsubscribe_int();
  mouse_unsubscribe_int();

  // 4. Always restore text mode, free sprites and double buffer
  cleanup_game_state();
  vg_exit();
  free_double_buffer();

  return 0;
}
