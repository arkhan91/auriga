# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# Trap handler address. mtvec resets to the core's TRAP_ADDR parameter. When the
# handler sits at TRAP_ADDR (run with --core-param TRAP_ADDR=0x100, the address of
# `trap_handler` below), a trap taken without ever writing mtvec lands in it, which is
# how a Zicsr core without a boot-time mtvec write (the small profile) handles
# exceptions. With any other TRAP_ADDR only the reset value of mtvec is checked.
# Only x0..x15 are used, so the test assembles for rv32e.

#include "riscv_test.h"
#include "test_macros.h"

#define CFG_BASE  0x3FF80
#define CFG_MAGIC 0x43464721

RVTEST_RV32U
RVTEST_CODE_BEGIN

  j    test_main

  .org 0x100
trap_handler:
  csrr a2, mcause
  csrr a3, mepc
  addi a5, a5, 1
  addi t2, a3, 4
  csrw mepc, t2
  mret

test_main:
  li   a5, 0
  li   TESTNUM, 2                 # mtvec reset value
  li   t0, CFG_BASE
  lw   t1, 28(t0)
  li   t2, CFG_MAGIC
  bne  t1, t2, fail               # not run under tb_core_isa
  lw   t1, 48(t0)                 # TRAP_ADDR
  csrr a0, mtvec
  bne  a0, t1, fail

  la   a1, trap_handler
  bne  a1, t1, done               # handler is not at TRAP_ADDR: nothing more to check

  li   TESTNUM, 3                 # a trap reaches the handler without a mtvec write
  la   a0, 1f
1:
  ecall
  li   t2, 1
  bne  a5, t2, fail
  li   t2, 11
  bne  a2, t2, fail
  bne  a3, a0, fail

done:
  TEST_PASSFAIL

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

RVTEST_DATA_END
