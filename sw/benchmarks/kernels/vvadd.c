// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* vvadd: c[i] = a[i] + b[i]. Streaming loads and stores, almost no control flow. */
#include "bench.h"

#define N 128
#define EXPECTED 0x613c6043u

static uint32_t a[N], b[N], c[N];

BENCH_KERNEL static uint32_t kernel(void)
{
    uint32_t seed = 1;
    for (int i = 0; i < N; i++) {
        a[i] = bench_rand(&seed);
        b[i] = bench_rand(&seed);
    }

    for (int rep = 0; rep < 8; rep++) {
        for (int i = 0; i < N; i++) {
            c[i] = a[i] + b[i];
        }
        a[0] += c[N - 1]; /* chain the repetitions so they cannot be merged */
    }

    uint32_t sum = 0;
    for (int i = 0; i < N; i++) {
        sum = bench_mix(sum, c[i]);
    }
    return sum;
}

int main(void)
{
    bench_run(kernel, EXPECTED);
    return 0;
}
