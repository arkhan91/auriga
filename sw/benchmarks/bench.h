// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* Common support for the self-checking benchmark kernels.
 *
 * A kernel is a function returning a 32-bit checksum. bench_run() measures it with the
 * machine cycle and instruction counters and reports through the result block at the
 * start of data memory (DMEM_BASE, set by the Makefile):
 *
 *     DMEM_BASE + 0   status   0x5A = checksum matched, anything else = mismatch
 *     DMEM_BASE + 4   cycles   mcycle delta
 *     DMEM_BASE + 8   instret  minstret delta
 *     DMEM_BASE + 12  value    checksum the kernel returned
 *
 * The emulator started with +bench prints BENCH_PASS / BENCH_FAIL when the status is
 * written. With -DBENCH_HOST the same source runs natively and prints the checksum,
 * which is how the expected values were produced and cross-checked.
 */
#ifndef BENCH_H
#define BENCH_H

#include <stdint.h>

#define BENCH_PASS_CODE 0x5Au
#define BENCH_FAIL_CODE 0xBADu

#define BENCH_KERNEL __attribute__((noinline))

#ifdef BENCH_HOST
#include <stdio.h>
#include <stdlib.h>

static inline void bench_run(uint32_t (*kernel)(void), uint32_t expected)
{
    uint32_t value = kernel();
    printf("checksum 0x%08x %s\n", value, value == expected ? "OK" : "MISMATCH (update EXPECTED)");
    exit(value == expected ? 0 : 1);
}

#else

#ifndef DMEM_BASE
#define DMEM_BASE 0x00001000u
#endif

static inline uint32_t bench_cycles(void)
{
    uint32_t v;
    __asm__ volatile ("csrr %0, mcycle" : "=r" (v));
    return v;
}

static inline uint32_t bench_instret(void)
{
    uint32_t v;
    __asm__ volatile ("csrr %0, minstret" : "=r" (v));
    return v;
}

static inline void bench_run(uint32_t (*kernel)(void), uint32_t expected)
{
    volatile uint32_t *mailbox = (volatile uint32_t *)DMEM_BASE;

    uint32_t c0 = bench_cycles();
    uint32_t i0 = bench_instret();
    uint32_t value = kernel();
    uint32_t c1 = bench_cycles();
    uint32_t i1 = bench_instret();

    mailbox[1] = c1 - c0;
    mailbox[2] = i1 - i0;
    mailbox[3] = value;
    mailbox[0] = (value == expected) ? BENCH_PASS_CODE : BENCH_FAIL_CODE;

    for (;;) {
        __asm__ volatile ("nop");
    }
}

#endif

/* Linear congruential generator used by the kernels to build their inputs. */
static inline uint32_t bench_rand(uint32_t *state)
{
    *state = *state * 1664525u + 1013904223u;
    return *state >> 8;
}

/* Fold a value into a running checksum. */
static inline uint32_t bench_mix(uint32_t sum, uint32_t v)
{
    return (sum << 5) + (sum >> 27) + v;
}

#endif
