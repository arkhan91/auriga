#include <stdint.h>

#define SMOKE_PASS 0x5a

int main(void)
{
    *(volatile uint32_t *)0x00000004 = SMOKE_PASS;

    for (;;) {
        __asm__ volatile ("nop");
    }
}
