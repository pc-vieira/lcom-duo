#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

// IRQs
#define IRQ_KEYBOARD 1

// Scancodes
#define BREAK_ESC   0x81
#define TWO_BYTES   0xE0

// Bit masks
#define MAKE_CODE        BIT(7)
#define ENABLE_INT       BIT(0)

#define FULL_OUT_BUFFER  BIT(0)
#define FULL_IN_BUFFER   BIT(1)
#define TIMEOUT_ERROR    BIT(6)
#define PARITY_ERROR     BIT(7)

// KBC Ports
#define KBC_STATUS_REG   0x64
#define KBC_IN_CMD       0x64
#define KBC_OUT_CMD      0x60

// KBC Commands
#define KBC_READ_CMD     0x20
#define KBC_WRITE_CMD    0x60

// Delays & Attempts
#define WAIT_KBC         20000
#define MAX_ATTEMPS      10

#endif 
