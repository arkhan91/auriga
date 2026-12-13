# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# Back-to-back accesses to the same address. Each access must be performed and
# observe the effect of the one before it. This catches a bus bridge that reuses a
# completed response for the next request to the same address (stale grant): the
# second store would be dropped, or a load would return old data.
#
# Registers x3 (TESTNUM) and x7 are reserved by TEST_CASE.

#include "riscv_test.h"
#include "test_macros.h"

RVTEST_RV32U
RVTEST_CODE_BEGIN

  # store, store, load
  TEST_CASE( 2, x14, 0x22, \
    la x1, tdat; li x8, 0x11; li x9, 0x22; \
    sw x8, 0(x1); sw x9, 0(x1); lw x14, 0(x1) )

  # store, load, store, load
  TEST_CASE( 3, x14, 0x44, \
    la x1, tdat; li x8, 0x33; li x9, 0x44; \
    sw x8, 4(x1); lw x10, 4(x1); sw x9, 4(x1); lw x14, 4(x1) )

  # sub-word stores into one word, then a word load
  TEST_CASE( 4, x14, 0x0000bbaa, \
    la x1, tdat; sw x0, 8(x1); li x8, 0xaa; li x9, 0xbb; \
    sb x8, 8(x1); sb x9, 9(x1); lw x14, 8(x1) )

  # load, load from the same address with a store to another word in between
  TEST_CASE( 5, x14, 0x400, \
    la x1, tdat; li x8, 0x100; li x9, 0x200; \
    sw x8, 12(x1); lw x10, 12(x1); sw x9, 16(x1); lw x11, 12(x1); add x14, x10, x11; \
    add x14, x14, x9 )

  # three stores to one address followed by a load
  TEST_CASE( 6, x14, 0x3, \
    la x1, tdat; li x8, 1; li x9, 2; li x10, 3; \
    sw x8, 20(x1); sw x9, 20(x1); sw x10, 20(x1); lw x14, 20(x1) )

  TEST_PASSFAIL

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

tdat:
  .word 0xdeadbeef, 0xdeadbeef, 0xdeadbeef, 0xdeadbeef, 0xdeadbeef, 0xdeadbeef

RVTEST_DATA_END
