#include <lcom/lcf.h>
#include "kbc.h"
#include "i8042.h"

int (kbc_read_status)(uint8_t *status) {
  if (status == NULL) return 1;
  
  // Read the KBC status register
  return util_sys_inb(KBC_ST_REG, status);
}

int (kbc_read_output)(uint8_t port, uint8_t *output) {
  if (output == NULL) return 1;

  uint8_t status;
  uint8_t attempts = 10; 

  while (attempts > 0) {
    if (kbc_read_status(&status) != 0) return 1;

    // Check if the output buffer is full (data available for reading)
    if ((status & KBC_OBF) != 0) {
      
      // Read the data from the specified port (usually 0x60)
      if (util_sys_inb(port, output) != 0) return 1;

      // Check for parity or timeout communication errors
      if ((status & (KBC_PAR_ERR | KBC_TO_ERR)) != 0) {
        return 1; // Invalid data, return error
      }

      return 0; // Success
    }
    
    // Wait for the KBC to process before trying again
    tickdelay(micros_to_ticks(DELAY_US));
    attempts--;
  }

  return 1; // Exceeded maximum number of attempts (Timeout)
}

int (kbc_write_command)(uint8_t port, uint8_t cmd) {
  uint8_t status;
  uint8_t attempts = 10;

  while (attempts > 0) {
    if (kbc_read_status(&status) != 0) return 1;

    // Check if Input Buffer is full. If it's 0, we can write!
    if ((status & KBC_IBF) == 0) {
      return sys_outb(port, cmd);
    }

    tickdelay(micros_to_ticks(DELAY_US));
    attempts--;
  }

  return 1; // Timeout
}

