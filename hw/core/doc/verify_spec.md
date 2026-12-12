# Auriga core verification specification

## 1. Purpose and status

This document defines the verification scope, flow and evidence for the Auriga
`core` RTL. The design contract is in [`riscv_spec.md`](riscv_spec.md); the UVM
coverage matrix is in
[`../verify/uvm/vp/verification_plan.md`](../verify/uvm/vp/verification_plan.md).

**Status: all regressions listed below pass** on the commit that adds illegal-instruction
exceptions, the hardware performance monitors, the retirement trace, the core tuning
parameters and the Xauriga custom instructions (parent `4a5947f`). ISA compliance was
demonstrated for RV32I and RV32M with the pinned riscv-tests suites, and machine
traps, interrupts, CSRs, counters, timing and the custom instructions are covered by
directed tests. The core is **not** claimed to be fully RISC-V compliant:
access faults, misaligned accesses, Zifencei, supervisor/user privilege and the
debug-mode CSRs are unimplemented (Section 9).

| Regression | Result |
|---|---|
| riscv-tests `rv32ui` (41) + `rv32um` (8) + directed (12), bare core, 3 wait-state profiles | **183 / 183** |
| The 57 tests that do not need the core testbench (not `trap_irq`, `timing`, `hpm`, `config`), through `tlul_core_bridge` in `auriga_tlul_soc` | **57 / 57** |
| `config.S` for `M_EXT_EN=0`, `XAURIGA_EN=0`, `HART_ID=5`, `HPM_COUNTERS` 0, 1, 29 and a combined configuration, 2 wait-state profiles each | all pass |
| rv32ui/um subset plus `config`, `xauriga`, `illegal_inst`, `csr_access` linked at `--boot-addr 0x2000`, 2 profiles | 26 / 26 |
| UVM directed suite (6 tests) | **6 / 6**, 0 UVM_ERROR / UVM_FATAL |
| `core_tb` (arithmetic, byte/word memory, branch flush) | PASS |
| `core_perf_tb` | PASS |
| `core_debug_tb` (`+iwait` 0, 1, 4, 9; 24 halt/resume rounds plus a jump loop) | PASS |
| `make -C hw/system/verilator_tb test` (JTAG debug, SoC smoke, SoC interrupt firmware, platform, system and interrupt controller, ASIC top) | PASS |
| UVM functional coverage (merged) | 27 / 33 bins (84.6%) at the previous revision; not re-measured; misses are ACT-only bins and 3 store-mask bins |

Every ISA run also checks the retirement trace (Section 5.3).

Before this work the same checks failed: all six UVM tests timed out at the
halt handshake, the JTAG debug test timed out, and the ISA suite passed 2 of 49.

## 2. Verification flow

```mermaid
flowchart LR
    subgraph L1["Unit level"]
        U1["core_tb<br/>core_perf_tb"]
        U2["core_debug_tb<br/>halt/resume, no lost or<br/>duplicate instructions"]
    end
    subgraph L2["Directed UVM"]
        V1["6 tests: smoke, stalls,<br/>load-use, subword, M, debug"]
        V2["scoreboard + functional coverage"]
    end
    subgraph L3["ISA compliance"]
        I1["riscv-tests rv32ui / rv32um<br/>pinned revision"]
        I2["directed .S tests<br/>(hazards, jumps, CSR)"]
        I3["random wait states<br/>0:0  3:3  7:5"]
    end
    subgraph L4["SoC level"]
        S1["same ELFs through<br/>tlul_core_bridge"]
        S2["jtag-debug-test<br/>soc-smoke / soc-irq"]
    end
    U1 --> V1 --> I1 --> S1
    U2 --> V2
    I2 --> I3
    I1 --> I3
    I3 --> S1
    S1 --> S2
    X["Mutation controls<br/>(Section 7)"] -. "prove tests can fail" .-> I3
```

## 3. Targets

