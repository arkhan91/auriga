# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# Xauriga custom-0 instructions: ABS, MIN, MAX, MINU, MAXU, CLZ, CNT and REV8.
# Operand corner cases, forwarding, load-use, in-place and x0 destinations, and the
# reserved encodings (funct7 != 0, unary operations with rs2 != 0).
#
# Registers x3 (TESTNUM) and x7 are reserved by TEST_CASE. x28..x31 belong to the
# trap handler: x28 entry count, x29 mcause, x30 mepc, x31 mtval.

#include "riscv_test.h"
#include "test_macros.h"

  .macro aur_abs rd, rs1
  .insn r 0x0b, 0, 0, \rd, \rs1, x0
  .endm
  .macro aur_min rd, rs1, rs2
  .insn r 0x0b, 1, 0, \rd, \rs1, \rs2
  .endm
  .macro aur_max rd, rs1, rs2
  .insn r 0x0b, 2, 0, \rd, \rs1, \rs2
  .endm
  .macro aur_minu rd, rs1, rs2
  .insn r 0x0b, 3, 0, \rd, \rs1, \rs2
  .endm
  .macro aur_maxu rd, rs1, rs2
  .insn r 0x0b, 4, 0, \rd, \rs1, \rs2
  .endm
  .macro aur_clz rd, rs1
  .insn r 0x0b, 5, 0, \rd, \rs1, x0
  .endm
  .macro aur_cnt rd, rs1
  .insn r 0x0b, 6, 0, \rd, \rs1, x0
  .endm
  .macro aur_rev8 rd, rs1
  .insn r 0x0b, 7, 0, \rd, \rs1, x0
  .endm

RVTEST_RV32U
RVTEST_CODE_BEGIN

  la   t0, trap_handler
  csrw mtvec, t0
  li   x28, 0

  # ---- ABS ----
  TEST_CASE(  2, x14, 5,          li x8, 5;          aur_abs x14, x8 )
  TEST_CASE(  3, x14, 5,          li x8, -5;         aur_abs x14, x8 )
  TEST_CASE(  4, x14, 0,          li x8, 0;          aur_abs x14, x8 )
  TEST_CASE(  5, x14, 0x80000000, li x8, 0x80000000; aur_abs x14, x8 )   # INT_MIN stays INT_MIN
  TEST_CASE(  6, x14, 1,          li x8, -1;         aur_abs x14, x8 )
  TEST_CASE( 42, x14, 0x40000000, li x8, 0x40000000; aur_abs x14, x8 )   # positive with bit 30 set
  TEST_CASE( 43, x14, 0x7FFFFFFF, li x8, 0x80000001; aur_abs x14, x8 )   # negative with bit 30 clear
  TEST_CASE( 44, x14, 0x7FFFFFFF, li x8, 0x7FFFFFFF; aur_abs x14, x8 )

  # ---- MIN / MAX (signed) ----
  TEST_CASE(  7, x14, 3,          li x8, 3;  li x9, 7;   aur_min x14, x8, x9 )
  TEST_CASE(  8, x14, -3,         li x8, -3; li x9, 7;   aur_min x14, x8, x9 )
  TEST_CASE(  9, x14, -7,         li x8, -3; li x9, -7;  aur_min x14, x8, x9 )
  TEST_CASE( 10, x14, 0x80000000, li x8, 0x80000000; li x9, 0x7FFFFFFF; aur_min x14, x8, x9 )
  TEST_CASE( 11, x14, 4,          li x8, 4;  li x9, 4;   aur_min x14, x8, x9 )
  TEST_CASE( 12, x14, 7,          li x8, 3;  li x9, 7;   aur_max x14, x8, x9 )
  TEST_CASE( 13, x14, 7,          li x8, -3; li x9, 7;   aur_max x14, x8, x9 )
  TEST_CASE( 14, x14, -3,         li x8, -3; li x9, -7;  aur_max x14, x8, x9 )
  TEST_CASE( 15, x14, 0x7FFFFFFF, li x8, 0x80000000; li x9, 0x7FFFFFFF; aur_max x14, x8, x9 )

  # ---- MINU / MAXU (unsigned) ----
  TEST_CASE( 16, x14, 1,          li x8, 0x80000000; li x9, 1;  aur_minu x14, x8, x9 )
  TEST_CASE( 17, x14, 5,          li x8, -1;         li x9, 5;  aur_minu x14, x8, x9 )
  TEST_CASE( 18, x14, 0x80000000, li x8, 0x80000000; li x9, 1;  aur_maxu x14, x8, x9 )
  TEST_CASE( 19, x14, -1,         li x8, -1;         li x9, 5;  aur_maxu x14, x8, x9 )

  # ---- CLZ ----
  TEST_CASE( 20, x14, 32, li x8, 0;          aur_clz x14, x8 )
  TEST_CASE( 21, x14, 31, li x8, 1;          aur_clz x14, x8 )
  TEST_CASE( 22, x14, 0,  li x8, 0x80000000; aur_clz x14, x8 )
  TEST_CASE( 23, x14, 15, li x8, 0x00010000; aur_clz x14, x8 )
  TEST_CASE( 24, x14, 0,  li x8, -1;         aur_clz x14, x8 )
  TEST_CASE( 25, x14, 16, li x8, 0x0000FFFF; aur_clz x14, x8 )

  # ---- CNT (population count) ----
  TEST_CASE( 26, x14, 0,  li x8, 0;          aur_cnt x14, x8 )
  TEST_CASE( 27, x14, 32, li x8, -1;         aur_cnt x14, x8 )
  TEST_CASE( 28, x14, 2,  li x8, 0x80000001; aur_cnt x14, x8 )
  TEST_CASE( 29, x14, 13, li x8, 0x12345678; aur_cnt x14, x8 )

  # ---- REV8 (byte swap) ----
  TEST_CASE( 30, x14, 0x78563412, li x8, 0x12345678; aur_rev8 x14, x8 )
  TEST_CASE( 31, x14, 0x12345678, li x8, 0x12345678; aur_rev8 x8, x8; aur_rev8 x14, x8 )

  # ---- forwarding: each result is consumed by the next instruction ----
  TEST_CASE( 32, x14, 18, li x8, -9; li x9, 3; aur_abs x10, x8; aur_max x12, x10, x9; add x14, x12, x10 )
  TEST_CASE( 33, x14, 1,  li x8, 0x80000001; aur_cnt x10, x8; aur_clz x14, x10; sub x14, x10, x14; addi x14, x14, 29 )

  # ---- a load feeding an Xauriga instruction (load-use) ----
  TEST_CASE( 34, x14, 32, la x5, tdat; lw x10, 0(x5); aur_cnt x14, x10 )
  TEST_CASE( 35, x14, 0x78563412, la x5, tdat + 4; lw x10, 0(x5); aur_rev8 x14, x10 )

  # ---- x0 as destination discards the result; as a source it reads zero ----
  TEST_CASE( 36, x14, 9,  li x8, 9; aur_abs x0, x8; add x14, x0, x8 )
  TEST_CASE( 37, x14, 32, aur_clz x14, x0 )
  TEST_CASE( 38, x14, 0,  li x8, 5; aur_min x14, x0, x0 )

  # ---- reserved encodings trap with mtval = the instruction word ----
  li   TESTNUM, 39
  la   x20, 1f
  li   x6, 0x1234
1:
  .word 0x0200030B                     # funct7 != 0
  li   x7, 1
  bne  x28, x7, fail
  li   x7, 2
  bne  x29, x7, fail
  li   x7, 0x0200030B
  bne  x31, x7, fail
  bne  x30, x20, fail
  li   x7, 0x1234
  bne  x6, x7, fail

  li   TESTNUM, 40
  la   x20, 1f
1:
  .word 0x0010030B                     # unary ABS with rs2 != 0
  li   x7, 2
  bne  x28, x7, fail
  li   x7, 0x0010030B
  bne  x31, x7, fail
  bne  x30, x20, fail
  li   x7, 0x1234
  bne  x6, x7, fail

  # ---- custom-0 funct3 values are all assigned; funct7 = 1 on a binary op also traps ----
  li   TESTNUM, 41
1:
  .word 0x0221930B                     # aur.min x6, x3, x2 with funct7 = 1
  li   x7, 3
  bne  x28, x7, fail

  TEST_PASSFAIL

trap_handler:
  csrr x29, mcause
  csrr x30, mepc
  csrr x31, mtval
  addi x28, x28, 1
  addi x26, x30, 4
  csrw mepc, x26
  mret

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

tdat:
  .word 0xFFFFFFFF
  .word 0x12345678

RVTEST_DATA_END
