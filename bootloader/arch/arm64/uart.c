/* uart.c - ARM UART Driver */
#include "uart.h"

/* UART base address for QEMU virt machine */
#define UART0_BASE 0x09000000
#define UART0_DR   (UART0_BASE + 0x00)
#define UART0_FR   (UART0_BASE + 0x18)
#define UART0_CR   (UART0_BASE + 0x30)
#define UART0_IMSC (UART0_BASE + 0x38)

/* UART flag register bits */
#define UART_FR_TXFF  (1 << 5) /* Transmit FIFO full */
#define UART_FR_RXFE  (1 << 4) /* Receive FIFO empty */

void uart_init(void) {
    /* For QEMU virt machine, UART is already initialized */
    /* In real hardware, you'd setup baud rate, etc here */
}

void uart_putc(char c) {
    volatile unsigned int *uart_dr = (unsigned int*)UART0_DR;
    volatile unsigned int *uart_fr = (unsigned int*)UART0_FR;
    
    /* Wait until TX FIFO is not full */
    while (*uart_fr & UART_FR_TXFF);
    
    /* Write character */
    *uart_dr = (unsigned int)c;
}

void uart_puts(const char *str) {
    while (*str) {
        uart_putc(*str);
        str++;
    }
}

char uart_getc(void) {
    volatile unsigned int *uart_dr = (unsigned int*)UART0_DR;
    volatile unsigned int *uart_fr = (unsigned int*)UART0_FR;
    
    /* Wait until RX FIFO is not empty */
    while (*uart_fr & UART_FR_RXFE);
    
    return (char)(*uart_dr & 0xFF);
}
