#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

#include <lcom/lcf.h>

#define DELAY_US    20000

/* KBC IRQ Line */
#define KBD_IRQ 1          

/* KBC Registers */
#define KBC_ST_REG  0x64   // Status Register
#define KBC_CMD_REG 0x64   // Command Register
#define KBC_OUT_BUF 0x60   // Output Buffer 
#define KBC_IN_BUF  0x60   // Input Buffer 

/* Status Register Bits */
#define KBC_OBF     BIT(0) // Output Buffer Full 
#define KBC_IBF     BIT(1) // Input Buffer Full 
#define KBC_AUX     BIT(5) // Mouse Data
#define KBC_TO_ERR  BIT(6) // Timeout Error
#define KBC_PAR_ERR BIT(7) // Parity Error

/* Scancodes */
#define ESC_BREAK   0x81   // Breakcode do ESC
#define TWO_BYTE_CODE 0xE0 // Primeiro byte de scancodes duplos
#define MAKE_CODE   BIT(7) // Bit que distingue Make de Break

/* KBC Commands */
#define KBC_READ_CMD  0x20 // Command to read KBC Command Byte
#define KBC_WRITE_CMD 0x60 // Command to write KBC Command Byte
#define KBC_INT_KBD   BIT(0) // Bit to enable Keyboard Interrupts


// ==========================================
// RATO PS/2 (Lab 4)
// ==========================================

#define MOUSE_IRQ 12 // Mouse IRQ line

// Mouse synchronization
#define MOUSE_SYNC_BIT BIT(3) // Bit 3 of the first byte must be 1

// Mouse commands sent to the device
#define MOUSE_EN_DATA_REPORT   0xF4 // Enable mouse data reporting
#define MOUSE_DIS_DATA_REPORT  0xF5 // Disable mouse data reporting
#define MOUSE_STREAM_MODE      0xEA // Set mouse to stream mode
#define MOUSE_READ_DATA        0xEB // Request data from mouse

// KBC commands for mouse management
#define KBC_WRITE_TO_MOUSE     0xD4 // Tell KBC to forward next byte to mouse

// Mouse responses to commands
#define MOUSE_ACK              0xFA // Command acknowledged
#define MOUSE_NACK             0xFE // Resend command
#define MOUSE_ERROR            0xFC // Consecutive invalid input error

#endif

