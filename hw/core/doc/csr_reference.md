# Auriga Core CSR Reference

Control and status registers of the Auriga core, as implemented by
[`csr_unit.sv`](../rtl/csr_unit.sv). The core runs only in machine mode, so every CSR is
a machine-level register or a read-only user-level alias. Each register has a box with
its address, access, reset value, bit-field map, field descriptions and typical use.
Instruction semantics are in [`isa_reference.md`](isa_reference.md); interrupts and
traps in [`riscv_spec.md`](riscv_spec.md) Section 7. The register definitions follow the
RISC-V Privileged specification ([references](riscv_spec.md#14-references)); this page
documents the Auriga subset, its WARL choices and its performance monitors.

**Availability.** The CSRs exist only when the core is built with Zicsr (`ZICSR_EN`: every
profile except smallest; see [`configuration.md`](configuration.md)). `mcycle`, `minstret`
and their user aliases need `ZICNTR_EN` (medium, performance, full). The interrupt CSRs
`mie` and `mip` are hard-wired to zero when `IRQ_EN = 0`. `mhpmcounterN` and `mhpmeventN`
exist for the first `HPM_COUNTERS` counters (0, 0, 2, 8, 29 in the smallest, small, medium,
performance and full profiles). `mtvec` resets to the `TRAP_ADDR` parameter (default 0).

## 1. Access rules

* **One access per cycle**, from the execute stage. The CSR is read in the cycle in
  which the instruction executes and written at the end of that cycle, so the next
  instruction sees the new value. The read value is the value before the write.
* **Write operand.** For CSRRW, CSRRS, CSRRC the operand is the forwarded `rs1` value;
  for CSRRWI, CSRRSI, CSRRCI it is the zero-extended 5-bit immediate. The new value is
  `operand` (RW), `old | operand` (RS) or `old & ~operand` (RC), then the register's
  WARL mask is applied.
* **Write attempt.** CSRRW and CSRRWI always attempt a write; CSRRS, CSRRC, CSRRSI and
  CSRRCI only when `rs1` / `uimm` is non-zero.
* **Illegal access.** An access to an address that does not exist, or a write attempt to
  a CSR whose address bits `[11:10]` are `11` (read-only), raises an
  illegal-instruction exception (`mcause = 2`, `mtval` = the instruction word). The CSR
  is unchanged and `rd` is not written. Such an instruction does not retire.
* **Reset.** All CSRs reset asynchronously with `arst_ni`; reset values are in the boxes.
* Not implemented: supervisor and user-mode CSRs, `mstatush`, `medeleg`/`mideleg`,
  `mcounteren`, PMP, debug CSRs (`dcsr` and `dpc` are kept by the JTAG debug module; the
  other CSRs are readable and writable through it while the core is halted), `time`, and
  the user `hpmcounter` aliases.

## 2. CSR address encoding

The 12-bit CSR address in `inst[31:20]` is structured as follows.

| 11:10 | 9:8 | 7:0 |
|:-:|:-:|:-:|
| *access* | *privilege* | *register number* |

| `[11:10]` | Meaning | `[9:8]` | Lowest privilege |
|---|---|---|---|
| `00`, `01`, `10` | read/write | `00` | user |
| `11` | read-only | `01` | supervisor |
| | | `11` | machine |

Every writable Auriga CSR has privilege bits `11` (machine). The read-only aliases
`cycle`, `instret`, `cycleh`, `instreth` (`0xC..`) have privilege bits `00`; since the
core is machine-only they are always accessible.

## 3. Register map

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

## 4. Register definitions

In a bit map, a bold name is a field, `0` is a reserved bit that reads zero and ignores
writes. Access codes: **RW** read/write, **RO** read-only, **WARL** write any value, read
a legal value.

<!-- BEGIN GENERATED: csr_boxes -->
#### mstatus

**Machine status** &nbsp;|&nbsp; address `0x300` &nbsp;|&nbsp; RW (WARL) &nbsp;|&nbsp; reset `0x00001800`

| 31:13 | 12:11 | 10:8 | 7 | 6:4 | 3 | 2:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| 0 | **MPP** | 0 | **MPIE** | 0 | **MIE** | 0 |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 12:11 | `MPP` | RO | 11 | Previous privilege level. Always machine mode, so it reads `11`. |
| 7 | `MPIE` | RW | 0 | Interrupt enable before the last trap. Trap entry sets `MPIE = MIE`; `MRET` sets `MIE = MPIE` and `MPIE = 1`. |
| 3 | `MIE` | RW | 0 | Global machine interrupt enable. Cleared by every trap; exceptions are taken whatever its value. |

**Use.** Enable or disable interrupts globally. All other bits read 0 and ignore writes, so writing all ones reads back `0x00001888`.

```asm
csrsi mstatus, 8        # enable machine interrupts (MIE = 1)
csrci mstatus, 8        # disable them
```

#### misa

**ISA and extensions** &nbsp;|&nbsp; address `0x301` &nbsp;|&nbsp; RO (writes ignored) &nbsp;|&nbsp; reset `0x40801100` (performance and full profiles)

| 31:30 | 29:24 | 23 | 22:13 | 12 | 11:9 | 8 | 7:5 | 4 | 3:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| **MXL** | 0 | **X** | 0 | **M** | 0 | **I** | 0 | **E** | 0 |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:30 | `MXL` | RO | 01 | Machine XLEN: 1 = 32 bits. |
| 23 | `X` | RO | `XAURIGA_EN` | Non-standard extensions present (Xauriga). |
| 12 | `M` | RO | `M_LEVEL == 2` | Integer multiply/divide. Set only for the full M; Zmmul (`M_LEVEL = 1`) is not advertised. |
| 8 | `I` | RO | `!RV32E_EN` | RV32I base ISA. |
| 4 | `E` | RO | `RV32E_EN` | RV32E base ISA (16 registers); `I` is then 0. |

**Use.** Discover the implemented ISA. The set is fixed at elaboration by the core profile and knobs; writes are ignored (legal WARL). No `A`, `C`, `F`, `D`, `S` or `U`. The CSRs exist only when `ZICSR_EN` is set (all profiles except smallest).

```asm
csrr  t0, misa
srli  t0, t0, 12
andi  t0, t0, 1        # t0 = M extension present
```

#### mie

**Machine interrupt enable** &nbsp;|&nbsp; address `0x304` &nbsp;|&nbsp; RW (WARL) &nbsp;|&nbsp; reset `0x00000000`

| 31:12 | 11 | 10:8 | 7 | 6:4 | 3 | 2:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| 0 | **MEIE** | 0 | **MTIE** | 0 | **MSIE** | 0 |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 11 | `MEIE` | RW | 0 | Machine external interrupt enable (`irq_external_i`). |
| 7 | `MTIE` | RW | 0 | Machine timer interrupt enable (`irq_timer_i`). |
| 3 | `MSIE` | RW | 0 | Machine software interrupt enable (`irq_software_i`). |

**Use.** Select which interrupt sources may interrupt the core; a source is taken when its bit is set here, it is pending in `mip` and `mstatus.MIE = 1`.

```asm
li   t0, (1 << 11) | (1 << 7)
csrs mie, t0           # enable external and timer interrupts
```

#### mip

**Machine interrupt pending** &nbsp;|&nbsp; address `0x344` &nbsp;|&nbsp; RO (writes ignored) &nbsp;|&nbsp; reset live inputs

| 31:12 | 11 | 10:8 | 7 | 6:4 | 3 | 2:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| 0 | **MEIP** | 0 | **MTIP** | 0 | **MSIP** | 0 |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 11 | `MEIP` | RO | input | External interrupt request (`irq_external_i`). |
| 7 | `MTIP` | RO | input | Timer interrupt request (`irq_timer_i`). |
| 3 | `MSIP` | RO | input | Software interrupt request (`irq_software_i`). |

**Use.** Observe the interrupt request levels. They mirror the inputs in the same cycle; the core cannot clear them, the source must.

```asm
csrr t0, mip           # poll pending interrupts
```

#### mtvec

**Trap vector base address** &nbsp;|&nbsp; address `0x305` &nbsp;|&nbsp; RW (WARL) &nbsp;|&nbsp; reset `0x00000000`

| 31:2 | 1 | 0 |
|:-:|:-:|:-:|
| **BASE** | **-** | **MODE** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:2 | `BASE` | RW | 0 | Word address of the trap handler or vector table. |
| 1 | `-` | RO | 0 | Reads 0 (modes 2 and 3 are reserved). |
| 0 | `MODE` | RW | 0 | 0 = direct: every trap goes to `BASE`. 1 = vectored: interrupts go to `BASE + 4 * cause`, exceptions to `BASE`. |

**Use.** Tell the core where to jump on a trap. A trap taken before software sets it jumps to address 0. With vectored mode, entries for causes 3, 7 and 11 are at `BASE + 0x0C`, `+0x1C` and `+0x2C`.

```asm
la   t0, trap_entry
csrw mtvec, t0          # direct mode
# vectored: la t0, vector_table ; ori t0, t0, 1 ; csrw mtvec, t0
```

#### mscratch

**Machine scratch** &nbsp;|&nbsp; address `0x340` &nbsp;|&nbsp; RW &nbsp;|&nbsp; reset `0x00000000`

| 31:0 |
|:-:|
| **mscratch** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:0 | `mscratch` | RW | 0 | 32 read/write bits with no hardware effect. |

**Use.** Free storage for the trap handler, typically a pointer to a save area, so that a handler can free one register with `csrrw sp, mscratch, sp`.

#### mepc

**Machine exception program counter** &nbsp;|&nbsp; address `0x341` &nbsp;|&nbsp; RW (WARL) &nbsp;|&nbsp; reset `0x00000000`

| 31:2 | 1:0 |
|:-:|:-:|
| **mepc** | **-** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:2 | `mepc` | RW | 0 | Address of the interrupted or faulting instruction (word aligned). |
| 1:0 | `-` | RO | 0 | Always 0 (`IALIGN = 32`). |

**Use.** Where `MRET` returns. For an interrupt it is the preempted instruction, which has not executed and runs after `MRET`; for ECALL, EBREAK and illegal instructions it is the instruction itself, so a handler that should skip it adds 4.

```asm
csrr t1, mepc
addi t1, t1, 4
csrw mepc, t1         # skip the ECALL on return
```

#### mcause

**Machine trap cause** &nbsp;|&nbsp; address `0x342` &nbsp;|&nbsp; RW &nbsp;|&nbsp; reset `0x00000000`

| 31 | 30:5 | 4:0 |
|:-:|:-:|:-:|
| **Interrupt** | **-** | **Code** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31 | `Interrupt` | RW | 0 | 1 if the trap is an interrupt, 0 for an exception. |
| 30:5 | `-` | RW | 0 | Zero when written by hardware. |
| 4:0 | `Code` | RW | 0 | Trap code (below). |

**Use.** Identify the trap source. Codes: interrupt 3 machine software, 7 machine timer, 11 machine external; exception 2 illegal instruction, 3 breakpoint, 11 environment call from M-mode. When several interrupts are pending the priority is external, software, timer.

```asm
csrr t0, mcause
bgez t0, exception     # bit 31 clear: exception
```

#### mtval

**Machine trap value** &nbsp;|&nbsp; address `0x343` &nbsp;|&nbsp; RW &nbsp;|&nbsp; reset `0x00000000`

| 31:0 |
|:-:|
| **mtval** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:0 | `mtval` | RW | 0 | Trap-specific information. |

**Use.** Illegal instruction (including illegal CSR access): the instruction word. ECALL, EBREAK and interrupts: 0.

#### mcycle, mcycleh

**Cycle counter (low and high halves)** &nbsp;|&nbsp; address `0xB00 / 0xB80` &nbsp;|&nbsp; RW &nbsp;|&nbsp; reset `0`

| 31:0 |
|:-:|
| **mcycle[31:0] / mcycle[63:32]** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:0 | `mcycle[31:0] / mcycle[63:32]` | RW | 0 | `mcycle` (0xB00) holds the low half and `mcycleh` (0xB80) the high half of the 64-bit count. |

**Use.** Counts every clock cycle after reset, including stalls, bubbles and debug halt, unless `mcountinhibit.CY` is set. Read-only aliases: `cycle` (`0xC00`) and `cycleh` (`0xC80`).

```asm
# 64-bit read without tearing
1: csrr t1, mcycleh
   csrr t0, mcycle
   csrr t2, mcycleh
   bne  t1, t2, 1b
```

#### minstret, minstreth

**Retired-instruction counter (low and high halves)** &nbsp;|&nbsp; address `0xB02 / 0xB82` &nbsp;|&nbsp; RW &nbsp;|&nbsp; reset `0`

| 31:0 |
|:-:|
| **minstret[31:0] / minstret[63:32]** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:0 | `minstret[31:0] / minstret[63:32]` | RW | 0 | `minstret` (0xB02) low half, `minstreth` (0xB82) high half. |

**Use.** Counts instructions that leave the execute stage without trapping. ECALL, EBREAK, illegal instructions and interrupt-preempted instructions do not count; `MRET` and CSR instructions do. A CSR write to the counter wins over the increment of the same instruction. Read-only aliases: `instret` (`0xC02`) and `instreth` (`0xC82`).

```asm
csrr a, minstret
# ... n instructions ...
csrr b, minstret       # b - a = n + 1
```

#### mhpmcounter3 ... mhpmcounter31, mhpmcounter3h ... mhpmcounter31h

**Programmable event counters (low and high halves)** &nbsp;|&nbsp; address `0xB03 - 0xB1F / 0xB83 - 0xB9F` &nbsp;|&nbsp; RW &nbsp;|&nbsp; reset `0`

| 31:0 |
|:-:|
| **count[31:0] / count[63:32]** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:0 | `count[31:0] / count[63:32]` | RW | 0 | `mhpmcounterN` (0xB00 + N) low half and `mhpmcounterNh` (0xB80 + N) high half for N = 3 .. 2 + `HPM_COUNTERS`. |

**Use.** Each counter increments in every cycle in which at least one event selected in `mhpmeventN` is active. Counters beyond `HPM_COUNTERS` do not exist: access is an illegal CSR access.

#### mhpmevent3 ... mhpmevent31

**Event selectors** &nbsp;|&nbsp; address `0x323 - 0x33F` &nbsp;|&nbsp; RW (WARL) &nbsp;|&nbsp; reset `0x00000000`

| 31:14 | 13:0 |
|:-:|:-:|
| 0 | **events** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 13:0 | `events` | RW | 0 | One bit per event (table in Section 5). Bits above 13 read 0. |

**Use.** Select the events counted by `mhpmcounterN`. A selector of 0 holds the counter. Several events selected together count a cycle once.

#### mcountinhibit

**Counter inhibit** &nbsp;|&nbsp; address `0x320` &nbsp;|&nbsp; RW (WARL) &nbsp;|&nbsp; reset `0x00000000`

| 31:3 | 2 | 1 | 0 |
|:-:|:-:|:-:|:-:|
| **HPM** | **IR** | **-** | **CY** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:3 | `HPM` | RW | 0 | Bit `3 + n` stops `mhpmcounter(3 + n)`; only bits for existing counters are implemented (mask `0x7D` with four counters). |
| 2 | `IR` | RW | 0 | Stops `minstret`. |
| 1 | `-` | RO | 0 | Reads 0 (no `time` counter). |
| 0 | `CY` | RW | 0 | Stops `mcycle`. |

**Use.** Freeze counters to take an exact measurement or save power in a counter-heavy build. A change takes effect from the cycle after the write.

```asm
csrwi mcountinhibit, 1   # stop mcycle
csrw   mcountinhibit, x0  # run all counters
```

#### mvendorid

**Vendor id** &nbsp;|&nbsp; address `0xF11` &nbsp;|&nbsp; RO &nbsp;|&nbsp; reset `0`

| 31:0 |
|:-:|
| **mvendorid** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:0 | `mvendorid` | RO | 0 | Not assigned. |

**Use.** Identification.

#### marchid

**Architecture id** &nbsp;|&nbsp; address `0xF12` &nbsp;|&nbsp; RO &nbsp;|&nbsp; reset `0`

| 31:0 |
|:-:|
| **marchid** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:0 | `marchid` | RO | 0 | Not assigned. |

**Use.** Identification.

#### mimpid

**Implementation id** &nbsp;|&nbsp; address `0xF13` &nbsp;|&nbsp; RO &nbsp;|&nbsp; reset `0x00010000`

| 31:0 |
|:-:|
| **mimpid** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:0 | `mimpid` | RO | `0x00010000` | Implementation revision 1.0. |

**Use.** Identification.

#### mhartid

**Hart id** &nbsp;|&nbsp; address `0xF14` &nbsp;|&nbsp; RO &nbsp;|&nbsp; reset `HART_ID`

| 31:0 |
|:-:|
| **mhartid** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:0 | `mhartid` | RO | `HART_ID` | Hart number (parameter; 0 in the SoC). |

**Use.** Identify the hart in multi-hart code. The core is single-hart.

#### mconfigptr

**Configuration pointer** &nbsp;|&nbsp; address `0xF15` &nbsp;|&nbsp; RO &nbsp;|&nbsp; reset `0`

| 31:0 |
|:-:|
| **mconfigptr** |

| Bits | Field | Access | Reset | Description |
|---|---|---|---|---|
| 31:0 | `mconfigptr` | RO | 0 | No configuration data structure. |

**Use.** Identification.
<!-- END GENERATED: csr_boxes -->

## 5. Performance monitors

### 5.1 Counter behavior

| Counter | Counts | Notes |
|---|---|---|
| `mcycle`/`mcycleh` | every clock cycle after reset | includes stalls, bubbles, debug halt |
| `minstret`/`minstreth` | instructions that retire | an instruction retires when it leaves the execute stage without trapping |
| `mhpmcounterN`/`N h` | selected events | `HPM_COUNTERS` (0 to 29; 0, 0, 2, 8, 29 by profile) counters starting at `mhpmcounter3` |

All counters are 64 bits; the low half rolls into the high half. Because a CSR is read
as the instruction executes, `csrr a, minstret`, `n` instructions, `csrr b, minstret`
gives `b - a = n + 1`.

A programmable counter increments in every cycle in which **at least one** selected
event is active, so two events selected together that occur in the same cycle count
once. A counter whose selector is 0 holds its value. An access to a counter or selector
beyond `HPM_COUNTERS` is an illegal CSR access.

### 5.2 Events

`mhpmeventN` selects events by bit; bits above 13 read 0.

| Bit | Event | Active in the cycle when |
|---|---|---|
| 0 | Retired instruction | an instruction retires |
| 1 | Load | a load retires |
| 2 | Store | a store retires |
| 3 | Conditional branch | a conditional branch retires (taken or not) |
| 4 | Taken control transfer | a taken branch, JAL or JALR completes |
| 5 | Multiply/divide | an M-extension instruction retires |
| 6 | Load-use bubble | the pipeline inserts a bubble because the next instruction needs a load result |
| 7 | Data wait | the core holds a load/store request that is not yet granted |
| 8 | Multiply/divide wait | the multiplier/divider freezes the pipeline |
| 9 | Instruction wait | a fetch request is outstanding and not granted |
| 10 | Exception | ECALL, EBREAK, illegal instruction or illegal CSR access is taken |
| 11 | Interrupt | an interrupt is taken |
| 12 | CSR | a CSR instruction retires |
| 13 | Branch misprediction | execute redirects fetch because the predicted next address was wrong; without a predictor, every taken control transfer |

Event 6 depends on instruction timing: with instruction-side wait states the consumer may
not be fetched when the load leaves decode, in which case no bubble is needed and none
is counted.

### 5.3 Example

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

Counters count from the cycle after their selector is written and stop in the cycle after
it is cleared, so the CSR instructions that arm or stop a counter may themselves be
counted by it; [`hpm.S`](../verify/compliance/isa/directed/hpm.S) derives exact counts
including those instructions.

## 6. CSR instruction forms and pseudo-instructions

The six CSR instructions (boxes in [`isa_reference.md`](isa_reference.md) Section 5.7)
have the I-type layout:

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *csr* | *rs1* / *uimm* | `001`..`111` | *rd* | `1110011` |

| Pseudo-instruction | Expands to | Use |
|---|---|---|
| `csrr rd, csr` | `csrrs rd, csr, x0` | Read a CSR |
| `csrw csr, rs` | `csrrw x0, csr, rs` | Write a CSR |
| `csrs csr, rs` | `csrrs x0, csr, rs` | Set bits |
| `csrc csr, rs` | `csrrc x0, csr, rs` | Clear bits |
| `csrwi csr, imm` | `csrrwi x0, csr, imm` | Write a 5-bit constant |
| `csrsi csr, imm` | `csrrsi x0, csr, imm` | Set bits with a constant |
| `csrci csr, imm` | `csrrci x0, csr, imm` | Clear bits with a constant |
| `rdcycle rd` | `csrrs rd, cycle, x0` | Read the cycle counter |
| `rdinstret rd` | `csrrs rd, instret, x0` | Read the retired-instruction counter |

## 7. Verification

[`csr_access.S`](../verify/compliance/isa/directed/csr_access.S) checks the WARL masks,
all CSR instruction forms, the identification registers, 64-bit counters and
`mcountinhibit`; [`illegal_inst.S`](../verify/compliance/isa/directed/illegal_inst.S)
checks the illegal-access rules; [`hpm.S`](../verify/compliance/isa/directed/hpm.S) checks
every event; [`config.S`](../verify/compliance/isa/directed/config.S) checks `HART_ID`,
`misa`, `ZICNTR_EN`, `IRQ_EN`, the M level and which counters exist for `HPM_COUNTERS` = 0 to 29. The
tests assume specific configurations (`csr_access.S` and `illegal_inst.S` four counters); the
runner applies each test only where its assumption holds. Run commands are in
[`verify_spec.md`](verify_spec.md).

The register boxes in Section 4 are generated by [`gen_reference.py`](../../../tools/core_docs/gen_reference.py)
(`python3 tools/core_docs/gen_reference.py`).
