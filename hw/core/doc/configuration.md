# Auriga Core Configuration

The Auriga core is one RTL module, [`core`](../rtl/core.sv), that is configured at
elaboration. A **profile** selects a coherent preset; individual **knobs** override
any part of it. This page is the reference for the profiles, the knobs, the behavior
of the smallest configuration and the software and verification flows that follow
from them. Architecture and interfaces are in [`riscv_spec.md`](riscv_spec.md); the
instruction and CSR definitions are in [`isa_reference.md`](isa_reference.md) and
[`csr_reference.md`](csr_reference.md).

## 1. Status

| Item | Status |
|---|---|
| Five profiles (smallest, small, medium, performance, full) | Implemented, verified in simulation (Section 8) |
| RV32I or RV32E base in every profile (`RV32E_EN`) | Implemented, verified |
| M (`M_LEVEL = 2`), Zmmul (`M_LEVEL = 1`), single-cycle, serial or DSP + serial unit (`MULDIV_STYLE`) | Implemented, verified |
| Xauriga, Zicsr, Zicntr, machine interrupts, performance counters as knobs | Implemented, verified |
| Compressed instructions (C) | **Not implemented** in any profile: the fetch path is 32-bit only |
| Synthesis area, timing and power per profile | **Not measured**: no figures are given here |

## 2. Profiles

`PROFILE` is an integer parameter of `core` (constants `PROFILE_*` in
[`core_pkg.sv`](../rtl/core_pkg.sv)). The preset table lives in the `cfg_*` functions of
that package; [`scripts/core_profiles.py`](../../../scripts/core_profiles.py) holds the
same numbers for software and test flows, and the ISA test bench fails a run if the
two disagree.

| | `smallest` (0) | `small` (1) | `medium` (2) | `performance` (3) | `full` (4) |
|---|:-:|:-:|:-:|:-:|:-:|
| Base ISA | RV32I | RV32I | RV32I | RV32I | RV32I |
| Zicsr (CSRs, `MRET`, software traps) | no | **yes** | yes | yes | yes |
| Machine interrupts (`IRQ_EN`) | no | yes | yes | yes | yes |
| Zicntr (`mcycle`, `minstret`) | no | no | yes | yes | yes |
| Performance counters (`HPM_COUNTERS`) | 0 | 0 | 2 | 8 | 29 |
| M extension (`M_LEVEL`) | none | none | M | M | M |
| Multiply/divide unit (`MULDIV_STYLE`) | - | - | serial, 34 cycles | single-cycle, 2 cycles | single-cycle, 2 cycles |
| Xauriga custom instructions | no | no | no | yes | yes |
| Register file cleared by reset (`REGFILE_RESET`) | no | no | no | yes | yes |
| Branch predictor (`BTB_ENTRIES`) | none | none | 16 entries | 16 entries | 16 entries |
| Exception behavior | halt (Section 4) | trap to `mtvec` | trap | trap | trap |
| Firmware `-march` (RV32I / RV32E) | `rv32i` / `rv32e` | `rv32i_zicsr` / `rv32e_zicsr` | `rv32im_zicsr` / `rv32em_zicsr` | `rv32im_zicsr` / `rv32em_zicsr` | `rv32im_zicsr` / `rv32em_zicsr` |

* **smallest** is the base ISA and nothing else: RV32I, or RV32E with `RV32E_EN = 1`.
  There are no CSRs, no interrupts and no counters.
* **small** adds only what software traps need: Zicsr, machine interrupts and `MRET`.
  The handler address is `TRAP_ADDR` (the reset value of `mtvec`).
* **medium** adds the M extension with the small serial unit, Zicntr, the branch predictor
  and two event counters.
* **performance** has the single-cycle multiply/divide unit, Xauriga and eight event
  counters.
* **full** is the performance profile with all 29 event counters. Apart from the
  counter count the performance and full profiles are identical: the core has no
  further speed options (no prefetch queue).

