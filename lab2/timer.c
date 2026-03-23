#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
  // Check for invalid timer or frequency limits
  if (timer > 2) return 1;
  if (freq > TIMER_FREQ || freq < 19) return 1;

  uint8_t st;
  // Read current timer configuration
  if (timer_get_conf(timer, &st) != 0) return 1;

  // Preserve the 4 least significant bits (mode and base)
  st &= 0x0F;

  // Build control word: preserved bits + LSB followed by MSB
  uint8_t ctrl_word = st | TIMER_LSB_MSB; 
  
  // Select the correct timer
  if (timer == 0) ctrl_word |= TIMER_SEL0;
  else if (timer == 1) ctrl_word |= TIMER_SEL1;
  else if (timer == 2) ctrl_word |= TIMER_SEL2;

  // Write control word to the control register
  if (sys_outb(TIMER_CTRL, ctrl_word) != 0) return 1;

  // Calculate the frequency divisor
  uint16_t div = TIMER_FREQ / freq;
  uint8_t lsb, msb;
  
  // Extract LSB and MSB
  util_get_LSB(div, &lsb);
  util_get_MSB(div, &msb);

  // Write LSB, then MSB to the selected timer port
  if (sys_outb(TIMER_0 + timer, lsb) != 0) return 1;
  if (sys_outb(TIMER_0 + timer, msb) != 0) return 1;

  return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
    /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int (timer_unsubscribe_int)() {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

void (timer_int_handler)() {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  if (timer > 2 || st == NULL) return 1;

  // Build Read-Back command
  uint8_t rb_cmd = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);

  // Write command to Control Register
  if (sys_outb(TIMER_CTRL, rb_cmd) != 0) return 1;

  // Read status byte from the selected timer port
  if (util_sys_inb(TIMER_0 + timer, st) != 0) return 1;

  return 0;
}

int (timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field) {
  union timer_status_field_val val;

  switch (field) {
    case tsf_all:
      val.byte = st;
      break;

    case tsf_initial:
      // Initialization mode: bits 4 and 5
      val.in_mode = (st >> 4) & 0x03;
      break;

    case tsf_mode:
      // Counting mode: bits 1, 2 and 3
      val.count_mode = (st >> 1) & 0x07;
      
      // i8254 manual: modes 6 and 7 are the same as 2 and 3
      if (val.count_mode == 6) val.count_mode = 2;
      if (val.count_mode == 7) val.count_mode = 3;
      break;

    case tsf_base:
      // Counting base (BCD or Binary): bit 0
      val.bcd = st & 0x01;
      break;

    default:
      return 1;
  }

  return timer_print_config(timer, field, val);
}
