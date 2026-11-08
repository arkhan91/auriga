# Auriga Core UVM Verification Plan

## 1. Scope

This plan defines the directed UVM verification of the Auriga core in this
folder. It covers instruction execution, data-memory transactions, bus
backpressure, debug halt/resume, architectural state checking, and optional ACT
image execution. It does not claim complete RISC-V ISA compliance; ACT4 is a
separate flow.

## 2. Testbench and checking strategy

- `core_driver` loads each `core_program_item`, resets and runs the DUT, then
  requests debug halt. ACT mode instead waits for `tohost` completion.
- `core_monitor` measures instruction/data grant stalls and publishes accepted
  data transactions.
- `core_scoreboard` checks load/store counts, requested GPR and memory values,
  required stalls, debug halt, and ACT pass status.
- `core_coverage` samples accepted memory transaction type/store byte mask and
  samples program-level coverage only after the scoreboard checks succeed.
- Verilator coverage is collected per test; `make coverage` merges the directed
  regression results and writes `results/coverage.info`.

## 3. Verification requirements and closure matrix

| ID | Requirement | Test | Required checks / coverage evidence |
|---|---|---|---|
| CORE-001 | Basic integer execution, branch, load, store, and state | `core_smoke_test` / `smoke` | Scoreboard passes expected registers, memory, one load and one store; scenario bin `smoke` hit |
| CORE-002 | Instruction and data request backpressure | `core_memory_stall_test` / `memory-stall` | Both requested stalls observed; both observed-stall bins and scenario bin hit |
| CORE-003 | Load-use dependency and dependent store | `core_load_use_test` / `load-use` | Expected load/store counts and architectural state pass; scenario bin hit |
| CORE-004 | Byte/halfword stores and signed/unsigned subword loads | `core_subword_memory_test` / `subword-memory` | State and transaction counts pass; byte and halfword store-mask bins hit; scenario bin hit |
| CORE-005 | Multiply/divide operations | `core_m_extension_test` / `m-extension` | Expected results pass; scenario bin hit |
| CORE-006 | Debug halt, GPR write/read, and resume PC | `core_debug_test` / `debug` | Halt and state pass; debug-write and resume bins hit; scenario bin hit |
| CORE-007 | ACT pass/fail completion via `tohost` | `core_act_test` / `act` | `act_done` and `act_pass` are exactly `1'b1`; scenario and ACT-mode bins hit |
| CORE-008 | Accepted data transaction coverage | All tests with data traffic | Load/store bins and store byte/halfword/word mask bins sampled |

## 4. Functional coverage points

Program coverage is sampled after `check_program` returns successfully, so a
fatal scoreboard check cannot falsely count as a passing scenario. The
`program_coverage_cg` coverpoints are:

- Scenario: smoke, memory stall, load-use, subword memory, M extension, debug,
  ACT, or unspecified.
- Mode: directed or ACT.
- Observed instruction/data stalls: not seen or seen.
- Debug-register write and resume: not used or used.
- Observed loads/stores: zero, one, or multiple.

The transaction covergroup samples accepted loads/stores and, for stores,
the byte-enable masks for byte, halfword, and word accesses. Verilator
structural/toggle coverage is merged separately by the Makefile.

## 5. Regression and closure rules

1. Run `make test UVM_HOME=<path>` for the required directed suite.
2. Run `make coverage UVM_HOME=<path>` to create the merged coverage report.
3. Run `make act UVM_HOME=<path> ACT_PLUSARGS="+ACT_IMAGE=<hex> +TOHOST_ADDR=<hex>"`
   when an ACT image and its `tohost` address are available; ACT is intentionally
   not part of `make test` because these external inputs are required.
4. Review each `results/<test>.log`. A requirement closes only when its test
   exits successfully, its scoreboard checks pass, and the required functional
   coverage bin is hit. Review `results/coverage.info` and the merged Verilator
   summary for structural coverage; uncovered points must be waived with a
   written rationale or addressed with additional tests.
5. Keep simulator logs, merged coverage, and the plan's closure status together
   for each sign-off run. Generated result files are ignored by version control.

## 6. Current status / open issue

**Blocked pending diagnosis:** the supplied `core_smoke_test.log` reports
`CORE_DRV: Core did not drain and halt before timeout` at 200830 ns. The current
changes make halt checking four-state-safe and improve the fatal message with
cycle count, requested-halt state, and PC, but do not assume the DUT-side cause
is fixed. Re-run smoke and capture the new diagnostic before closing CORE-001.
The UVM DPI warnings in that log are informational and are not the cause of the
failure.
