// SoC interrupt firmware. Exercises the whole interrupt path on the real SoC:
//
//   DMA done        -> interrupt controller (source 4) -> core machine external
//   timer compare   -> core machine timer
//   syscon SW_IRQ   -> core machine software
//
// plus the interrupt controller's threshold, the syscon identity and scratch
// registers, and the reset cause. It reports through the GPIO outputs: 0xC0DE
// means every step passed; 0xDEAD0000 | step identifies the first that failed.
//
// Handlers use the standard GCC machine-interrupt attribute. Addresses and
// interrupt numbers come from the generated header sw/include/auriga_soc_regs.h.
#include <stdint.h>

#include "auriga_soc_regs.h"

#define MMIO32(address) (*(volatile uint32_t *)(uintptr_t)(address))

#define MIE_MSIE (1u << 3)
#define MIE_MTIE (1u << 7)
#define MIE_MEIE (1u << 11)
#define MSTATUS_MIE (1u << 3)

#define PASS_CODE 0x0000C0DEu
#define FAIL_CODE 0xDEAD0000u

static volatile uint32_t dma_interrupts;
static volatile uint32_t timer_interrupts;
static volatile uint32_t software_interrupts;
static volatile uint32_t empty_claims;
static volatile uint32_t last_claim;
static volatile uint32_t unexpected_cause;

void __attribute__((interrupt("machine"))) trap_handler(void)
{
    uint32_t cause;
    __asm__ volatile ("csrr %0, mcause" : "=r"(cause));

    if (!(cause & 0x80000000u)) {
        unexpected_cause = cause | 0x100u;      /* an exception: not expected here */
        for (;;)
            ;
    }

    switch (cause & 31u) {
    case 11u: {                                 /* external, via the controller */
        uint32_t id = MMIO32(AURIGA_IRQ_CTRL_CLAIM_ADDR);
        last_claim = id;
        if (id == AURIGA_IRQ_DMA) {
            MMIO32(AURIGA_DMA_CTRL_STATUS_ADDR) = 2u;   /* clear done */
            dma_interrupts++;
        } else if (id == 0u) {
            empty_claims++;
        }
        if (id != 0u)
            MMIO32(AURIGA_IRQ_CTRL_CLAIM_ADDR) = id;    /* complete */
        break;
    }
    case 7u:                                    /* machine timer */
        MMIO32(AURIGA_TIMER_CONTROL_ADDR) = 0u;
        timer_interrupts++;
        break;
    case 3u:                                    /* machine software */
        MMIO32(AURIGA_SYSCON_SW_IRQ_ADDR) = 0u;
        software_interrupts++;
        break;
    default:
        unexpected_cause = cause;
        break;
    }
}

static void finish(uint32_t code)
{
    MMIO32(AURIGA_GPIO_OUT_ADDR) = code;
    for (;;)
        ;
}

static void check(int condition, uint32_t step)
{
    if (!condition)
        finish(FAIL_CODE | step);
}

static void start_dma_word(uint32_t source, uint32_t destination)
{
    MMIO32(AURIGA_DMA_CTRL_SRC_ADDR) = source;
    MMIO32(AURIGA_DMA_CTRL_DST_ADDR) = destination;
    MMIO32(AURIGA_DMA_CTRL_LENGTH_ADDR) = 4u;
    MMIO32(AURIGA_DMA_CTRL_CTRL_ADDR) = 3u;     /* start, interrupt enable */
}

int main(void)
{
    const uint32_t ram_word = AURIGA_MAIN_RAM_BASE_ADDR + 0x400u;
    const uint32_t tcm_word = AURIGA_TCM_BASE_ADDR;

    MMIO32(AURIGA_GPIO_ALT_FUNC_ADDR) = 0u;     /* GPIO outputs */

    /* Identity and scratch */
    check(MMIO32(AURIGA_SYSCON_SOC_ID_ADDR) == 0x41555247u, 1u);
    check((MMIO32(AURIGA_SYSCON_SOC_CONFIG_ADDR) & 0xFFu) == AURIGA_NUM_IRQ_SOURCES, 2u);
    MMIO32(AURIGA_SYSCON_SCRATCH0_ADDR) = 0x12345678u;
    check(MMIO32(AURIGA_SYSCON_SCRATCH0_ADDR) == 0x12345678u, 3u);
    check((MMIO32(AURIGA_SYSCON_RESET_CAUSE_ADDR) & 1u) != 0u, 4u);  /* power-on */

    /* Interrupt controller and core setup */
    __asm__ volatile ("csrw mtvec, %0" : : "r"((uintptr_t)trap_handler));
    MMIO32(AURIGA_IRQ_CTRL_ENABLE_ADDR) = 1u << (AURIGA_IRQ_DMA - 1u);
    __asm__ volatile ("csrs mie, %0" : : "r"(MIE_MEIE | MIE_MTIE | MIE_MSIE));
    __asm__ volatile ("csrs mstatus, %0" : : "r"(MSTATUS_MIE));

    /* DMA interrupt through the controller */
    MMIO32(ram_word) = 0xCAFEF00Du;
    start_dma_word(ram_word, tcm_word);
    while (dma_interrupts == 0u && unexpected_cause == 0u)
        ;
    check(unexpected_cause == 0u, 5u);
    check(last_claim == AURIGA_IRQ_DMA, 6u);
    check(MMIO32(tcm_word) == 0xCAFEF00Du, 7u);

    /* Threshold masks the source; lowering it releases the interrupt */
    MMIO32(AURIGA_IRQ_CTRL_THRESHOLD_ADDR) = 1u;        /* priority is 1: masked */
    MMIO32(ram_word) = 0x0BADCAFEu;
    start_dma_word(ram_word, tcm_word + 4u);
    while ((MMIO32(AURIGA_DMA_CTRL_STATUS_ADDR) & 2u) == 0u)
        ;                                               /* done, but no interrupt */
    for (volatile uint32_t spin = 0u; spin < 40u; spin++)
        ;
    check(dma_interrupts == 1u, 8u);
    check((MMIO32(AURIGA_IRQ_CTRL_PENDING_ADDR) & (1u << (AURIGA_IRQ_DMA - 1u))) != 0u, 9u);
    MMIO32(AURIGA_IRQ_CTRL_THRESHOLD_ADDR) = 0u;
    while (dma_interrupts == 1u && unexpected_cause == 0u)
        ;
    check(unexpected_cause == 0u, 10u);
    check(MMIO32(tcm_word + 4u) == 0x0BADCAFEu, 11u);

    /* Machine timer interrupt */
    MMIO32(AURIGA_TIMER_COMPARE_ADDR) = 200u;
    MMIO32(AURIGA_TIMER_CONTROL_ADDR) = 1u;
    while (timer_interrupts == 0u && unexpected_cause == 0u)
        ;
    check(unexpected_cause == 0u, 12u);

    /* Machine software interrupt from the system controller */
    MMIO32(AURIGA_SYSCON_SW_IRQ_ADDR) = 1u;
    while (software_interrupts == 0u && unexpected_cause == 0u)
        ;
    check(unexpected_cause == 0u, 13u);
    check(MMIO32(AURIGA_SYSCON_SW_IRQ_ADDR) == 0u, 14u);

    check(dma_interrupts == 2u && timer_interrupts == 1u && software_interrupts == 1u, 15u);
    check(MMIO32(AURIGA_SYSCON_SCRATCH0_ADDR) == 0x12345678u, 16u);

    finish(PASS_CODE);
    return 0;
}
