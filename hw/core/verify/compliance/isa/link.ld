/* SPDX-License-Identifier: Apache-2.0 */
/* Copyright (c) 2026 arkhan91 */
/* Linker script for riscv-tests images run by tb_core_isa.sv. The 256 KiB
   unified memory starts at address zero, which is the core's reset PC. */
OUTPUT_ARCH("riscv")
ENTRY(_start)

MEMORY
{
  ram (rwx) : ORIGIN = 0x00000000, LENGTH = 0x00040000
}

SECTIONS
{
  /* The runner overrides __boot (--defsym) to test a non-zero BOOT_ADDR. */
  PROVIDE(__boot = 0x0);
  .text.init __boot : { *(.text.init) } > ram
  .text : { *(.text .text.*) } > ram
  . = ALIGN(0x1000);
  .tohost : { KEEP(*(.tohost)) } > ram
  . = ALIGN(0x1000);
  .data : { *(.data .data.*) *(.sdata .sdata.*) } > ram
  .bss : { *(.sbss .sbss.*) *(.bss .bss.*) *(COMMON) } > ram
  _end = .;
}
