// SoC smoke firmware: one operation on every device. The testbench watches the
// results: RAM and TCM words, the GPIO outputs and the interrupt requests.
//
// Addresses come from the generated register header (see
// hw/auriga/data/auriga_soc.json and sw/include/auriga_soc_regs.h).
#include <stdint.h>

#include "auriga_soc_regs.h"

#define MMIO32(address) (*(volatile uint32_t *)(uintptr_t)(address))

int main(void)
{
    const uint32_t ram_source = AURIGA_MAIN_RAM_BASE_ADDR;
    const uint32_t tcm_destination = AURIGA_TCM_BASE_ADDR;

    MMIO32(ram_source) = 0x0000005a;
    MMIO32(AURIGA_GPIO_ALT_FUNC_ADDR) = 0;     /* GPIO outputs, not JTAG/UART */
    MMIO32(AURIGA_GPIO_OUT_ADDR) = 0x0000005a;

    MMIO32(AURIGA_TIMER_COMPARE_ADDR) = 64;
    MMIO32(AURIGA_TIMER_CONTROL_ADDR) = 1;

    MMIO32(AURIGA_UART_BAUD_ADDR) = 0;
    MMIO32(AURIGA_UART_CONTROL_ADDR) = 1;      /* TX interrupt enable */
    MMIO32(AURIGA_UART_TX_ADDR) = 0xa5;

    MMIO32(AURIGA_SPI_BAUD_ADDR) = 0;
    MMIO32(AURIGA_SPI_CONTROL_ADDR) = 1;       /* interrupt enable */
    MMIO32(AURIGA_SPI_TX_ADDR) = 0x3c;
    MMIO32(AURIGA_SPI_CMD_ADDR) = 1;           /* start */

    MMIO32(AURIGA_DMA_CTRL_SRC_ADDR) = ram_source;
    MMIO32(AURIGA_DMA_CTRL_DST_ADDR) = tcm_destination;
    MMIO32(AURIGA_DMA_CTRL_LENGTH_ADDR) = 4;
    MMIO32(AURIGA_DMA_CTRL_CTRL_ADDR) = 3;     /* start, interrupt enable */

    for (;;) {
        __asm__ volatile ("nop");
    }
}
