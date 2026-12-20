// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* fib: recursive Fibonacci(18). Pure call/return and branch behaviour, tiny data set. */
#include "bench.h"

#define EXPECTED 0x00000a18u

BENCH_KERNEL static uint32_t fib(uint32_t n)
{
    return n < 2 ? n : fib(n - 1) + fib(n - 2);
}

BENCH_KERNEL static uint32_t kernel(void)
{
    return fib(18); /* 2584 */
}

int main(void)
{
    bench_run(kernel, EXPECTED);
    return 0;
}
