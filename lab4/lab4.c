#include <lcom/lcf.h>
#include <stdint.h>
#include <stdbool.h>

#include "mouse.h"
#include "i8042.h"

int (timer_subscribe_int)(uint8_t *bit_no);
int (timer_unsubscribe_int)();

extern uint8_t mouse_byte;
extern bool mouse_ih_error;

void mouse_parse_packet(uint8_t packet_bytes[3], struct packet *pp) {
    pp->bytes[0] = packet_bytes[0];
    pp->bytes[1] = packet_bytes[1];
    pp->bytes[2] = packet_bytes[2];

    pp->lb = packet_bytes[0] & BIT(0);
    pp->rb = packet_bytes[0] & BIT(1);
    pp->mb = packet_bytes[0] & BIT(2);
    pp->x_ov = packet_bytes[0] & BIT(6);
    pp->y_ov = packet_bytes[0] & BIT(7);

    // X Delta with sign extension
    pp->delta_x = (packet_bytes[0] & BIT(4)) ? (0xFF00 | packet_bytes[1]) : packet_bytes[1];

    // Y Delta with sign extension
    pp->delta_y = (packet_bytes[0] & BIT(5)) ? (0xFF00 | packet_bytes[2]) : packet_bytes[2];
}

int (mouse_test_packet)(uint32_t cnt) {
    uint8_t bit_no;
    
    // 1. Enable data reporting using YOUR function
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

                        if (mouse_ih_error) continue;

                        if (byte_index == 0 && !(mouse_byte & MOUSE_SYNC_BIT)) {
                            continue;
                        }

                        packet_bytes[byte_index] = mouse_byte;
                        byte_index++;

                        if (byte_index == 3) {
                            struct packet pp;
                            mouse_parse_packet(packet_bytes, &pp);
                            mouse_print_packet(&pp);

                            packets_read++;
                            byte_index = 0;
                        }
                    }
                    break;
            }
        }
    }

    // 2. Unsubscribe first
    if (mouse_unsubscribe_int() != 0) return 1;

    // 3. IMPORTANT: Disable data reporting so the mouse stops sending interrupts
    // This is what prevents the KBC from hanging!
    if (mouse_write_command(MOUSE_DIS_DATA_REPORT) != 0) return 1;

    return 0;
}

int (mouse_test_async)(uint8_t idle_time) {
    uint8_t mouse_bit, timer_bit;
    
    // 1. Ativar o rato
    if (mouse_write_command(MOUSE_EN_DATA_REPORT) != 0) return 1;

    // 2. Subscrever ambos
    if (mouse_subscribe_int(&mouse_bit) != 0) return 1;
    if (timer_subscribe_int(&timer_bit) != 0) return 1;

    uint32_t mouse_mask = BIT(mouse_bit);
    uint32_t timer_mask = BIT(timer_bit);

    int ipc_status, r;
    message msg;
    
    // Variáveis de controlo
    uint8_t packet_bytes[3];
    uint8_t byte_index = 0;
    uint32_t timer_counter = 0;
    uint8_t seconds_elapsed = 0;

    while (seconds_elapsed < idle_time) {
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) continue;

        if (is_ipc_notify(ipc_status)) {
            switch (_ENDPOINT_P(msg.m_source)) {
                case HARDWARE:
                    // INTERRUPÇÃO DO RATO
                    if (msg.m_notify.interrupts & mouse_mask) {
                        mouse_ih();
                        if (mouse_ih_error) continue;
                        if (byte_index == 0 && !(mouse_byte & MOUSE_SYNC_BIT)) continue;

                        packet_bytes[byte_index++] = mouse_byte;

                        if (byte_index == 3) {
                            struct packet pp;
                            mouse_parse_packet(packet_bytes, &pp);
                            mouse_print_packet(&pp);
                            byte_index = 0;
                            
                            // MOVIMENTO DETETADO: Reset ao tempo!
                            timer_counter = 0;
                            seconds_elapsed = 0;
                        }
                    }

                    // INTERRUPÇÃO DO TIMER
                    if (msg.m_notify.interrupts & timer_mask) {
                        timer_counter++;
                        if (timer_counter % 60 == 0) { // Passou 1 segundo
                            seconds_elapsed++;
                            // Opcional: printf("%d segundos...\n", seconds_elapsed);
                        }
                    }
                    break;
            }
        }
    }

    // 3. Limpeza final (Ordem inversa)
    timer_unsubscribe_int();
    mouse_unsubscribe_int();
    mouse_write_command(MOUSE_DIS_DATA_REPORT);

    return 0;
}

int main(int argc, char *argv[]) {
  lcf_set_language("EN-US");
  lcf_trace_calls("/home/lcom/labs/lab4/trace.txt");
  lcf_log_output("/home/lcom/labs/lab4/output.txt");

  if (lcf_start(argc, argv))
    return 1;

  lcf_cleanup();
  return 0;
}
