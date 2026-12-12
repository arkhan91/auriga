# Auriga Core CSR Reference

Control and status registers of the Auriga core, as implemented by
[`csr_unit.sv`](../rtl/csr_unit.sv). The core runs only in machine mode, so every
CSR is a machine-level register or a read-only user-level alias. Instruction
semantics are in [`isa_reference.md`](isa_reference.md) Section 6; interrupts and
traps in [`riscv_spec.md`](riscv_spec.md) Section 7.

## 1. Access rules

* **One access per cycle**, from the execute stage. The CSR is read in the cycle in
  which the instruction executes and written at the end of that cycle, so the next
  instruction sees the new value. The read value is the value before the write.
* **Write operand.** For CSRRW, CSRRS, CSRRC the operand is the forwarded `rs1`
  value; for CSRRWI, CSRRSI, CSRRCI it is the zero-extended 5-bit immediate. The new
  value is `operand` (RW), `old | operand` (RS) or `old & ~operand` (RC), then the
  register's WARL mask is applied.
* **Write attempt.** CSRRW and CSRRWI always attempt a write; CSRRS, CSRRC,
  CSRRSI and CSRRCI only when `rs1` / `uimm` is non-zero.
* **Illegal access.** An access to an address that does not exist, or a write
  attempt to a CSR whose address bits `[11:10]` are `11` (read-only), raises an
  illegal-instruction exception (`mcause = 2`, `mtval` = the instruction word). The
  CSR is unchanged and `rd` is not written. Such an instruction does not retire.
* **Reset.** All CSRs reset asynchronously with `arst_ni`; reset values are in the
  tables below.
* Not implemented: supervisor and user-mode CSRs, `mstatush`, `medeleg`/`mideleg`,
  `mcounteren`, PMP, debug CSRs (`dcsr` and `dpc` are reachable only through the
  JTAG debug module), `time`, and the user `hpmcounter` aliases.

## 2. Register map

| Address | Name | Access | Reset | Description |
|---|---|---|---|---|
| `0x300` | `mstatus` | RW (WARL) | `0x00001800` | Machine status: `MIE`, `MPIE`, `MPP` |
| `0x301` | `misa` | RO (writes ignored) | `0x40801100` | ISA description |
| `0x304` | `mie` | RW (WARL) | 0 | Interrupt enables |
| `0x305` | `mtvec` | RW (WARL) | 0 | Trap vector base and mode |
| `0x320` | `mcountinhibit` | RW (WARL) | 0 | Counter inhibit |
| `0x323`-`0x33F` | `mhpmevent3`-`mhpmevent31` | RW (WARL) | 0 | Event selectors (first `HPM_COUNTERS` exist) |
| `0x340` | `mscratch` | RW | 0 | Scratch |
| `0x341` | `mepc` | RW (WARL) | 0 | Exception program counter |
| `0x342` | `mcause` | RW | 0 | Trap cause |
| `0x343` | `mtval` | RW | 0 | Trap value |
| `0x344` | `mip` | RO (writes ignored) | live | Pending interrupts |
| `0xB00` | `mcycle` | RW | 0 | Cycle counter, low |
| `0xB02` | `minstret` | RW | 0 | Retired instructions, low |
| `0xB03`-`0xB1F` | `mhpmcounter3`-`mhpmcounter31` | RW | 0 | Event counters, low |
| `0xB80` | `mcycleh` | RW | 0 | Cycle counter, high |
| `0xB82` | `minstreth` | RW | 0 | Retired instructions, high |
| `0xB83`-`0xB9F` | `mhpmcounter3h`-`mhpmcounter31h` | RW | 0 | Event counters, high |
| `0xC00` | `cycle` | RO | live | Alias of `mcycle` |
| `0xC02` | `instret` | RO | live | Alias of `minstret` |
| `0xC80` | `cycleh` | RO | live | Alias of `mcycleh` |
| `0xC82` | `instreth` | RO | live | Alias of `minstreth` |
| `0xF11` | `mvendorid` | RO | 0 | Vendor id (not assigned) |
| `0xF12` | `marchid` | RO | 0 | Architecture id (not assigned) |
| `0xF13` | `mimpid` | RO | `0x00010000` | Implementation revision 1.0 |
| `0xF14` | `mhartid` | RO | `HART_ID` | Hart id (parameter) |
| `0xF15` | `mconfigptr` | RO | 0 | No configuration structure |

`mstatus` reads `0x00001800` after reset: `MPP` is hard-wired to `11` and the two
writable bits reset to 0.

