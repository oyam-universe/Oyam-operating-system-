/* uart.c - simple UART output */
#define UART0_BASE 0x09000000
volatile unsigned int *uart0 = (unsigned int *)UART0_BASE;

void uart_putc(char c) {
    *uart0 = c;
}

void uart_puts(const char *s) {
    while(*s) {
        uart_putc(*s++);
    }
}
