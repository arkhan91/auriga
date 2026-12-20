// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* matmul: 12x12 integer matrix multiply. Exercises the M-extension multiplier and nested
 * loops with address arithmetic.
 */
#include "bench.h"

#define N 12
#define EXPECTED 0x4d213303u

static int32_t a[N][N], b[N][N], c[N][N];

BENCH_KERNEL static uint32_t kernel(void)
{
    uint32_t seed = 5;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            a[i][j] = (int32_t)(bench_rand(&seed) & 0xFF) - 128;
            b[i][j] = (int32_t)(bench_rand(&seed) & 0xFF) - 128;
        }
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int32_t acc = 0;
            for (int k = 0; k < N; k++) {
                acc += a[i][k] * b[k][j];
            }
            c[i][j] = acc;
        }
    }

    uint32_t sum = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            sum = bench_mix(sum, (uint32_t)c[i][j]);
        }
    }
    return sum;
}

int main(void)
{
    bench_run(kernel, EXPECTED);
    return 0;
}
