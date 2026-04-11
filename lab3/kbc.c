#include "kbc.h"

uint32_t counter_KBC = 0;
int (read_KBC_status)(uint8_t* status) {
    return util_sys_inb(KBC_STATUS_REG, status);
}

int read_KBC_output(uint8_t port, uint8_t *output, uint8_t mouse) {

    uint8_t status;
    uint8_t tries = 10;

    while (tries > 0) {

        // Ler status
        if (read_KBC_status(&status)) {
            printf("Error: Failed to read status!\n");
            return 1;
        }

        // Verifica se o output buffer está cheio
        if (status & BIT(0)) {

            // Ler output
            if (util_sys_inb(port, output)) {
                printf("Error: Failed to read output buffer!\n");
                return 1;
            }

            // Verificação de erros
            if (status & (BIT(6) | BIT(7))) {
                printf("Error: Parity or Timeout error!\n");
                return 1;
            }

            // Verifica origem (mouse vs teclado)
            if (mouse) {
                if (!(status & BIT(5))) {
                    printf("Error: Expected mouse data\n");
                    return 1;
                }
            } else {
                if (status & BIT(5)) {
                    printf("Error: Expected keyboard data\n");
                    return 1;
                }
            }

            return 0; // sucesso
        }

        tickdelay(micros_to_ticks(20000));
        tries--;
    }

    return 1; // timeout
}

int (write_KBC_command)(uint8_t port, uint8_t commandByte) {

    uint8_t status;
    uint8_t tries = MAX_ATTEMPS;

    while (tries > 0) {

        if (read_KBC_status(&status)) {
            printf("Error: Failed to read status!\n");
            return 1;
        }

        // Verifica se input buffer está livre
        if (!(status & FULL_IN_BUFFER)) {

            if (sys_outb(port, commandByte)) {
                printf("Error: Failed to write command!\n");
                return 1;
            }

            return 0;
        }

        tickdelay(micros_to_ticks(WAIT_KBC));
        tries--;
    }

    return 1; // timeout
}
