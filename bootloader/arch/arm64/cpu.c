/* cpu.c - CPU-related Functions Implementation */
#include "cpu.h"

unsigned long get_current_el(void) {
    unsigned long el;
    
    /* Read CurrentEL register */
    asm volatile("mrs %0, CurrentEL" : "=r" (el));
    
    return el;
}

void enable_mmu(void) {
    unsigned long sctlr;
    
    /* Read SCTLR_EL1 */
    asm volatile("mrs %0, sctlr_el1" : "=r" (sctlr));
    
    /* Enable MMU */
    sctlr |= SCTLR_EL1_M;
    
    /* Enable caches */
    sctlr |= SCTLR_EL1_C | SCTLR_EL1_I;
    
    /* Write back */
    asm volatile("msr sctlr_el1, %0" : : "r" (sctlr));
    asm volatile("isb");
}

void disable_mmu(void) {
    unsigned long sctlr;
    
    asm volatile("mrs %0, sctlr_el1" : "=r" (sctlr));
    sctlr &= ~(SCTLR_EL1_M | SCTLR_EL1_C | SCTLR_EL1_I);
    asm volatile("msr sctlr_el1, %0" : : "r" (sctlr));
    asm volatile("isb");
}

void cpu_idle(void) {
    asm volatile("wfi");
}
