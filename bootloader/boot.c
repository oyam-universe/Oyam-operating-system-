/* boot.c - main C code for bootloader */
void uart_puts(const char *s); // forward declaration

void boot_main() {
    uart_puts("OYAM OS Bootloader Running!\n");
    while(1);
}