The SoC default is `performance` ([`auriga_soc`](../../auriga/rtl/auriga_soc.sv),
Section 6). The core module defaults to `full`.

## 3. Knobs

All knobs are integer parameters of `core`. `-1` (`CFG_AUTO`) takes the value from the
profile; a value of 0 or more overrides it. Invalid combinations stop elaboration with
an error.

| Parameter | Values | Default | Effect |
|---|---|---|---|
| `PROFILE` | 0 to 4 | `full` (4) | Preset, Section 2 |
| `RV32E_EN` | 0, 1 | 0 | 1: 16 registers (RV32E), Section 5 |
| `ZICSR_EN` | -1, 0, 1 | profile | CSR instructions, the CSR unit, `MRET`, `WFI`, `FENCE.I`. 0: an exception halts the core (Section 4) |
| `ZICNTR_EN` | -1, 0, 1 | profile | `mcycle`, `minstret` and their user aliases; `mcountinhibit` bits `CY` and `IR`. Needs Zicsr |
| `IRQ_EN` | -1, 0, 1 | profile | Machine interrupts. 0: `mie` and `mip` read zero and ignore writes. Needs Zicsr |
| `M_LEVEL` | -1, 0, 1, 2 | profile | 0 none; 1 Zmmul (the four multiplies); 2 full M. `misa.M` is set only for 2 |
| `MULDIV_STYLE` | -1, 0, 1, 2 | profile | 1 single-cycle datapath (one frozen cycle); 0 serial shift-add multiplier and restoring divider (33 frozen cycles); 2 multiply on DSP blocks (2 frozen cycles) with the serial divider (33). Use 2 (or 0) on FPGAs: the single-cycle divider is too slow |
| `XAURIGA_EN` | -1, 0, 1 | profile | Xauriga custom-0 instructions; `misa.X` |
| `HPM_COUNTERS` | -1, 0 to 29 | profile | `mhpmcounter3`.. and `mhpmevent3`..; each is a 64-bit counter and a 14-bit selector. Needs Zicsr when non-zero |
| `REGFILE_RESET` | -1, 0, 1 | profile | 1: the register file is cleared by `arst_ni`. 0: registers hold unknown values after reset until software writes them (software must not read a register before writing it) |
| `BTB_ENTRIES` | -1, 0, 2, 4, 8, .. 256 | profile | Branch predictor: a direct-mapped branch target buffer with a 2-bit counter per entry. 0: no prediction (every taken branch or jump costs three extra cycles) |
| `TRAP_ADDR` | 32 bit, word aligned | `0` | Reset value of `mtvec`: where a trap goes before software writes `mtvec` |
| `BOOT_ADDR` | 32 bit, word aligned | `0` | PC after reset |
| `HART_ID` | 32 bit | `0` | Value of `mhartid` |
| `TRACE_EN` | 0, 1 | 0 | Retirement trace port |

Examples:

```systemverilog
// Smallest possible core: RV32E, nothing else
core #(.PROFILE(PROFILE_SMALLEST), .RV32E_EN(1)) u_core (...);

// Software traps on a base core, handler at 0x100
core #(.PROFILE(PROFILE_SMALL), .TRAP_ADDR(32'h0000_0100)) u_core (...);

// Medium profile with multiplies only (Zmmul)
core #(.PROFILE(PROFILE_MEDIUM), .M_LEVEL(1)) u_core (...);
```

## 4. Exceptions without Zicsr

The smallest profile has no `mtvec`, `mepc`, `mcause` or `MRET`, so a trap handler is
impossible. Instead an exception **stops the core in the debug halt state**
(`debug_halted_o` high, the same state a debugger halt request produces):

| Cause | Behavior |
|---|---|
| `ECALL`, `EBREAK` | Core halts |
| Illegal instruction: reserved or unknown encoding, any CSR instruction, `MRET`, `WFI`, `FENCE.I`, and in RV32E any use of `x16`..`x31` | Core halts |

At the halt:

