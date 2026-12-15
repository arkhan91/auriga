# DMA UVM Verification Plan

## 1. Scope

Module-level directed and constrained-random verification of `tlul_dma`
([`../../../rtl/tlul_dma.sv`](../../../rtl/tlul_dma.sv)) against
[`TLUL_DMA_SPEC.md`](../../../doc/TLUL_DMA_SPEC.md). It covers the register map,
transfers, address modes, error reporting, abort, reset and the interrupt level. It
does not cover SoC routing, the interrupt controller or firmware.

## 2. Strategy

- `dma_ctrl_agent` drives the control port; `dma_mem_agent` answers the DMA host port
  with configurable timing and injected faults.
- `dma_scoreboard` compares every register response, `irq_o`, every memory request and
  the final memory against `dma_ref_model`, written from the specification. Events carry
  the accepting clock cycle so mid-transfer reads are predicted exactly.
- Handshake rules are checked passively in the monitors; state invariants are RTL
  assertions (`--assert`).
- `dma_checker_selfcheck_test` proves the scoreboard detects injected mismatches.
- Every directed test finishes with `expect_outcome()` checks that its scenario really
  produced the transfers it targets.

## 3. Requirements and closure matrix

| ID | Requirement | Test | Evidence |
| --- | --- | --- | --- |
| DMA-001 | All registers read their reset value; reset clears registers, status and `irq_o` | `dma_reset_test`, `dma_reset_transfer_test` | Reset reads checked by the scoreboard; `DMA_OUT_RESET` transfers; control register bins |
| DMA-002 | `SRC`, `DST`, `LENGTH` read back full-word and byte-lane writes; `CTRL` keeps bits 3:1 | `dma_register_test` | Readback expectations; lane masks `lane0`, `other_partial` bins |
| DMA-003 | `STATUS` bits are write-one-to-clear; `BUSY` and `ERROR_CODE` are read-only; bytes other than lane 0 are ignored | `dma_register_test`, `dma_abort_test` | Expected `STATUS` after each clear |
| DMA-004 | `REMAINING` is read-only and counts words not copied (0 after done or a rejected start) | `dma_register_test`, `dma_error_test`, `dma_abort_test` | Denied write; `REMAINING` after failure, abort and rejected start |
| DMA-005 | Unknown offsets, wrong size, bad mask, misaligned and corrupt requests are denied and change nothing | `dma_register_test` | `denied_cp`, size/mask/corrupt bins; state read back |
| DMA-006 | A copy moves every word with Get then PutFullData (size 2, mask F, source `SOURCE_ID`) and sets `DONE` | `dma_copy_test` | Scoreboard request checks; `expect_copied`; `done` outcome |
| DMA-007 | Overlapping ranges copy word by word in ascending order | `dma_copy_test` | Memory contents after forward and backward overlap |
| DMA-008 | Fixed source, fixed destination and both | `dma_fixed_test` | `fixed_modes`, `outcome_by_fixed` bins; memory contents |
| DMA-009 | Address-space limits apply only to a side that advances; a range ending at 2^32 is valid | `dma_fixed_test`, `dma_error_test` | Config errors and top-of-memory copies |
| DMA-010 | Invalid configuration: `ERROR`, code 1, no memory request, `REMAINING` 0 | `dma_error_test` | Status read; no `MEM_UNEXPECTED` finding |
| DMA-011 | Denied or corrupt response sets code 2 (read) or 3 (write); wrong opcode, size or source sets code 4; the transfer stops | `dma_error_test` | Each fault on the first, a middle and the last word; `REMAINING` |
| DMA-012 | Recovery after every error; new error replaces the code; valid start clears it | `dma_error_test` | Following good transfer |
| DMA-013 | Abort stops after the word in flight and sets `ABORTED`; last-word abort completes normally; abort while idle is ignored | `dma_abort_test` | `aborted` outcome, `abort_remaining_cp` bins |
| DMA-014 | While busy only `STATUS` clears and the `CTRL` abort bit are accepted | `dma_abort_test` | Denied writes while busy; `denied_by_busy` cross |
| DMA-015 | `irq_o` equals enable and (done or error or aborted) and drops when cleared | All tests | Level checked at every register access |
| DMA-016 | Memory backpressure and latency do not change results | `dma_copy_test`, `dma_abort_test`, `dma_random_test` | `a_wait_cp`, `latency_cp`, crosses |
| DMA-017 | Control response held off (`d_ready` delay) and back-to-back accesses | `dma_register_test` | `d_ready_delay` and zero-idle items |
| DMA-018 | Reset in every engine state: no request after reset, registers cleared, later transfer works | `dma_reset_transfer_test` | `DMA_OUT_RESET` x4, recovery transfers |
| DMA-019 | Scoreboard detects wrong read data, wrong write data and stray memory writes | `dma_checker_selfcheck_test` | Detected counts for `CTRL_RDATA`, `MEM_DATA`, `MEM_CONTENT` |
| DMA-020 | Random mix of all of the above | `dma_random_test` | Zero scoreboard findings over the seeds run |

## 4. Functional coverage

`dma_coverage` reports three covergroups in each log:

- **Control:** register (including unmapped and misaligned) × opcode, mask class, size,
  corrupt, denied × busy.
- **Memory:** direction × latency, direction × `a_ready` wait, direction × denied,
  corrupt and protocol-error responses.
- **Transfer:** outcome (done, config, read, write, protocol, aborted, reset), length
  class, fixed modes, interrupt enable, abort position, and their crosses.

Verilator structural coverage is collected per test and merged by `make coverage`.

## 5. Regression and closure rules

1. `make test UVM_HOME=<path>` runs all tests with seed 1. Every test must print
   `DMA_TEST_PASSED`.
2. Run `make random UVM_HOME=<path> SEED=<n> ITERATIONS=200` for additional seeds.
3. `make coverage UVM_HOME=<path>` merges coverage; review unhit bins and either add
   stimulus or waive them in writing.
4. A requirement closes when its tests pass with zero `UVM_ERROR`/`UVM_FATAL`. Coverage
   is reported only together with passing results.

## 6. Open items

- Same-cycle ordering of a register access and a memory response is modelled but only
  reached by random stimulus.
- A device that never responds is not tested (the DMA has no timeout).
- Reset during a control access is not exercised.
