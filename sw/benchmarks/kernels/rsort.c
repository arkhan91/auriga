// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* rsort: LSD radix sort (8-bit digits, 4 passes) of 128 words. Byte extraction, histogram
 * updates (load-modify-store dependences) and scattered stores.
 */
#include "bench.h"

#define N 128
#define EXPECTED 0xf3fb4adfu

static uint32_t data[N], tmp[N];
static uint32_t count[256];

BENCH_KERNEL static uint32_t kernel(void)
{
    uint32_t seed = 13;
    for (int i = 0; i < N; i++) {
        data[i] = bench_rand(&seed) * 257u;
    }

    uint32_t *src = data, *dst = tmp;
    for (int shift = 0; shift < 32; shift += 8) {
        for (int k = 0; k < 256; k++) {
            count[k] = 0;
        }
        for (int i = 0; i < N; i++) {
            count[(src[i] >> shift) & 0xFF]++;
        }
        uint32_t pos = 0;
        for (int k = 0; k < 256; k++) {
            uint32_t c = count[k];
            count[k] = pos;
            pos += c;
        }
        for (int i = 0; i < N; i++) {
            dst[count[(src[i] >> shift) & 0xFF]++] = src[i];
        }
        uint32_t *t = src;
        src = dst;
        dst = t;
    }

    /* four passes: the sorted data is back in data[] */
    uint32_t sum = 0;
    for (int i = 0; i < N; i++) {
        if (i > 0 && src[i - 1] > src[i]) {
            return 0xDEADu;
        }
        sum = bench_mix(sum, src[i]);
    }
    return sum;
}

int main(void)
{
    bench_run(kernel, EXPECTED);
    return 0;
}
