// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* qsort: recursive quicksort of 128 words. Unpredictable branches, recursion, stack use. */
#include "bench.h"

#define N 128
#define EXPECTED 0xfa2650a6u

static uint32_t data[N];

BENCH_KERNEL static void quicksort(uint32_t *v, int lo, int hi)
{
    while (lo < hi) {
        uint32_t pivot = v[(lo + hi) / 2];
        int i = lo, j = hi;
        while (i <= j) {
            while (v[i] < pivot) i++;
            while (v[j] > pivot) j--;
            if (i <= j) {
                uint32_t t = v[i];
                v[i] = v[j];
                v[j] = t;
                i++;
                j--;
            }
        }
        /* recurse into the smaller part, loop on the larger one */
        if (j - lo < hi - i) {
            quicksort(v, lo, j);
            lo = i;
        } else {
            quicksort(v, i, hi);
            hi = j;
        }
    }
}

BENCH_KERNEL static uint32_t kernel(void)
{
    uint32_t seed = 11;
    for (int i = 0; i < N; i++) {
        data[i] = bench_rand(&seed);
    }

    quicksort(data, 0, N - 1);

    uint32_t sum = 0;
    for (int i = 0; i < N; i++) {
        if (i > 0 && data[i - 1] > data[i]) {
            return 0xDEADu; /* not sorted */
        }
        sum = bench_mix(sum, data[i]);
    }
    return sum;
}

int main(void)
{
    bench_run(kernel, EXPECTED);
    return 0;
}
