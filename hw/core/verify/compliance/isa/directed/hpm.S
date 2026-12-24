# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# Hardware performance monitors: the programmable counters mhpmcounter3..6 with their
# event selectors, event combination, the 64-bit carry and mcountinhibit. Each group
# runs a fixed kernel and requires exact counts. Counts of wait-state events depend
# on the testbench memory model (CFG_BASE words) and are checked for zero/non-zero.
#
# Event numbers (core_pkg EV_*): 0 retire, 1 load, 2 store, 3 branch, 4 redirect,
# 5 mul/div, 6 load-use bubble, 7 data wait, 8 mul/div wait, 9 fetch wait,
# 10 exception, 11 interrupt, 12 CSR, 13 misprediction.
#
# Registers: x3 (TESTNUM) and x7 are used by the macros. x24/x25 hold the
# configured instruction/data wait states. x28..x31 belong to the trap handler.

#include "riscv_test.h"
#include "test_macros.h"

#define CFG_BASE 0x3FF80

  .macro ZERO_COUNTERS
  csrw mhpmcounter3, x0
  csrw mhpmcounter4, x0
  csrw mhpmcounter5, x0
  csrw mhpmcounter6, x0
  csrw mhpmcounter3h, x0
  csrw mhpmcounter4h, x0
  csrw mhpmcounter5h, x0
  csrw mhpmcounter6h, x0
  .endm

  # Arm the four selectors from x15..x18 (events for counters 3..6). Counter 3 is
  # armed last, so a retire counter starts counting at the first kernel instruction.
  .macro ARM
  csrw mhpmevent6, x18
  csrw mhpmevent5, x17
  csrw mhpmevent4, x16
  csrw mhpmevent3, x15
  .endm

  .macro STOP
  csrw mhpmevent3, x0
  csrw mhpmevent4, x0
  csrw mhpmevent5, x0
  csrw mhpmevent6, x0
  .endm

  .macro EXPECT n, value
  csrr x8, mhpmcounter\n
  li   x7, \value
  bne  x8, x7, fail
  .endm

  # counter n is zero when wait states are 0, non-zero otherwise
  .macro EXPECT_WAIT n, waitreg
  csrr x8, mhpmcounter\n
  beqz \waitreg, 1f
  beqz x8, fail
  j    2f
1:
  bnez x8, fail
2:
  .endm

RVTEST_RV32U
RVTEST_CODE_BEGIN

  la   t0, trap_handler
  csrw mtvec, t0
  li   x28, 0
  la   x5, data
  li   x6, 7
  li   x9, 3

  li   x20, CFG_BASE
  lw   x24, 0(x20)               # iwait
  lw   x25, 4(x20)               # dwait
  # x27 = mul/div freeze cycles of section 3 (3 multiplies, 2 divides) for MULDIV_STYLE
  lw   x26, 52(x20)
  li   x27, 5                    # 1: one cycle each
  li   x7, 1
  beq  x26, x7, 1f
  li   x27, 3 * 2 + 2 * 33       # 2: DSP multiply, serial divide
  li   x7, 2
  beq  x26, x7, 1f
  li   x27, 5 * 33               # 0: serial
1:

  # ---- 1: instruction classes: loads, stores, branches, taken redirects ----
  li   TESTNUM, 2
  ZERO_COUNTERS
  li   x15, 1 << 1               # load
  li   x16, 1 << 2               # store
  li   x17, 1 << 3               # conditional branch
  li   x18, 1 << 4               # taken branch or jump
  ARM
  lw   x10, 0(x5)
  lw   x11, 4(x5)
  lw   x12, 8(x5)
  lw   x13, 0(x5)
  lw   x14, 4(x5)
  sw   x6, 8(x5)
  sw   x6, 12(x5)
  sw   x6, 16(x5)
  li   x19, 4
1:
  addi x19, x19, -1
  bnez x19, 1b                   # four branches, three taken
  jal  x0, 2f                    # jump: redirect, not a conditional branch
  nop
  nop
2:
  la   x19, 3f
  jalr x0, 0(x19)                # jump: redirect
  nop
3:
  beq  x0, x0, 4f                # taken conditional branch
  nop
4:
  bne  x0, x0, 5f                # not taken
