// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/* Program for the core-local ITCM, loaded by the debugger (tb_auriga_soc_tcm_debug.sv).
 * It runs from the ITCM base: it stores a word in the DTCM, drives the GPIO outputs and
 * loops. Built by `make -C sw/simple tcm_prog.mem` (linked at 0x10000000, no start-up code,
 * no stack: it only uses registers).
 */
#include <stdint.h>

#include "auriga_soc_regs.h"

#define MMIO32(address) (*(volatile uint32_t *)(uintptr_t)(address))

void _start(void)
{
    MMIO32(AURIGA_DTCM_BASE_ADDR) = 0xCAFE1234u;
    MMIO32(AURIGA_GPIO_ALT_FUNC_ADDR) = 0;
    MMIO32(AURIGA_GPIO_OUT_ADDR) = 0x77u;
    for (;;)
        __asm__ volatile ("nop");
}
