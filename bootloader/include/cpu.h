/* cpu.h - CPU-related Definitions */
#ifndef CPU_H
#define CPU_H

/* Exception Levels */
#define CURRENT_EL_EL1   (1 << 2)
#define CURRENT_EL_EL2   (2 << 2)
#define CURRENT_EL_EL3   (3 << 2)

/* System Control Register (SCTLR_EL1) bits */
#define SCTLR_EL1_M      (1 << 0)  /* MMU enable */
#define SCTLR_EL1_C      (1 << 2)  /* Data cache enable */
#define SCTLR_EL1_I      (1 << 12) /* Instruction cache enable */

/* Function prototypes */
unsigned long get_current_el(void);
void cpu_idle(void);
void enable_mmu(void);
void disable_mmu(void);

#endif /* CPU_H */
