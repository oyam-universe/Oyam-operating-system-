/* entry.S - Exception Vector Table */
.section .text.entry
.global _entry
.global lower_el_handler
.global lower_el_irq

_entry:
    /* Current EL with SP_EL0 (Synchronous) */
    b _start_entry
    
    .align 7
    
    /* Current EL with SP_ELx (IRQ) */
    b irq_handler
    
    .align 7
    
    /* Lower EL using AArch64 (Synchronous) */
    b lower_el_handler
    
    .align 7
    
    /* Lower EL using AArch64 (IRQ) */
    b lower_el_irq
    
    .align 7

_start_entry:
    /* Disable MMU and caches */
    msr sctlr_el1, xzr
    
    /* Setup vector table address */
    ldr x0, =_entry
    msr vbar_el1, x0
    
    /* Jump to main boot */
    b _start

irq_handler:
    /* Save registers */
    stp x0, x1, [sp, #-16]!
    stp x2, x3, [sp, #-16]!
    
    /* Handle IRQ here */
    ldr x0, =0x12345678  /* IRQ status reg */
    
    /* Restore registers */
    ldp x2, x3, [sp], #16
    ldp x0, x1, [sp], #16
    eret

/* Lower EL handlers - simple implementations */
lower_el_handler:
    /* Just return for now */
    eret

lower_el_irq:
    /* Just return for now */
    eret
