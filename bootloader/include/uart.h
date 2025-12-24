/* uart.h - UART Driver Header */
#ifndef UART_H
#define UART_H

void uart_init(void);
void uart_putc(char c);
void uart_puts(const char *str);
char uart_getc(void);

/* Helper macros */
#define DEBUG_MSG(msg) uart_puts("[DEBUG] " msg "\r\n")
#define INFO_MSG(msg)  uart_puts("[INFO]  " msg "\r\n")
#define ERROR_MSG(msg) uart_puts("[ERROR] " msg "\r\n")

#endif /* UART_H */
