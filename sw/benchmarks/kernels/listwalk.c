// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* listwalk: pointer chasing through a shuffled 256-node ring. Every load feeds the next
 * address, so the load-use latency and the data-port round trip dominate.
 */
#include "bench.h"

#define NODES 256
#define STEPS 2048
#define EXPECTED 0xdd2a29f0u

struct node {
    struct node *next;
    uint32_t payload;
};

static struct node nodes[NODES];
static uint16_t order[NODES];

BENCH_KERNEL static uint32_t kernel(void)
{
    uint32_t seed = 23;

    /* Fisher-Yates shuffle of the visiting order, then link the nodes in that order */
    for (int i = 0; i < NODES; i++) {
        order[i] = (uint16_t)i;
    }
    for (int i = NODES - 1; i > 0; i--) {
        int j = (int)(bench_rand(&seed) % (uint32_t)(i + 1));
        uint16_t t = order[i];
        order[i] = order[j];
        order[j] = t;
    }
    for (int i = 0; i < NODES; i++) {
        struct node *n = &nodes[order[i]];
        n->next = &nodes[order[(i + 1) % NODES]];
        n->payload = bench_rand(&seed);
    }

    struct node *p = &nodes[order[0]];
    uint32_t sum = 0;
    for (int s = 0; s < STEPS; s++) {
        sum += p->payload;
        p = p->next;
    }
    return sum;
}

int main(void)
{
    bench_run(kernel, EXPECTED);
    return 0;
}