| Target | Location | Scope | Limits |
|---|---|---|---|
| Standalone TBs | `hw/core/tb/core_tb.sv`, `core_perf_tb.sv` | Small directed program; workload CPI | Not architectural compliance |
| Debug regression | `hw/core/tb/core_debug_tb.sv` | Halt at many moments behind random fetch latency; resume at the same PC; GPR write while halted; PC redirect; halt inside a jump loop | Instruction stream is synthetic |
| UVM directed suite | `hw/core/verify/uvm/` | Functional scenarios with scoreboard and coverage | Six fixed programs |
| ISA compliance | `hw/core/verify/compliance/isa/` | riscv-tests + Auriga directed tests; core and SoC DUTs | See Section 5 |
| ACT4 adapter | `hw/core/verify/compliance/` (runner: `scripts/run_core_act.py`) | External architectural certification flow | **Not run**: ACT4, Sail and tools are not installed here |
| SoC debug/smoke | `hw/system/verilator_tb/` | JTAG halt/resume, SoC and wrapper smoke | SoC-level only |

## 4. Commands

Inside Linux/WSL with Verilator 5 and (for ISA) a `riscv64-unknown-elf` toolchain:

```sh
make -C hw/core/verify unit            # core_tb, core_perf_tb, core_debug_tb
make -C hw/core/verify isa             # bare core, waits 0:0, 3:3, 7:5
make -C hw/core/verify isa-soc         # through the TileLink bridge
make -C hw/core/verify uvm UVM_HOME=/path/to/uvm
make -C hw/core/verify regress UVM_HOME=/path/to/uvm   # all of the above
make -C hw/system/verilator_tb jtag-debug-test soc-smoke soc-irq
make -C hw/core/verify clean
```

Parameter variants and a non-zero boot address (bare core only):

```sh
# from the repository root
python3 scripts/run_core_isa_tests.py --dut core --suites au --only config \
        --core-param M_EXT_EN=0 --core-param XAURIGA_EN=0 --core-param HPM_COUNTERS=2
python3 scripts/run_core_isa_tests.py --dut core --suites ui,au --only add,lw,jal,config \
        --boot-addr 0x2000
```

Debugging aids of the ISA testbench: `--itrace` prints the pipeline state each cycle,
`+bustrace` (run the built model directly) prints both bus ports each cycle,
and `+tracefile=<file>` / `+tracestdout` write the disassembled retirement trace.

The ISA runner clones riscv-tests on first use into the git-ignored
`compliance/isa/work/`. Build products never enter the repository.

## 5. ISA compliance

### 5.1 Method

