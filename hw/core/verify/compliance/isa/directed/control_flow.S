# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# JAL/JALR, taken branches and the pipeline flush they cause: link values, targets,
# the JALR bit-0 rule, call/return, loops, and the absence of any side effect from
# the wrong-path instructions that follow a taken control transfer.
#
# Registers x3 (TESTNUM) and x7 are reserved by TEST_CASE.

#include "riscv_test.h"
#include "test_macros.h"

RVTEST_RV32U
RVTEST_CODE_BEGIN

  # JAL skips the instruction after it
  TEST_CASE( 2, x14, 1, li x14, 0; jal x1, 1f; li x14, 99; 1: li x14, 1 )

  # JAL link value is the address of the next instruction
  # (auipc at p, jal at p+4, link = p+8)
  TEST_CASE( 3, x14, 1, \
    auipc x8, 0; jal x1, 1f; li x14, 99; 1: addi x8, x8, 8; sub x14, x1, x8; seqz x14, x14 )

  # the link register is usable by the very next instruction
  TEST_CASE( 4, x14, 1, \
    jal x1, 1f; 1: la x8, 1b; sub x14, x1, x8; seqz x14, x14 )

  # JALR to a register target
  TEST_CASE( 5, x14, 1, li x14, 0; la x8, 1f; jalr x1, 0(x8); li x14, 99; 1: li x14, 1 )

  # JALR clears bit 0 of the target: the pc observed at the target is even
  TEST_CASE( 6, x14, 1, \
    la x8, 1f; addi x8, x8, 1; jalr x0, 0(x8); li x14, 99; \
    1: auipc x9, 0; andi x14, x9, 1; seqz x14, x14 )

  # JALR immediate offset
  TEST_CASE( 7, x14, 1, li x14, 0; la x8, 1f; addi x8, x8, -4; jalr x0, 4(x8); li x14, 99; 1: li x14, 1 )

  # call and return
  TEST_CASE( 8, x14, 7, li x14, 0; jal x1, 3f; j 2f; 3: li x14, 7; jalr x0, 0(x1); 2: nop )

  # loop: 4 + 3 + 2 + 1
  TEST_CASE( 9, x14, 10, li x14, 0; li x8, 4; 1: add x14, x14, x8; addi x8, x8, -1; bnez x8, 1b )

  # wrong-path instructions after a taken branch have no effect
  TEST_CASE( 10, x14, 0, li x14, 0; beq x0, x0, 1f; li x14, 99; li x14, 98; li x14, 97; 1: nop )
  TEST_CASE( 11, x14, 0, li x14, 0; li x8, 3; li x9, 4; beq x0, x0, 1f; mul x14, x8, x9; 1: nop )
  TEST_CASE( 12, x14, 0x55, \
    la x1, tdat; li x8, 0x55; sw x8, 0(x1); beq x0, x0, 1f; sw x0, 0(x1); 1: lw x14, 0(x1) )

  # a wrong-path CSR write after a taken branch does not happen
  TEST_CASE( 13, x14, 0x77, \
    li x8, 0x77; csrw mscratch, x8; beq x0, x0, 1f; csrwi mscratch, 9; 1: csrr x14, mscratch )

  # a load whose consumer is on the wrong path of a taken branch
  TEST_CASE( 14, x14, 1, \
    la x1, tdat; li x14, 0; lw x8, 0(x1); beq x0, x0, 1f; add x9, x8, x8; li x14, 99; 1: li x14, 1 )

  # JAL right behind a load, with a load-dependent wrong-path instruction: the link
  # must still be written
  # (auipc at p, lw at p+4, jal at p+8, link = p+12)
  TEST_CASE( 15, x14, 1, \
    la x1, tdat; auipc x8, 0; lw x9, 0(x1); jal x10, 1f; add x11, x9, x9; \
    1: addi x8, x8, 12; sub x14, x10, x8; seqz x14, x14 )

  # backward and forward conditional branches of every kind
  TEST_CASE( 16, x14, 6, \
    li x14, 0; li x8, 1; li x9, 2; \
    blt x8, x9, 1f; li x14, 99; 1: addi x14, x14, 1; \
    bge x9, x8, 2f; li x14, 99; 2: addi x14, x14, 1; \
    bltu x8, x9, 4f; li x14, 99; 4: addi x14, x14, 1; \
    bgeu x9, x8, 5f; li x14, 99; 5: addi x14, x14, 1; \
    bne x8, x9, 6f; li x14, 99; 6: addi x14, x14, 1; \
    beq x8, x8, 8f; li x14, 99; 8: addi x14, x14, 1 )

  TEST_PASSFAIL

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

tdat:
  .word 0x1234

RVTEST_DATA_END
