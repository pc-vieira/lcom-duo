#include "mouse.h"
#include "i8042.h"
#include "../lab3/kbc.h"

int mouse_hook_id = 2; // ID único para o rato (Timer=0, KBD=1)
uint8_t mouse_byte;    // Variável global para guardar o byte lido
bool mouse_ih_error = false;

int (mouse_subscribe_int)(uint8_t *bit_no) {
    if (bit_no == NULL) return 1;
    *bit_no = mouse_hook_id;

    // Nota: IRQ_EXCLUSIVE é importante para o rato não ser controlado pelo Minix ao mesmo tempo
    if (sys_irqsetpolicy(MOUSE_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &mouse_hook_id) != 0)
        return 1;

    return 0;
}

int (mouse_unsubscribe_int)() {
    if (sys_irqrmpolicy(&mouse_hook_id) != 0)
        return 1;
    return 0;
}

void (mouse_ih)() {
    uint8_t status;
    mouse_ih_error = false;

    // 1. Ler o Status Register (0x64)
    if (util_sys_inb(KBC_ST_REG, &status) != 0) {
        mouse_ih_error = true;
        return;
    }

    // 2. Verificar se o Output Buffer está cheio (OBF)
    if (status & KBC_OBF) {
        // 3. Verificar se os dados são do Rato (AUX)
        if (status & KBC_AUX) {
            // 4. Ler o byte (0x60)
            if (util_sys_inb(KBC_OUT_BUF, &mouse_byte) != 0) {
                mouse_ih_error = true;
                return;
            }
            // 5. Verificar erros de paridade ou timeout
            if ((status & KBC_PAR_ERR) || (status & KBC_TO_ERR)) {
                mouse_ih_error = true;
            }
        } else {
            mouse_ih_error = true; // Dados não são do rato
        }
    } else {
        mouse_ih_error = true; // Buffer vazio
    }
}


int (mouse_write_command)(uint8_t cmd) {
    uint8_t ack;
    int attempts = 10; // Segurança para não entrar em loop infinito

    while (attempts > 0) {
        // 1. Mandar o comando 0xD4 para o KBC (Porto 0x64)
        if (kbc_write_command(KBC_CMD_REG, KBC_WRITE_TO_MOUSE) != 0) return 1;

        // 2. Mandar o comando do rato para o Input Buffer (Porto 0x60)
        if (kbc_write_command(KBC_IN_BUF, cmd) != 0) return 1;

        // 3. Ler o ACK do rato
        if (util_sys_inb(KBC_OUT_BUF, &ack) != 0) return 1;

        if (ack == MOUSE_ACK) return 0;   
        if (ack == MOUSE_ERROR) return 1; 
        
        attempts--;
        tickdelay(micros_to_ticks(DELAY_US)); 
    }
    return 1; // Falhou após 10 tentativas
}
