# Auriga clock, reset and power management specification

This document specifies how clocks, resets and (optionally) power domains are managed in the Auriga SoC.
It separates what the RTL implements today from the proposed extensions, so the two are never confused.

| Area | Status |
| --- | --- |
| Single external system clock, no clock generated, divided or gated in RTL | **Implemented** |
| Reset synchronizer, software core reset, peripheral reset hold, reset cause | **Implemented** (`auriga_reset_ctrl`, `auriga_syscon`) |
| Peripheral clock-enable request | **Implemented** as an output only (`peripheral_clock_enable_o`) |
| Clock gating, clock switching, dividers | Proposed |
| Low-power states, power domains, isolation and retention (UPF) | Proposed |

Everything marked "implemented" is verified in simulation only; there is no CDC or RDC signoff, no UPF and no
physical power-domain implementation. Proposed items are design intent and have no RTL.

## 1. Implemented behavior

### 1.1 Clock

* One externally supplied clock `clk_i` drives the whole SoC. The clock must be running and stable before reset is
  released.
* `jtag_tck_i` is a separate external clock domain, handled inside the JTAG debug block (`riscv_debug_tap`), which
  crosses to `clk_i` with toggle handshakes. The debug module and its system bus access host run on `clk_i`.
* `peripheral_clock_enable_o` is a control output: `system_reset_released && CLOCK_CTRL.PERIPHERAL_CLOCK_ENABLE
  && !RESET_CTRL.PERIPHERAL_RESET_HOLD`. The design passes `clk_i` through unchanged; a real clock gate or PLL would be
  a characterized cell supplied by the implementation, with its own constraints.

### 1.2 Reset

[`auriga_reset_ctrl`](../hw/system/rtl/auriga_reset_ctrl.sv) turns the external asynchronous active-low reset
`arst_ni` and two software requests into three resets. The register interface is
[`auriga_syscon`](../hw/system/rtl/auriga_syscon.sv); the register map is in
[`hw/system/doc/README.md`](../hw/system/doc/README.md).

| Reset | Released | Asserted by |
| --- | --- | --- |
| `system_reset_ni_o` | `SYNC_STAGES` (2) `clk_i` edges after `arst_ni` is released | `arst_ni` only; software cannot assert it |
| `core_reset_ni_o` | with system | system reset, or a software reset of `SOFT_RESET_CYCLES` (2) cycles |
| `peripheral_reset_ni_o` | with system | system reset, or `RESET_CTRL.PERIPHERAL_RESET_HOLD` |

| Domain | Covered by |
| --- | --- |
| System | Interconnect, memories, DMA, interrupt controller, JTAG debug logic, debug monitor |
| Core | Core, data cache; the TileLink bridge is flushed, not reset, so a request in the fabric is completed |
| Peripheral | GPIO, timer, UART, SPI |
| External reset only | System controller (`RESET_CAUSE`, scratch registers) |

Rules:

* Assertion is asynchronous from `arst_ni`; release is synchronous to `clk_i`.
* All three reset outputs are driven by flip-flops (no logic in front of asynchronous reset pins); a peripheral
  reset hold therefore takes effect one cycle after the register changes.
* A software core reset (`RESET_CTRL.CORE_RESET`) starts only after the write's TileLink response has been accepted
  and sets `RESET_CAUSE.SOFTWARE`; a power-on or external reset sets `RESET_CAUSE.EXTERNAL`. Both bits are write-1-to-clear
  and survive a core reset.
* A software reset is synchronous and needs a running clock.
* A TileLink request to a block held in reset is never answered. The debug monitor's `PENDING_AGE` makes that visible
  (see the [debug guide](../hw/debug/doc/debug_guide.md)).

### 1.3 Reset sequences

**Power-on.** `arst_ni` asserts; all three resets assert asynchronously. After it releases, `system_reset_ni_o` releases
two edges later and `core_reset_ni_o` and `peripheral_reset_ni_o` release with it. `RESET_CAUSE` reads `0x1`.

**Software core reset.** Firmware writes `RESET_CTRL.CORE_RESET`; the system controller delays the reset until the write
response has been accepted, then holds `core_reset_ni_o` low for two cycles. Memory, peripherals, scratch registers and
`RESET_CAUSE.EXTERNAL` are untouched; `RESET_CAUSE.SOFTWARE` is set.

