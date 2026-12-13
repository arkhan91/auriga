# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# Load-use hazards. A load is followed by an instruction that consumes its result at
# every distance and through every kind of operand: ALU operand, store data, load
# address, and branch comparison. The core must stall for exactly the load and forward
# the loaded data, never the address, and must not lock up while doing so.
#
# Registers x3 (TESTNUM) and x7 are reserved by TEST_CASE.

#include "riscv_test.h"
#include "test_macros.h"

RVTEST_RV32U
RVTEST_CODE_BEGIN

  # distance 1, 2, 3, 4 into an ALU operand
  TEST_CASE( 2, x14, 0x1235, la x1, tdat; lw x8, 0(x1); addi x14, x8, 1 )
  TEST_CASE( 3, x14, 0x1235, la x1, tdat; lw x8, 0(x1); nop; addi x14, x8, 1 )
  TEST_CASE( 4, x14, 0x1235, la x1, tdat; lw x8, 0(x1); nop; nop; addi x14, x8, 1 )
  TEST_CASE( 5, x14, 0x1235, la x1, tdat; lw x8, 0(x1); nop; nop; nop; addi x14, x8, 1 )

  # both operands from loads
  TEST_CASE( 6, x14, 0x1234 + 0x4321, \
    la x1, tdat; lw x8, 0(x1); lw x9, 4(x1); add x14, x8, x9 )

  # load into store data, then read back
  TEST_CASE( 7, x14, 0x1234, \
    la x1, tdat; la x10, scratch; lw x8, 0(x1); sw x8, 0(x10); lw x14, 0(x10) )

  # load into the address of the next load (pointer chasing)
  TEST_CASE( 8, x14, 0x1234, la x1, ptr; lw x8, 0(x1); lw x14, 0(x8) )

  # load into a branch comparison, taken and not taken
  TEST_CASE( 9, x14, 1, \
    la x1, tdat; li x14, 0; lw x8, 0(x1); li x9, 0x1234; \
    bne x8, x9, 1f; li x14, 1; 1: nop )
  TEST_CASE( 10, x14, 1, \
    la x1, tdat; li x14, 0; lw x8, 0(x1); \
    beq x8, x8, 1f; li x14, 99; 1: li x14, 1 )

  # a load whose destination is x0 never creates a hazard
  TEST_CASE( 11, x14, 5, la x1, tdat; lw x0, 0(x1); addi x14, x0, 5 )

  # a chain of dependent loads and adds
  TEST_CASE( 12, x14, 0x1234 + 0x4321 + 1, \
    la x1, tdat; lw x8, 0(x1); lw x9, 4(x1); add x10, x8, x9; addi x14, x10, 1 )

  # load immediately followed by a dependent load-use pair
  TEST_CASE( 13, x14, 0x1235 + 0x1235, \
    la x1, tdat; lw x8, 0(x1); addi x9, x8, 1; add x14, x9, x9 )

  TEST_PASSFAIL

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

tdat:
  .word 0x1234, 0x4321
ptr:
  .word tdat
scratch:
  .word 0

RVTEST_DATA_END
