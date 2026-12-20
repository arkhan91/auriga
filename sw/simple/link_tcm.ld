/* Linker script for the core-local TCM firmware (auriga_soc_tcm.c).
 *
 *   ROM   boot ROM, where the core starts: code, constants and the load image of the ITCM
 *   RAM   main RAM on the bus (used here as the slow data reference)
 *   ITCM  core-local instruction memory: code linked to run here is copied from the ROM
 *   DTCM  core-local data memory: results, buffers and the stack
 *
 * The addresses match hw/auriga/data/auriga_soc.json; the sizes match the testbench
 * (4 KiB for each memory).
 */
OUTPUT_ARCH(riscv)
ENTRY(_start)

MEMORY
{
    ROM  (rx)  : ORIGIN = 0x00000000, LENGTH = 4K
    RAM  (rw)  : ORIGIN = 0x00001000, LENGTH = 4K
    ITCM (rwx) : ORIGIN = 0x10000000, LENGTH = 4K
    DTCM (rw)  : ORIGIN = 0x10010000, LENGTH = 4K
}

SECTIONS
{
    .text 0x00000000 :
    {
        KEEP(*(.text.startup))
        *(.text .text.*)
    } > ROM

    .rodata :
    {
        *(.rodata .rodata.* .srodata .srodata.*)
        . = ALIGN(4);
    } > ROM

    /* Linked at the ITCM address, stored in the ROM image right after the constants */
    .itcm : AT(ALIGN(LOADADDR(.rodata) + SIZEOF(.rodata), 4))
    {
        . = ALIGN(4);
        _itcm_start = .;
        *(.itcm .itcm.*)
        . = ALIGN(4);
        _itcm_end = .;
    } > ITCM
    _itcm_load = LOADADDR(.itcm);

    .ram_data (NOLOAD) :
    {
        *(.ram_data .ram_data.*)
    } > RAM

    .dtcm (NOLOAD) :
    {
        *(.dtcm.results)                /* the testbench reads this block at the DTCM base */
        *(.dtcm .dtcm.*)
        *(.bss .bss.* .sbss .sbss.* COMMON)
    } > DTCM

    .data_unsupported :
    {
        *(.data .data.* .sdata .sdata.*)
    } > RAM

    _stack_top = ORIGIN(DTCM) + LENGTH(DTCM);

    /DISCARD/ : { *(.comment) *(.gnu*) *(.note*) *(.eh_frame*) }
}

ASSERT(SIZEOF(.data_unsupported) == 0, "initialised data is not supported: use .dtcm or .ram_data")
