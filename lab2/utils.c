#include <lcom/lcf.h>
#include <stdint.h>

// Static counter to prevent external modification (encapsulation)
static uint32_t sys_inb_counter = 0;

// Getter to safely retrieve the number of sys_inb calls
uint32_t get_sys_inb_counter() {
  return sys_inb_counter;
}

// Extracts the least significant byte (LSB) from a 16-bit value
int(util_get_LSB)(uint16_t val, uint8_t *lsb) {
  if (lsb == NULL) return 1; // Null pointer protection

  *lsb = val & 0xFF;
  return 0;
}

// Extracts the most significant byte (MSB) from a 16-bit value
int(util_get_MSB)(uint16_t val, uint8_t *msb) {
  if (msb == NULL) return 1; // Null pointer protection

  *msb = (val >> 8) & 0xFF;
  return 0;
}

// Reads 8 bits from a port and increments the usage counter
int(util_sys_inb)(int port, uint8_t *value) {
  if (value == NULL) return 1; // Null pointer protection

  uint32_t temp_val;

  if (sys_inb(port, &temp_val) != 0) return 1;

  *value = temp_val & 0xFF;
  
  sys_inb_counter++; // Increment the static counter safely

  return 0;
}
