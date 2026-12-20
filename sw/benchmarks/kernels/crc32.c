// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* crc32: bit-serial CRC-32 (reflected, polynomial 0xEDB88320) over 256 bytes. Shifts, xor
 * and a short data-dependent branch per bit; no multiplier and almost no memory traffic.
 */
#include "bench.h"

#define BYTES 256
#define EXPECTED 0x02ab2334u

static uint8_t buf[BYTES];

BENCH_KERNEL static uint32_t crc32(const uint8_t *p, int n)
{
    uint32_t crc = 0xFFFFFFFFu;
    for (int i = 0; i < n; i++) {
        crc ^= p[i];
        for (int bit = 0; bit < 8; bit++) {
            if (crc & 1u) {
                crc = (crc >> 1) ^ 0xEDB88320u;
            } else {
                crc >>= 1;
            }
        }
    }
    return ~crc;
}

BENCH_KERNEL static uint32_t kernel(void)
{
    uint32_t seed = 17;
    for (int i = 0; i < BYTES; i++) {
        buf[i] = (uint8_t)bench_rand(&seed);
    }
    return crc32(buf, BYTES);
}

int main(void)
{
    bench_run(kernel, EXPECTED);
    return 0;
}
