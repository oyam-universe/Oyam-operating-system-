/* memory.h - Memory Management */
#ifndef MEMORY_H
#define MEMORY_H

/* Memory regions for QEMU virt machine */
#define UART0_BASE       0x09000000
#define GIC_DIST_BASE    0x08000000
#define GIC_CPU_BASE     0x08010000
#define RAM_START        0x40000000
#define RAM_END          0x80000000

#define KERNEL_LOAD_ADDR  0x40080000UL
#define DTB_LOAD_ADDR     0x44000000UL

/* Memory types */
#define MEM_TYPE_NORMAL  0
#define MEM_TYPE_DEVICE  1
#define MEM_TYPE_NORMAL_NC 2

/* Page sizes */
#define PAGE_SIZE_4K     0x1000
#define PAGE_SIZE_2M     0x200000
#define PAGE_SIZE_1G     0x40000000

/* Function prototypes */
void mem_init(void);
void *mem_alloc(unsigned long size);
void mem_free(void *ptr);
void mem_dump_info(void);

#endif /* MEMORY_H */
