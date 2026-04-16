#include <lcom/lcf.h>
#include "kbd.h"
#include "i8042.h"
#include "kbc.h" // Required to use kbc_read_status

// Static variables to enforce encapsulation
static int kbd_hook_id = KBD_IRQ;
static uint8_t scancode = 0;
static bool ih_error = false;

// Getter for the last read scancode
uint8_t get_scancode() { 
  return scancode; 
}

// Getter for the interrupt handler error flag
bool get_ih_error() { 
  return ih_error; 
}

int (kbd_subscribe_int)(uint8_t *bit_no) {
  if (bit_no == NULL) return 1;
  
  // Pass the hook_id via bit_no
  *bit_no = kbd_hook_id;
  
  // Subscribe to keyboard interrupts with exclusive policy
  // IRQ_EXCLUSIVE prevents Minix's default handler from stealing our scancodes
  if (sys_irqsetpolicy(KBD_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &kbd_hook_id) != 0) {
    return 1;
  }
  
  return 0;
}

int (kbd_unsubscribe_int)() {
  // Unsubscribe from keyboard interrupts
  if (sys_irqrmpolicy(&kbd_hook_id) != 0) {
    return 1;
  }
  
  return 0;
}

void (kbc_ih)() {
  uint8_t status;
  
  // Reset the error flag for the current interrupt cycle
  ih_error = false; 

  // 1. Read the KBC Status Register
  if (kbc_read_status(&status) != 0) {
    ih_error = true;
    return;
  }

  // 2. Check if the Output Buffer is full (data available for reading)
  if (status & KBC_OBF) {
    
    // 3. Read the scancode from the Output Buffer
    if (util_sys_inb(KBC_OUT_BUF, &scancode) != 0) {
      ih_error = true;
      return;
    }

    // 4. Check for communication errors (Parity or Timeout)
    if ((status & (KBC_PAR_ERR | KBC_TO_ERR)) != 0) {
      ih_error = true; // Read data is invalid
    }
  }
}

