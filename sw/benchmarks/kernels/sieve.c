// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* sieve: sieve of Eratosthenes below 2000 (303 primes). Byte stores with a stride and
 * a counting loop.
 */
#include "bench.h"

#define LIMIT 2000
#define EXPECTED 0x2f043a3au

static uint8_t composite[LIMIT];

BENCH_KERNEL static uint32_t kernel(void)
{
    for (int i = 0; i < LIMIT; i++) {
        composite[i] = 0;
    }

    for (int p = 2; p * p < LIMIT; p++) {
        if (!composite[p]) {
            for (int m = p * p; m < LIMIT; m += p) {
                composite[m] = 1;
            }
        }
    }

    uint32_t count = 0, sum = 0;
    for (int i = 2; i < LIMIT; i++) {
        if (!composite[i]) {
            count++;
            sum += (uint32_t)i;
        }
    }
    return (count << 24) ^ sum; /* 303 primes */
}

int main(void)
{
    bench_run(kernel, EXPECTED);
    return 0;
}
