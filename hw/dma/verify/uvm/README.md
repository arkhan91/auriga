# DMA UVM testbench

Module-level UVM verification of [`tlul_dma`](../../rtl/tlul_dma.sv). It has one DUT and
no fabric: the control port and the DMA host port are driven and observed directly.
The contract it checks is [`TLUL_DMA_SPEC.md`](../../doc/TLUL_DMA_SPEC.md); the
requirements and closure matrix are in [`vp/verification_plan.md`](vp/verification_plan.md).

```text
uvm/
├── interfaces/    # dma_uvm_if: clock, reset, both TileLink ports, irq, cycle counter
├── agents/        # Items, control agent, memory agent, memory model, reset control
├── scoreboards/   # Reference model and scoreboard
├── coverage/      # Control, memory and transfer covergroups
├── env/           # Environment wiring and backdoor preload helpers
├── sequences/     # Register helpers and scenario sequences
├── tests/         # One UVM test per scenario
├── pkg/           # Package and include order
├── tb/            # DUT and testbench top
├── vp/            # Verification plan
├── results/       # Ignored logs and coverage data
└── Makefile
```

## Run

Needs Linux/WSL, Verilator 5 with `--timing`, and an Accellera UVM source tree.

```sh
make test UVM_HOME=/path/to/uvm
```

The Makefile also looks in `.deps/uvm-core`, `~/.local/share/uvm-core`,
`/usr/local/share/uvm`, `/usr/share/uvm` and `/opt/uvm`. Each test is its own target
(`dma_reset_test`, `dma_register_test`, `dma_copy_test`, `dma_fixed_test`,
`dma_error_test`, `dma_abort_test`, `dma_reset_transfer_test`, `dma_random_test`,
`dma_checker_selfcheck_test`), plus `selfcheck`, `random`, `coverage` and `wave`.

| Variable | Default | Meaning |
| --- | --- | --- |
| `SEED` | `1` | `+verilator+seed` for the random stimulus; printed in each log |
| `ITERATIONS` | `60` | Transfers in `dma_random_test` |
| `BUILD_JOBS` | `4` | Parallel C++ jobs |

[`scripts/run_test.sh`](../../../../scripts/run_test.sh) runs one test and writes
`results/<test>.log` and `results/<test>.coverage.dat`. It fails on a non-zero exit
status, on any `UVM_ERROR`/`UVM_FATAL` in the report (they do not change the exit
status by themselves) and, for this bench, unless the log contains
`DMA_TEST_PASSED: <test>`. The build is incremental ([`scripts/uvm.mk`](../../../../scripts/uvm.mk)).
`make coverage` runs the tests, merges the Verilator coverage and writes
`results/coverage.info` and an HTML report with a test ranking in
`results/coverage_html/`; `make coverage-report` rebuilds the report from the data
already in `results/`.

## Architecture

- **Interface.** `dma_uvm_if` carries the pins and a cycle counter that advances on
  the falling edge. Drivers change signals on the falling edge and monitors sample on
  the rising edge, so every monitor stamps the same cycle on the same event.
- **Control agent** (`dma_ctrl_agent`, active or passive). `dma_ctrl_item` is one
  register access (opcode, offset, data, mask, size, corrupt, source) plus timing knobs
  (`idle_cycles`, `d_ready_delay`). The driver performs the handshake; the monitor
  publishes the access with the accepting cycle, the response and the `irq_o` level on
  that cycle, and announces reset. It also checks that the D response holds until
  accepted.
- **Memory agent** (`dma_mem_agent`). A reactive responder serves `dma_mem_model`
  (sparse memory with one mapped window; unwritten words read as an address-derived
  pattern). `dma_mem_cfg` sets `a_ready` waits, response latency and fault rules
  (denied, corrupt, wrong opcode, wrong size, wrong source) by address. A write reaches
  the model when its response is accepted. The monitor publishes request/response pairs
  and checks that A is stable until accepted, one request is outstanding, and `d_ready`
  is high exactly while a response is awaited.
- **Reset control.** `dma_reset_ctrl` owns `arst_ni`; tests reset only between register
  accesses.
- **Scoreboard.** `dma_ref_model` is written from the specification, not from the RTL.
  Register accesses are applied at the accepting cycle and memory responses at their
  cycle, in cycle order, so even `STATUS` and `REMAINING` reads taken mid-transfer are
  predicted exactly. It checks response fields, read data, denied decisions, `irq_o`,
  every request on the DMA port, data integrity (the Put carries what the Get returned
  and the memory the reference expects), error codes, abort behavior and the final
  memory contents against a mirror that `env.preload()` keeps in step with the model.
  Memory events are cloned before queueing. `check_phase` flushes the queue and fails
  on unfinished transfers or leftover events.
- **Checker self-test.** In negative mode the scoreboard counts findings instead of
  reporting them. `dma_checker_selfcheck_test` injects a wrong read prediction, a wrong
  write-data prediction and a stray memory write, and fails unless each is detected.
- **Coverage.** `dma_coverage` samples control accesses (register × opcode, mask, size,
  denied while busy), memory requests (direction × latency / `a_ready` wait / denied)
  and finished transfers (outcome × interrupt enable × fixed modes, abort position).

## Adding a test

1. Add a sequence in `sequences/` that extends `dma_base_seq` (use `run_transfer`,
   `wait_idle`, `env.mem_cfg` for timing and faults, `env.preload` for memory).
2. Add a test in `tests/` that runs it and calls `expect_outcome()` in `check_scenario()`.
3. Include both in `pkg/dma_uvm_pkg.sv` (sequences before tests), add the test name to
   `TESTS` in the `Makefile`, and add a row to the verification plan.

Pass/fail decisions on DMA behavior belong in the scoreboard; sequences check only that
they created the situation they were written for.

## Limits

- The bench is module level. SoC integration (crossbar routing, interrupt controller,
  firmware) is not covered.
- Reset is applied between register accesses, not in the middle of one.
- The memory responder answers at least one cycle after accepting a request.
