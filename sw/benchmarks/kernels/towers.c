// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* towers: Towers of Hanoi with 10 discs on three explicit stacks. Deep recursion, calls
 * and returns (jal / jalr), many short loads and stores.
 */
#include "bench.h"

#define DISCS 10
#define EXPECTED 0xcbfb5584u

static uint32_t peg[3][DISCS + 1];
static uint32_t height[3];
static uint32_t moves;

BENCH_KERNEL static void move(int from, int to)
{
    uint32_t disc = peg[from][--height[from]];
    if (height[to] > 0 && peg[to][height[to] - 1] < disc) {
        moves = 0xFFFFFFFFu; /* illegal move */
    }
    peg[to][height[to]++] = disc;
    moves++;
}

BENCH_KERNEL static void hanoi(int n, int from, int to, int via)
{
    if (n == 0) {
        return;
    }
    hanoi(n - 1, from, via, to);
    move(from, to);
    hanoi(n - 1, via, to, from);
}

BENCH_KERNEL static uint32_t kernel(void)
{
    height[0] = DISCS;
    height[1] = 0;
    height[2] = 0;
    moves = 0;
    for (int i = 0; i < DISCS; i++) {
        peg[0][i] = DISCS - i;
    }

    hanoi(DISCS, 0, 2, 1);

    uint32_t sum = bench_mix(moves, height[2]);
    for (int i = 0; i < DISCS; i++) {
        sum = bench_mix(sum, peg[2][i]);
    }
    return sum;
}

int main(void)
{
    bench_run(kernel, EXPECTED);
    return 0;
}
