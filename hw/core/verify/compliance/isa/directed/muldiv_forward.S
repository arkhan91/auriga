# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# M-extension operand forwarding and result use. The multiply/divide unit takes its
# operands from the forwarded register values and delivers its result late, while the
# pipeline is frozen, so every producer/consumer relationship around it is checked.
#
# Registers x3 (TESTNUM) and x7 are reserved by TEST_CASE.

#include "riscv_test.h"
#include "test_macros.h"

RVTEST_RV32U
RVTEST_CODE_BEGIN

  # operands produced by the immediately preceding instructions
  TEST_CASE( 2, x14, 42, li x8, 7; li x9, 6; mul x14, x8, x9 )
  TEST_CASE( 3, x14, 42, li x8, 7; li x9, 6; nop; mul x14, x8, x9 )
  TEST_CASE( 4, x14, 42, li x8, 7; li x9, 6; nop; nop; mul x14, x8, x9 )

  # result consumed by the very next instruction
  TEST_CASE( 5, x14, 43, li x8, 7; li x9, 6; mul x10, x8, x9; addi x14, x10, 1 )
  TEST_CASE( 6, x14, 84, li x8, 7; li x9, 6; mul x10, x8, x9; add x14, x10, x10 )
  TEST_CASE( 7, x14, 43, li x8, 7; li x9, 6; mul x10, x8, x9; nop; addi x14, x10, 1 )

  # division and remainder, and their use
  TEST_CASE( 8, x14, 7, li x8, 42; li x9, 6; div x14, x8, x9 )
  TEST_CASE( 9, x14, 3, li x8, 45; li x9, 7; rem x10, x8, x9; addi x14, x10, 0 )

  # dependent chain: multiply, divide the product, multiply again
  TEST_CASE( 10, x14, 7, li x8, 7; li x9, 6; mul x10, x8, x9; div x14, x10, x9 )
  TEST_CASE( 11, x14, 84, li x8, 7; li x9, 6; mul x10, x8, x9; li x11, 2; mul x14, x10, x11 )

  # signed/unsigned high multiplies
  TEST_CASE( 12, x14, 0xffffffff, li x8, -1; li x9, 1; mulh x14, x8, x9 )
  TEST_CASE( 13, x14, 0xffffffff, li x8, -1; li x9, 1; mulhsu x14, x8, x9 )
  TEST_CASE( 14, x14, 0, li x8, -1; li x9, 1; mulhu x14, x8, x9 )

  # special cases defined by the M extension
  TEST_CASE( 15, x14, 0xffffffff, li x8, 5; li x9, 0; div x14, x8, x9 )
  TEST_CASE( 16, x14, 5, li x8, 5; li x9, 0; rem x14, x8, x9 )
  TEST_CASE( 17, x14, 0x80000000, li x8, 0x80000000; li x9, -1; div x14, x8, x9 )
  TEST_CASE( 18, x14, 0, li x8, 0x80000000; li x9, -1; rem x14, x8, x9 )

  # a multiply between a load and its consumer
  TEST_CASE( 19, x14, 0x1234 + 6, \
    la x1, tdat; li x9, 6; lw x8, 0(x1); mul x10, x9, x9; add x14, x8, x9 )

  TEST_PASSFAIL

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

tdat:
  .word 0x1234

RVTEST_DATA_END
