/* linker.ld - place code at 0x80000 */
ENTRY(_start)

SECTIONS
{
    . = 0x80000;

    .text : {
        *(.text*)
    }

    .rodata : {
        *(.rodata*)
    }

    .bss : {
        *(.bss*)
        *(COMMON)
    }
}
