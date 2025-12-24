/* boot.s - ARM64 Primary Bootloader */
.section .text.boot
.global _start

_start:
    /* Set stack pointer for EL1 (Exception Level 1) */
    ldr x0, =stack_top
    mov sp, x0
    
    /* Clear .bss section (zero init) */
    ldr x0, =_bss_start
    ldr x1, =_bss_end
    mov x2, #0
    
clear_bss:
    cmp x0, x1
    b.ge clear_done
    str x2, [x0], #8
    b clear_bss
    
clear_done:
    /* Call C main function */
    bl boot_main
    
    /* Halt if main returns */
halt:
    wfi    /* Wait for interrupt */
    b halt

/* Stack memory */
.section .bss.stack
.align 16
stack_bottom:
    .space 8192    /* 8KB stack */
stack_top:
