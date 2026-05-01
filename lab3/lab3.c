#include <lcom/lcf.h>
#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>

#include "kbc.h"
#include "kbd.h"
#include "i8042.h"
#include <lcom/timer.h>

#include "../lab2/utils.h"
#include "../lab2/timer.h"

int main(int argc, char *argv[]) {
  lcf_set_language("EN-US");
  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  if (lcf_start(argc, argv)) return 1;

  lcf_cleanup();
  return 0;
}

// Test reading scancodes via interrupts
int(kbd_test_scan)() {
  uint8_t bit_no;
  if (kbd_subscribe_int(&bit_no) != 0) return 1;

  uint32_t irq_set = BIT(bit_no);
  int ipc_status, r;
  message msg;

  uint8_t current_scancode = 0;
  uint8_t bytes[2];
  uint8_t size = 0; 

  // Loop until the ESC breakcode is received
  while (current_scancode != ESC_BREAK) {
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) continue;

    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          if (msg.m_notify.interrupts & irq_set) {
            kbc_ih(); 

            if (!get_ih_error()) {
              current_scancode = get_scancode();
              bytes[size++] = current_scancode;

              // Wait for the second byte if it's a two-byte scancode
              if (current_scancode == TWO_BYTE_CODE) continue; 

              // Print the complete scancode
              bool make = !(current_scancode & MAKE_CODE);
              kbd_print_scancode(make, size, bytes);
              size = 0; 
            }
          }
          break;
      }
    }
  }

  if (kbd_unsubscribe_int() != 0) return 1;

  #ifdef LAB3
  // Print the total number of sys_inb calls using the getter
  kbd_print_no_sysinb(get_sys_inb_counter());
  #endif

  return 0;
}

// Test reading scancodes via polling (no interrupts)
int(kbd_test_poll)() {
  uint8_t current_scancode = 0;
  uint8_t bytes[2];
  uint8_t size = 0;

  // Loop until the ESC breakcode is received
  while (current_scancode != ESC_BREAK) {
    // Read directly from the KBC output buffer
    if (kbc_read_output(KBC_OUT_BUF, &current_scancode) == 0) {
      bytes[size++] = current_scancode;

      // Wait for the second byte if it's a two-byte scancode
      if (current_scancode == TWO_BYTE_CODE) continue;

      // Print the complete scancode
      bool make = !(current_scancode & MAKE_CODE);
      kbd_print_scancode(make, size, bytes);
      size = 0;
    }
    else {
      tickdelay(micros_to_ticks(DELAY_US));
    }
  }

  // Re-enable interrupts to leave KBC in a valid state
  uint8_t cmd_byte;
  if (kbc_write_command(KBC_CMD_REG, KBC_READ_CMD) != 0) return 1;
  if (kbc_read_output(KBC_OUT_BUF, &cmd_byte) != 0) return 1;

  cmd_byte |= KBC_INT_KBD;

  if (kbc_write_command(KBC_CMD_REG, KBC_WRITE_CMD) != 0) return 1;
  if (kbc_write_command(KBC_IN_BUF, cmd_byte) != 0) return 1;

  #ifdef LAB3
  // Print the total number of sys_inb calls using the getter
  kbd_print_no_sysinb(get_sys_inb_counter());
  #endif

  return 0;
}

// Test reading scancodes with an idle timeout
int(kbd_test_timed_scan)(uint8_t n) {
  uint8_t kbd_bit_no, timer_bit_no;
  
  if (kbd_subscribe_int(&kbd_bit_no) != 0) return 1;
  if (timer_subscribe_int(&timer_bit_no) != 0) return 1;

  uint32_t irq_set_kbd = BIT(kbd_bit_no);
  uint32_t irq_set_timer = BIT(timer_bit_no);

  int ipc_status, r;
  message msg;

  uint8_t current_scancode = 0;
  uint8_t bytes[2];
  uint8_t size = 0; 

  uint32_t initial_timer_counter = get_timer_counter();
  uint8_t seconds_passed = 0;
  uint32_t sys_freq = sys_hz(); // Get dynamic system frequency

  // Loop until ESC breakcode or timeout is reached
  while (current_scancode != ESC_BREAK && seconds_passed < n) {
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) continue;

    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          
          // Handle keyboard interrupts
          if (msg.m_notify.interrupts & irq_set_kbd) {
            kbc_ih(); 

            if (!get_ih_error()) {
              current_scancode = get_scancode();
              bytes[size++] = current_scancode;

              // Wait for the second byte if it's a two-byte scancode
              if (current_scancode == TWO_BYTE_CODE) continue; 

              // Print the complete scancode
              bool make = !(current_scancode & MAKE_CODE);
              kbd_print_scancode(make, size, bytes);
              size = 0; 

              // Reset timer tracking on keyboard activity
              initial_timer_counter = get_timer_counter();
              seconds_passed = 0;
            }
          }

          // Handle timer interrupts
          if (msg.m_notify.interrupts & irq_set_timer) {
            timer_int_handler(); 

            // Increment seconds counter using the timer library's counter
            if ((get_timer_counter() - initial_timer_counter) >= sys_freq) {
              seconds_passed++;
              initial_timer_counter += sys_freq;
            }
          }
          break;
      }
    }
  }

  if (kbd_unsubscribe_int() != 0) return 1;
  if (timer_unsubscribe_int() != 0) return 1;

  #ifdef LAB3
  // Print the total number of sys_inb calls using the getter
  kbd_print_no_sysinb(get_sys_inb_counter());
  #endif

  return 0;
}
