// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* memcpy: word copy and byte copy of a 512-byte block. Load/store throughput and the
 * cost of byte accesses (sub-word loads and stores).
 */
#include "bench.h"

#define BYTES 512
#define EXPECTED 0x94c3d148u

static uint32_t src[BYTES / 4], dst[BYTES / 4];

BENCH_KERNEL static void copy_words(uint32_t *d, const uint32_t *s, int n)
{
    for (int i = 0; i < n; i++) {
        d[i] = s[i];
    }
}

BENCH_KERNEL static void copy_bytes(uint8_t *d, const uint8_t *s, int n)
{
    for (int i = 0; i < n; i++) {
        d[i] = s[i];
    }
}

BENCH_KERNEL static uint32_t kernel(void)
{
    uint32_t seed = 7;
    for (int i = 0; i < BYTES / 4; i++) {
        src[i] = bench_rand(&seed);
    }

    uint32_t sum = 0;
    for (int rep = 0; rep < 4; rep++) {
        copy_words(dst, src, BYTES / 4);
        sum = bench_mix(sum, dst[rep]);
        copy_bytes((uint8_t *)dst, (const uint8_t *)src + 0, BYTES);
        sum = bench_mix(sum, dst[BYTES / 4 - 1 - rep]);
        src[rep] += sum;
    }
    return sum;
}

int main(void)
{
    bench_run(kernel, EXPECTED);
    return 0;
}
