#include <lcom/lcf.h>


#include <stdbool.h>
#include <stdint.h>

#include "i8254.h"
#include "i8042.h"
#include "keyboard.h"
#include "kbc.h"
#include "timer.c"


extern uint32_t counter_KBC;
extern uint32_t counter_TIMER;
extern uint8_t scancode;

int main(int argc, char *argv[]) {
  lcf_set_language("EN-US");

  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  if (lcf_start(argc, argv))
    return 1;

  lcf_cleanup();
  return 0;
}


int (kbd_test_scan)() {

    int ipc_status;
    uint8_t irq_set;
    message msg;

    if (keyboard_subscribe_interrupts(&irq_set)) return 1;

    while (scancode != BREAK_ESC) {

        if (driver_receive(ANY, &msg, &ipc_status) != 0) {
            printf("Error\n");
            continue;
        }

        if (is_ipc_notify(ipc_status)) {
            if (_ENDPOINT_P(msg.m_source) == HARDWARE) {

                if (msg.m_notify.interrupts & irq_set) {
                    kbc_ih();

                    kbd_print_scancode(
                        !(scancode & MAKE_CODE),
                        (scancode == TWO_BYTES) ? 2 : 1,
                        &scancode
                    );
                }
            }
        }
    }

    if (keyboard_unsubscribe_interrupts()) return 1;
    if (kbd_print_no_sysinb(counter_KBC)) return 1;

    return 0;
}

int (kbd_test_poll) (){

    while (scancode != BREAK_ESC) {

        if (!read_KBC_output(KBC_OUT_CMD, &scancode, 0)) {
            kbd_print_scancode(
                !(scancode & MAKE_CODE),
                (scancode == TWO_BYTES) ? 2 : 1,
                &scancode
            );
        }
    }

    return keyboard_restore();
}

int (kbd_test_timed_scan)(uint8_t n) {

    int ipc_status;
    uint8_t irq_set_timer, irq_set_kbc;
    message msg;

    int seconds = 0;

    if (timer_subscribe_int(&irq_set_timer)) return 1;
    if (keyboard_subscribe_interrupts(&irq_set_kbc)) return 1;

    while (scancode != BREAK_ESC && seconds < n) {

        if (driver_receive(ANY, &msg, &ipc_status) != 0) {
            printf("Error\n");
            continue;
        }

        if (is_ipc_notify(ipc_status)) {
            if (_ENDPOINT_P(msg.m_source) == HARDWARE) {

                if (msg.m_notify.interrupts & irq_set_kbc) {
                    kbc_ih();

                    kbd_print_scancode(
                        !(scancode & MAKE_CODE),
                        (scancode == TWO_BYTES) ? 2 : 1,
                        &scancode
                    );

                    seconds = 0;
                    counter_TIMER = 0;
                }

                if (msg.m_notify.interrupts & irq_set_timer) {
                    timer_int_handler();

                    if (counter_TIMER % 60 == 0)
                        seconds++;
                }
            }
        }
    }

    if (timer_unsubscribe_int()) return 1;
    if (keyboard_unsubscribe_interrupts()) return 1;
    if (kbd_print_no_sysinb(counter_KBC)) return 1;

    return 0;
}
