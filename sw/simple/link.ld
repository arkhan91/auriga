/* Linker script for Auriga RV32IMC Core - Proper Memory Layout
 * 
 * Memory Usage:
 *   IMEM: 0x00000000 - 0x00000FFF (4 KB) - Code + Read-only data
 *   DMEM: 0x00001000 - 0x00001FFF (4 KB) - Initialized data + BSS + Stack
 */

MEMORY
{
    IMEM (rx)  : ORIGIN = 0x00000000, LENGTH = 4K
    DMEM (rwx) : ORIGIN = 0x00001000, LENGTH = 4K
}

ENTRY(_start)

SECTIONS
{
    /* Code section in IMEM starting at reset vector */
    .text 0x00000000 : 
    {
        KEEP(*(.text.startup))
        *(.text)
        *(.text.*)
    } > IMEM
    
    /* Read-only data (strings, constants) in IMEM */
    .rodata : 
    {
        *(.rodata)
        *(.rodata.*)
    } > IMEM
    
    /* Mark end of code in IMEM */
    _etext = .;
    
    /* 
     * Data section - Runtime in DMEM, Loadtime in IMEM
     * Startup code copies initialized values from IMEM to DMEM
     */
    .data 0x00001000 : AT (_etext)
    {
        _sdata = .;
        *(.data)
        *(.data.*)
        _edata = .;
    } > DMEM
    
    _data_lma = LOADADDR(.data);
    
    /* Zero-initialized data in DMEM */
    .bss :
    {
        _sbss = .;
        *(.bss)
        *(.bss.*)
        *(COMMON)
        _ebss = .;
    } > DMEM
    
    /* Stack at top of DMEM, grows downward */
    _stack_top = ORIGIN(DMEM) + LENGTH(DMEM);
    
    /* Heap if needed */
    .heap (NOLOAD) :
    {
        _heap_start = .;
        . += 256;
        _heap_end = .;
    } > DMEM
    
    /DISCARD/ : { *(.comment) *(.gnu*) }
}