5:
  STOP
  EXPECT 3, 5                    # loads
  EXPECT 4, 3                    # stores
  EXPECT 5, 6                    # conditional branches: 4 + beq + bne
  EXPECT 6, 6                    # taken: 3 loop + jal + jalr + beq

  # ---- 2: retired instructions, multiply/divide, load-use bubbles, CSR instructions ----
  li   TESTNUM, 3
  ZERO_COUNTERS
  li   x15, 1 << 0               # retire
  li   x16, 1 << 5               # mul/div
  li   x17, 1 << 6               # load-use bubble
  li   x18, 1 << 12              # CSR instruction
  ARM
  mul  x10, x6, x9
  mulh x10, x6, x9
  mulhu x10, x6, x9
  div  x10, x6, x9
  remu x10, x6, x9
  lw   x10, 0(x5)
  add  x11, x10, x10             # load-use
  lw   x12, 4(x5)
  add  x11, x12, x12             # load-use
  csrr x12, mscratch
  csrw mscratch, x12
  csrrsi x0, mscratch, 1
  nop
  nop
  STOP
  EXPECT 3, 15                   # 14 kernel instructions + the csrw that stops the counter
  EXPECT 4, 5
  bnez x24, 1f                   # with instruction wait states the consumer may not be fetched yet
  EXPECT 5, 2
1:
  EXPECT 6, 10                   # 3 in the kernel, plus the writes that arm counters 5, 4, 3 and the four STOP writes

  # ---- 3: stall cycles and exceptions ----
  li   TESTNUM, 4
  ZERO_COUNTERS
  li   x15, 1 << 7               # data memory wait cycle
  li   x16, 1 << 9               # instruction fetch wait cycle
  li   x17, 1 << 8               # mul/div freeze cycle
  li   x18, 1 << 10              # exception
  ARM
  lw   x10, 0(x5)
  sw   x6, 8(x5)
  lw   x11, 4(x5)
  mul  x12, x6, x9
  mulh x12, x6, x9
  mulhu x12, x6, x9
  div  x12, x6, x9
  remu x12, x6, x9
  ecall
  ebreak
  .word 0x0000037F
  csrr x13, 0x7C0
  STOP
  EXPECT_WAIT 3, x25
  EXPECT_WAIT 4, x24
  csrr x8, mhpmcounter5
  bne  x8, x27, fail             # frozen cycles of the multiplies and divides
  EXPECT 6, 4

  # ---- 4: several events on one counter count a cycle once ----
  li   TESTNUM, 5
  ZERO_COUNTERS
  li   x15, (1 << 0) | (1 << 1)  # retire or load
  li   x16, 1 << 0               # retire
  li   x17, 0
  li   x18, 0
  ARM
  lw   x10, 0(x5)
  lw   x11, 4(x5)
  add  x12, x6, x9
  lw   x13, 8(x5)
  nop
  STOP
  EXPECT 3, 6                    # 5 kernel instructions + the stopping csrw: a retiring load counts once
  EXPECT 4, 8                    # also counts the csrw that arms counter 3 and the one that stops itself

  # ---- 5: a counter is 64 bits wide ----
  li   TESTNUM, 6
  ZERO_COUNTERS
  li   x7, -2
  csrw mhpmcounter3, x7
  li   x15, 1 << 0
  li   x16, 0
  li   x17, 0
  li   x18, 0
  ARM
  nop
  nop
  nop
  STOP
  csrr x8, mhpmcounter3h
  li   x7, 1
  bne  x8, x7, fail
  csrr x8, mhpmcounter3
  li   x7, 2                     # -2 plus 3 nops and the stopping csrw
  bne  x8, x7, fail

  # ---- 6: mcountinhibit stops one counter and leaves the others running ----
  li   TESTNUM, 7
  ZERO_COUNTERS
  li   x15, 1 << 0
  li   x16, 1 << 0
  li   x17, 0
  li   x18, 0
  ARM
  csrwi mcountinhibit, 1 << 3    # inhibit counter 3 only
  nop
  nop
  nop
  csrw mcountinhibit, x0
  STOP
  EXPECT 3, 2                    # the inhibiting csrwi and the stopping csrw
  EXPECT 4, 8                    # arming csrw, csrwi, 3 nops, csrw mcountinhibit, 2 stopping csrws

  # ---- 7: taken branches and mispredictions of a counted loop ----
  li   TESTNUM, 8
  ZERO_COUNTERS
  li   x15, 1 << 4               # taken branch or jump
  li   x16, 1 << 13              # misprediction
  li   x17, 0
  li   x18, 0
  li   x19, 10
  ARM
1:
  addi x19, x19, -1
  bnez x19, 1b                   # ten branches, nine taken
  STOP
  EXPECT 3, 9
  li   x10, 9                    # without a predictor every taken branch is a misprediction
  lw   x11, 56(x20)              # BTB_ENTRIES
  beqz x11, 1f
  li   x10, 2                    # the first taken branch and the loop exit
1:
  csrr x8, mhpmcounter4
  bne  x8, x10, fail

  TEST_PASSFAIL

trap_handler:
  csrr x29, mcause
  csrr x30, mepc
  addi x28, x28, 1
  addi x30, x30, 4
  csrw mepc, x30
  mret

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

data:
  .word 1, 2, 3, 4, 5, 6
RVTEST_DATA_END
