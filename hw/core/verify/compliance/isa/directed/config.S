# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# Core configuration check. tb_core_isa.sv publishes the core's parameters at CFG_BASE
# (see the testbench header); this test checks that the core behaves as configured:
#   BOOT_ADDR     first instruction address after reset
#   HART_ID       mhartid
#   M_LEVEL       0: mul and div trap; 1 (Zmmul): mul executes, div traps; 2: both execute,
#                 misa.M set only for 2
#   XAURIGA_EN    custom-0 operations execute, or trap; misa.X
#   ZICNTR_EN     mcycle, minstret and their aliases exist, or trap
#   IRQ_EN        mie holds the three machine interrupt enables, or reads zero
#   HPM_COUNTERS  exactly mhpmcounter3..(2+n), their upper halves and selectors exist,
#                 and mcountinhibit implements one bit per counter
#
# Run it with scripts/run_core_isa_tests.py --only config and any profile or combination of
#   --core-param HART_ID=5 --core-param M_LEVEL=1 --core-param XAURIGA_EN=0
#   --core-param HPM_COUNTERS=0|1|29  --boot-addr 0x2000
#
# Registers: x3 (TESTNUM) and x7 are used by the macros. x20..x27 hold the
# configuration. x28..x31 belong to the trap handler:
#   x28 entry count  x29 mcause  x30 mepc  x31 mtval

#include "riscv_test.h"
#include "test_macros.h"

#define CFG_BASE  0x3FF80
#define CFG_MAGIC 0x43464721

  .macro aur_cnt rd, rs1
  .insn r 0x0b, 6, 0, \rd, \rs1, x0
  .endm

RVTEST_RV32U
RVTEST_CODE_BEGIN

  la   t0, trap_handler
  csrw mtvec, t0
  li   x28, 0

  li   x20, CFG_BASE
  lw   x7, 28(x20)
  li   x21, CFG_MAGIC
  li   TESTNUM, 2
  bne  x7, x21, fail             # not run under tb_core_isa
  lw   x21, 8(x20)               # HART_ID
  lw   x22, 12(x20)              # M_LEVEL
  lw   x23, 16(x20)              # XAURIGA_EN
  lw   x24, 20(x20)              # HPM_COUNTERS
  lw   x25, 24(x20)              # BOOT_ADDR

  # ---- boot address: the image is linked at BOOT_ADDR and started there ----
  li   TESTNUM, 3
  la   x8, _start
  bne  x8, x25, fail
  auipc x9, 0
  sub  x9, x9, x25
  li   x7, 0x100                 # this auipc is within the first 256 bytes of the image
  bgeu x9, x7, fail

  # ---- identification ----
  li   TESTNUM, 4
  csrr x8, mhartid
  bne  x8, x21, fail

  li   TESTNUM, 5                # misa = MXL | I | M? | X?
  li   x9, 0x40000100
  li   x7, 2
  bne  x22, x7, 1f           # misa.M is set only for the full M, not for Zmmul
  li   x7, 0x1000
  or   x9, x9, x7
1:
  beqz x23, 2f
  li   x7, 0x800000
  or   x9, x9, x7
2:
  csrr x8, misa
  bne  x8, x9, fail

  # ---- multiply: executes with M_LEVEL >= 1, otherwise an illegal instruction ----
  li   TESTNUM, 6
  li   x8, 3
  li   x9, 4
  li   x10, 0
  mv   x27, x28
mul_site:
  mul  x10, x8, x9
  beqz x22, mul_absent
  li   x7, 12
  bne  x10, x7, fail
  bne  x28, x27, fail            # no trap
  j    mul_done
mul_absent:
  bnez x10, fail                 # no result written
  addi x27, x27, 1
  bne  x28, x27, fail
  li   x7, 2
  bne  x29, x7, fail
  la   x7, mul_site
  bne  x30, x7, fail
  lw   x7, 0(x30)
  bne  x31, x7, fail
mul_done:

  # ---- divide: executes only with the full M (level 2), otherwise an illegal instruction ----
  li   TESTNUM, 10
  li   x8, 12
  li   x9, 4
  li   x10, 0
  mv   x27, x28
div_site:
  div  x10, x8, x9
  li   x7, 2
  beq  x22, x7, div_present
  bnez x10, fail                 # no result written
  addi x27, x27, 1
  bne  x28, x27, fail
  li   x7, 2
  bne  x29, x7, fail
  j    div_done
div_present:
  li   x7, 3
  bne  x10, x7, fail
  bne  x28, x27, fail
div_done:

  # ---- Xauriga: executes with XAURIGA_EN, otherwise an illegal instruction ----
  li   TESTNUM, 7
  li   x8, 0xFF
  li   x10, 0
  mv   x27, x28
aur_site:
  aur_cnt x10, x8
  beqz x23, aur_absent
  li   x7, 8
  bne  x10, x7, fail
  bne  x28, x27, fail
  j    aur_done
aur_absent:
  bnez x10, fail
  addi x27, x27, 1
  bne  x28, x27, fail
  li   x7, 2
  bne  x29, x7, fail
aur_done:

  # ---- performance counters: counter i exists exactly when i - 3 < HPM_COUNTERS ----
  li   TESTNUM, 8
  mv   x27, x28
  .irp idx, 3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
  csrr x6, 0xB00 + \idx          # mhpmcounter(idx)
  csrr x6, 0xB80 + \idx          # mhpmcounter(idx)h
  csrr x6, 0x320 + \idx          # mhpmevent(idx)
  .endr
  sub  x8, x28, x27              # traps taken: three CSRs per missing counter
  li   x9, 29
  sub  x9, x9, x24
  slli x10, x9, 1
  add  x9, x9, x10               # 3 * (29 - HPM_COUNTERS)
  bne  x8, x9, fail

  # ---- mcountinhibit has CY and IR (with Zicntr) and one bit per counter ----
  li   TESTNUM, 9
  li   x8, -1
  csrw mcountinhibit, x8
  csrr x8, mcountinhibit
  li   x9, 1
  sll  x9, x9, x24
  addi x9, x9, -1
  slli x9, x9, 3
  lw   x21, 40(x20)             # ZICNTR_EN: CY and IR exist only with Zicntr
  beqz x21, 3f
  ori  x9, x9, 5
3:
  bne  x8, x9, fail
  csrw mcountinhibit, x0

  # ---- Zicntr: mcycle, minstret and the user aliases exist exactly when ZICNTR_EN ----
  li   TESTNUM, 11
  lw   x21, 40(x20)
  mv   x27, x28
  csrr x6, mcycle
  csrr x6, minstret
  csrr x6, cycle
  sub  x8, x28, x27
  li   x9, 0
  bnez x21, 1f
  li   x9, 3
1:
  bne  x8, x9, fail

  # ---- interrupts: mie keeps MSIE, MTIE and MEIE only when IRQ_EN ----
  li   TESTNUM, 12
  lw   x21, 44(x20)
  li   x8, 0x888
  csrw mie, x8
  csrr x9, mie
  bnez x21, 2f
  li   x8, 0
2:
  bne  x9, x8, fail
  csrw mie, x0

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

RVTEST_DATA_END
