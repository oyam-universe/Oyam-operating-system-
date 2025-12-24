/* main.c - Bootloader Main Function */
#include "uart.h"
#include "cpu.h"
#include "memory.h"
#include <string.h>  // Fix strcmp error

/* Function prototypes */
typedef void (*kernel_entry_t)(unsigned long, unsigned long, unsigned long);
void mmu_init(void);
void setup_identity_mapping(void);
void boot_shell(void);
void process_command(const char *cmd);
void jump_to_kernel(void)
{
    uart_puts("Kernel found at 0x40080000\r\n");
    uart_puts("Jumping to Linux kernel...\r\n");

    kernel_entry_t kernel =
        (kernel_entry_t)KERNEL_LOAD_ADDR;

    /* Disable interrupts */
    asm volatile("msr daifset, #0xf");
    asm volatile("isb");

    /* Jump to Linux */
    kernel(DTB_LOAD_ADDR, 0, 0);

    while (1); /* never returns */
}

/* Bootloader version */
#define BOOTLOADER_VERSION "1.0.0"
#define OS_NAME "oyam_os"

void boot_main(void) {
    /* Initialize hardware */
    uart_init();
    
    /* Print boot banner */
    uart_puts("\r\n=================================\r\n");
    uart_puts("   oyam_os Bootloader (ARM64)    \r\n");
    uart_puts("=================================\r\n");
    uart_puts("Version: ");
    uart_puts(BOOTLOADER_VERSION);
    uart_puts("\r\n");
    
    /* Hardware detection */
    uart_puts("[1/4] Detecting CPU...\r\n");
    unsigned long el = get_current_el();
    uart_puts("  Running at Exception Level: ");
    uart_putc('0' + (el >> 2));
    uart_puts("\r\n");
    
    /* Initialize memory */
    uart_puts("[2/4] Initializing memory...\r\n");
    mem_init();
    
    /* Setup MMU (identity mapping) */
    uart_puts("[3/4] Setting up MMU...\r\n");
    mmu_init();
    setup_identity_mapping();
    
    /* Ready to load kernel */
    uart_puts("[4/4] Ready to load kernel...\r\n");
    uart_puts("Bootloader initialized successfully!\r\n");
    uart_puts("Looking for kernel image...\r\n");

   /* QEMU already loaded kernel */
   jump_to_kernel();

   /* fallback */
   uart_puts("Kernel returned unexpectedly!\r\n");
   boot_shell();
  }

void boot_shell(void) {
    char buffer[256];
    int index = 0;
    
    uart_puts("\r\nboot> ");
    
    while (1) {
        char c = uart_getc();
        
        /* Echo character */
        uart_putc(c);
        
        if (c == '\r') {
            uart_putc('\n');
            buffer[index] = '\0';
            
            /* Process command */
            process_command(buffer);
            
            /* Reset buffer */
            index = 0;
            uart_puts("boot> ");
        } else if (c == 0x08 || c == 0x7F) { /* Backspace/Delete */
            if (index > 0) {
                uart_puts("\b \b");
                index--;
            }
        } else {
            if (index < 255) {
                buffer[index++] = c;
            }
        }
    }
}

void process_command(const char *cmd) {
    /* Simple command processing */
    if (strcmp(cmd, "help") == 0) {
        uart_puts("Available commands:\r\n");
        uart_puts("  help    - Show this help\r\n");
        uart_puts("  info    - Show system info\r\n");
        uart_puts("  mmu     - Toggle MMU\r\n");
        uart_puts("  reboot  - Reboot system\r\n");
    } else if (strcmp(cmd, "info") == 0) {
        uart_puts("System Information:\r\n");
        uart_puts("  Bootloader: oyam_os v");
        uart_puts(BOOTLOADER_VERSION);
        uart_puts("\r\n");
        uart_puts("  Architecture: ARM64\r\n");
        mem_dump_info();
    } else if (strcmp(cmd, "reboot") == 0) {
        uart_puts("Rebooting...\r\n");
        /* Trigger reset */
        asm volatile("dsb sy");
        asm volatile("wfi");
    } else if (strcmp(cmd, "") == 0) {
        /* Empty command, do nothing */
    } else {
        uart_puts("Unknown command: ");
        uart_puts(cmd);
        uart_puts("\r\nType 'help' for available commands\r\n");
    }
}
