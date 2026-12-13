# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# Traps and machine interrupts: ECALL/EBREAK entry and return, interrupt masking,
# precise preemption (no instruction is lost or executed twice), cause priority,
# and interrupts arriving during loads, stores, multiplies and taken branches.
#
# tb_core_isa.sv provides the interrupt lines (see IRQ_BASE there):
#   IRQ_BASE + 8n     store d: raise line n after d cycles
#   IRQ_BASE + 8n + 4 store any: lower line n
# with n = 0 external (mcause 11), 1 timer (mcause 7), 2 software (mcause 3).
#
# Registers: x3 (TESTNUM) and x7 are used by the macros. x24..x31 belong to the
# trap handler and to the test harness; the test body uses x5..x6, x8..x23.
#   x28 handler entry count      x29 last mcause     x30 last mepc
#   x25 log pointer (priority test)

#include "riscv_test.h"
#include "test_macros.h"

# The runner defines AURIGA_M_LEVEL (0 none, 1 Zmmul, 2 M): without the instructions the
# loops run the same pipeline pattern with additions.
#if AURIGA_M_LEVEL >= 1
#define MUL_OR_ADD mul
#else
#define MUL_OR_ADD add
#endif
#if AURIGA_M_LEVEL >= 2
#define DIV_OR_ADD div
#else
#define DIV_OR_ADD add
#endif

#define IRQ_BASE      0x3FF00
#define MIE_MEIE      0x800
#define MIE_MSIE      0x008
#define MIE_MTIE      0x080
#define MSTATUS_MIE   0x8

# After an ECALL returns: exactly one more handler entry, and MIE restored.
  .macro ecall_checked
  addi x24, x24, 1
  bne  x28, x24, fail
  csrr x16, mstatus
  andi x16, x16, MSTATUS_MIE
  beqz x16, fail
  .endm

RVTEST_RV32U
RVTEST_CODE_BEGIN

  la   t0, trap_handler
  csrw mtvec, t0
  li   x28, 0
  la   x25, trap_log

  # ---- ECALL: entry, mepc/mcause, return after the instruction ----
  li   TESTNUM, 2
  li   x10, 0
  addi x10, x10, 1
ecall_site:
  ecall
  addi x10, x10, 1
  li   x7, 1
  bne  x28, x7, fail
  li   x7, 11
  bne  x29, x7, fail
  la   x7, ecall_site
  bne  x30, x7, fail
  li   x7, 2
  bne  x10, x7, fail

  # ---- EBREAK ----
  li   TESTNUM, 3
ebreak_site:
  ebreak
  li   x7, 2
  bne  x28, x7, fail
  li   x7, 3
  bne  x29, x7, fail
  la   x7, ebreak_site
  bne  x30, x7, fail

  # ---- Interrupts stay off while mstatus.MIE is clear ----
  li   TESTNUM, 4
  li   t0, MIE_MEIE
  csrs mie, t0
  li   t1, IRQ_BASE
  li   t2, 2
  sw   t2, 0(t1)                 # raise external line in 2 cycles
  li   x10, 0
  .rept 24
  addi x10, x10, 1
  .endr
  li   x7, 2
  bne  x28, x7, fail             # no new handler entry
  li   x7, 24
  bne  x10, x7, fail

  # ---- ... and then fire as soon as it is set; the preempted instruction
  #      runs exactly once after the handler returns ----
  li   TESTNUM, 5
  li   x10, 0
  csrsi mstatus, MSTATUS_MIE
  .rept 32
  addi x10, x10, 1
  .endr
  li   x7, 3
  bne  x28, x7, fail
  li   x7, 0x8000000B
  bne  x29, x7, fail
  li   x7, 32
  bne  x10, x7, fail
  csrci mstatus, MSTATUS_MIE

  # ---- mie gating: MIE set, but the source is not enabled ----
  li   TESTNUM, 6
  li   t0, MIE_MEIE
  csrc mie, t0
  li   t1, IRQ_BASE
  sw   x0, 0(t1)                 # delay 0
  csrsi mstatus, MSTATUS_MIE
  li   x10, 0
  .rept 20
  addi x10, x10, 1
  .endr
  li   x7, 3
  bne  x28, x7, fail
  li   t0, MIE_MEIE
  csrs mie, t0                   # enabling it takes the pending interrupt
  .rept 16
  nop
  .endr
  li   x7, 4
  bne  x28, x7, fail

  # ---- timer and software interrupts ----
  li   TESTNUM, 7
  li   t0, MIE_MTIE
  csrs mie, t0
  li   t1, IRQ_BASE
  li   t2, 3
  sw   t2, 8(t1)                 # timer line
  li   x10, 0
  .rept 24
  addi x10, x10, 1
  .endr
  li   x7, 5
  bne  x28, x7, fail
  li   x7, 0x80000007
  bne  x29, x7, fail
  li   x7, 24
  bne  x10, x7, fail

  li   TESTNUM, 8
  li   t0, MIE_MSIE
  csrs mie, t0
  li   t1, IRQ_BASE
  li   t2, 3
  sw   t2, 16(t1)                # software line
  li   x10, 0
  .rept 24
  addi x10, x10, 1
  .endr
  li   x7, 6
  bne  x28, x7, fail
  li   x7, 0x80000003
  bne  x29, x7, fail
  li   x7, 24
  bne  x10, x7, fail

  # ---- priority: external, then software, then timer ----
  li   TESTNUM, 9
  la   x25, trap_log
  csrci mstatus, MSTATUS_MIE
  li   t1, IRQ_BASE
  sw   x0, 8(t1)
  sw   x0, 16(t1)
  sw   x0, 0(t1)
  .rept 12
  nop
  .endr
  csrsi mstatus, MSTATUS_MIE     # all three pending at once
  .rept 40
  nop
  .endr
  li   x7, 9
  bne  x28, x7, fail
  la   x8, trap_log
  lw   x9, 0(x8)
  li   x7, 0x8000000B
  bne  x9, x7, fail
  lw   x9, 4(x8)
  li   x7, 0x80000003
  bne  x9, x7, fail
  lw   x9, 8(x8)
  li   x7, 0x80000007
  bne  x9, x7, fail

  # ---- stress: an interrupt at every phase of a loop with loads, stores,
  #      multiplies and taken branches. The arithmetic result must be exact. ----
  li   TESTNUM, 10
  li   x10, 0                    # i
  li   x11, 40                   # iterations
  li   x12, 0                    # running sum
  mv   x24, x28                  # handler entries so far
  la   x13, scratch
  li   x14, IRQ_BASE
