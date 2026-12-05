# Auriga Clock and Reset Specification

## Scope and design choice

Auriga uses an externally supplied system clock and active-low asynchronous
reset, following a Caravel-style integration boundary: the enclosing board,
Caravel harness, or testbench owns clock generation and reset sequencing. The
SoC does not synthesize a clock internally. The SKY130 physical flow builds the
clock tree from `clk_i`; RTL does not create gated or divided clocks.

The top-level pins are `clk_i` and `arst_ni` on
[`auriga_soc_wrapper`](../../auriga/rtl/auriga_soc_wrapper.sv). The current ASIC SDC
uses a 25 ns (40 MHz) clock period as a bring-up constraint only. It is not a
characterized maximum-frequency or product guarantee. The external source must
be running and stable before reset is released.

## Clock topology

- `clk_i` drives the SoC clocked logic, including the CRU, core, interconnect,
  memories, DMA, and peripherals. It is the only functional SoC clock.
- `jtag_tck_i` is an independent external JTAG clock domain; it is not derived
  from `clk_i`.
- Clock buffering and skew management belong to the SKY130 physical-design
  flow's clock-tree synthesis (CTS), not RTL logic.
- `peripheral_clock_enable_o` is a software-controlled enable/status output.
  It is not an RTL clock gate and currently does not stop peripheral state from
  advancing. Do not AND it with `clk_i`; a future power-saving implementation
  must use a characterized integrated clock-gating cell and update its timing,
  verification, and physical views.

No ring oscillator, PLL, or DLL is instantiated. A ring oscillator is
process-, voltage-, and temperature-sensitive, and a PLL/DLL requires a
process-specific hard macro and analog verification. Neither can be represented
reliably by ordinary synthesizable RTL. Adding an internal source requires a
SKY130-compatible macro with simulation, Liberty, LEF, GDS, startup/lock,
frequency, jitter, and generated-clock constraints qualified together. This
baseline instead requires the external clock source.

## Reset behavior

`arst_ni` asserts reset asynchronously. Its deassertion passes through the
two-stage synchronizer in [`auriga_cru`](../rtl/auriga_cru.sv), clocked by
`clk_i`. Reset release therefore takes two rising edges after `arst_ni` goes
high. The synchronized `system_reset_ni_o` drives the SoC interconnect,
system-side JTAG logic, ROM, RAM, TCM, and DMA. Core and peripheral resets are
derived from the same synchronized release:

- `core_reset_ni_o = system_reset_ni_o` except for a one-cycle software reset
  pulse.
- `peripheral_reset_ni_o = system_reset_ni_o` unless software holds peripheral
  reset asserted.
- Reset assertion remains asynchronous, including for the synchronized reset
  outputs. A stopped `clk_i` therefore does not prevent assertion, but it does
  prevent release.

The external reset source must meet the input electrical requirements and must
remain asserted long enough to reset all attached logic. The synchronizer
reduces reset-removal risk; it is not a substitute for board-level
power-on-reset design or CDC analysis.

## CRU register interface

The CRU is mapped at `CRU_BASE_ADDR` (default `0xF000_0000`) and receives full
system addresses from the TileLink interconnect. Registers are 32-bit aligned,
full-word accesses; unsupported requests are returned as denied.

| Offset | Register | Access | Fields |
|---:|---|---|---|
| `0x00` | Status | Read | bit 0: synchronized system reset released; bit 1: core reset pending/active; bit 2: peripheral reset asserted; bit 3: peripheral clock enable |
| `0x04` | Reset control | Write/read | bit 0: request a one-cycle core reset after the write response is accepted; bit 1: hold peripheral reset while set |
| `0x08` | Clock control | Write/read | bit 0: peripheral clock enable output |

Reset defaults clear the peripheral reset hold and enable the peripheral clock
output. Software reset controls do not override the external reset pin.

## Verification

From the repository root:

```sh
make -C hw/system/verilator_tb cru-test
make -C hw/system/verilator_tb soc-smoke
make -C implementation/asic sim
make -C implementation/asic lint
```

The CRU test checks asynchronous reset assertion, two-edge synchronous
deassertion, register access, and software reset controls. The wrapper smoke
test checks the integrated reset release and executes firmware. ASIC lint
validates the RTL against the selected LibreLane/SKY130 setup; simulation and
lint are not analog oscillator, CDC, or tapeout signoff.

`make -C implementation/asic sim-all` runs the broader system regression,
including the independent JTAG-debug test.
