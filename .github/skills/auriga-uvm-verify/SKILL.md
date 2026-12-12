---
name: auriga-uvm-verify
description: Build and run Auriga SystemVerilog UVM verification environments, with module-level isolation by default and top-level SoC composition only when cross-block behavior is under test.
---

# auriga-uvm-verify

## Scope

Use this skill to create or review UVM transactions, sequences, agents,
monitors, drivers, scoreboards, environments, tests, coverage, and verification
plans.

Choose one verification level:

- **Module level:** one DUT, one interface domain, focused protocol/register/
  datapath correctness.
- **SoC level:** wrapper or top integration, address routing, shared reset/
  clock behavior, DMA/core/peripheral interaction, firmware boot, or cross-block
  coverage.

Do not scale an environment merely to increase component count. Reuse a proven
module agent when a SoC test needs it.

## Module-level UVM

Keep the boundary narrow:

- Sequence item contains protocol payload and test knobs only.
- Clock/reset/live pins stay in the SystemVerilog interface and clocking block.
- Driver translates transactions into legal pin/bus timing.
- Monitor passively observes requests and responses.
- Scoreboard creates independent expected results.
- Agent can be active or passive and exposes the needed analysis ports.
- Environment and test set only the constraints and sequencing under test.

Package include order must follow type dependencies:

```text
transaction
sequencer
driver
monitor
scoreboard
agent
environment
sequences
tests
```

In `run_phase`, raise and drop objections around actual simulation work.
Register factory overrides before item creation or agent construction.

## SoC-level UVM

At SoC level, define the integration contract first:

- Host ordering and TileLink fabric slot mapping.
- External and internal device address windows.
- Reset domains and software reset behavior.
- Clock domains and JTAG-independent clock.
- Interrupt routing and error outputs.
- DMA ownership and cache coherence assumptions.
- Firmware load image and memory backing.
- Pin mux or wrapper integration, where applicable.

Design the environment around real integration points:

- Keep core, memory, and fabric agents protocol-accurate.
- Scoreboard cross-block transactions instead of duplicating every RTL state.
- Split boot/smoke, memory-map, DMA, reset, debug, and interrupt scenarios.
- Use directed tests for integration policy and randomized tests only where
  constraints preserve legal behavior.
- Verify firmware boot separately from unit-level register tests.

Use `auriga-soc-integration` for SoC architecture and composition decisions.

## Scoreboard rules

- Clone transactions before queueing.
- Define response latency and source/size/denied semantics.
- Detect missing, unexpected, reordered, duplicated, or stale items.
- Include reset flushing and timeout behavior.
- Perform final completeness checks in `check_phase` or equivalent end-of-test
  accounting.
- Confirm mismatch detection with an intentional injected error.

## Factory and phasing

- Apply type or instance overrides in `build_phase`/configuration before creating
  overridden components.
- Keep generated type overrides separate from test-specific sequence choices.
- Do not couple randomization to simulation time or raw clock edges.
- Use objections only in phases that generate simulation activity.

## Verification reporting

Record:

- Module or SoC level and DUT scope.
- Exact Make target or launcher command.
- UVM test name and selected seed.
- Pass/fail and observed failures.
- Coverage closure scope, if collected.
- Cross-block assumptions and open corners.

Do not claim top-level correctness from a module smoke run.

## Gotchas

- Do not place clock/reset/pin toggles in a sequence item.
- Do not instantiate `uvm_driver` and drive pins from the monitor.
- Do not compare duplicate RTL implementation logic as if it were independent
  reference behavior.
- Do not add memory-map assumptions that differ from wrapper or SoC RTL.
- Do not report coverage without functional pass results.