stress_loop:
  la   x25, trap_log             # the handler logs every entry; keep it in bounds
  andi x15, x10, 15
  addi x15, x15, 1
  sw   x15, 0(x14)               # raise the external line after 1..16 cycles
  add  x12, x12, x10
  sw   x12, 0(x13)
  lw   x16, 0(x13)
  MUL_OR_ADD x17, x16, x16
  addi x24, x24, 1
spin:
  blt  x28, x24, spin
  addi x10, x10, 1
  blt  x10, x11, stress_loop
  li   x7, 780                   # 0 + 1 + ... + 39
  bne  x12, x7, fail
  li   x7, 49
  bne  x28, x7, fail

  # ---- ECALL next to instructions that stall the pipeline. The trap must be
  #      taken exactly once (mstatus.MIE is saved to MPIE a single time), so
  #      MIE is set again after every return. ----
  li   TESTNUM, 11
  li   x11, 7
  li   x12, 3
  la   x13, scratch
  mv   x24, x28
  lw   x16, 0(x13)
  ecall
  ecall_checked
  sw   x12, 0(x13)
  ecall
  ecall_checked
  MUL_OR_ADD x16, x11, x12
  ecall
  ecall_checked
  DIV_OR_ADD x16, x11, x12
  ecall
  ecall_checked
  lw   x16, 0(x13)
  lw   x17, 0(x13)
  ecall
  ecall_checked

  # ---- An interrupt can land on any phase of a short loop, including the
  #      cycle in which a taken branch is redirecting fetch. The loop count must
  #      come out exact: a wrong return address would end it early. ----
  li   TESTNUM, 12
  li   x10, 0
  li   x20, 0
  li   x21, 16
  li   x14, IRQ_BASE
  mv   x24, x28
tight_outer:
  la   x25, trap_log
  addi x15, x20, 1               # delay k + 1: every phase of the loop is hit
  sw   x15, 0(x14)
  li   x17, 0
  li   x18, 24
tight_inner:
  addi x10, x10, 1
  addi x17, x17, 1
  blt  x17, x18, tight_inner
  addi x24, x24, 1
tight_wait:
  blt  x28, x24, tight_wait
  addi x20, x20, 1
  blt  x20, x21, tight_outer
  li   x7, 384                   # 16 * 24
  bne  x10, x7, fail

  TEST_PASSFAIL

# Trap handler: x28 counts entries, x29/x30 record mcause/mepc. An exception
# returns after the faulting instruction; an interrupt returns to the preempted
# instruction. The interrupt line named by mcause is acknowledged, and the cause
# is appended to the log at x25 (used by the priority test).
trap_handler:
  csrr x29, mcause
  csrr x30, mepc
  addi x28, x28, 1
  bgez x29, handler_exception
  sw   x29, 0(x25)
  addi x25, x25, 4
  li   x31, IRQ_BASE
  andi x26, x29, 31
  li   x27, 11
  beq  x26, x27, ack_external
  li   x27, 7
  beq  x26, x27, ack_timer
  sw   x0, 20(x31)
  j    handler_return
ack_external:
  sw   x0, 4(x31)
  j    handler_return
ack_timer:
  sw   x0, 12(x31)
handler_return:
  lw   x31, 4(x31)               # read back so the acknowledge has completed
  mret
handler_exception:
  addi x30, x30, 4
  csrw mepc, x30
  addi x30, x30, -4
  mret

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

trap_log:
  .word 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
  .word 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
scratch:
  .word 0

RVTEST_DATA_END
