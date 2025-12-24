/* link.ld - ARM64 Bootloader Linker Script */
ENTRY(_entry)

SECTIONS
{
    /* QEMU virt machine loads kernel at 0x40080000 */
    . = 0x40080000;
    
    __start = .;
    
    .text : {
        *(.text.entry)
        *(.text.boot)
        *(.text*)
    }
    
    .rodata : {
        *(.rodata*)
    }
    
    .data : {
        *(.data*)
    }
    
    /* BSS section */
    .bss : {
        _bss_start = .;
        *(.bss*)
        *(COMMON)
        _bss_end = .;
    }
    
    /* Stack at the end */
    .stack : {
        . = ALIGN(16);
        *(.bss.stack)
    }
    
    __end = .;
    
    /* 4KB alignment for page tables */
    . = ALIGN(4096);
    __page_table_start = .;
}