## 3. Trap and status CSRs

### 3.1 `mstatus` (0x300)

| Bits | Name | Access | Description |
|---|---|---|---|
| 31:13 | - | 0 | Reserved |
| 12:11 | `MPP` | RO = `11` | Previous privilege: machine only |
| 10:8 | - | 0 | Reserved |
| 7 | `MPIE` | RW | `MIE` before the last trap; restored to `MIE` by `MRET` |
| 6:4 | - | 0 | Reserved |
| 3 | `MIE` | RW | Global machine interrupt enable |
| 2:0 | - | 0 | Reserved |

Trap entry: `MPIE = MIE; MIE = 0`. `MRET`: `MIE = MPIE; MPIE = 1`. Exceptions
(ECALL, EBREAK, illegal instruction) are always taken regardless of `MIE`.
`mstatus` after writing all ones reads `0x00001888`.

### 3.2 `misa` (0x301)

| Bits | Name | Value | Description |
|---|---|---|---|
| 31:30 | `MXL` | `01` | XLEN = 32 |
| 23 | `X` | `XAURIGA_EN` | Non-standard extensions present (Xauriga) |
| 12 | `M` | `M_EXT_EN` | Integer multiply/divide |
| 8 | `I` | 1 | RV32I base |
| others | | 0 | No `A`, `C`, `F`, `D`, `S`, `U` |

Writes are ignored (a legal WARL behavior): the supported set is fixed at
elaboration. With the defaults `misa = 0x40801100`.

### 3.3 `mie` (0x304) and `mip` (0x344)

| Bit | Name | `mie` | `mip` | Meaning |
|---|---|---|---|---|
| 11 | `MEIE` / `MEIP` | RW | RO | Machine external interrupt (`irq_external_i`) |
| 7 | `MTIE` / `MTIP` | RW | RO | Machine timer interrupt (`irq_timer_i`) |
| 3 | `MSIE` / `MSIP` | RW | RO | Machine software interrupt (`irq_software_i`) |

All other bits read 0 and ignore writes. `mip` mirrors the three input levels in
the same cycle; the core cannot clear them, the source must. A write to `mip` is
legal and has no effect.

### 3.4 `mtvec` (0x305)

| Bits | Name | Description |
|---|---|---|
| 31:2 | `BASE` | Trap vector base (word address) |
| 1 | - | Reads 0 (modes 2 and 3 are reserved) |
| 0 | `MODE` | 0 = direct: all traps go to `BASE`. 1 = vectored: interrupts go to `BASE + 4 * cause`, exceptions to `BASE` |

Reset value 0: a trap taken before software sets `mtvec` jumps to address
`0x00000000`.

### 3.5 `mscratch` (0x340), `mepc` (0x341), `mcause` (0x342), `mtval` (0x343)

| Register | Behavior |
|---|---|
| `mscratch` | 32 read/write bits, no hardware effect |
| `mepc` | Bits `[1:0]` read 0 (`IALIGN = 32`). Set by hardware on a trap to the address of the interrupted or faulting instruction; `MRET` continues there. For an interrupt the preempted instruction has not executed and runs after `MRET`; for ECALL/EBREAK software normally adds 4 |
| `mcause` | Bit 31 = interrupt flag; bits `[4:0]` = code; the other bits are zero on hardware writes but readable and writable by software |
| `mtval` | Illegal instruction: the instruction word. ECALL, EBREAK and interrupts: 0 |

Trap causes:

| Interrupt | Code | Source | Exception | Code |
|---|---|---|---|---|
| 1 | 3 | Machine software (`irq_software_i`) | 0 | not raised (no misalignment check) |
| 1 | 7 | Machine timer (`irq_timer_i`) | 2 | Illegal instruction |
| 1 | 11 | Machine external (`irq_external_i`) | 3 | Breakpoint (EBREAK) |
| | | | 11 | Environment call from M-mode (ECALL) |

When several interrupts are pending the priority is external, software, timer.

## 4. Counters and performance monitors

### 4.1 Fixed counters

| Counter | Counts | Notes |
|---|---|---|
| `mcycle`/`mcycleh` | every clock cycle after reset | includes stalls, bubbles, debug halt |
| `minstret`/`minstreth` | instructions that retire | an instruction retires when it leaves the execute stage without trapping. ECALL, EBREAK, illegal instructions and interrupt-preempted instructions do not retire; MRET and CSR instructions do. A CSR write to the counter wins over the increment of the same instruction |

