#include <lcom/lcf.h>
#include <stdint.h>
#include <stdbool.h>

#include "mouse.h"
#include "../lab3/i8042.h"
#include <lcom/timer.h>
#include "../lab2/timer.h"

// Test receiving a specific number of packets
int (mouse_test_packet)(uint32_t cnt) {
    uint8_t bit_no;
    if (mouse_write_command(MOUSE_EN_DATA_REPORT) != 0) return 1;
    if (mouse_subscribe_int(&bit_no) != 0) return 1;

    uint32_t irq_set = BIT(bit_no);
    int ipc_status, r;
    message msg;

    uint8_t packet_bytes[3];
    uint8_t byte_index = 0;
    uint32_t packets_read = 0;

    while (packets_read < cnt) {
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) continue;
        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    if (msg.m_notify.interrupts & irq_set) {
                        mouse_ih();
                        if (mouse_has_error()) continue; // Check error using getter
                        
                        // Build packet using abstracted function and getter
                        if (mouse_process_byte(packet_bytes, &byte_index, mouse_get_byte())) {
                            struct packet pp;
                            mouse_parse_packet(packet_bytes, &pp);
                            mouse_print_packet(&pp);
                            packets_read++;
                        }
                    }
                    break;
            }
        }
    }

    mouse_unsubscribe_int();
    mouse_write_command(MOUSE_DIS_DATA_REPORT);
    return 0;
}

// Test mouse with timer for idle timeout
int (mouse_test_async)(uint8_t idle_time) {
    uint8_t mouse_bit, timer_bit;
    if (mouse_write_command(MOUSE_EN_DATA_REPORT) != 0) return 1;
    if (mouse_subscribe_int(&mouse_bit) != 0) return 1;
    if (timer_subscribe_int(&timer_bit) != 0) return 1;

    uint32_t mouse_mask = BIT(mouse_bit);
    uint32_t timer_mask = BIT(timer_bit);
    int ipc_status, r;
    message msg;
    
    uint8_t packet_bytes[3];
    uint8_t byte_index = 0;
    uint32_t initial_timer_counter = get_timer_counter();
    uint8_t seconds_elapsed = 0;

    uint32_t sys_freq = sys_hz(); // Get dynamic system frequency to replace magic numbers

    while (seconds_elapsed < idle_time) {
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) continue;
        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    if (msg.m_notify.interrupts & mouse_mask) {
                        mouse_ih();
                        if (!mouse_has_error()) { // Check error using getter
                            // Process byte and check if packet is complete
                            if (mouse_process_byte(packet_bytes, &byte_index, mouse_get_byte())) {
                                struct packet pp;
                                mouse_parse_packet(packet_bytes, &pp);
                                mouse_print_packet(&pp);
                                initial_timer_counter = get_timer_counter(); // Reset timer on movement
                                seconds_elapsed = 0;
                            }
                        }
                    }
                    if (msg.m_notify.interrupts & timer_mask) {
                        timer_int_handler(); // Call framework handler
                        if ((get_timer_counter() - initial_timer_counter) >= sys_freq) {
                            seconds_elapsed++; // Use dynamic frequency
                            initial_timer_counter += sys_freq;
                        }
                    }
                    break;
            }
        }
    }

    timer_unsubscribe_int();
    mouse_unsubscribe_int();
    mouse_write_command(MOUSE_DIS_DATA_REPORT);
    return 0;
}

int main(int argc, char *argv[]) {
  lcf_set_language("EN-US");
  lcf_trace_calls("/home/lcom/labs/lab4/trace.txt");
  lcf_log_output("/home/lcom/labs/lab4/output.txt");
  if (lcf_start(argc, argv)) return 1;
  lcf_cleanup();
  return 0;
}
