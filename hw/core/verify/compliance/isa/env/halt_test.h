// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Halt tests for configurations without Zicsr (the smallest profile). That
// configuration has no trap CSRs and no MRET, so an exception stops the core in the
// debug halt state at the faulting instruction. The test checks that
//   * instructions older than the fault complete (the marker store reaches memory),
//   * the faulting instruction and everything after it never takes effect (the store
//     that would signal "pass" is never executed),
//   * the core halts with pc at the faulting instruction (label `halt_pc`).
// tb_core_isa.sv runs it with +haltpc=<address of halt_pc>.
#ifndef AURIGA_ISA_HALT_TEST_H
#define AURIGA_ISA_HALT_TEST_H

#include "riscv_test.h"

#define HALT_TEST(insn) \
RVTEST_RV32U; \
RVTEST_CODE_BEGIN \
        la   t0, tohost; \
        li   t1, 0x600D600D; \
        sw   t1, 64(t0); \
        li   t1, 5; \
        .globl halt_pc; \
halt_pc: \
        insn; \
        li   t1, 1; \
        sw   t1, 0(t0); \
RVTEST_CODE_END; \
        .data; \
RVTEST_DATA_BEGIN \
RVTEST_DATA_END

#endif
