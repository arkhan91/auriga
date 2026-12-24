# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# Instruction timing. Each case reads mcycle before and after a short sequence and
# checks the cycle count against the latency table in hw/core/doc/isa_reference.md.
# The two CSR reads cost one cycle between them, so a sequence of n single-cycle
# instructions takes n cycles and the measured delta is n + 1.
#
# The numbers hold for a memory that answers in the same cycle. With wait states
# configured by the testbench (CFG_BASE words) the test only checks function.
#
# Registers: x3 (TESTNUM) and x7 are used by the macros; x20..x22 hold the
# measurement; the cases use x5, x6, x8..x19.

#include "riscv_test.h"
#include "test_macros.h"

#define CFG_BASE 0x3FF80

# Run `body`, then require exactly `cycles` cycles for it.
#define TIMED(n, cycles, body...) \
  li    TESTNUM, n; \
  csrr  x20, mcycle; \
  body; \
  csrr  x21, mcycle; \
  sub   x21, x21, x20; \
  li    x22, (cycles) + 1; \
  beqz  x25, 9f; \
  bne   x21, x22, fail; \
9:

RVTEST_RV32U
RVTEST_CODE_BEGIN

  la   x5, data_word
  li   x6, 7
  li   x8, 3
  li   x9, 5
  li   x11, 0
  li   x23, 12
  li   x24, 10

  # With wait states the cycle counts differ: the sequences still run, unchecked.
  li   TESTNUM, 1
  li   x20, CFG_BASE
  lw   x21, 0(x20)               # iwait
  lw   x22, 4(x20)               # dwait
  or   x21, x21, x22
  seqz x25, x21                  # x25 = 1: enforce cycle counts

  # ---- single-cycle integer instructions, including dependent chains ----
  TIMED( 2, 4, add x10, x6, x8; add x12, x6, x9; xor x13, x8, x9; sll x14, x6, x8 )
  TIMED( 3, 4, add x10, x6, x8; add x12, x10, x8; add x13, x12, x8; add x14, x13, x8 )
  TIMED( 4, 3, lui x10, 0x12345; auipc x12, 0x1; addi x13, x10, 1 )

  # ---- Xauriga operations take one cycle and forward like the ALU ----
  TIMED( 5, 3, .insn r 0x0b, 5, 0, x10, x6, x0; .insn r 0x0b, 6, 0, x12, x10, x0; add x13, x12, x8 )

  # ---- loads and stores: one cycle each; a consumer of a load waits one cycle ----
  TIMED( 6, 3, lw x10, 0(x5); lw x12, 4(x5); sw x6, 8(x5) )
  TIMED( 7, 3, lw x10, 0(x5); add x12, x8, x9; add x13, x10, x8 )        # one instruction between: no stall
  TIMED( 8, 3, lw x10, 0(x5); add x12, x10, x8 )                         # consumer next to the load: one bubble
  TIMED( 9, 3, lw x10, 0(x5); sw x10, 8(x5) )                            # store data is a consumer too
  TIMED(10, 3, lw x10, 0(x5); lb x12, 0(x5); lbu x13, 1(x5) )
  TIMED(11, 2, lw x0, 0(x5); add x12, x0, x8 )                           # a load into x0 never stalls

  # ---- branches: not taken costs one cycle; taken (or any jump) costs four ----
  TIMED(12, 2, beq x6, x8, 1f; add x12, x6, x8; 1: )
  TIMED(13, 5, bne x6, x8, 1f; add x12, x6, x8; add x13, x6, x8; 1: add x14, x6, x8 )
  TIMED(14, 5, jal x0, 1f; add x12, x6, x8; add x13, x6, x8; 1: add x14, x6, x8 )
  TIMED(15, 7, la x15, 1f; jalr x0, 0(x15); add x12, x6, x8; 1: add x14, x6, x8 )

  # ---- multiply and divide take two cycles and forward their result ----
  TIMED(16, 2, mul x10, x6, x8 )
  TIMED(17, 3, mul x10, x6, x8; add x12, x10, x9 )
  TIMED(18, 2, div x10, x6, x8 )
  TIMED(19, 2, remu x10, x6, x8 )
  TIMED(20, 7, mul x10, x6, x8; mulh x12, x6, x8; add x13, x6, x8; mulhu x14, x6, x8 )

  # ---- CSR instructions take one cycle and forward ----
  TIMED(21, 3, csrr x10, mscratch; csrw mscratch, x10; csrr x12, mscratch )
  TIMED(22, 2, csrwi mscratch, 5; add x13, x6, x8 )

  # ---- a counted loop: li (1), then 4 iterations of addi (1) + bnez. Without a
  #      predictor three bnez are taken (4 cycles each) and the last falls through (1).
  #      With one, the first bnez misses the BTB (4), the next two are predicted taken
  #      (1 each) and the fall-through is mispredicted (4) ----
  li    TESTNUM, 23
  li    x14, 18
  li    x15, CFG_BASE
  lw    x15, 56(x15)             # BTB_ENTRIES
  beqz  x15, 1f
  li    x14, 15
1:
  csrr  x20, mcycle
  li    x10, 4
2:
  addi  x10, x10, -1
  bnez  x10, 2b
  csrr  x21, mcycle
  sub   x21, x21, x20
  addi  x22, x14, 1
  beqz  x25, 9f
  bne   x21, x22, fail
9:

  TEST_PASSFAIL

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

data_word:
  .word 0x11223344
  .word 0x55667788
  .word 0

RVTEST_DATA_END
