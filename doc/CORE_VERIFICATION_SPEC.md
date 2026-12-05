# Auriga core verification specification

## 1. Purpose and status

This document defines the verification scope and evidence required for the
Auriga `core` RTL. It is the project-level verification specification; the
testbench-specific coverage matrix remains in
[`hw/core/verify/uvm/vp/verification_plan.md`](../hw/core/verify/uvm/vp/verification_plan.md).
The core's port contract and implementation limitations are specified in
[`hw/core/doc/RV32IMCSR_SPEC.md`](../hw/core/doc/RV32IMCSR_SPEC.md), and
practical integration guidance is in [`hw/core/README.md`](../hw/core/README.md).

**Current evidence is not passing signoff.** The checked-in UVM result logs
under `hw/core/verify/uvm/results/`, timestamped 2026-11-04, show all six
directed tests terminating with `CORE_DRV` halt timeouts. The reported PC and
timeout cycle counts vary by test. Treat those runs as failures; the
informational UVM DPI warnings are not the reported fatal cause. No new tests
were run while preparing this document.

## 2. Verification targets and responsibilities

| Target | Location | Intended scope | Limitations |
| --- | --- | --- | --- |
| Standalone core functional test | `hw/core/tb/core_tb.sv` | Selected arithmetic, LUI/AUIPC, byte/word memory operations, and taken-branch flushing | Small directed program; not architectural compliance |
| Standalone performance workload | `hw/core/tb/core_perf_tb.sv` | Bounded arithmetic/multiply/memory workload and simulation-specific cycle/IPC/CPI reporting | Workload metric only; not a frequency or performance guarantee |
| Directed UVM regression | `hw/core/verify/uvm/` | Smoke/state checks, memory backpressure, load-use, subword transfers, M operations, and debug halt/resume | Current checked-in result logs fail at the driver halt timeout; see Section 4 |
| ACT4 adapter | `hw/core/verify/compliance/` | Optional external architectural-test framework execution against the configured core profile | Requires external ACT4/Sail/toolchain setup; the profile excludes compressed and privileged certification |

`hw/core/tb/rv32imc_tb.sv` is a legacy testbench and is not evidence that the
current `core` top supports compressed instructions. A standalone decoder or
an instruction listed in RTL is not, by itself, a verified feature.

## 3. Required regression commands

Run the UVM targets from the repository root:

```sh
make -C hw/core/verify/uvm test UVM_HOME=/path/to/uvm
make -C hw/core/verify/uvm coverage UVM_HOME=/path/to/uvm
```

For standalone smoke/performance tests, use Verilator from the repository root
with the RTL dependency list maintained by `hw/core/verify/uvm/Makefile`:

```sh
RTL="hw/core/rtl/core_pkg.sv \
hw/core/rtl/core_regfile.sv hw/core/rtl/alu.sv \
hw/core/rtl/core_decoder_rv32m.sv hw/core/rtl/core_execution.sv \
hw/core/rtl/core_fetch.sv hw/core/rtl/core_mem.sv \
hw/core/rtl/core_writeback.sv hw/core/rtl/forwarding_unit.sv \
hw/core/rtl/hazard_detection_unit.sv hw/core/rtl/core_debug_control.sv \
hw/core/rtl/mul_div_unit.sv hw/core/rtl/csr_unit.sv hw/core/rtl/core.sv"
verilator --binary --timing -Wno-fatal --top-module core_tb \
  -Mdir build/core_tb $RTL hw/core/tb/core_tb.sv
./build/core_tb/Vcore_tb
verilator --binary --timing -Wno-fatal --top-module core_perf_tb \
  -Mdir build/core_perf_tb $RTL hw/core/tb/core_perf_tb.sv
./build/core_perf_tb/Vcore_perf_tb
```

The UVM flow requires Verilator and an Accellera UVM source installation. The
optional ACT adapter requires its external framework, Sail reference model,
and RISC-V toolchain; see
[`hw/core/verify/compliance/README.md`](../hw/core/verify/compliance/README.md).
ACT is not included in the directed `make test` target.

## 4. UVM requirement matrix

| ID | Requirement | UVM test / target | Closure evidence |
| --- | --- | --- | --- |
| CORE-001 | Basic integer execution, branch, load/store, and architectural state | `core_smoke_test` / `smoke` | Successful simulator exit, scoreboard checks pass, smoke scenario coverage hit |
| CORE-002 | Instruction- and data-request backpressure | `core_memory_stall_test` / `memory-stall` | Both stalls observed and corresponding coverage bins hit |
| CORE-003 | Load-use dependency and dependent store | `core_load_use_test` / `load-use` | Expected state and transaction counts pass; scenario bin hit |
| CORE-004 | Byte/halfword stores and signed/unsigned subword loads | `core_subword_memory_test` / `subword-memory` | State and transaction checks pass; required store-mask bins hit |
| CORE-005 | M-extension operations | `core_m_extension_test` / `m-extension` | Expected arithmetic results pass; scenario bin hit |
| CORE-006 | Debug halt, GPR access, and resume PC | `core_debug_test` / `debug` | Halt/state checks pass; debug-write and resume bins hit |
| CORE-007 | ACT pass/fail completion using `tohost` | `core_act_test` / `act` | For a supplied image, ACT done/pass checks and scenario bins pass |
| CORE-008 | Accepted data-transaction coverage | All tests with data traffic | Load/store and supported byte/halfword/word store-mask bins sampled |

CORE-007 is conditional on providing an ACT image and its `tohost` address.
It is not a prerequisite for the normal directed suite.

### Latest available UVM evidence

The workspace's existing logs report the same failure class for all six
directed tests: the driver requested halt but the core did not report drained
and halted before the 20,000-cycle timeout. Therefore CORE-001 through CORE-006
are **open**, regardless of individual scoreboard/coverage artifacts in those
runs. Rerun after resolving the halt behavior; retain each simulator log and
coverage output from the same run when recording closure. Do not mark a
requirement closed based only on a coverage bin or an old log.

## 5. Acceptance and reporting rules

1. A directed requirement closes only when its test exits successfully, all
   scoreboard/assertion checks pass, and its required functional coverage
   evidence is present.
2. Record the RTL revision, simulator/UVM versions, exact command, exit status,
   and result paths for each regression run.
3. Keep functional coverage distinct from Verilator structural/toggle
   coverage. Uncovered structural points require a written rationale or
   additional tests; structural coverage does not substitute for checking
   architectural behavior.
4. A failure, timeout, missing log, or missing required bin leaves the
   corresponding requirement open. Preserve failures for diagnosis; do not
   overwrite the only evidence without archiving it.
5. Claims of full RISC-V ISA/privileged compliance require an explicitly
   configured and passing external compliance flow. The current targeted
   tests do not establish that claim.

## 6. Exclusions

This plan does not establish complete RV32I or privileged-specification
compliance, compressed-instruction support, interrupt delivery, complete
exception/fault behavior, alignment-fault handling, memory protection,
multi-cycle external data-response behavior, silicon timing, area, power, or
general performance. Update this specification whenever the verification
environment, required coverage, or evidence status changes.
