---
name: auriga-module-dv
description: [Module-level] Build and run focused RTL or Verilator UVM verification environments for one Auriga hardware block, with isolated stimulus, scoreboard checks, and module-level coverage.
---

# auriga-module-dv

## Scope

Use this skill for verification of one isolated DUT. The target should expose
its own clocks, resets, interfaces, register behavior, datapath, and timing
without needing SoC-level arbitration or address-map configuration.

## Verification workflow

### 1. Lock the module contract

Before writing stimulus, inspect:

- DUT ports and reset behavior.
- Clocking and ready-valid/pin timing.
- Register and datapath semantics.
- Existing directed tests and Make targets.
- Module README/specification and JSON register map.

Create a concise verification plan containing:

- Normal operation.
- Reset and idle behavior.
- Busy/back-to-back behavior.
- Malformed or unsupported requests.
- Interrupt/status behavior.
- Register access, reset, masks, and side effects.
- Parameter and timeout boundaries.

### 2. Separate interface, stimulus, and checking

Keep:

- Clocks and reset sequencing in the testbench top or clocking interface.
- Protocol payload and test knobs in sequence items.
- Raw pin or bus driving in interface, driver, and monitor code.
- Reference values and pass/fail decisions in a scoreboard or test-specific
  checker.

A module-level UVM environment may contain transactions, sequencer, driver,
passive monitor, agent, scoreboard, environment, sequences, tests, and
coverage. Omit components that the chosen testbench does not need.

### 3. Build the checker

A useful scoreboard must:

- Use one reference model or explicit independent expectations.
- Clone transactions before queuing them.
- Account for pipeline or response latency.
- Detect unexpected, missing, reordered, duplicated, and malformed responses.
- Perform completeness and accounting checks in `check_phase`.
- Include a timeout or end-of-test deadlock failure.

Test the checker with an intentional mismatch before relying on passing logs.

### 4. Run and report exact results

Use the DUT or verification Makefile. Record:

- Exact command.
- UVM test name or directed test target.
- Pass/fail and relevant seed if applicable.
- Coverage or lint scope, if run.
- Known unverified cases.

Do not report all module verification complete if only smoke tests pass.

## Recommended structure

```text
verify/dv/
├── interfaces/
├── env/
│   ├── agents/
│   ├── sequences/
│   ├── scoreboards/
│   └── coverage/
├── pkg/
├── tb/
├── tests/
└── Makefile
```

Use existing names and conventions before introducing a new structure.

## Gotchas

- Do not put clocks, reset, or raw wire toggles in a sequence item.
- Do not use production RTL as the only reference model.
- Do not queue the same mutable object without cloning.
- Do not add SoC-level master arbitration or external address decoding merely
  to make a module test run.
- Do not confuse activity coverage with functional correctness.