* `debug_pc_o` is the address of the faulting instruction.
* Every instruction older than the fault has completed (its register, memory and bus
  effects are done); the faulting instruction and everything after it have no effect,
  and the sequential fetch is dropped.
* The core stays halted. A debugger can read and write registers and resume it at any
  PC through the JTAG debug interface (`debug_resume_i` with `debug_resume_pc_i`), which
  also clears the condition.
* Without a debugger the core simply stays stopped: there is no reset-on-exception and
  no other recovery.

Instruction-fetch or data-bus errors are not exceptions in any profile (the interface
has no error input); this is unchanged by the profile.

The **small** profile (Zicsr on) traps normally: the exception enters the handler at
`mtvec`, which resets to `TRAP_ADDR`, and `MRET` returns. A handler located at
`TRAP_ADDR` therefore works without software having to write `mtvec` first.

## 5. RV32E

With `RV32E_EN = 1` the register file has `x0`..`x15`. The ABI is `ilp32e`
(`-march=rv32e... -mabi=ilp32e`).

* An instruction whose source register or destination register is `x16`..`x31` is an
  illegal instruction; it has no side effect. Registers that an instruction does not use
  are not checked: for example the `rs1` field of `CSRRWI`, `CSRRSI` and `CSRRCI` is a
  5-bit literal, and `LUI` and `JAL` have no source registers.
* `misa` has the `E` bit (bit 4) set and the `I` bit (bit 8) clear when Zicsr is present.
* A debugger read of `x16`..`x31` returns 0 and a write is ignored.

## 6. SoC integration

The parameters are passed through [`auriga_tlul_soc`](../../system/rtl/auriga_tlul_soc.sv)
and [`auriga_core_complex`](../../system/rtl/auriga_core_complex.sv):

| Level | Parameters |
|---|---|
| [`auriga_soc`](../../auriga/rtl/auriga_soc.sv) | `CORE_PROFILE` (default `PROFILE_PERFORMANCE`), `CORE_RV32E_EN`, `CORE_MULDIV_STYLE`, `CORE_TRAP_ADDR`, `CORE_BOOT_ADDR` |
| `auriga_tlul_soc`, `auriga_core_complex` | the above plus `CORE_ZICSR_EN`, `CORE_ZICNTR_EN`, `CORE_IRQ_EN`, `CORE_M_LEVEL`, `CORE_MULDIV_STYLE`, `CORE_XAURIGA_EN`, `CORE_HPM_COUNTERS`, `CORE_REGFILE_RESET`, `CORE_BTB_ENTRIES`; the complex also has `CORE_BOOT_ADDR` and `CORE_HART_ID` |

Consequences for the SoC:

