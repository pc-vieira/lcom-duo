#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>

#include "kbc.h"
#include "kbd.h"
#include "i8042.h"
#include <lcom/timer.h>

// External counter from utils.c for sys_inb calls
extern uint32_t sys_inb_counter; 

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");

  // enables to save the output of printf function calls on a file
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(kbd_test_scan)() {
  uint8_t bit_no;
  
  // Subscribe keyboard interrupts
  if (kbd_subscribe_int(&bit_no) != 0) return 1;

  uint32_t irq_set = BIT(bit_no);
  int ipc_status, r;
  message msg;

  uint8_t current_scancode = 0;
  uint8_t bytes[2]; // Array to store 1-byte or 2-byte scancodes
  uint8_t size = 0; 

  // Main loop: run until the ESC breakcode is read
  while (current_scancode != ESC_BREAK) {
    
    // Receive message from driver
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) continue;

    // Check if it's a notification
    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          // Check if it's a hardware interrupt from the keyboard
          if (msg.m_notify.interrupts & irq_set) {
            
            // Invoke keyboard interrupt handler
            kbc_ih(); 

            // Process scancode if no read errors occurred
            if (!get_ih_error()) {
              current_scancode = get_scancode();
              
              // Store current byte in the array
              bytes[size] = current_scancode;
              size++;

              // Wait for the next interrupt if it's a two-byte scancode
              if (current_scancode == TWO_BYTE_CODE) continue; 

              // Determine if it's a makecode or breakcode
              bool make = !(current_scancode & MAKE_CODE);

              // Print the assembled scancode
              kbd_print_scancode(make, size, bytes);
              
              // Reset size for the next scancode
              size = 0; 
            }
          }
          break;
        default:
          break;
      }
    }
  }

  // Unsubscribe keyboard interrupts
  if (kbd_unsubscribe_int() != 0) return 1;

  // Print number of sys_inb calls (Lab 3 requirement)
  #ifdef LAB3
  kbd_print_no_sysinb(sys_inb_counter);
  #endif

  return 0;
}

int(kbd_test_poll)() {
  uint8_t current_scancode = 0;
  uint8_t bytes[2];
  uint8_t size = 0;

  // 1. Main Polling Loop (No interrupts used here!)
  while (current_scancode != ESC_BREAK) {
    
    // Continuously poll the Output Buffer
    if (kbc_read_output(KBC_OUT_BUF, &current_scancode) == 0) {
      
      bytes[size] = current_scancode;
      size++;

      // Wait for the next byte if it's a two-byte scancode
      if (current_scancode == TWO_BYTE_CODE) continue;

      bool make = !(current_scancode & MAKE_CODE);
      kbd_print_scancode(make, size, bytes);
      size = 0;
    }
    else {
      // Small delay to prevent the polling loop from consuming 100% CPU
      tickdelay(micros_to_ticks(DELAY_US));
    }
  }

  // 2. Restore KBC Interrupts (Crucial to prevent Minix keyboard freeze)
  uint8_t cmd_byte;

  // 2.1 Read current Command Byte
  if (kbc_write_command(KBC_CMD_REG, KBC_READ_CMD) != 0) return 1;
  if (kbc_read_output(KBC_OUT_BUF, &cmd_byte) != 0) return 1;

  // 2.2 Set the bit to enable Keyboard Interrupts
  cmd_byte |= KBC_INT_KBD;

  // 2.3 Write the updated Command Byte back to the KBC
  if (kbc_write_command(KBC_CMD_REG, KBC_WRITE_CMD) != 0) return 1;
  if (kbc_write_command(KBC_IN_BUF, cmd_byte) != 0) return 1;

  // 3. Print the number of sys_inb calls
  #ifdef LAB3
  kbd_print_no_sysinb(sys_inb_counter);
  #endif

  return 0;
}

int(kbd_test_timed_scan)(uint8_t n) {
  uint8_t kbd_bit_no;
  uint8_t timer_bit_no;
  
  // Subscribe to both keyboard and timer interrupts
  if (kbd_subscribe_int(&kbd_bit_no) != 0) return 1;
  if (timer_subscribe_int(&timer_bit_no) != 0) return 1;

  uint32_t irq_set_kbd = BIT(kbd_bit_no);
  uint32_t irq_set_timer = BIT(timer_bit_no);

  int ipc_status, r;
  message msg;

  uint8_t current_scancode = 0;
  uint8_t bytes[2];
  uint8_t size = 0; 

  // Variables to track elapsed time
  uint32_t timer_ticks = 0;
  uint8_t seconds_passed = 0;

  // Main loop: runs until ESC breakcode is read OR timeout is reached
  while (current_scancode != ESC_BREAK && seconds_passed < n) {
    
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) continue;

    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          
          // --- Hardware Interrupt: Keyboard ---
          if (msg.m_notify.interrupts & irq_set_kbd) {
            
            kbc_ih(); 

            if (!get_ih_error()) {
              current_scancode = get_scancode();
              bytes[size] = current_scancode;
              size++;

              if (current_scancode == TWO_BYTE_CODE) continue; 

              bool make = !(current_scancode & MAKE_CODE);
              kbd_print_scancode(make, size, bytes);
              size = 0; 

              // Reset the idle timer on any keyboard activity
              timer_ticks = 0;
              seconds_passed = 0;
            }
          }

          // --- Hardware Interrupt: Timer 0 ---
          if (msg.m_notify.interrupts & irq_set_timer) {
            
            // Standard timer interrupt handler
            timer_int_handler(); 
            timer_ticks++;

            // Increment seconds counter every sys_hz() ticks (typically 60Hz = 1 second)
            if (timer_ticks % sys_hz() == 0) {
              seconds_passed++;
            }
          }
          break;
        default:
          break;
      }
    }
  }

  // Unsubscribe from both hardware interrupts
  if (kbd_unsubscribe_int() != 0) return 1;
  if (timer_unsubscribe_int() != 0) return 1;

  // Print number of sys_inb calls (Lab 3 requirement)
  #ifdef LAB3
  kbd_print_no_sysinb(sys_inb_counter);
  #endif

  return 0;
}

