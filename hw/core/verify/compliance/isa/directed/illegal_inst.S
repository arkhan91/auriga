# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
#
# Illegal-instruction exceptions: every reserved or unsupported encoding and every
# illegal CSR access traps with mcause 2 and mtval = the instruction word, leaves
# the destination register and memory untouched, and returns after the instruction.
# Legal encodings that look unusual (WFI, FENCE, FENCE.I, read-only CSR reads) do
# not trap, and wrong-path instructions never trap.
#
# Registers: x3 (TESTNUM) and x7 are used by the macros. x24 is the expected
# number of handler entries. x26..x31 belong to the trap handler:
#   x27 mstatus at entry  x28 entry count  x29 mcause  x30 mepc  x31 mtval

#include "riscv_test.h"
#include "test_macros.h"

# Execute one instruction that must trap, then check the trap record. x6 holds a
# sentinel that the instruction must not overwrite.
  .macro ILLEGAL n, insn:vararg
  li   TESTNUM, \n
  la   x20, 1f
  lw   x21, 0(x20)               # expected mtval: the instruction word itself
  li   x6, 0x1234
  addi x24, x24, 1
1:
  \insn
  bne  x28, x24, fail
  li   x7, 2
  bne  x29, x7, fail
  bne  x30, x20, fail
  bne  x31, x21, fail
  li   x7, 0x1234
  bne  x6, x7, fail
  .endm

# Execute one instruction that must not trap.
  .macro LEGAL n, insn:vararg
  li   TESTNUM, \n
  \insn
  bne  x28, x24, fail
  .endm

RVTEST_RV32U
RVTEST_CODE_BEGIN

  la   t0, trap_handler
  csrw mtvec, t0
  li   x28, 0
  li   x24, 0
  la   x10, scratch

  # ---- reserved opcodes and compressed-looking words ----
  ILLEGAL  2, .word 0x00000000
  ILLEGAL  3, .word 0xFFFFFFFF
  ILLEGAL  4, .word 0x0000037F          # unused major opcode
  ILLEGAL  5, .word 0x00000301          # bits [1:0] != 11: a compressed encoding

  # ---- reserved OP / OP-IMM encodings ----
  ILLEGAL  6, .word 0x40002333          # slt with funct7 = 0100000
  ILLEGAL  7, .word 0x80000333          # add with funct7[6] set
  ILLEGAL  8, .word 0x02001313          # slli with a non-zero upper immediate
  ILLEGAL  9, .word 0x60005313          # srli/srai with funct7 = 011xxxx

  # ---- reserved loads, stores, branches, jumps ----
  ILLEGAL 10, .word 0x00006303          # load funct3 = 110 (lwu, RV64)
  ILLEGAL 11, .word 0x00003303          # load funct3 = 011 (ld, RV64)
  ILLEGAL 12, .word 0x00007303          # load funct3 = 111
  ILLEGAL 13, .word 0x00653023          # store funct3 = 011 (sd): must not write memory
  lw   x8, 0(x10)
  bnez x8, fail
  ILLEGAL 14, .word 0x00002063          # branch funct3 = 010
  ILLEGAL 15, .word 0x00001367          # jalr funct3 = 001: must not jump or link

  # ---- reserved SYSTEM and MISC-MEM encodings ----
  ILLEGAL 16, .word 0x10200073          # sret: there is no supervisor mode
  ILLEGAL 17, .word 0x00000373          # ecall with rd != 0
  ILLEGAL 18, .word 0x00004373          # SYSTEM funct3 = 100
  ILLEGAL 19, .word 0x0000230F          # MISC-MEM funct3 = 010

  # ---- illegal CSR accesses: unknown address, write to a read-only CSR ----
  ILLEGAL 20, csrr   x6, 0x7C0
  ILLEGAL 21, csrrw  x6, 0x7C0, x7
  ILLEGAL 22, csrr   x6, sstatus        # no supervisor CSRs
  ILLEGAL 23, csrr   x6, satp
  ILLEGAL 24, csrrw  x6, mhartid, x7    # read-only: any write traps
  ILLEGAL 25, csrrs  x6, mvendorid, x7
  ILLEGAL 26, csrrwi x6, mhartid, 1
  ILLEGAL 27, csrrw  x6, cycle, x7
  ILLEGAL 28, csrr   x6, 0xB07          # mhpmcounter7: only counters 3..6 exist
  ILLEGAL 29, csrr   x6, 0xB9F          # mhpmcounter31h
  ILLEGAL 30, csrr   x6, 0x327          # mhpmevent7
  ILLEGAL 31, csrr   x6, time

  # ---- an illegal CSR write has no effect ----
  li   TESTNUM, 32
  csrwi mscratch, 9
  li   x7, 0
  la   x20, 1f
  lw   x21, 0(x20)
  addi x24, x24, 1
