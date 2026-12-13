# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# RV32E with Zicsr: the 16-register base with machine-mode traps. misa reports E and
# not I; every instruction that names x16..x31 (as a source or as the destination) is
# an illegal-instruction trap with mtval = the instruction word and no side effect;
# x15 and ECALL work. Only x0..x15 are used, so the test assembles for rv32e.
#
# Registers: x3 (TESTNUM), x5..x7 are used by the macros. x10 expected mepc,
# x11 expected mtval, x12 mcause, x13 mepc, x14 mtval, x15 trap count (handler).

#include "riscv_test.h"
#include "test_macros.h"

  .macro ILLEGAL n, word
  li   TESTNUM, \n
  la   a0, 1f
  li   a1, \word
  addi t1, t1, 1
1:
  .word \word
  bne  a5, t1, fail
  li   t2, 2
  bne  a2, t2, fail
  bne  a3, a0, fail
  bne  a4, a1, fail
  .endm

RVTEST_RV32U
RVTEST_CODE_BEGIN

  la   t0, trap_handler
  csrw mtvec, t0
  li   a5, 0
  li   t1, 0

  li   TESTNUM, 2                 # misa: MXL = 1, E set, I clear
  csrr a0, misa
  li   t2, 0x40000110
  and  a0, a0, t2
  li   t2, 0x40000010
  bne  a0, t2, fail

  li   ra, 0x55
  ILLEGAL 3, 0x00100813           # addi x16, x0, 1
  ILLEGAL 4, 0x00080093           # addi x1, x16, 0: ra must not be written
  li   t2, 0x55
  bne  ra, t2, fail
  ILLEGAL 5, 0x00182023           # sw x1, 0(x16)
  ILLEGAL 6, 0x00001837           # lui x16, 1

  li   TESTNUM, 7                 # x15 is a valid register: no trap
  addi a5, a5, 0
  bne  a5, t1, fail

  li   TESTNUM, 8                 # ECALL traps with cause 11 and mepc at the ECALL
  la   a0, 2f
  addi t1, t1, 1
2:
  ecall
  bne  a5, t1, fail
  li   t2, 11
  bne  a2, t2, fail
  bne  a3, a0, fail

  TEST_PASSFAIL

trap_handler:
  csrr a2, mcause
  csrr a3, mepc
  csrr a4, mtval
  addi a5, a5, 1
  addi t2, a3, 4
  csrw mepc, t2
  mret

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

RVTEST_DATA_END
