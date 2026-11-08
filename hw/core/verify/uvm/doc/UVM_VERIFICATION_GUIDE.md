# Auriga Core UVM Verification Guide

## Purpose and scope

This directory contains a SystemVerilog UVM testbench for directed testing of
the Auriga core. Verilator builds the testbench with timing, assertions, and
coverage enabled. The tests exercise instruction execution, memory behavior,
bus backpressure, debug control, and optional ACT images.

The testbench is not a complete ISA reference model. The scoreboard checks
expected state and selected bus behavior for each directed test; passing these
tests does not establish full RISC-V architectural compliance. ACT4 is a
separate optional compliance flow documented in
[`../../compliance/README.md`](../../compliance/README.md).

## Testbench architecture

```text
tb/core_uvm_tb.sv
  ├── interfaces/core_uvm_if.sv
  ├── core DUT
  └── pkg/core_uvm_pkg.sv
        ├── sequences/core_program_item.sv
        ├── sequences/core_program_sequence.sv
        ├── agents/core_agent.sv
        │     ├── agents/core_driver.sv
        │     └── agents/core_monitor.sv
        ├── env/core_env.sv
        │     ├── scoreboards/core_scoreboard.sv
        │     └── coverage/core_coverage.sv
        └── tests/
```

### Testbench top and interface

`tb/core_uvm_tb.sv` instantiates the DUT and the virtual interface, configures
the interface in `uvm_config_db`, and starts UVM. The interface provides
behavioral instruction and data memories, grant/valid behavior, byte-lane
stores, and optional ACT completion detection through `tohost`.

### Program item and sequence

`core_program_item` is the directed-test input object. Each test fills a
program item with instructions, initial memory, expected state, and optional
stall/debug settings. `core_program_sequence` sends that object to the
sequencer. The driver installs the program, resets and runs the core, then
halts it for checks.

The program item provides:

| Field | Purpose |
|---|---|
| `instructions`, `instruction_count` | Up to 1024 instruction words and the number to install. Unused words default to NOP. |
| `initial_data` | Initial contents of 256 data-memory words; unspecified entries default to zero. |
| `expected_registers`, `expected_register_valid` | Expected GPR values. Mark only registers the test intends to check. |
| `expected_memory`, `expected_memory_valid` | Expected data-memory words. Mark only words the test intends to check. |
| `run_cycles`, `max_cycles` | Normal run duration before requesting a halt and the timeout for halt/ACT completion. |
| `expected_loads`, `expected_stores` | Expected data-interface transaction counts. |
| `stall_instruction_bus`, `stall_data_bus` | Enable deterministic instruction/data grant stalls. |
| `require_instruction_stall`, `require_data_stall` | Require the monitor to observe a stall in the corresponding path. |
| `write_debug_register`, `debug_register`, `debug_register_value` | Exercise a debug GPR write after the core halts. |
| `check_resume_pc`, `resume_pc` | Resume at a specified PC and check the debug PC output. |
| `act_mode` | Select ACT-image execution rather than a directed instruction program. |

### Agent, monitor, scoreboard, and coverage

The agent connects the program sequencer to the driver and creates the monitor.
The monitor counts observed instruction/data backpressure and publishes
accepted load/store transactions through an analysis port.

The scoreboard consumes those transactions to count loads and stores. After
the driver halts the core, it checks requested GPR values through the debug
read port, requested memory words, transaction counts, and required stall
observations. In ACT mode it checks the interface's `tohost` pass indication.

The coverage subscriber samples accepted data transactions. Its current
coverpoints distinguish loads from stores and classify byte-enable masks for
byte, halfword, and word stores. It also samples program scenario, observed
instruction/data stalls, debug operations, and load/store-count bins after the
scoreboard checks pass. The UVM report prints the functional and transaction
coverage percentages. This remains directed functional coverage, not complete
instruction coverage or an ISA reference model.

## Existing tests

| UVM test | Focus |
|---|---|
| `core_smoke_test` | Arithmetic, store/load, branch behavior, and register/memory results. |
| `core_memory_stall_test` | Instruction and data grant backpressure. |
| `core_load_use_test` | Load-use dependency, forwarding/stall behavior, and dependent store. |
| `core_subword_memory_test` | Byte/halfword stores and signed/unsigned subword loads. |
| `core_m_extension_test` | Multiply and divide operations. |
| `core_debug_test` | Halt, GPR debug write/read, and resume PC. |
| `core_act_test` | Runs a preloaded ACT image and waits for its `tohost` result. |

## Adding a directed test

1. Add a class in `tests/` extending `core_base_test`.
2. Register it with `` `uvm_component_utils `` and create a
   `core_program_item` in `run_phase`.
3. Populate the instruction words and expected results. Set each corresponding
   `expected_*_valid` bit for every value to check.
4. Call `run_program(program_item)` between raising and dropping the UVM phase
   objection.
5. Add the test's include to `pkg/core_uvm_pkg.sv` and a matching Make target
   if it should be independently runnable.

Keep directed programs within the item limits: at most 1024 instruction words
and 256 initialized/checked data words.

## Build, run, and results

From this directory, provide an Accellera UVM source installation:

```sh
make build UVM_HOME=/path/to/uvm
make test UVM_HOME=/path/to/uvm
make subword-memory UVM_HOME=/path/to/uvm
```

Targets are also available for `smoke`, `memory-stall`, `load-use`,
`m-extension`, `debug`, and `act`. For manual ACT execution, pass the image
plusargs:

```sh
make act UVM_HOME=/path/to/uvm \
  ACT_PLUSARGS="+ACT_IMAGE=/path/to/test.hex +TOHOST_ADDR=00001234"
```

The scripts save each test's simulator output as `results/<test>.log` and
Verilator coverage output as `results/<test>.coverage.dat`. Results are
generated artifacts and are ignored by version control. `make clean` removes
the simulator build; `make clean-results` removes saved logs and coverage
files. `make coverage` additionally merges the regression data into
`results/merged.coverage.dat` and writes `results/coverage.info`. The verification
requirements and closure matrix are in [`../vp/verification_plan.md`](../vp/verification_plan.md).

The UVM build requires Verilator and Accellera UVM sources. ACT execution also
requires an ELF-to-Verilog-hex conversion and a `tohost` symbol address; the
compliance runner handles those steps for generated ACT4 ELFs. The ACT
framework and Sail reference model are external prerequisites.