1:
  csrrw x6, 0x7C0, x7
  csrr x8, mscratch
  li   x7, 9
  bne  x8, x7, fail

  # ---- legal look-alikes do not trap ----
  LEGAL 33, wfi
  LEGAL 34, fence
  LEGAL 35, .word 0x0000100F            # fence.i
  LEGAL 36, csrr    x6, mhartid         # reading a read-only CSR is fine
  LEGAL 37, csrrs   x0, mhartid, x0     # no write attempt (rs1 = x0)
  LEGAL 38, csrrsi  x6, mhartid, 0      # no write attempt (immediate 0)
  LEGAL 39, csrrc   x6, mimpid, x0
  LEGAL 40, csrrw   x0, misa, x0        # misa is WARL: the write is ignored
  LEGAL 41, csrr    x6, cycle
  LEGAL 42, csrr    x6, instreth

  # ---- wrong-path instructions never trap ----
  li   TESTNUM, 43
  jal  x0, 1f
  .word 0xFFFFFFFF
  .word 0x00000000
1:
  bne  x28, x24, fail
  li   TESTNUM, 44
  li   x8, 1
  bnez x8, 1f
  .word 0x00000000
  .word 0x00000000
1:
  bne  x28, x24, fail

  # ---- trap state: MIE is saved to MPIE and cleared; mret restores it ----
  li   TESTNUM, 45
  csrsi mstatus, 8
  la   x20, 1f
  lw   x21, 0(x20)
  addi x24, x24, 1
1:
  .word 0x0000037F
  bne  x28, x24, fail
  li   x7, 0x1880                      # MPP = M, MPIE = 1, MIE = 0 inside the handler
  bne  x27, x7, fail
  csrr x8, mstatus
  andi x8, x8, 8
  beqz x8, fail                        # MIE is back after mret
  csrci mstatus, 8

  # ---- an illegal instruction behind a load that waits for the bus ----
  li   TESTNUM, 46
  la   x20, 1f
  addi x24, x24, 1
  lw   x8, 0(x10)
1:
  .word 0x0000037F
  bne  x28, x24, fail
  bne  x30, x20, fail

  # ---- a CSR access that traps does not retire: minstret does not count it ----
  li   TESTNUM, 47
  csrr x12, minstret
  addi x24, x24, 1
  csrr x6, 0x7C0
  csrr x13, minstret
  sub  x13, x13, x12
  li   x7, 10                          # csrr, addi, 8 handler instructions; the trapping csrr is not counted
  bne  x13, x7, fail

  TEST_PASSFAIL

# Handler: record the cause, return address, trap value and mstatus, then resume
# at the instruction after the faulting one.
trap_handler:
  csrr x29, mcause
  csrr x30, mepc
  csrr x31, mtval
  csrr x27, mstatus
  addi x28, x28, 1
  addi x26, x30, 4
  csrw mepc, x26
  mret

RVTEST_CODE_END

  .data
RVTEST_DATA_BEGIN

  TEST_DATA

scratch:
  .word 0

RVTEST_DATA_END