Both are 64 bits; the low half rolls into the high half. `cycle`, `cycleh`,
`instret`, `instreth` read the same values (read-only). Because the CSR is read as
the instruction executes, `csrr a, minstret` then `n` instructions then
`csrr b, minstret` gives `b - a = n + 1`.

### 4.2 Programmable counters

`HPM_COUNTERS` (0 to 29, default 4) counters `mhpmcounter3` to
`mhpmcounter(2 + HPM_COUNTERS)`, each 64 bits, each with a selector
`mhpmeventN`. A counter increments in every cycle in which **at least one**
selected event is active, so two selected events in one cycle count once. A counter
whose selector is 0 holds its value. An access to a counter or selector beyond
`HPM_COUNTERS` is an illegal CSR access.

`mhpmeventN` selects events by bit; bits above 12 read 0.

| Bit | Event | Active in the cycle when |
|---|---|---|
| 0 | Retired instruction | an instruction retires |
| 1 | Load | a load retires |
| 2 | Store | a store retires |
| 3 | Conditional branch | a conditional branch retires (taken or not) |
| 4 | Taken control transfer | a taken branch, JAL or JALR redirects fetch |
| 5 | Multiply/divide | an M-extension instruction retires |
| 6 | Load-use bubble | the pipeline inserts a bubble because the next instruction needs a load result |
| 7 | Data wait | the core holds a load/store request that is not yet granted |
| 8 | Multiply/divide wait | the multiplier/divider freezes the pipeline |
| 9 | Instruction wait | a fetch request is outstanding and not granted |
| 10 | Exception | ECALL, EBREAK, illegal instruction or illegal CSR access is taken |
| 11 | Interrupt | an interrupt is taken |
| 12 | CSR | a CSR instruction retires |

Event 6 depends on instruction timing: with instruction-side wait states the
consumer may not be fetched when the load leaves decode, in which case no bubble is
needed and none is counted.

### 4.3 `mcountinhibit` (0x320)

| Bit | Name | Description |
|---|---|---|
| 0 | `CY` | Stops `mcycle` |
| 2 | `IR` | Stops `minstret` |
| `3 + n` | `HPMn` | Stops `mhpmcounter(3 + n)` for `n < HPM_COUNTERS` |
| others | | Read 0, ignore writes |

A bit takes effect from the cycle after the write. With four counters the writable
mask is `0x0000007D`.

### 4.4 Example

Count loads, stores and taken branches in a code region and read the results:

```asm
    # counter 3 = loads, 4 = stores, 5 = taken control transfers
    csrw  mhpmcounter3, x0
    csrw  mhpmcounter4, x0
    csrw  mhpmcounter5, x0
    li    t0, 1 << 1                 # EV_LOAD
    csrw  mhpmevent3, t0
    li    t0, 1 << 2                 # EV_STORE
    csrw  mhpmevent4, t0
    li    t0, 1 << 4                 # EV_REDIRECT
    csrw  mhpmevent5, t0
    # ... code under measurement ...
    csrw  mhpmevent3, x0             # stop
    csrw  mhpmevent4, x0
    csrw  mhpmevent5, x0
    csrr  a0, mhpmcounter3
    csrr  a1, mhpmcounter4
    csrr  a2, mhpmcounter5
```

Counters count from the cycle after their selector is written and stop in the cycle
after it is cleared, so the CSR instructions that arm or stop a counter may
themselves be counted by it; [`hpm.S`](../verify/compliance/isa/directed/hpm.S) derives
exact counts including those instructions.

## 5. Identification

| Register | Value | Meaning |
|---|---|---|
| `mvendorid` | 0 | Not registered with a vendor id |
| `marchid` | 0 | Not registered with an architecture id |
| `mimpid` | `0x00010000` | Implementation revision 1.0 |
| `mhartid` | `HART_ID` | Hart id; 0 in the SoC |
| `mconfigptr` | 0 | No configuration data structure |

## 6. Verification

[`csr_access.S`](../verify/compliance/isa/directed/csr_access.S) checks the WARL
masks, all CSR instruction forms, the identification registers, 64-bit counters and
`mcountinhibit`; [`illegal_inst.S`](../verify/compliance/isa/directed/illegal_inst.S)
checks the illegal-access rules; [`hpm.S`](../verify/compliance/isa/directed/hpm.S)
checks every event; [`config.S`](../verify/compliance/isa/directed/config.S) checks
`HART_ID`, `misa` and which counters exist for `HPM_COUNTERS` = 0, 1, 2 and 29.
Run commands are in [`verify_spec.md`](verify_spec.md).
