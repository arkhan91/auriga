# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# Register x0 semantics, CSR operand selection, and the architectural identity of the
# implementation (misa).
#
# Registers x3 (TESTNUM) and x7 are reserved by TEST_CASE.

#include "riscv_test.h"
#include "test_macros.h"

RVTEST_RV32U
RVTEST_CODE_BEGIN

  # a write to x0 is discarded, and the discarded value is never forwarded
  TEST_CASE( 2, x14, 0, li x8, 5; addi x0, x8, 7; addi x14, x0, 0 )
  TEST_CASE( 3, x14, 5, li x8, 5; add x0, x8, x8; add x14, x0, x8 )
  TEST_CASE( 4, x14, 0, la x1, tdat; lw x0, 0(x1); add x14, x0, x0 )

  # CSRRW with a register operand: the rs1 value is written
  TEST_CASE( 5, x14, 0x1234, li x8, 0x1234; csrw mscratch, x8; csrr x14, mscratch )

  # CSRRW with the register produced by the previous instruction
  TEST_CASE( 6, x14, 0x55, li x8, 0x55; csrw mscratch, x8; li x9, 1; csrr x14, mscratch )

  # CSRRWI: the 5-bit literal is written
  TEST_CASE( 7, x14, 21, csrwi mscratch, 21; csrr x14, mscratch )

  # the old CSR value is returned by CSRRW
  TEST_CASE( 8, x14, 21, csrwi mscratch, 21; li x8, 9; csrrw x14, mscratch, x8 )

  # misa advertises RV32 with the I and M extensions and the X (Xauriga) bit
  TEST_CASE( 9, x14, 0x40801100, csrr x14, misa )

  TEST_PASSFAIL

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

tdat:
  .word 0xdeadbeef

RVTEST_DATA_END