- Suite: [riscv-tests](https://github.com/riscv-software-src/riscv-tests) at
  revision `61d7d4863db26c864aeeb84c8381b614b762085e` (override with
  `--riscv-tests-rev`), `rv32ui` and `rv32um`.
- Environment: `isa/env/riscv_test.h` is a minimal bare-metal environment. A test
  passes by storing `1` to `tohost` and fails by storing `(testnum << 1) | 1`;
  `gp` carries the test number. The testbench stops on the first `tohost` write.
- DUTs: `tb_core_isa.sv` (core with a unified memory and a bridge-like random
  wait-state model for both ports) and `tb_soc_isa.sv` (`auriga_tlul_soc` with
  `tlul_ram`, failing on any denied access).
- Wait-state profiles `iwait<=I dwait<=D`: `0:0`, `3:3`, `7:5`, seeded and
  reproducible (`--seed`).
- Excluded, with reasons printed on every run: `fence_i` (no Zifencei) and
  `ma_data` (no misaligned support).

### 5.2 Directed tests (`isa/directed/*.S`)

| File | Targets |
|---|---|
| `same_address.S` | Back-to-back stores/loads to one address, sub-word stores into one word (stale bridge response) |
| `load_use.S` | Load followed by a consumer at distance 1-4 via ALU, store data, load address and branch; `x0` destination |
| `control_flow.S` | JAL/JALR link values and targets, bit-0 clearing, call/return, loops, all branch types, wrong-path suppression of stores, multiplies and CSR writes, JAL right behind a load |
| `muldiv_forward.S` | M operands from every forwarding distance, back-to-back M results, high multiplies, divide by zero, signed overflow |
| `x0_and_csr.S` | `x0` as destination and source, CSRRW/CSRRWI operand selection, `misa = 0x40801100` |
| `illegal_inst.S` | Illegal-instruction exception for reserved opcodes, compressed-looking words, reserved OP/OP-IMM, load/store/branch/JALR funct3, SRET, ECALL with `rd`, reserved SYSTEM/MISC-MEM, unknown CSRs, writes to read-only CSRs, counters beyond `HPM_COUNTERS`: `mcause`, `mepc`, `mtval`, no effect on `rd`/memory/CSR, trap state (`MPIE`/`MIE`), wrong-path instructions never trap, trap behind a waiting load, `minstret` not counting a trapping instruction; legal look-alikes (WFI, FENCE, FENCE.I, read-only CSR reads) do not trap |
| `csr_access.S` | WARL masks of `mstatus`, `mie`, `mtvec`, `mepc`; all six CSR instruction forms on `mscratch`; `mcause`, `mtval`, `mip`, `misa`; identification CSRs; `cycle`/`instret` aliases; 64-bit counter writes, carry into the high half, `mcountinhibit` for `CY`/`IR`; `mhpmcounter`/`mhpmevent` read/write |
| `hpm.S` | Every performance event with exact counts (loads, stores, branches, taken transfers, retire, mul/div, load-use, CSR) and zero/non-zero checks for wait events (testbench wait-state settings), exception events, several events on one counter, 64-bit carry, `mcountinhibit` per counter |
| `timing.S` | Cycle-exact latencies of ALU, Xauriga, load, load-use, store, branch (taken/not taken), JAL, JALR, multiply, divide, CSR and a counted loop (zero-wait memory only; with wait states the sequences run unchecked) |
| `xauriga.S` | All eight Xauriga operations with corner operands, forwarding, load-use, in-place and `x0` operands, reserved encodings |
| `config.S` | Reads the parameters published by the testbench and checks boot address, `mhartid`, `misa`, M and Xauriga present or illegal, which `mhpmcounter`/`mhpmevent` CSRs exist, and the `mcountinhibit` mask |
| `trap_irq.S` | ECALL/EBREAK entry and return (`mepc`, `mcause`, return after the instruction, once only, also next to loads, stores, multiply and divide); interrupts masked by `mstatus.MIE` and by `mie`; precise preemption (the preempted instruction runs exactly once); timer, software and external causes; priority external > software > timer; a stress loop with an interrupt in every phase of loads, stores, multiplies and taken branches; a short loop hit in every phase, including the cycle a taken branch redirects. Needs the interrupt model in `tb_core_isa.sv`, so it runs on the bare core only; the SoC interrupt path is covered by the `soc-irq` firmware test |

### 5.3 Trace checks in the testbench

`tb_core_isa.sv` instantiates the core with `TRACE_EN = 1` and checks every record:
the instruction at the record's pc must equal `insn`; a straight-line instruction must
be followed by `pc + 4`; `rd_addr` must equal the instruction's `rd`; the load and
store masks must be non-zero exactly for loads and stores; a trapped or preempted
instruction must have no register or memory effect; after the program ends a shadow
register file built from the records must equal the core's register file; and
`minstret` must be within six of the number of retired records (not checked when the
program writes `minstret`, `minstreth` or `mcountinhibit`).

The testbench also publishes the core parameters and the wait-state settings to the
program at `CFG_BASE` (`0x3FF80`) so that one source adapts to the variant.

## 6. Requirement matrix

| ID | Requirement | Evidence | Status |
|---|---|---|---|
| CORE-001 | Integer execution, branches, load/store, state | UVM smoke; `core_tb`; `rv32ui` | Closed |
| CORE-002 | Instruction and data backpressure | UVM `memory-stall`; ISA wait-state profiles | Closed |
| CORE-003 | Load-use dependency and forwarding | UVM `load-use`; `load_use.S`; `rv32ui` loads | Closed |
| CORE-004 | Byte/halfword stores and loads | UVM `subword`; `rv32ui` `lb/lh/sb/sh` | Closed |
| CORE-005 | M extension, including corner cases | UVM `m-extension`; `rv32um`; `muldiv_forward.S` | Closed |
| CORE-006 | Debug halt, GPR access, resume PC | UVM `debug`; `core_debug_tb`; `jtag-debug-test` | Closed |
| CORE-007 | ACT4 pass/fail through `tohost` | `core_act_test`, ACT adapter | **Open**: ACT4 not run |
| CORE-008 | Accepted data-transaction coverage | UVM coverage (store-mask 4/7 bins) | Partly closed |
| CORE-009 | RV32I conformance (riscv-tests) | 41 tests x 3 profiles + SoC | Closed |
| CORE-010 | RV32M conformance (riscv-tests) | 8 tests x 3 profiles + SoC | Closed |
| CORE-011 | Jumps, flush and wrong-path isolation | `control_flow.S`; `rv32ui` `jal/jalr/b*` | Closed |
| CORE-012 | Behavior through the TileLink bridge | `isa-soc`, 57 / 57 | Closed |
| CORE-013 | No lost or duplicated instruction across halt/resume | `core_debug_tb` | Closed |
| CORE-014 | Trap and interrupt behavior | `trap_irq.S` (bare core, 3 profiles), `soc-irq` (SoC) | Closed for ECALL/EBREAK/MRET and machine interrupts |
| CORE-015 | Misaligned access, access faults | none | **Open**: not supported |
| CORE-016 | Illegal-instruction exceptions and illegal CSR accesses | `illegal_inst.S`, `csr_access.S` (also through the SoC) | Closed |
| CORE-017 | CSR WARL behavior and counters | `csr_access.S` | Closed |
| CORE-018 | Performance events, exact counts | `hpm.S` | Closed for the default four counters; `config.S` for the counter count |
| CORE-019 | Instruction latencies as documented | `timing.S` | Closed for zero-wait memory |
| CORE-020 | Xauriga custom instructions | `xauriga.S` (also through the SoC) | Closed |
| CORE-021 | Tuning parameters | `config.S` variants; boot-address run | Closed |
| CORE-022 | Retirement trace | trace checks on every ISA test (Section 5.3) | Closed |

## 7. Defects found and test sensitivity

### 7.1 Defects found and fixed

| Defect | Effect | Covered by |
|---|---|---|
| Fetch register kept a stale valid bit | Halt never completed; instruction executed twice on grant withdrawal | UVM (all), `core_debug_tb`, ISA with waits |
| ADDI with negative immediate treated bit 30 as SUB | Wrong result | `rv32ui` |
| JAL/JALR never redirected; wrong link value | Wrong control flow | `rv32ui`, `control_flow.S` |
| SRL/SRA swapped, arithmetic shift performed logically | Wrong result | `rv32ui` |
| MULHSU signedness; `INT_MIN / -1` | Wrong result | `rv32um`, `muldiv_forward.S` |
| Unused rs fields caused false hazards and forwards | Spurious stalls and wrong data | ISA suite |
| M and CSR operand selects ignored forwarding; CSR write data was 0 | Wrong M/CSR results | `muldiv_forward.S`, `x0_and_csr.S` |
| Wrong-path CSR, exception and multiply side effects during flush | Corrupted state | `control_flow.S` |
| Load-use freeze of all stages deadlocked | lb/lw tests timed out | `rv32ui` loads, `load_use.S` |
| FENCE opcode wrong | FENCE not recognized | decoder review (no test) |
| `misa` advertised C and S | Wrong feature discovery | `x0_and_csr.S` |
| Debug module abstract read used the wrong register address | Wrong GPR read over JTAG | `jtag-debug-test` |
| UVM expected values wrong for two tests; timing-fragile stall model | False failures | UVM rerun |

### 7.2 Mutation controls

A passing result is meaningful only if the tests can fail. Single-line mutations
of the current RTL were run against the directed suite, and one file revert
against the standard suite:

| Mutation | Result |
|---|---|
| Revert `core_fetch.sv` to the original | 49 of 147 pass (only the zero-latency profile) |
| Remove the load-use stall | `load_use.S` and `same_address.S` fail |
| Link address `pc + 8` | `control_flow.S` fails |
| JALR keeps target bit 0 | `control_flow.S` test 6 fails (first version of the test did not detect this; it was strengthened) |
| `flush_i` while stalled clears R2 | Survives. By analysis the condition cannot occur in the current design (Section 4.2 of the spec), so the mutant is treated as equivalent |
| Interrupted instruction not squashed | `trap_irq.S` fails (all profiles) |
| `mret` does not return to `mepc` | `trap_irq.S` fails (all profiles) |
| Interrupt priority changed | `trap_irq.S` fails (all profiles) |
| Interrupt taken while an older branch redirects | `trap_irq.S` fails in one of the three profiles (the first version of the test used delays that never hit that cycle; it was changed) |
| Interrupt taken while the pipeline is stalled; ECALL acted on while stalled | Survive. A taken interrupt or trap flushes the instruction in R1 anyway, so these guards are conservative and equivalent in the current design |

### 7.3 Mutation controls for the trap, CSR, counter, option and trace logic

52 single-line mutants of the RTL were run against the whole suite (bare core, three
wait-state profiles; option mutants against `config.S` with the matching parameter).
**All 52 were killed.** One (`AUR.ABS` using bit 30 instead of the sign) initially
survived, because every operand in `xauriga.S` had bit 30 equal to the sign or was
`INT_MIN`; three test cases were added and it is now killed. Mutated areas:

| Area | Mutants |
|---|---|
| Illegal-instruction path | exception never raised; `mtval` zero; instruction not squashed; reserved load/store/branch/FENCE funct3 unchecked; ECALL `rd`/`rs1` unchecked; WFI illegal; CSR write flag always set |
| CSR access | illegal CSR ignored; read-only write allowed; unknown CSR allowed; `mtvec` bit 1 writable; `mepc` unaligned; `MPP` zero; `mcycleh` write lost; `instreth` alias; `mcountinhibit` mask; event mask |
| Counters | ECALL counted as retired; inhibit ignored for `minstret`, `mcycle` and per-counter; all thirteen events (individually removed or altered); events OR-ed incorrectly |
| Xauriga | CLZ off by one; ABS sign bit; MINU signed; MAX swapped; REV8 order; CNT wrong; `funct7` and `rs2` checks removed; decoded when disabled |
| Options | `BOOT_ADDR` ignored; `HART_ID` ignored; `misa.M` always set; M decoded when disabled |
| Trace | wrong write data; wrong pc; record presented twice; load mask removed; trap flag dropped |

The mutation script was a scratch tool and is not part of the repository.

## 8. Acceptance and reporting rules

1. A requirement closes only when its test exits successfully, scoreboard and
   assertion checks pass, and the required coverage is present.
2. Record the RTL revision, tool versions, exact command and result paths.
3. Keep functional coverage distinct from Verilator structural coverage. The
   merged structural percentages include UVM library code and are not a core
   metric.
4. A failure, timeout, missing log or missing bin leaves the requirement open.
5. Claiming full compliance requires a passing ACT4 run and the unimplemented
   exceptions of Section 9.

## 9. Exclusions and open work

- ACT4/Sail certification was not run; the adapter is unexercised here.
- Vectored `mtvec` and `mtval` for interrupts are checked at CSR level only, not by an
  interrupt test; SRET is checked only as an illegal instruction.
- `FENCE.I` self-modifying-code distance is not tested.
- No misaligned or faulting accesses; no Zifencei; no RV32C.
- The timing test needs zero-wait memory; event 6 (load-use) is only checked with
  zero instruction wait states.
- No gate-level, timing, power or area claims; the physical flow was not re-run with
  the performance counters, Xauriga operations or trace. CPI is a property of one
  small workload.
- The UVM `act` and `unspecified` scenario bins and three store-mask bins are
  not hit.
