#include <minix/sysutil.h>
#include <lcom/lcf.h>
#include "i8042.h"
#include "kbc.c"
uint8_t scancode = 0;
int keyboard_hook_id = 1;

int (keyboard_subscribe_interrupts)(uint8_t *bit_no) {
    if (!bit_no) return 1;

    *bit_no = BIT(keyboard_hook_id);

    return sys_irqsetpolicy(IRQ_KEYBOARD,
                            IRQ_REENABLE | IRQ_EXCLUSIVE,
                            &keyboard_hook_id);
}

int keyboard_unsubscribe_interrupts() {
    return sys_irqrmpolicy(&keyboard_hook_id);
}

void (kbc_ih)() {
    if (read_KBC_output(KBC_OUT_CMD, &scancode, 0)) {
        printf("Error: Failed to read scancode!\n");
    }
}

int (keyboard_restore)() {
    uint8_t commandByte;

    // Ler command byte atual
    if (write_KBC_command(KBC_IN_CMD, KBC_READ_CMD)) return 1;
    if (read_KBC_output(KBC_OUT_CMD, &commandByte, 0)) return 1;

    // Ativar interrupções
    commandByte |= ENABLE_INT;

    // Escrever novo command byte
    if (write_KBC_command(KBC_IN_CMD, KBC_WRITE_CMD)) return 1;
    if (write_KBC_command(KBC_WRITE_CMD, commandByte)) return 1;

    return 0;
}
