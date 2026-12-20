// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* Startup for the benchmarks: stack, .data copy from the program image, .bss clear,
 * then main(). If main returns, its result is published in the result block at DMEM_BASE
 * (status 0x5A, mcycle, minstret, return value) so the emulator's +bench can end the run.
 */
    .section .text.startup, "ax", @progbits
    .globl _start
    .type _start, @function
_start:
    .option push
    .option norelax
    la   sp, _stack_top
    .option pop

    la   a0, _sdata
    la   a1, _data_lma
    la   a2, _edata
1:  bgeu a0, a2, 2f
    lw   t0, 0(a1)
    sw   t0, 0(a0)
    addi a0, a0, 4
    addi a1, a1, 4
    j    1b

2:  la   a0, _sbss
    la   a2, _ebss
3:  bgeu a0, a2, 4f
    sw   zero, 0(a0)
    addi a0, a0, 4
    j    3b

4:  call main

    li   t0, DMEM_BASE
    csrr t1, mcycle
    sw   t1, 4(t0)
    csrr t1, minstret
    sw   t1, 8(t0)
    sw   a0, 12(t0)
    li   t1, 0x5A
    sw   t1, 0(t0)
5:  j    5b
    .size _start, .-_start