* **Software must match the profile.** The boot ROM and firmware must be built with the
  profile's `-march` (Section 2). `python3 scripts/core_profiles.py <profile> [--rv32e]
  --march` prints the flags, and [`sw/simple/Makefile`](../../../sw/simple/Makefile)
  takes `CORE_PROFILE` and `CORE_RV32E`. Programs that use CSRs or interrupts (for
  example the SoC interrupt test) cannot run on the smallest profile.
* **Interrupts.** With `IRQ_EN = 0` the interrupt controller and system controller still
  exist and still raise `irq_external_o`/`irq_software_o`, but the core ignores them.
* **Debug.** The JTAG debug module is part of the core complex in every profile, so a
  smallest-profile core can always be halted, inspected and resumed externally.
* **Address map and bus** are independent of the profile.

## 7. Behavior contract summary

| Question | Answer |
|---|---|
| Does `misa` change with the profile? | Yes: `I` or `E`, `M` only for full M, `X` for Xauriga. It exists only with Zicsr |
| Does the instruction or data interface change? | No. All profiles have the same ports |
| Does the pipeline change? | No. Only the multiply/divide latency differs (Section 3) |
| Can compressed code run? | No, in any profile |
| Is an instruction not in the configured ISA executed? | No: it is an illegal instruction (a trap, or a halt without Zicsr) |

## 8. Verification

The ISA flow ([`scripts/run_core_isa_tests.py`](../../../scripts/run_core_isa_tests.py))
takes `--profile`, `--rv32e` and `--core-param NAME=VALUE`. It builds the tests, runs only
the tests that apply to the configuration and fails if the RTL resolved a different
configuration than `scripts/core_profiles.py` expects. Run everything with:

```sh
make -C hw/core/verify unit profiles isa-soc
```

Results of the last run (Verilator 5.053, riscv-tests revision
`61d7d4863db26c864aeeb84c8381b614b762085e`; each configuration ran with the three
memory wait-state settings `0:0`, `3:3` and `7:5`):

| Configuration | Runs | Result |
|---|---|---|
| `smallest`, RV32I / RV32E | 147 / 153 | all pass |
| `small`, RV32I / RV32E | 138 / 135 | all pass |
| `medium`, RV32I / RV32E | 168 / 165 | all pass |
| `performance`, RV32I / RV32E | 180 / 165 | all pass |
| `full`, RV32I / RV32E | 180 / 165 | all pass |
| `full` with `HPM_COUNTERS = 4`, wait states `0:0`, `3:3` (tests that assume four counters) | 124 | all pass |
| `small` with `TRAP_ADDR = 0x100`, RV32I and RV32E (`trap_addr.S`) | 3 + 3 | all pass |
| `medium` and `performance` RV32E with `M_LEVEL = 1` (`zmmul.S`) | 2 + 2 | all pass |
| Multiply/divide units against an RV32M model: single-cycle and serial, corner-case pairs and random operands | 13152 operations | all pass |

Through the SoC (`--dut soc`, TileLink bridge and fabric) the RV32I runs of all five
profiles and the smallest profile with RV32E pass; the SoC system tests
(`make -C hw/system/verilator_tb test`, performance profile) pass.

What the tests cover per feature:

| Feature | Test |
|---|---|
| Base ISA | riscv-tests `rv32ui` and the directed tests `load_use.S`, `same_address.S` |
| M | riscv-tests `rv32um`, `muldiv_forward.S`; serial vs. single-cycle in `hw/core/tb/mul_div_tb.sv` |
| Zmmul | `zmmul.S`: multiplies work, divide and remainder trap |
| Halt without Zicsr | `halt_ecall.S`, `halt_ebreak.S`, `halt_illegal.S`, `halt_csr.S`, `halt_mret.S`, `halt_fencei.S`: the core halts at the faulting PC, older stores complete, younger instructions never run (checked by [`tb_core_isa.sv`](../verify/compliance/isa/tb_core_isa.sv)) |
| RV32E | `halt_rv32e_dest.S`, `halt_rv32e_src.S` (smallest), `rv32e_zicsr.S` (traps with `mtval`, ECALL, `x15` usable, `misa.E`), plus every `rv32ui` test that assembles for RV32E running on the 16-register core |
| Handler address | `trap_addr.S` |
| Knobs and `misa` | `config.S` (M level, Xauriga, counters, Zicntr, IRQ, hart id, boot address) |
| Interrupts, traps, CSRs, counters | `trap_irq.S`, `illegal_inst.S`, `csr_access.S`, `hpm.S`, `x0_and_csr.S`, `timing.S` |

The halt tests were also run against a copy of the RTL with the halt logic removed and
failed with a timeout, so they do detect a missing halt.

## 9. Known limitations

* No compressed instructions in any profile; no A, F, D, B, S or U.
* Area, timing and power of the profiles have not been measured.
* Without Zicsr there is no software-visible way to learn which exception occurred; only
  the halted PC (and the instruction in memory) identify it.
* With `REGFILE_RESET = 0` registers are unknown after reset; the test benches rely on
  Verilator initializing them to zero and the tests write a register before reading it.
* The SoC test bench for the halt behavior (`debug_halted_o` at SoC level) does not
  exist; the halt contract is verified on the bare core.
