#include "mouse.h"
#include "../lab3/i8042.h"
#include "../lab3/kbc.h" 

// Variables are now static to avoid extern usage
static int mouse_hook_id = 2; 
static uint8_t mouse_byte;    
static bool mouse_ih_error = false;

// Getter for the last read mouse byte
uint8_t (mouse_get_byte)() { return mouse_byte; }

// Getter for the interrupt handler error flag
bool (mouse_has_error)() { return mouse_ih_error; }

// Subscribe mouse interrupts with exclusive access
int (mouse_subscribe_int)(uint8_t *bit_no) {
    if (bit_no == NULL) return 1; // Null pointer protection
    *bit_no = (uint8_t) mouse_hook_id;
    return sys_irqsetpolicy(MOUSE_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &mouse_hook_id);
}

// Unsubscribe mouse interrupts and reset hook ID to allow resubscription
int (mouse_unsubscribe_int)() {
    if (sys_irqrmpolicy(&mouse_hook_id) != 0) return 1;
    mouse_hook_id = 2; // Crucial fix for resubscribe bug
    return 0;
}

// Mouse Interrupt Handler to read a byte from the KBC
void (mouse_ih)() {
    uint8_t status;
    mouse_ih_error = false;

    if (util_sys_inb(KBC_ST_REG, &status) != 0) {
        mouse_ih_error = true;
        return;
    }

    // Check if buffer is full and data is from the mouse
    if ((status & KBC_OBF) && (status & KBC_AUX)) {
        if (util_sys_inb(KBC_OUT_BUF, &mouse_byte) != 0) mouse_ih_error = true;
        if (status & (KBC_PAR_ERR | KBC_TO_ERR)) mouse_ih_error = true;
    } 
    else mouse_ih_error = true;
}

// Process mouse bytes and return true when a 3-byte packet is complete
bool (mouse_process_byte)(uint8_t *bytes, uint8_t *index, uint8_t byte) {
    if (bytes == NULL || index == NULL) return false; // Null pointer protection

    // Check synchronization: bit 3 of byte 0 must be 1
    if (*index == 0 && !(byte & MOUSE_SYNC_BIT)) return false;

    bytes[(*index)++] = byte;

    if (*index == 3) {
        *index = 0; // Reset index for next packet
        return true;
    }
    return false;
}

// Send a command to the mouse and wait for ACK
int (mouse_write_command)(uint8_t cmd) {
    uint8_t ack;
    int attempts = 10; 

    while (attempts--) {
        // Tell KBC to forward command to the mouse
        if (kbc_write_command(KBC_CMD_REG, KBC_WRITE_TO_MOUSE) != 0) return 1;
        // Write the command byte
        if (kbc_write_command(KBC_IN_BUF, cmd) != 0) return 1;
        // Read acknowledgement
        if (util_sys_inb(KBC_OUT_BUF, &ack) != 0) return 1;

        if (ack == MOUSE_ACK) return 0;
        tickdelay(micros_to_ticks(DELAY_US)); 
    }
    return 1; 
}

// Parse raw bytes into the packet structure
void (mouse_parse_packet)(uint8_t packet_bytes[3], struct packet *pp) {
    if (packet_bytes == NULL || pp == NULL) return; // Null pointer protection

    pp->bytes[0] = packet_bytes[0];
    pp->bytes[1] = packet_bytes[1];
    pp->bytes[2] = packet_bytes[2];

    pp->lb = packet_bytes[0] & BIT(0);
    pp->rb = packet_bytes[0] & BIT(1);
    pp->mb = packet_bytes[0] & BIT(2);
    pp->x_ov = packet_bytes[0] & BIT(6);
    pp->y_ov = packet_bytes[0] & BIT(7);

    // X delta with sign extension
    pp->delta_x = (packet_bytes[0] & BIT(4)) ? (0xFF00 | packet_bytes[1]) : packet_bytes[1];
    // Y delta with sign extension
    pp->delta_y = (packet_bytes[0] & BIT(5)) ? (0xFF00 | packet_bytes[2]) : packet_bytes[2];
}

