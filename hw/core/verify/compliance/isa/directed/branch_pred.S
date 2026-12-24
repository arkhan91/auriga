# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# Branch prediction must never change what a program computes. Each group makes the
# predictor wrong in a different way and checks the result; tb_core_isa.sv also
# checks the pc of every retired instruction. Without a predictor the same programs
# run unpredicted.
#
# Registers: x3 (TESTNUM) and x7 are used by the macros. Only x0..x15, for RV32E.

#include "riscv_test.h"
#include "test_macros.h"

# Overwrite the instruction at patch_site with the one at `template`. The nops let
# the store reach memory before the patched code is fetched.
  .macro PATCH template
  la   x14, patch_site
  la   x15, \template
  lw   x13, 0(x15)
  sw   x13, 0(x14)
  nop
  nop
  nop
  nop
  .endm

RVTEST_RV32U
RVTEST_CODE_BEGIN

  # ---- a backward branch: taken many times, then falls through ----
  li   TESTNUM, 2
  li   x8, 0
  li   x9, 100
1:
  add  x8, x8, x9
  addi x9, x9, -1
  bnez x9, 1b
  li   x10, 5050
  bne  x8, x10, fail

  # ---- a branch that alternates, so its counter keeps being wrong ----
  li   TESTNUM, 3
  li   x8, 0
  li   x9, 0
  li   x10, 20
1:
  andi x11, x9, 1
  beqz x11, 2f
  addi x8, x8, 1
  j    3f
2:
  addi x8, x8, 100
3:
  addi x9, x9, 1
  blt  x9, x10, 1b
  li   x10, 1010
  bne  x8, x10, fail

  # ---- jumps 64 bytes apart share a table entry and evict each other ----
  li   TESTNUM, 4
  li   x8, 0
  li   x9, 10
  .balign 64
1:
  j    2f
  .balign 64
2:
  j    3f
  .balign 64
3:
  addi x8, x8, 1
  addi x9, x9, -1
  bnez x9, 1b
  li   x10, 10
  bne  x8, x10, fail

  # ---- a return whose target differs between the two call sites ----
  li   TESTNUM, 5
  li   x8, 0
  li   x9, 6
1:
  jal  x1, add_one
  addi x8, x8, 10
  jal  x1, add_one
  addi x8, x8, 100
  addi x9, x9, -1
  bnez x9, 1b
  li   x10, 6 * 112
  bne  x8, x10, fail

  # ---- an indirect call that moves to another target every time ----
  li   TESTNUM, 6
  li   x8, 0
  li   x9, 12
  li   x10, 0
  la   x11, table
1:
  slli x12, x10, 2
  add  x12, x11, x12
  lw   x13, 0(x12)
  jalr x1, 0(x13)
  addi x10, x10, 1
  li   x12, 3
  bne  x10, x12, 2f
  li   x10, 0
2:
  addi x9, x9, -1
  bnez x9, 1b
  li   x10, 4 * 111
  bne  x8, x10, fail

  # ---- the wrong path past a predicted loop holds a store that must not repeat ----
  li   TESTNUM, 7
  la   x10, scratch
  sw   x0, 0(x10)
  li   x9, 5
1:
  lw   x11, 0(x10)
  addi x11, x11, 1
  sw   x11, 0(x10)
  addi x9, x9, -1
  bnez x9, 1b
  lw   x11, 0(x10)
  li   x12, 5
  bne  x11, x12, fail

  # ---- a branch on a load result, in a loop (load-use bubble before the branch) ----
  li   TESTNUM, 8
  li   x8, 0
  la   x10, node0
1:
  lw   x11, 4(x10)
  add  x8, x8, x11
  lw   x10, 0(x10)
  bnez x10, 1b
  li   x12, 15
  bne  x8, x12, fail

#if AURIGA_M_LEVEL == 2
  # ---- multi-cycle operations at the target of a predicted branch ----
  li   TESTNUM, 9
  li   x8, 1
  li   x9, 8
  li   x10, 3
1:
  mul  x8, x8, x10
  addi x9, x9, -1
  bnez x9, 1b
  li   x12, 6561
  bne  x8, x12, fail
  li   x9, 8
2:
  div  x8, x8, x10
  addi x9, x9, -1
  bnez x9, 2b
  li   x12, 1
  bne  x8, x12, fail
#endif

  # ---- a predicted jump is overwritten by an instruction that is not a branch ----
  li   TESTNUM, 10
  li   x8, 0
  jal  x1, patched
  jal  x1, patched               # the jump skips "+1": +2 per call
  PATCH template_addi
  jal  x1, patched               # +16 +1 +2
  jal  x1, patched
  li   x10, 2 * 2 + 2 * 19
  bne  x8, x10, fail

  # ---- a predicted jump gets another target ----
  li   TESTNUM, 11
  li   x8, 0
  PATCH template_near
  jal  x1, patched
  jal  x1, patched               # +2 per call
  PATCH template_far
  jal  x1, patched               # skips both additions
  jal  x1, patched
  li   x10, 4
  bne  x8, x10, fail

  TEST_PASSFAIL

add_one:
  addi x8, x8, 1
  ret

case_1:
  addi x8, x8, 1
  ret
case_10:
  addi x8, x8, 10
  ret
case_100:
  addi x8, x8, 100
  ret

  .balign 64
patched:
patch_site:
  j    . + 8
  addi x8, x8, 1
  addi x8, x8, 2
  ret

# Never executed here: the instructions that get copied to patch_site.
template_addi:
  addi x8, x8, 16
template_near:
  j    . + 8
template_far:
  j    . + 12

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

table:
  .word case_1, case_10, case_100
scratch:
  .word 0
node0:
  .word node1, 1
node1:
  .word node2, 2
node2:
  .word node3, 3
node3:
  .word node4, 4
node4:
  .word 0, 5

RVTEST_DATA_END