**Peripheral reset.** Firmware sets and later clears `RESET_CTRL.PERIPHERAL_RESET_HOLD`; the peripheral clock-enable
request is withdrawn while it is set.

## 2. Proposed extensions

Names below use the Auriga prefix and follow the existing `auriga_*` modules. None of them exists in the repository.

### 2.1 Partitioning

Keep **policy** (state machines that decide) separate from **mechanism** (local gates, synchronizers, isolation cells):

| Tier | Proposed block | Role |
| --- | --- | --- |
| Policy | `auriga_power_ctrl` | Low-power state machine, wake-up aggregation, power-switch and isolation requests |
| Policy | `auriga_clock_ctrl` | Software clock-enable registers, idle-hint aggregation, clock-source selection |
| Policy | `auriga_reset_ctrl` (exists) | Reset synchronization and software resets; would gain more reset domains and ordered release |
| Mechanism | `auriga_clock_gate`, `auriga_reset_sync`, `auriga_iso_cell` | Technology wrappers placed inside each domain; replaced by library cells in the implementation repository |
| Boundary | `auriga_pd_boundary_*` | Wrappers around a switchable domain holding isolation, retention and level-shifter cells |

Technology cells (clock gates, isolation, level shifters, power switches) must stay out of this repository, as the pad
ring and RAM macros do: they enter through the implementation repository.

### 2.2 Interface signals (proposed)

| Signal group | Direction | Description |
| --- | --- | --- |
| `por_n_i` | Input | Raw power-on reset from the analog front end |
| `idle_i[N-1:0]` | Input | Peripheral activity hints that block hardware clock gating while a block is busy |
| `scan_mode_i` | Input | DFT mode: clocks ungated and resets directly controllable |
| `pwr_switch_en_o` / `pwr_switch_ack_i` | Out / In | Power-switch request and acknowledge |
| `pwr_iso_o` | Output | Isolation clamp request for a switchable domain |
| `pwr_clk_en_o` / `pwr_clk_val_i` | Out / In | Root-clock enable and clock-valid handshake |

### 2.3 Handshakes (proposed)

| Interface | Signals | Protocol |
| --- | --- | --- |
| Quiescence (ARM Q-Channel) | `qreqn`, `qacceptn`, `qdeny`, `qactive` | The controller lowers `qreqn` before gating clock or power; the block drains its transactions and accepts (or denies if busy) |
| Power state (ARM P-Channel) | `preq`, `pstate`, `paccept`, `pdeny` | Multi-state requests (on, retention, off); the block completes its own housekeeping first |
| Reset | `rst_req_o`, `rst_ack_i` | Reset is physically asserted in the leaf synchronizers before isolation or power removal proceeds |

Never cut a clock or power on a timer or register write alone. Without an explicit quiescence handshake, a TileLink
transfer cut off mid-flight hangs the fabric: the crossbar has one request in flight per host and device and no timeout.

### 2.4 Domain matrix (proposed)

| Subsystem | Power domain | Clock | Reset |
| --- | --- | --- | --- |
| Reset and system controllers, wake-up logic | Always on | Free-running low-frequency clock | Power-on reset only; keeps reset cause across sleep |
| Core complex (`core`, bridge, JTAG debug) | Switchable; clock-gated on `WFI`, power-gated in deep sleep | Main clock, gated on quiescence | Core reset (today `core_reset_ni_o`) |
| Interconnect, boot ROM, RAM, scratch RAM ("TCM") | Switchable; retained RAM only if the memory macro supports it | Main clock | System reset (today `system_reset_ni_o`) |
| Core-local ITCM/DTCM (inside the core complex, optional) | With the core (their contents must survive a core reset, so a gate must keep the arrays powered); retained RAM only if the memory macro supports it | Main clock | Core reset resets their control state only; the array contents are not reset |
| DMA | Switchable | Main clock | System reset |
| GPIO, timer, UART, SPI | Switchable; wake detection stays always on | Main clock with software enable (today `peripheral_clock_enable_o`) | Peripheral reset (today `peripheral_reset_ni_o`) |

A deep-sleep implementation must decide which state survives (boot and wake vectors, `RESET_CAUSE`, scratch) and keep
exactly that in the always-on domain.

### 2.5 Proposed sequences

