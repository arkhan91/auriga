# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# Zmmul (M_LEVEL = 1): MUL, MULH, MULHSU and MULHU execute; DIV, DIVU, REM and REMU
# are illegal instructions (mcause 2, destination untouched). Only x0..x15 are used,
# so the test assembles for rv32e.
#
# Registers: x3 (TESTNUM), x5..x7 are used by the macros. x13 mepc, x14 mcause and
# x15 trap count belong to the handler.

#include "riscv_test.h"
#include "test_macros.h"

  .macro NOT_DIVIDE n, word
  li   TESTNUM, \n
  la   a0, 1f
  li   a2, 0x55
  addi t1, t1, 1
1:
  .word \word                   # <op> a2, a1, a1
  bne  a5, t1, fail
  bne  a3, a0, fail
  li   t2, 2
  bne  a4, t2, fail
  li   t2, 0x55
  bne  a2, t2, fail
  .endm

RVTEST_RV32U
RVTEST_CODE_BEGIN

  la   t0, trap_handler
  csrw mtvec, t0
  li   a5, 0
  li   t1, 0

  li   a0, 0x80000000
  li   a1, 0x80000000
  li   TESTNUM, 2
  mul  a2, a0, a1
  bnez a2, fail                   # low word of 2^62
  li   TESTNUM, 3
  mulh a2, a0, a1
  li   t2, 0x40000000
  bne  a2, t2, fail               # (-2^31)^2 = 2^62
  li   TESTNUM, 4
  mulhsu a2, a0, a1
  li   t2, 0xC0000000
  bne  a2, t2, fail               # -2^31 * 2^31 = -2^62
  li   TESTNUM, 5
  mulhu a2, a0, a1
  li   t2, 0x40000000
  bne  a2, t2, fail
  li   TESTNUM, 6
  li   a0, 7
  li   a1, -3
  mul  a2, a0, a1
  li   t2, -21
  bne  a2, t2, fail
  bne  a5, x0, fail               # none of the multiplies trapped

  li   a1, 3
  NOT_DIVIDE 7, 0x02B5C633          # div
  NOT_DIVIDE 8, 0x02B5D633          # divu
  NOT_DIVIDE 9, 0x02B5E633          # rem
  NOT_DIVIDE 10, 0x02B5F633         # remu

  TEST_PASSFAIL

trap_handler:
  csrr a4, mcause
  csrr a3, mepc
  addi a5, a5, 1
  addi t2, a3, 4
  csrw mepc, t2
  mret

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

RVTEST_DATA_END
