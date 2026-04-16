#include <lcom/lcf.h>
#include "kbd.h"
#include "i8042.h"
#include "kbc.h" 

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

// Subscribe keyboard interrupts with exclusive policy
int (kbd_subscribe_int)(uint8_t *bit_no) {
  if (bit_no == NULL) return 1; // Null pointer protection
  
  *bit_no = kbd_hook_id;
  
  // IRQ_EXCLUSIVE prevents Minix's default handler from stealing scancodes
  if (sys_irqsetpolicy(KBD_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &kbd_hook_id) != 0) return 1;
  
  return 0;
}

// Unsubscribe keyboard interrupts and reset hook ID
int (kbd_unsubscribe_int)() {
  if (sys_irqrmpolicy(&kbd_hook_id) != 0) return 1;
  
  kbd_hook_id = KBD_IRQ; // CRUCIAL: Reset ID to allow resubscription
  
  return 0;
}

// Keyboard Interrupt Handler to read scancodes
void (kbc_ih)() {
  uint8_t status;
  ih_error = false; // Reset error flag for current cycle

  // Read the KBC Status Register
  if (kbc_read_status(&status) != 0) {
    ih_error = true;
    return;
  }

  // Check if the Output Buffer has data available
  if (status & KBC_OBF) {
    // Read the scancode from the Output Buffer
    if (util_sys_inb(KBC_OUT_BUF, &scancode) != 0) {
      ih_error = true;
      return;
    }

    // Check for parity or timeout communication errors
    if ((status & (KBC_PAR_ERR | KBC_TO_ERR)) != 0) {
      ih_error = true; 
    }
  } 
  else {
    ih_error = true; // Mark error if interrupted but buffer is empty
  }
}