**Clock gating entry and exit.** Clear the software enable (or enter `WFI` and request quiescence), wait for the block to
report idle, then latch the gate enable low while the clock is low so no runt pulse is produced. Exit reverses this on an
active clock edge.

**Clock-source switch.** Quiesce the consumers, switch only when the new source is valid, then re-enable them. The
switch must be glitch-free; the current design has a single clock source, so this is only needed if a second one is added.

**Sleep entry.** Quiesce transactions, assert domain resets and wait for the reset acknowledge, assert isolation, gate the
clock, then disable the power switch.

**Wake-up.** A wake-up event in the always-on domain asserts isolation, enables the power switch and waits for
power-good, enables the root clock and waits for it to be valid, releases isolation, and finally releases resets
synchronously in ordered stages (system, then core and peripherals).

### 2.6 Proposed design rules

1. **Reset domain crossings.** A signal from a switchable domain into the always-on domain must be gated by the
   isolation clamp during reset and power-down, or sampled with a qualification enable, so an asynchronous assertion
   cannot propagate metastability.
2. **Local mechanism.** Clock gates and reset synchronizers sit inside the domain they serve so clock and reset trees stay
   local.
3. **One source of truth.** Domain, clock and reset lists should be generated from one description, as the address map is
   generated from `hw/auriga/data/auriga_soc.json`, so RTL, assertions and UPF cannot drift.
4. **Scan.** `scan_mode_i` bypasses all gates and reset synchronizers.

## 3. Verification

### 3.1 Implemented

`make -C hw/system/verilator_tb syscon-test` checks reset defaults and release sequencing, asynchronous assertion with
two-edge synchronous release, reset cause (power-on, software, clear), that a core reset waits for the write response, that
scratch and `RESET_CAUSE` survive it, the peripheral reset hold and clock-enable output, and that denied accesses change
nothing. `soc-smoke`, `soc-irq` and the ISA runs exercise the same resets through the full SoC.

### 3.2 Proposed assertions

These properties apply only if the proposed blocks are built. Signal names are those of section 2.2.

```systemverilog
// Reset release needs an enabled, valid clock
assert_clk_valid_before_release: assert property (
  @(posedge clk_aon_i) disable iff (!por_n_i)
  $rose(system_reset_ni_o) |-> (pwr_clk_en_o && pwr_clk_val_i)
);

// A busy block must never have its clock gated by hardware
assert_no_gate_while_busy: assert property (
  @(posedge clk_i) disable iff (!system_reset_ni_o || scan_mode_i)
  (!idle_i[0]) |=> clk_periph_en_o
);

// Power must not drop while the domain is un-isolated or out of reset
assert_isolate_and_reset_before_power_off: assert property (
  @(posedge clk_aon_i) disable iff (!por_n_i)
  (!pwr_switch_en_o) |-> (pwr_iso_o && !core_reset_ni_o)
);

// Isolation releases only after power is acknowledged good
assert_pwr_good_before_unisolate: assert property (
  @(posedge clk_aon_i) disable iff (!por_n_i)
  $fell(pwr_iso_o) |-> (pwr_switch_en_o && pwr_switch_ack_i)
);
```

Assumptions needed for formal runs: the always-on clock runs once power-on reset releases, `por_n_i` is held low for at
least four always-on cycles, `scan_mode_i` is static during functional operation, and the power-switch acknowledge arrives
within a bounded settling time.

Coverage goals: a complete deep-sleep entry and wake-up cycle; a wake-up that arrives during sleep entry; a software
core reset requested while the core is busy; and a software clock disable that races a hardware busy hint, where the
hardware hint must win.

## 4. Integration and signoff checklist

* **CDC and RDC.** Crossings between the always-on clock and the main clock use at least two-stage synchronizers, and a
  reset-domain-crossing review confirms that asserting a switchable-domain reset cannot corrupt always-on state.
  Today the only crossing in the design is TCK to `clk_i` inside the JTAG TAP; it is reviewed by simulation only.
* **Power intent.** If power domains are added, define the domains, isolation and retention in IEEE 1801 (UPF) to match the
  RTL isolation and power-switch timing.
* **DFT.** Check that scan mode bypasses every added clock gate and reset synchronizer.
* **Clock and reset constraints.** The ASIC SDC uses a 25 ns period as a bring-up constraint only; it is not a
  characterized frequency. See `auriga-impl`.
