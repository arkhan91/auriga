# Auriga clock, reset and power management specification

This document specifies how clocks, resets and (optionally) power domains are managed in the Auriga SoC.
It separates what the RTL implements today from the proposed extensions, so the two are never confused.

| Area | Status |
| --- | --- |
| One external root clock with a gated clock per domain (core, memory, DMA, GPIO, timer, UART, SPI) | **Implemented** (`auriga_clock_ctrl`) |
| One reset per domain, ordered release, drain before software reset, reset cause | **Implemented** (`auriga_reset_ctrl`, `auriga_syscon`) |
| Bus isolation of a stopped or reset domain | **Implemented** (`auriga_tlul_isolate`) |
| Core sleep in `WFI` | **Implemented** (`core`, `sleep_o`) |
| Technology clock-gate cells in the ASIC and FPGA flows | Supplied by the implementation repositories, see 1.4 |
| Clock switching, dividers, PLLs, scan support | Proposed |
| Low-power states, power domains, isolation and retention (UPF) | Proposed |

Everything marked "implemented" is verified in simulation only; there is no CDC or RDC signoff, no gate-level or
timing verification of the gated clocks, no UPF and no physical power-domain implementation. Proposed items are design
intent and have no RTL.

## 1. Implemented behavior

### 1.1 Strategy

* **One root clock, gated branches.** `clk_i` is the only functional clock source. Every domain clock is `clk_i`
  behind a glitch-free clock gate, so the domains are synchronous and edge aligned: no new clock-domain crossings, no
  synchronizers or asynchronous bus bridges between them.
* **Policy central, mechanism local.** The system controller decides (enable and hold registers,
  `auriga_clock_ctrl`, `auriga_reset_ctrl`); an isolation cell on every bus port enforces it.
* **Never hang the bus.** A clock stops and a software reset is asserted only after the domain's outstanding bus
  requests have completed. An access to a disabled or held domain is answered with `denied`.

`jtag_tck_i` is a separate external clock domain, handled inside the JTAG debug block (`riscv_debug_tap`), which
crosses to `clk_i` with toggle handshakes.

### 1.2 Domains

The bit number is the domain's bit in `CLOCK_EN`, `RESET_HOLD` and `DOMAIN_STATUS`.

| Bit | Domain | Contents | Clock runs | Software reset |
| ---: | --- | --- | --- | --- |
| - | always on (`clk_i`) | Crossbar, system controller, interrupt controller, debug logic and monitor, core bridge, TCMs, data cache | Always | None (TCM control state and data cache follow the core reset) |
| 0 | core | `core` | Except while asleep in `WFI`; also during a core reset | `RESET_CTRL.CORE_RESET` |
| 1 | memory | Boot ROM, main RAM, scratch RAM | Only while a bus access is presented or outstanding, and in reset | None |
| 2 | DMA | `tlul_dma` | `CLOCK_EN`, and until its requests complete | `RESET_HOLD` |
| 3 | GPIO | `gpio` | `CLOCK_EN` and `CLOCK_CTRL` | `RESET_HOLD` or `PERIPHERAL_RESET_HOLD` |
| 4 | timer | `timer` | as GPIO | as GPIO |
| 5 | UART | `uart_tlul` | as GPIO | as GPIO |
| 6 | SPI | `spi_engine` | as GPIO | as GPIO |

The platform (`auriga_tlul_soc`) is generic: it takes the number of device domains and which of them are automatic
(gated by bus activity) or peripherals (also under `CLOCK_CTRL` and `PERIPHERAL_RESET_HOLD`). The table above is what
[`auriga_soc`](../hw/auriga/rtl/auriga_soc.sv) configures.

`ENABLE_CLOCK_GATING = 0` ties every domain clock to `clk_i`. Isolation and resets behave the same, but a disabled
block keeps running internally (a timer keeps counting) and `DOMAIN_STATUS` reports every clock as running.

### 1.3 Clock control

* `CLOCK_EN` (per domain, resets to all ones) and `CLOCK_CTRL` (all four peripherals, as before) disable clocks. A
  disabled block keeps its state and its pins hold their level; it is isolated, so accesses are denied, and its
  interrupts are held low. A UART or SPI frame in flight freezes: wait for the block to be idle first.
* A DMA disabled during a transfer finishes the request in flight, then stops; enabling it resumes the transfer.
* Nothing stops the clock of the crossbar, system controller, interrupt controller or debug logic.
* **`WFI`** sleeps once it leaves execute if at least one interrupt is enabled in `mie`, and wakes when an enabled
  interrupt is pending (whatever `mstatus.MIE`) or the debugger asks for a halt. With `mie = 0` it is a no-op. While
  the core clock is stopped `mcycle` and the performance counters do not advance.
