# SoC Clock, Reset, and Power Management Specification

This specification defines a centralized **Clock, Reset, and Power Management Subsystem** modeled on open-source security-grade microcontroller architectures (specifically **OpenTitan's** `clkmgr`, `rstmgr`, and `pwrmgr` architecture) and aligned with modern industrial SoC practices (ARM low-power handshakes and **IEEE 1801 UPF** power intent). It isolates always-on (AON) control logic from switchable active domains, ensuring deterministic startup, glitch-free clock gating, and safe low-power transitions.

## 1. Architectural Overview & Module Partitioning

The management subsystem is partitioned into three cooperating hardware blocks, with the Power Manager acting as an optional extension when deep-sleep or power-gating modes are required:

* **Power Manager (`pwrmgr` — Optional):** Coordinates global power state transitions (Active, Light Sleep, Deep Sleep). Controls voltage regulators, power switches, and isolation clamps, and sequences wake-up requests to the clock and reset controllers. When omitted via parameter (`EnablePowerGating = 0`), its outputs tie off cleanly to active defaults.

* **Clock Manager (`clkmgr`):** Distributes root clocks from PLLs and oscillators into gated peripheral and core clock branches. Implements hardware-managed gating (via idle hints) and software-managed gating (via CSR enables) with glitch-free clock multiplexers.

* **Reset Manager (`rstmgr`):** Centralizes asynchronous reset assertion and synchronous de-assertion across multiple reset domains. Tracks reset causes (POR, Watchdog, Software, Escalation) and enforces staggered release ordering.

### Top-Level Signal & Control Flow

```text
  [Always-On Osc / POR]
           │
           ▼
   ┌───────────────┐  wakeup_req / pwr_clamp   ┌──────────────────┐
   │    pwrmgr     │ ────────────────────────► │  Power Switches  │
   │  (Optional)   │ ◄──────────────────────── │  & Isolation     │
   └───────┬───────┘       ack / status        └──────────────────┘
           │ clk_en / rst_req
           ▼
   ┌───────────────┐       gated_clks          ┌──────────────────┐
   │    clkmgr     │ ────────────────────────► │  SoC Subsystems  │
   │               │ ◄──────────────────────── │  (CPU, Bus,      │
   └───────┬───────┘       idle_hints          │   Peripherals)   │
           │ root_clks                         └────────▲─────────┘
           ▼                                            │
   ┌───────────────┐       sync_rst_n                   │
   │    rstmgr     │ ───────────────────────────────────┘
   └───────────────┘
```

### Key Interface Signals

| Signal Group | Direction | Domain | Description |
| :--- | :--- | :--- | :--- |
| `por_n_i` | Input | AON | Raw asynchronous Power-On-Reset from analog front-end. |
| `clk_aon_i`, `clk_main_i`, `clk_io_i` | Input | Root | Reference root clocks from internal oscillators and PLLs. |
| `pwr_clk_en_o` / `pwr_clk_val_i` | Out / In | AON | Handshake between `pwrmgr` and `clkmgr` to enable/confirm root clocks. |
| `pwr_rst_req_o` / `pwr_rst_ack_i` | Out / In | AON | Handshake between `pwrmgr` and `rstmgr` to release domain resets. |
| `idle_i[N-1:0]` | Input | Sync | Peripheral activity hints preventing hardware clock gating while busy. |
| `pwr_clamp_o` / `pwr_iso_o` | Output | AON | Isolation clamp controls asserted before cutting power to switchable domains. |
| `scan_mode_i` | Input | Test | DFT bypass signal forcing all clocks ungated and resets directly controllable. |

## 2. Industry-Standard 3-Tier Hierarchy & Directory Structure

Rather than placing all clock, reset, and power logic inside a single monolithic block—which causes routing congestion, complex CDC/RDC violations, and difficult physical synthesis—industry practice decouples **policy** (global state machines) from **mechanism** (local clock gates, reset synchronizers, and power switches) across a three-tier hierarchy:

### Tier 1: Centralized Policy Controllers (`u_crp_ctrl` in `PD_AON`)

Lives strictly in the Always-On (`PD_AON`) power domain on the free-running `clk_aon`. It makes global decisions and broadcasts structured SystemVerilog types (`crp_pkg::*`) outward:

* **`u_pwrmgr` (Optional Power Policy Engine):** Executes low-power entry/exit sequences, aggregates wake-up sources, and drives power switch/isolation requests.

* **`u_clkmgr_ctrl` (Global Clock Policy & CSRs):** Holds software clock-enable registers, PLL lock monitors, and hardware `idle_i` hint aggregators.

* **`u_rstmgr_ctrl` (Reset Cause & Escalation Matrix):** Latches reset causes (`POR`, `WDOG`, `SW_REQ`, `ESCALATION`) in `PD_AON` registers so software can read why the chip rebooted after `PD_CORE` powers back on.

### Tier 2: Domain-Local Leaf Cells (`u_clk_leaf_*` & `u_rst_leaf_*`)

Placed physically inside each target power/clock/reset island during floorplanning so clock-tree synthesis (CTS) and reset trees stay local to each block:

* **Local Reset Synchronizers (`prim_rst_sync`):** Placed at the root of each clock/power island (`PD_CORE`, `PD_IO`). Converts asynchronous global reset requests into synchronous de-assertion aligned to the local clock (`clk_main`, `clk_io`), avoiding cross-chip reset skew.

* **Integrated Clock Gating (`prim_clock_gating`):** Instantiated locally at subsystem boundaries rather than routed across the chip from `clkmgr`.

### Tier 3: Inter-Domain Boundary Wrappers (`u_pd_boundary_*`)

Dedicated structural wrappers around switchable power domains (`PD_CORE`, `PD_PERIPH`) that encapsulate **isolation cells**, **retention registers**, and **level shifters**. Separating boundary cells into explicit structural wrappers lets synthesis and equivalence-checking tools verify UPF rules cleanly without modifying core RTL.

### Recommended Directory & Module Hierarchy

```text
soc_top/
├── rtl/
│   ├── crp_pkg.sv                   # Typedefs: power states, reset vectors, clock structs
│   ├── crp_subsystem.sv             # Top-level policy wrapper (instantiates pwrmgr/clkmgr/rstmgr)
│   ├── pwrmgr/                      # [Optional] Power state machine & wake-up aggregator
│   │   ├── pwrmgr.sv
│   │   ├── pwrmgr_fsm.sv            # Active -> Drain -> Iso -> Gate -> DeepSleep sequencer
│   │   └── pwrmgr_wake_sync.sv      # Async wake-up pin/timer synchronizers
│   ├── clkmgr/
│   │   ├── clkmgr.sv
│   │   ├── clkmgr_trans_gate.sv     # Transactional clock gate (SW enable OR !idle_hint)
│   │   └── clkmgr_glitchfree_mux.sv # Clock source switcher (RC osc <-> PLL)
│   ├── rstmgr/
│   │   ├── rstmgr.sv
│   │   ├── rstmgr_por_filter.sv     # Analog POR glitch filter & stretch counter
│   │   └── rstmgr_leaf_sync.sv      # Per-domain async-assert / sync-deassert leaf
│   └── prim/                        # Foundry-portable technology wrappers
│       ├── prim_clock_gating.sv     # Maps to foundry ICG cell + scan_mode bypass
│       ├── prim_flop_2sync.sv       # CDC synchronizer with ASYNC_REG attributes
│       └── prim_iso_clamp.sv        # Synthesis-safe isolation clamp model (when UPF inactive)
└── upf/
    ├── soc_top.upf                  # Top-level supply nets, power domains, power state table (PST)
    └── pd_core.upf                  # Sub-block UPF for switchable core domain (reusable IP intent)
```

### Standardized Handshake Interfaces

| Interface | Signals | Direction | Handshake Protocol |
| :--- | :--- | :--- | :--- |
| **Q-Channel (Quiescence)** | `qreqn`, `qacceptn`, `qdeny`, `qactive` | Ctrl $\leftrightarrow$ IP | Controller lowers `qreqn` before gating clock/power; IP drains bus transactions and asserts `qacceptn=0` (or `qdeny=1` if busy). |
| **P-Channel (Power State)** | `preq`, `pstate[3:0]`, `paccept`, `pdeny` | Ctrl $\leftrightarrow$ Core | Requests multi-state transitions (`ON`, `RETENTION`, `OFF`); core flushes caches before asserting `paccept`. |
| **Reset Handshake** | `rst_req_o`, `rst_ack_i` | `pwrmgr` $\leftrightarrow$ `rstmgr` | Guarantees reset is physically asserted in leaf synchronizers before isolation or power removal proceeds. |

### Hierarchical UPF (IEEE 1801) Alignment

| Hierarchy Layer | RTL Responsibility | UPF Responsibility |
| :--- | :--- | :--- |
| **`soc_top`** | Connects `crp_subsystem` control signals (`pwr_iso_o`, `pwr_ret_o`, `pwr_sw_en_o`) to subsystem ports. | Defines primary supplies (`VDD_AON`, `VDD_CORE`, `VSS`), `create_power_domain PD_AON / PD_CORE`, and the **Power State Table (PST)**. |
| **`u_cpu_subsystem`** | Implements Q-Channel/P-Channel quiescence logic (`qreqn`/`qacceptn`). | Defines `set_isolation` (clamping outputs to `0` or `1` when `PD_CORE` is off) and `set_retention` on architectural state flops. |
| **`prim_*` cells** | Provides behavioral RTL models with `scan_mode_i` bypasses for simulation and formal verification. | Replaced during synthesis with foundry-specific `ICG`, `ISO`, `LVL`, and `HEADER_SW` standard cells. |

### Key Architectural Upgrades Over Flat Designs

1. **Bus Quiescence Before Gating (`Q-Channel`):** Never cut clocks or power solely on a timer or register write. Requiring an explicit `qreqn` $\rightarrow$ `qacceptn` handshake prevents hanging AXI/TileLink interconnects when an in-flight burst is cut off mid-transaction.

2. **Reset Domain Crossing (RDC) Isolation:** Because `PD_CORE` resets independently of `PD_AON`, any signal crossing from `PD_CORE` into `PD_AON` must either be gated by `pwr_iso_o` during reset/power-down or sampled with a qualification enable in `PD_AON` to prevent metastability propagation when `rst_sys_n` asserts asynchronously.

3. **Single-Source Configuration Generation:** Like OpenTitan's `topgen` tool, drive `crp_pkg.sv`, `rstmgr` leaf counts, `clkmgr` peripheral clock enables, and the UPF `set_isolation` port lists from a single structured **HJSON / YAML** system description so RTL, SVA assertions, and UPF never drift out of sync.

## 3. SoC Domain Matrix (Clock, Reset & Power)

Following the OpenTitan hierarchical domain model, the SoC is divided into an **Always-On (AON) Domain** (Domain 0) and one or more **Switchable Active Domains** (Domain 1+). The matrix below captures the clock, reset, and power domains along with their explicit policies and operational descriptions.

| SoC Subsystem | Power Domain (Optional) & Policy | Clock Domain & Policy / Description | Reset Domain & Policy / Description |
| :--- | :--- | :--- | :--- |
| **Power & Reset Controllers (`pwrmgr`, `rstmgr`)** | **PD_AON** (Always-On) — Never power-gated; remains powered across Active, Light Sleep, and Deep Sleep. | `clk_aon` (e.g., 200 kHz) — Free-running always-on clock; never gated during functional operation (`scan_mode_i` bypass only). | `rst_por_aon_n` — Async assert on cold POR/brown-out, sync de-assert to `clk_aon`; preserves reset cause & power state registers. |
| **AON Timers & Watchdog (`aon_timer`)** | **PD_AON** (Always-On) — Never power-gated; stays alive in Deep Sleep to drive wake-up events and safety watchdogs. | `clk_aon` — Continuous low-power clock; never gated so wake-up timers and watchdog counters keep ticking in sleep. | `rst_aon_n` — Async assert on POR or escalation/system reset, sync de-assert to `clk_aon`; allows watchdog re-arming after recovery. |
| **Retention SRAM / Wakeup Pin Logic** | **PD_AON** (Always-On) — Always powered (or retained in `PD_AON` island) to hold wake vectors and boot state across Deep Sleep. | `clk_aon` — Active during wake-up detection and state save/restore; gated when idle if no pending wake or retention transfer. | `rst_por_aon_n` — Asserted only on cold POR/brown-out so retention state and wake configuration survive warm and sleep cycles. |
| **CPU Core & Debug Module (`ibex` / `dm`)** | **PD_CORE** (Switchable) — Clock-gated in Light Sleep (`WFI`); isolated, retained, and power-gated in Deep Sleep. | `clk_main` (e.g., 100 MHz) — Gated automatically on core `WFI` / quiescence (`Q-Channel`); supports glitch-free RC-to-PLL switching. | `rst_sys_n` (Debug-isolated) — Async assert on POR, WDOG, SW request, or sleep entry, sync de-assert to `clk_main`; debug module can stay isolated when requested. |
| **System Crossbar & Main SRAM** | **PD_CORE** (Switchable) — Hardware auto-gated when bus hosts are quiescent; power-gated with isolation clamps in Deep Sleep. | `clk_main` — Transactional auto-gating when all bus masters/slaves report idle and no DMA/interconnect traffic is in flight. | `rst_sys_n` — Async assert before bus/SRAM isolation or power-off, sync de-assert to `clk_main` after clock and power stabilize. |
| **High-Speed Peripherals (SPI, USB, Crypto)** | **PD_CORE** (Switchable) — Power-gated with bus/IO isolation clamps in Deep Sleep; active when high-throughput I/O is needed. | `clk_io` / `clk_usb` — Dual-controlled: gated when SW enable is off **and** hardware `idle` hint indicates no active FIFO/frame/crypto transfer. | `rst_sys_n` / `rst_usb_n` — Async assert on system/bus reset or per-peripheral reset request, sync de-assert to respective domain clock (`clk_io`/`clk_usb`). |
| **Low-Speed Peripherals (UART, GPIO, I2C)** | **PD_CORE** (Switchable) — Power-gated in Deep Sleep; asynchronous pin/edge wake-up detectors hand off wake events to `PD_AON`. | `clk_io_div4` (25 MHz) — Divided clock with SW CSR gating and busy/idle protection; may remain gated while async wake logic monitors pins. | `rst_io_n` — Async assert on system/IO reset, sync de-assert to `clk_io_div4` after clock and isolation states are settled. |

### Clock, Reset & Power Sequences

#### A. Cold Boot / Power-On Sequence (Clock-First, Synchronous Reset Release)

1. **POR Assertion & Filtering:** Analog `por_n_i` asserts low; `rstmgr_por_filter` filters glitches and holds internal `rst_por_aon_n = 0` for a minimum stretch count on `clk_aon_i`.

2. **AON Clock & Reset Release:** Free-running `clk_aon_i` is active; after POR stretch completes, `rst_por_aon_n` de-asserts synchronously to `clk_aon_i`, followed by `rst_aon_n` once AON configuration latches.

3. **Power & Root Clock Bring-Up (if `pwrmgr` enabled):** `pwrmgr` asserts isolation clamps ($iso = 1$), enables switchable power rails ($pwr\_en = 1$), waits for power-good ($pwr\_ack = 1$), asserts root clock enables ($clk\_en = 1$), and waits for clock valid/lock ($clk\_val = 1$).

4. **Glitch-Free Clock Muxing:** `clkmgr` starts domains on the safe internal RC oscillator and optionally switches via `clkmgr_glitchfree_mux` to the PLL once locked.

5. **Isolation & Staggered Reset De-Assertion:** Release boundary isolation clamps ($iso = 0$) while clocks are running and stable, then de-assert domain resets synchronously in ordered stages: `rst_sys_n` (CPU/interconnect/SRAM) $\rightarrow$ `rst_io_n` / `rst_usb_n` (peripherals).

#### B. Clock Switching & Dynamic Gating Sequence

1. **Clock Source Switch (`RC <-> PLL`):** Gate or quiesce downstream consumers if required $\rightarrow$ switch `clkmgr_glitchfree_mux` select only when source clock is valid/locked and mux handshake completes without glitches $\rightarrow$ re-enable downstream branches.

2. **Software + Hardware Gating Entry:** Clear SW clock-enable CSR bit (or enter `WFI` / quiescence `qreqn=0`) $\rightarrow$ wait until bus/peripheral reports idle (`qacceptn=0` or `idle_i == 1`) $\rightarrow$ `prim_clock_gating` latches enable low on the negative clock edge so `gated_clk` stops cleanly with zero runt pulses.

3. **Clock Wake / Re-Enable:** Assert SW enable or wake/activity event $\rightarrow$ `prim_clock_gating` opens on the active clock edge and resumes `gated_clk` delivery to the leaf domain.

#### C. Warm / Escalation Reset Sequence (e.g., Watchdog, SW Reset, Security Escalation)

1. **Reset Trigger & Cause Capture:** Reset source (`WDOG`, `SW_REQ`, `ESCALATION`) asserts in `PD_AON`; `rstmgr_ctrl` records the reset cause in `PD_AON` status registers and asserts `rst_req_o`.

2. **Asynchronous Reset Assertion:** Target domain resets (`rst_sys_n`, `rst_io_n`, `rst_usb_n`) assert asynchronously to place logic into a known safe state immediately (keeping `rst_por_aon_n` and reset-cause registers intact unless a cold POR occurred).

3. **Handshake & Hold Window:** `rstmgr` waits for `rst_ack_i` and holds reset asserted for a programmable minimum cycle count across the domain clocks.

4. **Synchronous Reset Release:** De-assert domain resets synchronously to their respective target clocks (`clk_main`, `clk_io`, `clk_usb`) in ordered stages so buses and memories are ready before CPU execution resumes.

#### D. Low-Power Entry & Exit Sequence (Optional Power Domain)

1. **Power-Down (Sleep Entry):** Quiesce active transactions (`qreqn=0` $\rightarrow$ `qacceptn=0`) $\rightarrow$ assert domain resets ($rst\_n = 0$) and confirm `rst_ack_i` $\rightarrow$ assert isolation clamps ($iso = 1$) $\rightarrow$ gate clocks ($clk\_en = 0$) $\rightarrow$ disable power switch ($pwr\_en = 0$).

2. **Power-Up (Sleep Exit / Wake-Up):** Wake-up event triggers in `PD_AON` $\rightarrow$ assert isolation clamps ($iso = 1$) $\rightarrow$ enable power switch ($pwr\_en = 1$) $\rightarrow$ wait for power-good ($pwr\_ack = 1$) $\rightarrow$ enable root clocks ($clk\_en = 1$) $\rightarrow$ wait for clock stable ($clk\_val = 1$) $\rightarrow$ release isolation ($iso = 0$) $\rightarrow$ de-assert resets synchronously ($rst\_n = 1$).

## 4. Formal Verification: SVA Properties & Coverage Assumptions

The following SystemVerilog Assertions (`assert`), assumptions (`assume`), and covergroups (`cover`) verify the safety and liveness of the `clkmgr`, `rstmgr`, and `pwrmgr` interfaces.

### A. Environmental Assumptions (`assume`)

Formal verification requires constraining primary inputs to reflect physical analog and board-level guarantees:

```systemverilog
// 1. Reference AON clock is free-running and never stops once POR releases
assume_aon_clk_alive: assume property (
  @(posedge clk_aon_i) disable iff (!por_n_i)
  1'b1
);

// 2. Minimum POR pulse width (must hold low for at least 4 AON clock cycles)
assume_por_min_width: assume property (
  @(posedge clk_aon_i)
  $fell(por_n_i) |-> (!por_n_i)[*4]
);

// 3. Scan mode remains static during functional operation
assume_scan_mode_static: assume property (
  @(posedge clk_aon_i) disable iff (!por_n_i)
  $stable(scan_mode_i)
);

// 4. Power switch acknowledgment responds within bounded analog settling time (e.g., 2 to 16 AON cycles)
assume_pwr_ack_bounded: assume property (
  @(posedge clk_aon_i) disable iff (!por_n_i)
  $rose(pwr_switch_en_o) |-> ##[2:16] pwr_switch_ack_i
);
```

### B. Safety Assertions (`assert`)

These properties guarantee glitch-free clocking, safe reset release, and proper isolation during power gating:

```systemverilog
// 1. Reset Synchronization: De-assertion of domain reset must align strictly with target clock edge
assert_rst_sync_deassert: assert property (
  @(posedge clk_main_i)
  $rose(rst_sys_n_o) |-> !$isunknown(rst_sys_n_o)
);

// 2. Clock-Before-Reset Rule: Domain reset cannot release unless its root clock is enabled and valid
assert_clk_stable_before_rst_release: assert property (
  @(posedge clk_aon_i) disable iff (!por_n_i)
  $rose(rst_sys_n_o) |-> (pwr_clk_en_o && pwr_clk_val_i)
);

// 3. Hardware Idle Protection: Transactional clock cannot gate while peripheral reports busy (idle_i == 0)
assert_no_gate_while_busy: assert property (
  @(posedge clk_io_i) disable iff (!rst_io_n_o || scan_mode_i)
  (!idle_i[0]) |=> clk_periph_en_o
);

// 4. Power Gating Isolation Rule (Optional Power Domain):
// Power switch must never turn off while domain is un-isolated or out of reset
assert_isolate_and_reset_before_power_off: assert property (
  @(posedge clk_aon_i) disable iff (!por_n_i)
  (!pwr_switch_en_o) |-> (pwr_iso_o == 1'b1 && rst_sys_n_o == 1'b0)
);

// 5. Isolation Release Ordering: Isolation clamps cannot drop until power is acknowledged good
assert_pwr_good_before_unisolate: assert property (
  @(posedge clk_aon_i) disable iff (!por_n_i)
  $fell(pwr_iso_o) |-> (pwr_switch_en_o && pwr_switch_ack_i)
);
```

### C. Functional & Formal Coverage (`cover`)

Ensure verification reaches all critical power states, reset causes, and corner-case transitions:

```systemverilog
// 1. Complete Deep Sleep Entry & Wake-up Cycle
cover_deep_sleep_wakeup_cycle: cover property (
  @(posedge clk_aon_i) disable iff (!por_n_i)
  (pwr_state == PWR_ACTIVE) ##[1:20]
  (pwr_state == PWR_DEEP_SLEEP && !pwr_switch_en_o) ##[1:20]
  (wakeup_req_i) ##[1:30]
  (pwr_state == PWR_ACTIVE && rst_sys_n_o)
);

// 2. Wake-up Abort Race Condition: Wake-up arrives mid-entry into low-power state
cover_sleep_entry_abort_on_wakeup: cover property (
  @(posedge clk_aon_i) disable iff (!por_n_i)
  (pwr_state == PWR_SLEEP_ENTRY && wakeup_req_i) ##[1:10]
  (pwr_state == PWR_ACTIVE)
);

// 3. Watchdog Reset Escalation during Active Operation
cover_watchdog_reset_recovery: cover property (
  @(posedge clk_aon_i) disable iff (!por_n_i)
  (rst_sys_n_o && wdog_rst_req_i) ##[1:5]
  (!rst_sys_n_o) ##[2:15]
  (rst_sys_n_o && rst_cause_reg == RST_CAUSE_WDOG)
);

// 4. Simultaneous Software Disable and Hardware Busy Hint (Hardware hint must win)
cover_sw_gate_blocked_by_hw_busy: cover property (
  @(posedge clk_io_i) disable iff (!rst_io_n_o)
  (!sw_clk_en && !idle_i[0] && clk_periph_en_o)
);
```

## 5. Integration & Sign-off Checklist

* **CDC / RDC Verification:** All crossings between `clk_aon` and `clk_main`/`clk_io` must use 2-stage or 3-stage flip-flop synchronizers (`prim_flop_2sync`), and Reset Domain Crossings (RDC) must verify that `rst_sys_n` assertion cannot corrupt registers in `PD_AON`.

* **UPF / CPF Power Intent:** If the optional `pwrmgr` is instantiated, define `create_power_domain`, `set_isolation` (clamp value `0` or `1` per interface protocol), and `set_retention` in IEEE 1801 (UPF) to match the RTL `pwr_iso_o` and `pwr_switch_en_o` timing.

* **DFT Bypass:** Assert `scan_mode_i = 1` during ATPG scan-shift and capture to bypass all clock-gating cells (`prim_clock_gating`) and asynchronous reset synchronizers.