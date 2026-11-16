#include <stdint.h>

#define MMIO32(address) (*(volatile uint32_t *)(uintptr_t)(address))

int main(void)
{
    const uint32_t ram_source = 0x00001000;
    const uint32_t tcm_destination = 0x00002000;

    MMIO32(ram_source) = 0x0000005a;
    MMIO32(0x40000004) = 0;
    MMIO32(0x40000000) = 0x0000005a;

    MMIO32(0x40001004) = 64;
    MMIO32(0x40001008) = 1;

    MMIO32(0x40002010) = 0;
    MMIO32(0x4000200c) = 1;
    MMIO32(0x40002000) = 0xa5;

    MMIO32(0x40003014) = 0;
    MMIO32(0x40003010) = 1;
    MMIO32(0x40003004) = 0x3c;
    MMIO32(0x40003000) = 1;

    MMIO32(0x40004000) = ram_source;
    MMIO32(0x40004004) = tcm_destination;
    MMIO32(0x40004008) = 4;
    MMIO32(0x4000400c) = 3;

    for (;;) {
        __asm__ volatile ("nop");
    }
}
