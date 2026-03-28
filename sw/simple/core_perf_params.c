// core_perf_params.c
// Extended RISC-V core performance workload for parameterized benchmarking.

#include <stdint.h>

#define ITERATIONS 200000
#define MEM_SIZE 128

volatile uint32_t perf_result = 0;
volatile uint32_t perf_params[4];

void run_arithmetic(uint32_t *acc) {
    for (uint32_t i = 1; i <= 1000; ++i) {
        *acc += i;
        *acc -= (i >> 1);
        *acc *= 3;
        *acc /= (i % 17 + 1);
        *acc ^= 0x55AA55AA;
        *acc |= 0x0F0F0F0F;
        *acc &= 0xFFFFFFFF;
    }
}

void run_branching(uint32_t *acc) {
    for (uint32_t i = 0; i < 1000; ++i) {
        if ((i & 3) == 0) {
            *acc += 7;
        } else if ((i & 3) == 1) {
            *acc += 13;
        } else if ((i & 3) == 2) {
            *acc += 19;
        } else {
            *acc += 23;
        }
    }
}

void run_memory_stress(uint32_t *acc, volatile uint32_t buf[MEM_SIZE]) {
    for (uint32_t i = 0; i < MEM_SIZE; ++i) {
        buf[i] = i * 31 + *acc;
    }
    for (uint32_t i = 0; i < MEM_SIZE; ++i) {
        *acc += buf[(i * 7) % MEM_SIZE];
    }
}

int main(void) {
    volatile uint32_t core_score = 0;
    static volatile uint32_t memory_buf[MEM_SIZE];

    // Parameter bank for reporting from debugger or post-mortem
    perf_params[0] = 0xDEADBEEF;
    perf_params[1] = 0xCAFEBABE;

    for (uint32_t i = 0; i < ITERATIONS; ++i) {
        run_arithmetic((uint32_t *)&core_score);
        run_branching((uint32_t *)&core_score);
        run_memory_stress((uint32_t *)&core_score, memory_buf);
    }

    perf_result = core_score;
    perf_params[2] = core_score;
    perf_params[3] = ITERATIONS;

    while (1) {
        asm volatile("nop");
    }
    return 0;
}
