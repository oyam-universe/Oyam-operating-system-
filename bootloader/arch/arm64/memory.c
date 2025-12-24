/* memory.c - Memory Management Functions */
#include <stddef.h>
#include "memory.h"
#include "uart.h"

/* Simple memory allocator for bootloader */
static unsigned char mem_pool[1024 * 16];  /* 16KB pool */
static unsigned long mem_ptr = 0;

void mem_init(void) {
    mem_ptr = 0;
    uart_puts("  Memory pool initialized (16KB)\r\n");
}

void *mem_alloc(unsigned long size) {
    void *ptr;
    
    /* Align to 8 bytes */
    size = (size + 7) & ~7;
    
    if (mem_ptr + size > sizeof(mem_pool)) {
        return NULL;
    }
    
    ptr = &mem_pool[mem_ptr];
    mem_ptr += size;
    
    return ptr;
}

void mem_free(void *ptr) {
    /* Simple allocator doesn't support free */
    /* In bootloader, we don't need complex memory management */
}

void mem_dump_info(void) {
    uart_puts("  Memory Usage:\r\n");
    uart_puts("    Total: 16KB\r\n");
    uart_puts("    Used: ");
    
    /* Convert mem_ptr to string */
    char buf[32];
    unsigned long used_kb = mem_ptr / 1024;
    unsigned long used_b = mem_ptr % 1024;
    
    int i = 0;
    if (used_kb > 0) {
        /* Simple itoa for KB */
        unsigned long n = used_kb;
        while (n > 0) {
            buf[i++] = '0' + (n % 10);
            n /= 10;
        }
        for (int j = 0; j < i/2; j++) {
            char tmp = buf[j];
            buf[j] = buf[i-1-j];
            buf[i-1-j] = tmp;
        }
        buf[i] = '\0';
        uart_puts(buf);
        uart_puts("KB ");
    }
    
    /* Bytes */
    if (used_b > 0 || used_kb == 0) {
        i = 0;
        unsigned long n = used_b;
        do {
            buf[i++] = '0' + (n % 10);
            n /= 10;
        } while (n > 0);
        for (int j = 0; j < i/2; j++) {
            char tmp = buf[j];
            buf[j] = buf[i-1-j];
            buf[i-1-j] = tmp;
        }
        buf[i] = '\0';
        uart_puts(buf);
        uart_puts("B");
    }
    
    uart_puts("\r\n    Free: ");
    
    unsigned long free = sizeof(mem_pool) - mem_ptr;
    unsigned long free_kb = free / 1024;
    unsigned long free_b = free % 1024;
    
    if (free_kb > 0) {
        i = 0;
        unsigned long n = free_kb;
        while (n > 0) {
            buf[i++] = '0' + (n % 10);
            n /= 10;
        }
        for (int j = 0; j < i/2; j++) {
            char tmp = buf[j];
            buf[j] = buf[i-1-j];
            buf[i-1-j] = tmp;
        }
        buf[i] = '\0';
        uart_puts(buf);
        uart_puts("KB ");
    }
    
    if (free_b > 0 || free_kb == 0) {
        i = 0;
        unsigned long n = free_b;
        do {
            buf[i++] = '0' + (n % 10);
            n /= 10;
        } while (n > 0);
        for (int j = 0; j < i/2; j++) {
            char tmp = buf[j];
            buf[j] = buf[i-1-j];
            buf[i-1-j] = tmp;
        }
        buf[i] = '\0';
        uart_puts(buf);
        uart_puts("B");
    }
    
    uart_puts("\r\n");
}
