// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/*
 * Core-local TCM firmware: how software uses the ITCM and DTCM.
 *
 *  - The boot ROM image carries a copy of the code linked for the ITCM (section .itcm).
 *    The startup loop below copies it with ordinary stores (the TCMs are private to the
 *    core, so DMA cannot do this) and then calls it.
 *  - The same loop runs once from the boot ROM (fetched over the bus) and once from the
 *    ITCM; the machine cycle counter gives both times.
 *  - The same array code runs on a buffer in main RAM (over the bus) and in the DTCM.
 *  - The stack lives in the DTCM (see tcm.ld from tools/swgen/gen_linker.py; its crt0.S
 *    also copies .itcm, so the loop below repeats that copy to show how it is done).
 *
 * The testbench (hw/auriga/tb/tb_auriga_soc_tcm.sv) reads the result block in the DTCM:
 *   [0] 0x5A = pass, or 0xE0000000 | step of the first failing check
 *   [1] cycles of the loop run from the boot ROM     [2] the same loop run from the ITCM
 *   [3] cycles of the array code on main RAM         [4] the same on the DTCM
 */
#include <stdint.h>

#include "auriga_soc_regs.h"

#define ITCM_CODE __attribute__((section(".itcm"), noinline))
#define DTCM_DATA __attribute__((section(".dtcm")))
#define RAM_DATA  __attribute__((section(".ram_data")))

volatile uint32_t results[8] __attribute__((section(".dtcm.results")));
volatile uint32_t dtcm_buffer[64] DTCM_DATA;
volatile uint8_t  byte_buffer[16] DTCM_DATA;
volatile uint32_t ram_buffer[64] RAM_DATA;

extern uint32_t _itcm_start[], _itcm_end[], _itcm_load[];

static inline uint32_t cycle_counter(void)
{
    uint32_t value;
    __asm__ volatile ("csrr %0, mcycle" : "=r" (value));
    return value;
}

/* The same code twice: one copy stays in the boot ROM, the other runs from the ITCM. */
#define LOOP_KERNEL(name, attributes)                           \
    attributes uint32_t name(void)                              \
    {                                                           \
        uint32_t sum = 1;                                       \
        for (uint32_t i = 0; i < 200; i++)                      \
            sum = sum * 5 + (sum >> 3) + i;                     \
        return sum;                                             \
    }

LOOP_KERNEL(loop_in_rom, __attribute__((noinline)))
LOOP_KERNEL(loop_in_itcm, ITCM_CODE)

/* Two instructions in the ITCM, `li a0, 1; ret`, that the program patches later */
__asm__(".section .itcm,\"ax\",@progbits\n"
        ".balign 4\n"
        ".globl tcm_value\n"
        "tcm_value:\n"
        "    li a0, 1\n"
        "    ret\n"
        ".previous\n");
extern uint32_t tcm_value(void);

__attribute__((noinline)) static uint32_t array_kernel(volatile uint32_t *buffer)
{
    uint32_t sum = 0;
    for (uint32_t i = 0; i < 64; i++)
        buffer[i] = i * 7 + 1;
    for (uint32_t i = 0; i < 64; i++)
        sum += buffer[i];
    return sum;
}

static void finish(uint32_t status)
{
    results[0] = status;
    for (;;)
        __asm__ volatile ("nop");
}

int main(void)
{
    results[0] = 0;

    /* Load the ITCM from the ROM image and read it back through the data port. */
    for (uint32_t *to = _itcm_start, *from = _itcm_load; to < _itcm_end; to++, from++)
        *to = *from;
    for (uint32_t *to = _itcm_start, *from = _itcm_load; to < _itcm_end; to++, from++)
        if (*to != *from)
            finish(0xE0000001u);

    /* The same loop from the ROM and from the ITCM */
    uint32_t start = cycle_counter();
    uint32_t rom_sum = loop_in_rom();
    results[1] = cycle_counter() - start;

    start = cycle_counter();
    uint32_t itcm_sum = loop_in_itcm();
    results[2] = cycle_counter() - start;
    if (rom_sum != itcm_sum)
        finish(0xE0000002u);

    /* Word accesses on main RAM (bus) and on the DTCM */
    start = cycle_counter();
    uint32_t ram_sum = array_kernel(ram_buffer);
    results[3] = cycle_counter() - start;

    start = cycle_counter();
    uint32_t dtcm_sum = array_kernel(dtcm_buffer);
    results[4] = cycle_counter() - start;
    if (ram_sum != 14176u || dtcm_sum != 14176u)
        finish(0xE0000003u);

    /* Byte and halfword accesses in the DTCM keep their neighbours */
    for (uint32_t i = 0; i < 16; i++)
        byte_buffer[i] = (uint8_t)(i ^ 0xA5u);
    if (*(volatile uint32_t *)byte_buffer != 0xA6A7A4A5u)
        finish(0xE0000004u);
    *(volatile uint16_t *)(byte_buffer + 4) = 0xBEEFu;
    if (*(volatile uint32_t *)(byte_buffer + 4) != 0xA2A3BEEFu)
        finish(0xE0000005u);
    if (byte_buffer[5] != 0xBEu || byte_buffer[7] != 0xA2u)
        finish(0xE0000006u);

    /* Code the core has just written is what it fetches next: no cache, no fence.i needed */
    if (tcm_value() != 1u)
        finish(0xE0000007u);
    ((volatile uint32_t *)(uintptr_t)tcm_value)[0] = 0x00200513u;   /* li a0, 2 */
    if (tcm_value() != 2u)
        finish(0xE0000008u);
    finish(0x5Au);
    return 0;
}
