// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* Worked example for emulator/README.md: add 1..10 and publish the result.
 * The loop keeps the running sum in memory (volatile), so every iteration shows
 * up as a load and a store in the retirement trace and in the waveform.
 */
#include <stdint.h>

#define RESULT ((volatile uint32_t *)0x00001000)

int main(void)
{
    volatile uint32_t sum = 0;

    for (uint32_t i = 1; i <= 10; i++) {
        sum += i;
    }

    *RESULT = sum; /* 55 = 0x37 */

    for (;;) {
        __asm__ volatile ("nop");
    }
}
