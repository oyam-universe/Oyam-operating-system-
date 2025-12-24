/* 64-bit ARM bare-metal bootloader */

.section .text
.global _start

_start:
    // stack setup
    ldr x0, =stack_top
    mov sp, x0

    // call C function
    bl boot_main

halt:
    b halt

// stack space
.section .bss
.align 16
stack:
    .skip 0x4000
stack_top:
