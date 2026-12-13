# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# Machine-mode CSR behavior: WARL masks, read-modify-write instructions on every
# writable CSR, the identification CSRs, the 64-bit counters and mcountinhibit.
# Assumes four programmable counters, M, Xauriga and RV32I (run with --core-param HPM_COUNTERS=4).
#
# Registers x3 (TESTNUM) and x7 are reserved by TEST_CASE.

#include "riscv_test.h"
#include "test_macros.h"

RVTEST_RV32U
RVTEST_CODE_BEGIN

  # ---- mstatus: only MIE (bit 3) and MPIE (bit 7) are writable; MPP reads as M ----
  TEST_CASE( 2, x14, 0x1888, li x8, -1; csrw mstatus, x8; csrr x14, mstatus )
  TEST_CASE( 3, x14, 0x1800, csrw mstatus, x0; csrr x14, mstatus )
  TEST_CASE( 4, x14, 0x1808, csrw mstatus, x0; csrsi mstatus, 8; csrr x14, mstatus )
  TEST_CASE( 5, x14, 0x1800, csrsi mstatus, 8; csrci mstatus, 8; csrr x14, mstatus )

  # ---- mie: MSIE, MTIE, MEIE only ----
  TEST_CASE( 6, x14, 0x888, li x8, -1; csrw mie, x8; csrr x14, mie )
  TEST_CASE( 7, x14, 0x088, li x8, 0x800; csrc mie, x8; csrr x14, mie )
  TEST_CASE( 8, x14, 0x008, csrw mie, x0; csrsi mie, 8; csrr x14, mie )
  csrw mie, x0

  # ---- mtvec: base and mode; mode 2 and 3 are reserved ----
  TEST_CASE( 9, x14, 0x101, li x8, 0x103; csrw mtvec, x8; csrr x14, mtvec )
  TEST_CASE(10, x14, 0x000, li x8, 0x002; csrw mtvec, x8; csrr x14, mtvec )
  TEST_CASE(11, x14, 0x201, li x8, 0x200; csrw mtvec, x8; csrsi mtvec, 1; csrr x14, mtvec )

  # ---- mepc: four-byte aligned ----
  TEST_CASE(12, x14, 0x00000004, li x8, 7; csrw mepc, x8; csrr x14, mepc )
  TEST_CASE(13, x14, 0xFFFFFFFC, li x8, -1; csrw mepc, x8; csrr x14, mepc )

  # ---- mscratch: all CSR instruction forms ----
  TEST_CASE(14, x14, 0xFF, li x8, 0xF0; csrw mscratch, x8; li x8, 0x0F; csrs mscratch, x8; csrr x14, mscratch )
  TEST_CASE(15, x14, 0xC3, li x8, 0x3C; csrc mscratch, x8; csrr x14, mscratch )
  TEST_CASE(16, x14, 0xDF, csrsi mscratch, 0x1C; csrr x14, mscratch )
  TEST_CASE(17, x14, 0xC3, csrci mscratch, 0x1C; csrr x14, mscratch )
  TEST_CASE(18, x14, 0xC3, li x8, 0xFF; csrrw x14, mscratch, x8; csrr x9, mscratch; li x8, 0xC3; csrrw x0, mscratch, x8; csrrs x14, mscratch, x0 )
  TEST_CASE(19, x14, 0x12345678, li x8, 0x12345678; csrw mscratch, x8; csrr x14, mscratch )

  # ---- mcause and mtval hold any value ----
  TEST_CASE(20, x14, 0x8000000B, li x8, 0x8000000B; csrw mcause, x8; csrr x14, mcause )
  TEST_CASE(21, x14, 0xDEADBEEF, li x8, 0xDEADBEEF; csrw mtval, x8; csrr x14, mtval )

  # ---- mip mirrors the request inputs and ignores writes; misa is WARL ----
  TEST_CASE(22, x14, 0, li x8, -1; csrw mip, x8; csrr x14, mip )
  TEST_CASE(23, x14, 0x40801100, csrw misa, x0; csrr x14, misa )

  # ---- identification ----
  TEST_CASE(24, x14, 0x00000000, csrr x14, mvendorid )
  TEST_CASE(25, x14, 0x00000000, csrr x14, marchid )
  TEST_CASE(26, x14, 0x00010000, csrr x14, mimpid )
  TEST_CASE(27, x14, 0x00000000, csrr x14, mhartid )
  TEST_CASE(28, x14, 0x00000000, csrr x14, mconfigptr )

  # ---- cycle counter: the user-level alias reads the same counter ----
  TEST_CASE(29, x14, 1, csrr x8, mcycle; csrr x9, cycle; sltu x14, x8, x9 )

  # ---- the 64-bit counters: a write wins over the increment of the same cycle ----
  TEST_CASE(30, x14, 100, li x8, 100; csrw minstret, x8; csrr x14, minstret )
  TEST_CASE(31, x14, 101, csrr x8, minstret; csrr x14, minstret; sub x14, x14, x8; addi x14, x14, 100 )
  TEST_CASE(32, x14, 7, li x8, 7; csrw minstreth, x8; csrr x14, minstreth )
  TEST_CASE(33, x14, 7, csrr x14, instreth )
  TEST_CASE(34, x14, 5, li x8, 5; csrw mcycleh, x8; csrr x14, mcycleh )
  # A carry out of mcycle increments mcycleh
  TEST_CASE(35, x14, 6, li x8, 0xFFFFFFF0; csrw mcycle, x8; .rept 40; nop; .endr; csrr x14, mcycleh )
  TEST_CASE(36, x14, 1, csrr x8, mcycle; li x9, 5000; sltu x14, x8, x9 )   # wrapped: low half is small
  TEST_CASE(37, x14, 6, csrr x14, cycleh )

  # ---- mcountinhibit ----
  TEST_CASE(38, x14, 0x7D, li x8, -1; csrw mcountinhibit, x8; csrr x14, mcountinhibit )
  TEST_CASE(39, x14, 0,   csrw mcountinhibit, x0; csrr x14, mcountinhibit )
  # instructions retired do not count while IR is set
  TEST_CASE(40, x14, 0, csrwi mcountinhibit, 4; csrr x8, minstret; nop; nop; nop; csrr x9, minstret; sub x14, x9, x8 )
  TEST_CASE(41, x14, 2, csrw mcountinhibit, x0; csrr x8, minstret; nop; csrr x9, minstret; sub x14, x9, x8 )
  # cycles do not count while CY is set
  TEST_CASE(42, x14, 0, csrwi mcountinhibit, 1; csrr x8, mcycle; nop; nop; nop; csrr x9, mcycle; sub x14, x9, x8 )
  TEST_CASE(43, x14, 1, csrw mcountinhibit, x0; csrr x8, mcycle; nop; nop; csrr x9, mcycle; sltu x14, x8, x9 )

  # ---- programmable counters: registers 3..6, both halves, and their selectors ----
  TEST_CASE(44, x14, 0x1FFF, li x8, -1; csrw mhpmevent3, x8; csrr x14, mhpmevent3 )
  TEST_CASE(45, x14, 0x0000, csrw mhpmevent3, x0; csrr x14, mhpmevent3 )
  TEST_CASE(46, x14, 0x1234, li x8, 0x1234; csrw mhpmcounter3, x8; csrr x14, mhpmcounter3 )
  TEST_CASE(47, x14, 0x5678, li x8, 0x5678; csrw mhpmcounter6h, x8; csrr x14, mhpmcounter6h )
  TEST_CASE(48, x14, 0x1234, csrr x14, mhpmcounter3 )                       # no event selected: it holds
  TEST_CASE(49, x14, 0x0004, li x8, 4; csrw mhpmevent6, x8; csrr x14, mhpmevent6 )
  csrw mhpmevent6, x0

  TEST_PASSFAIL

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

RVTEST_DATA_END