* `peripheral_clock_enable_o` is still `system_reset_released && CLOCK_CTRL.PERIPHERAL_CLOCK_ENABLE &&
  !RESET_CTRL.PERIPHERAL_RESET_HOLD`, for logic outside the SoC.

### 1.4 The clock-gate cell

[`auriga_clock_gate`](../hw/system/rtl/auriga_clock_gate.sv) is a behavioral latch-and-AND model and the only
technology-dependent cell. It is listed in `hw/system/system_sim.f`, not `system.f`, like the behavioral RAM array. A
flow that uses clock gating supplies its own module of the same name and ports (a library clock-gating cell, or on an
FPGA a global clock buffer with clock enable, with constraints for the gated clocks); otherwise it sets
`ENABLE_CLOCK_GATING = 0`. The behavioral model must not be synthesized into LUT fabric.

### 1.5 Reset

[`auriga_reset_ctrl`](../hw/system/rtl/auriga_reset_ctrl.sv) turns the external asynchronous active-low reset
`arst_ni` and the software requests into the system reset, the core reset and one reset per device domain. The register
interface is [`auriga_syscon`](../hw/system/rtl/auriga_syscon.sv); the register map is in
[`hw/system/doc/README.md`](../hw/system/doc/README.md). The clock must be running and stable before reset is released.

| Order | Reset | Released, in `clk_i` edges after `arst_ni` | Asserted by |
| ---: | --- | --- | --- |
| 1 | system | `SYNC_STAGES` (2) | `arst_ni` only; software cannot assert it |
| 2 | device domains, `peripheral_reset_ni_o` | 3 | system reset, or the domain's software hold |
| 3 | core | 4 | system reset, or a software reset of `SOFT_RESET_CYCLES` (2) cycles |

Rules:

* Assertion is asynchronous from `arst_ni`; release is synchronous to `clk_i`.
* Every reset output is driven by a flip-flop (no logic in front of asynchronous reset pins).
* A domain hold isolates the domain at once and asserts the reset once no request is outstanding, at the earliest one
  cycle after the register changes. It stays asserted until the hold is cleared.
* A software core reset (`RESET_CTRL.CORE_RESET`) starts only after the write's TileLink response has been accepted
  and after the data cache and any debugger TCM access have completed; it sets `RESET_CAUSE.SOFTWARE`. A power-on or
  external reset sets `RESET_CAUSE.EXTERNAL`. Both bits are write-1-to-clear and survive a core reset.
* The TileLink bridge is flushed, not reset, by a core reset, so a request already in the fabric is completed.
* A software reset is synchronous and needs a running clock.
* The system controller itself, with `RESET_CAUSE` and the scratch registers, uses the external reset.

### 1.6 Sequences

**Power-on.** `arst_ni` asserts; all resets assert asynchronously. After it releases, the system, device and core
resets release in that order. `RESET_CAUSE` reads `0x1` and every clock is enabled.

**Software core reset.** Firmware writes `RESET_CTRL.CORE_RESET`; new data cache and debugger TCM requests are held
off, and once the response has been accepted and the outstanding ones have completed, `core_reset_ni_o` is low for two
cycles. Memory, peripherals, scratch registers and `RESET_CAUSE.EXTERNAL` are untouched.

**Stopping or resetting a device.** Firmware disables its interrupt in the interrupt controller, clears its
`CLOCK_EN` bit or sets its `RESET_HOLD` bit, and may poll `DOMAIN_STATUS`. Undo by writing the bit back.

## 2. Proposed extensions

Names below use the Auriga prefix and follow the existing `auriga_*` modules. None of the proposed blocks or signals
exists in the repository.

### 2.1 Partitioning

Keep **policy** (state machines that decide) separate from **mechanism** (local gates, synchronizers, isolation cells):

| Tier | Block | Role |
| --- | --- | --- |
| Policy | `auriga_power_ctrl` (proposed) | Low-power state machine, wake-up aggregation, power-switch and isolation requests |
| Policy | `auriga_clock_ctrl` (exists) | Would gain clock-source selection and peripheral idle hints |
| Policy | `auriga_reset_ctrl` (exists) | Would gain power-sequencing handshakes |
| Mechanism | `auriga_clock_gate`, `auriga_tlul_isolate` (exist), `auriga_iso_cell` (proposed) | Placed at the domain boundary; technology cells are replaced in the implementation repository |
| Boundary | `auriga_pd_boundary_*` (proposed) | Wrappers around a switchable domain holding isolation, retention and level-shifter cells |

Technology cells (clock gates, isolation, level shifters, power switches) must stay out of this repository, as the pad
ring and RAM macros do: they enter through the implementation repository. The behavioral `auriga_clock_gate` is a
simulation model for such a cell.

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
Clock gating and reset handle this today with the isolation cells' outstanding-request tracking (section 1); a power
switch would need the block-level handshakes above as well.

### 2.4 Power domain matrix (proposed)

