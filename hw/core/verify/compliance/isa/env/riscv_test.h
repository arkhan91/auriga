// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Bare-metal environment for the riscv-tests rv32ui/rv32um suites on the Auriga
// core. It replaces the upstream "p" environment, which bootstraps through CSRs
// and ecall; the Auriga core implements only machine mode and a CSR subset, so
// tests start straight at `_start` with no mtvec or privilege setup.
//
// Completion protocol (matches tb_core_isa.sv):
//   store 1                  to `tohost` -> every test case passed
//   store (testnum << 1) | 1 to `tohost` -> test case `testnum` failed
#ifndef AURIGA_ISA_RISCV_TEST_H
#define AURIGA_ISA_RISCV_TEST_H

#define RVTEST_RV32U .macro init; .endm
#define RVTEST_RV64U RVTEST_RV32U
#define TESTNUM gp

#define RVTEST_CODE_BEGIN \
        .section .text.init; \
        .align 2; \
        .globl _start; \
_start: \
        li TESTNUM, 0; \
        init;

#define RVTEST_CODE_END \
        j .;

#define RVTEST_PASS \
        fence; \
        li TESTNUM, 1; \
        la t0, tohost; \
        sw TESTNUM, 0(t0); \
1:      j 1b;

#define RVTEST_FAIL \
        fence; \
1:      beqz TESTNUM, 1b; \
        sll TESTNUM, TESTNUM, 1; \
        or TESTNUM, TESTNUM, 1; \
        la t0, tohost; \
        sw TESTNUM, 0(t0); \
2:      j 2b;

#define EXTRA_DATA

#define RVTEST_DATA_BEGIN \
        EXTRA_DATA \
        .pushsection .tohost,"aw",@progbits; \
        .align 6; .global tohost; tohost: .word 0; .word 0; \
        .align 6; .global fromhost; fromhost: .word 0; .word 0; \
        .popsection; \
        .align 4; .global begin_signature; begin_signature:

#define RVTEST_DATA_END \
        .align 4; .global end_signature; end_signature:

#endif
