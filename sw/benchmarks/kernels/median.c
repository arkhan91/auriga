// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* median: 3-point median filter over a signal. Data-dependent branches and short loads. */
#include "bench.h"

#define N 200
#define EXPECTED 0x0232a575u

static uint32_t in[N], out[N];

BENCH_KERNEL static uint32_t kernel(void)
{
    uint32_t seed = 3;
    for (int i = 0; i < N; i++) {
        in[i] = bench_rand(&seed) & 0xFFFF;
    }

    for (int rep = 0; rep < 4; rep++) {
        out[0] = in[0];
        out[N - 1] = in[N - 1];
        for (int i = 1; i < N - 1; i++) {
            uint32_t a = in[i - 1], b = in[i], c = in[i + 1];
            uint32_t m;
            if (a > b) {
                if (b > c)      m = b;
                else if (a > c) m = c;
                else            m = a;
            } else {
                if (a > c)      m = a;
                else if (b > c) m = c;
                else            m = b;
            }
            out[i] = m;
        }
        in[rep] ^= out[N / 2];
    }

    uint32_t sum = 0;
    for (int i = 0; i < N; i++) {
        sum = bench_mix(sum, out[i]);
    }
    return sum;
}

int main(void)
{
    bench_run(kernel, EXPECTED);
    return 0;
}