Clocks and resets are as in section 1.2; only the power domains are proposed.

| Subsystem | Power domain |
| --- | --- |
| Reset and system controllers, wake-up logic | Always on, with a free-running low-frequency clock; keeps reset cause across sleep |
| Core complex (`core`, bridge, JTAG debug) | Switchable; power-gated in deep sleep |
| Interconnect, boot ROM, RAM, scratch RAM ("TCM") | Switchable; retained RAM only if the memory macro supports it |
| Core-local ITCM/DTCM (inside the core complex, optional) | With the core (their contents must survive a core reset, so a gate must keep the arrays powered); retained RAM only if the memory macro supports it |
| DMA | Switchable |
| GPIO, timer, UART, SPI | Switchable; wake detection stays always on |

A deep-sleep implementation must decide which state survives (boot and wake vectors, `RESET_CAUSE`, scratch) and keep
exactly that in the always-on domain.

### 2.5 Proposed sequences

**Clock-source switch.** Quiesce the consumers, switch only when the new source is valid, then re-enable them. The
switch must be glitch-free; the current design has a single clock source, so this is only needed if a second one is added.

**Sleep entry.** Quiesce transactions, assert domain resets and wait for the reset acknowledge, assert isolation, gate the
clock, then disable the power switch.

**Wake-up.** A wake-up event in the always-on domain asserts isolation, enables the power switch and waits for
power-good, enables the root clock and waits for it to be valid, releases isolation, and finally releases resets
in the order of section 1.5.

### 2.6 Proposed design rules

1. **Reset domain crossings.** A signal from a switchable domain into the always-on domain must be gated by the
   isolation clamp during reset and power-down, or sampled with a qualification enable, so an asynchronous assertion
   cannot propagate metastability.
2. **Local mechanism.** Clock gates and reset synchronizers sit inside the domain they serve so clock and reset trees stay
   local.
3. **One source of truth.** Domain, clock and reset lists should be generated from one description, as the address map is
   generated from `hw/auriga/data/auriga_soc.json`, so RTL, assertions and UPF cannot drift.
4. **Scan.** `scan_mode_i` bypasses all gates and reset synchronizers. The clock-gate cell has a `test_en_i` pin for
   this; it is tied low today.

## 3. Verification

### 3.1 Implemented

Run from the repository root:

* `make -C hw/system/verilator_tb syscon-test`: ordered release and asynchronous assertion, reset cause, that a core
  reset waits for the write response and for an outstanding core request, that a domain reset waits for its outstanding
  request, each gated clock counted while enabled, disabled, busy, held and asleep, the domain registers, and that
  denied accesses change nothing.
* `make -C hw/system/verilator_tb soc-clock-reset` (with and without the data cache): `WFI` sleep and wake by software
  interrupt, debug halt and core reset; no clock for a sleeping core or an idle memory; denied accesses to gated and
  held devices, with GPIO state kept or cleared; a timer that stops counting; DMA stopped and resumed, and reset, in the
  middle of a transfer; core resets during data cache refills; and that the trap taken out of `WFI` returns after it.
* `soc-smoke`, `soc-irq` and the ISA runs exercise the same resets and gated clocks through the full SoC.

Not covered: gate-level or timing simulation of the gated clocks, CDC/RDC analysis, and a slow completer behind an
isolation cell at SoC level (every device answers in one cycle; the drain wait is checked in `syscon-test`).

### 3.2 Proposed assertions

These properties apply only if the proposed blocks are built. Signal names are those of section 2.2.

```systemverilog
// Reset release needs an enabled, valid clock
assert_clk_valid_before_release: assert property (
  @(posedge clk_aon_i) disable iff (!por_n_i)
  $rose(system_reset_ni_o) |-> (pwr_clk_en_o && pwr_clk_val_i)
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
core reset requested while the core is busy; and a software clock disable that races an outstanding request.

## 4. Integration and signoff checklist

* **Clock gates.** Provide the technology cell (section 1.4), constrain the gated clocks and their enable paths, and
  build the clock tree balanced with `clk_i`. The memory gate's enable comes from the bus request through the crossbar
  arbitration, so it is the enable path most likely to be critical.
* **CDC and RDC.** The gated clocks are synchronous to `clk_i`; the only asynchronous crossing is TCK to `clk_i` inside
  the JTAG TAP, reviewed by simulation only. A reset-domain-crossing review should confirm that asserting a domain
  reset cannot corrupt always-on state.
* **Power intent.** If power domains are added, define the domains, isolation and retention in IEEE 1801 (UPF) to match the
  RTL isolation and power-switch timing.
* **DFT.** Connect `test_en_i` of the clock gates to scan enable and make the resets controllable in scan mode.
* **Clock and reset constraints.** The ASIC SDC uses a 25 ns period as a bring-up constraint only; it is not a
  characterized frequency. See `auriga-impl`.
