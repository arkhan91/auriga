// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* muldiv: multiply, high-multiply, divide and remainder on pseudo-random operands.
 * Measures the latency of the M-extension unit (single-cycle or serial, depending on
 * the core profile) and its interaction with the pipeline.
 */
#include "bench.h"

#define ITERATIONS 128
#define EXPECTED 0xfe9770dcu

BENCH_KERNEL static uint32_t kernel(void)
{
    uint32_t seed = 29;
    uint32_t sum = 0;

    for (int i = 0; i < ITERATIONS; i++) {
        uint32_t x = bench_rand(&seed) | 1u;
        uint32_t y = (bench_rand(&seed) & 0xFFFFu) + 1u;
        int32_t sx = (int32_t)x;
        int32_t sy = (int32_t)y - 0x8000;
        if (sy == 0) {
            sy = 1;
        }

        sum = bench_mix(sum, x * y);                                  /* mul */
        sum = bench_mix(sum, (uint32_t)(((uint64_t)x * y) >> 32));    /* mulhu */
        sum = bench_mix(sum, (uint32_t)(((int64_t)sx * sy) >> 32));   /* mulh */
        sum = bench_mix(sum, x / y);                                  /* divu */
        sum = bench_mix(sum, x % y);                                  /* remu */
        sum = bench_mix(sum, (uint32_t)(sx / sy));                    /* div */
        sum = bench_mix(sum, (uint32_t)(sx % sy));                    /* rem */
    }
    return sum;
}

int main(void)
{
    bench_run(kernel, EXPECTED);
    return 0;
}
