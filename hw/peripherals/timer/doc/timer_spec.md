# Timer Peripheral

## Purpose and status

`timer` is an implemented 32-bit count/compare timer with a level interrupt.
It is a TileLink-UL device used by the SoC for elapsed-cycle measurement and
machine timer interrupts.

Authoritative sources:

- RTL: [`../rtl/timer.sv`](../rtl/timer.sv)
- Register description: [`../data/timer_regs.json`](../data/timer_regs.json)
- SoC integration: [`../../../auriga/rtl/auriga_soc.sv`](../../../auriga/rtl/auriga_soc.sv)
- Generated SoC address map: [`../../../auriga/doc/address_map.md`](../../../auriga/doc/address_map.md)

The timer has focused PWM coverage and is also exercised by the SoC smoke and
interrupt tests.

## PWM output

The timer includes one implemented PWM output with an independent phase
counter. The output is available at the `auriga_soc` boundary for a wrapper to
route to a physical pin or testbench.

Selected profile:

- one PWM output;
- a dedicated period register;
- active-high output by default, with runtime inversion control;
- the existing `COMPARE` value is the PWM high-time threshold;
- the existing elapsed-cycle `COUNT` continues to increment independently of
  the PWM phase.

External logic signal:

| Port | Direction | Width | Meaning |
| --- | --- | --- | --- |
| `pwm_o` | output | 1 | Single-channel PWM waveform |

No physical chip or FPGA pin is currently assigned to this signal. The RTL
output is intentionally left available for implementation repositories to
route without changing the timer register behavior.

### PWM registers

| Offset | Register | Access | Reset | Description |
| --- | --- | --- | --- | --- |
| `0x0C` | `PERIOD` | RW | `0x00000000` | Number of PWM clock ticks in one period |
| `0x08[1]` | `CONTROL.PWM_ENABLE` | RW | `0` | Enables PWM phase advancement and output |
| `0x08[2]` | `CONTROL.PWM_INVERT` | RW | `0` | Inverts the active output state |

The existing register assignments remain:

| Register/bit | Existing behavior |
| --- | --- |
| `CONTROL[0]` `ENABLE` | Enables the 32-bit elapsed `COUNT` and the level timer interrupt |
| `CONTROL[31:3]` | Reserved |
| `COMPARE` | Timer interrupt threshold and PWM duty threshold |

### PWM state and operation

An internal `pwm_phase_q` advances separately from `COUNT`:

```systemverilog
if (pwm_enable_q && period_q != 0) begin
    if (pwm_phase_q >= period_q - 1'b1)
        pwm_phase_q <= 0;
    else
        pwm_phase_q <= pwm_phase_q + 1'b1;
end
```

The PWM output is evaluated from the current phase and compare threshold:

```systemverilog
pwm_active = pwm_enable_q &&
             (period_q != 0) &&
             (pwm_phase_q < compare_q);
pwm_o = pwm_invert_q ? !pwm_active : pwm_active;
```

The output is level-stable between clock edges. For a requested period of
`P` and duty of `D`, behavior is:

- each PWM period contains `P` rising clock edges;
- `pwm_phase_q` counts `0, 1, ... P-1`;
- `pwm_o` is active for `min(D, P)` phase positions;
- output frequency is `f_clk / P`;
- requested duty percentage is `min(D, P) / P`.

Examples for a 40 MHz clock:

| `PERIOD` | `COMPARE` | Frequency | Active duty |
| ---: | ---: | ---: | ---: |
| 400 | 100 | 100 kHz | 25% |
| 2000 | 1000 | 20 kHz | 50% |
| 40000 | 16000 | 1 kHz | 40% |

`PERIOD = 0` disables phase advancement and produces the inactive output state
after reset or after a write. `COMPARE = 0` produces 0% active duty.
`COMPARE >= PERIOD` produces 100% active duty. `PWM_INVERT` reverses the final
pin level after these calculations; therefore, a 0% active configuration
drives `1` when inversion is enabled.

### Interaction with the count/compare timer

PWM phase advancement is independent of `timer_enable_q` and `COUNT`. This
preserves the existing timer functions:

- `CONTROL[0]` controls the elapsed counter and `timer_interrupt`;
- `CONTROL[1]` controls PWM;
- `CONTROL[2]` controls polarity.

`COMPARE` remains shared by the two functions. Software that needs a timer
interrupt and PWM duty threshold cannot use unrelated values simultaneously.
Future independent-threshold requirements should add a separate PWM duty
register rather than overloading `COMPARE` further.

Writing `PERIOD`, `COMPARE`, or polarity is accepted immediately by the
registers. The PWM output changes combinationally with `COMPARE` and polarity.
The phase counter is not reset by those writes unless the implementation adds
an explicit restart or synchronous-update policy. Resetting `PWM_ENABLE`
stops the phase and leaves the output inactive (or high when inverted).

### PWM reset behavior

Reset performs:

- set `PERIOD` to zero;
- clear `pwm_phase_q`;
- clear `PWM_ENABLE`;
- clear `PWM_INVERT`;
- drive `pwm_o` to the non-inverted inactive level, zero.

The existing `COUNT`, `COMPARE`, `CONTROL[0]`, and timer interrupt reset
behavior remains unchanged.

`pwm_o` is wired from `timer` through `auriga_peripheral_subsystem` to
`auriga_soc`. The generated address map and C header include `PERIOD`; the
authoritative JSON register description includes all PWM control bits.

## SoC integration

| Property | Value |
| --- | --- |
| SoC base address | `0x40001000` |
| SoC window | `0x40001000` to `0x40001FFF` (4 KiB) |
| TileLink device slot | Generated `TIMER_INDEX`; currently slot 4 in the external-device array |
| Clock | Main system `clk_i` |
| Reset | Timer domain reset supplied to `auriga_peripheral_subsystem` |
| Outputs | `timer_interrupt`, `pwm_o` |
| Interrupt route | Connected directly to the core's machine timer interrupt input (`mtip`); it does not pass through the external interrupt controller |

The module has a logic `pwm_o` port but no current physical chip/FPGA pin
assignment. One count step is one rising edge of `clk_i` while enabled.

## TileLink interface

| Port | Direction | Width/type | Meaning |
| --- | --- | --- | --- |
| `clk_i` | input | 1 | Counter and request clock |
| `arst_ni` | input | 1 | Active-low asynchronous reset |
| `host_i` | input | `tl_h2d_t` | TileLink A request and D-ready |
| `device_o` | output | `tl_d2h_t` | TileLink A-ready and D response |
| `timer_interrupt` | output | 1 | Level compare interrupt |
| `pwm_o` | output | 1 | Single-channel PWM waveform |

The timer supports one outstanding TileLink request. `device_o.a_ready` is
high only while no D response is pending. An accepted request captures its
`size` and `source` in the response. The D response is held until
`host_i.d_ready`.

Supported operations are:

- `Get` -> `AccessAckData`
- `PutFullData` -> `AccessAck`
- `PutPartialData` -> `AccessAck`

The following requests are denied:

- unsupported A opcode;
- corrupt request;
- transfer size other than `2'd2` (four bytes);
- address not word-aligned;
- decoded offset greater than `0x0c`.

A denied access does not change timer state. A denied read returns zero D data.
The timer currently uses `host_i.a.address[7:0]` to decode registers.

## Implemented register map

| Offset | Register | Access | Reset | Description |
| --- | --- | --- | --- | --- |
| `0x00` | `COUNT` | RW | `0x00000000` | Current 32-bit counter value |
| `0x04` | `COMPARE` | RW | `0x00000000` | Comparison value used for the interrupt level |
| `0x08` | `CONTROL` | RW | `0x00000000` | Counter enable, PWM enable and PWM inversion |
| `0x0C` | `PERIOD` | RW | `0x00000000` | PWM period in clock ticks |

### `COUNT` (`0x00`)

| Bits | Field | Access | Reset | Behavior |
| --- | --- | --- | --- | --- |
| `31:0` | `VALUE` | RW | `0x00000000` | Counter state |

While enabled, `VALUE` increments by one on every rising clock edge. It wraps
modulo 2^32 from `0xFFFFFFFF` to `0x00000000`.

The register is software writable. A bus write to `COUNT` is the last
assignment in the clocked block, so it overrides the normal increment that
would otherwise occur on the same edge.

`PutPartialData` writes only byte lanes selected by `host_i.a.mask`.
`PutFullData` normally uses `1111`.

### `COMPARE` (`0x04`)

| Bits | Field | Access | Reset | Behavior |
| --- | --- | --- | --- | --- |
| `31:0` | `VALUE` | RW | `0x00000000` | Interrupt threshold |

The value is stored exactly as written. There is no prescaler, compare-clear
mode, one-shot mode or separate interrupt enable bit.

### `CONTROL` (`0x08`)

| Bits | Field | Access | Reset | Behavior |
| --- | --- | --- | --- | --- |
| `31:3` | Reserved | R | `0` | Read as zero |
| `2` | `PWM_INVERT` | RW | `0` | Inverts the PWM output |
| `1` | `PWM_ENABLE` | RW | `0` | Enables PWM phase advancement |
| `0` | `ENABLE` | RW | `0` | `1` increments the counter; `0` stops it |

Only a write with byte lane 0 selected updates these three control bits.
Reserved bits and other lanes do not change state. Reads return
`{29'b0, pwm_invert_q, pwm_enable_q, timer_enable_q}`.

### `PERIOD` (`0x0C`)

| Bits | Field | Access | Reset | Behavior |
| --- | --- | --- | --- | --- |
| `31:0` | `VALUE` | RW | `0x00000000` | PWM period in rising clock edges |

Byte lanes selected by `host_i.a.mask` update the period value. `0` stops phase
advancement and drives the inactive PWM state.

## Counter and interrupt behavior

The interrupt output is purely combinational:

```systemverilog
timer_interrupt = timer_enable_q &&
                  (timer_count_q >= timer_compare_q);
```

Consequences:

- The interrupt is level-sensitive.
- It is inactive while `ENABLE` is zero, including when
  `COUNT >= COMPARE` is true.
- With the reset values unchanged, enabling the timer immediately asserts the
  interrupt because `COUNT == COMPARE == 0`.
- The interrupt remains asserted after the count passes `COMPARE`; there is no
  auto-clear, write-one-to-clear register or pulse generation.
- Software clears the condition by disabling `ENABLE`, increasing `COMPARE`
  above `COUNT`, or lowering `COUNT` below `COMPARE`. On later 32-bit counter
  wrap, the compare condition may deassert and reassert according to the current
  unsigned values.
- Reads do not acknowledge or clear the interrupt.

The comparison is unsigned 32-bit (`>=`), not a wrap-aware elapsed-time
comparison.

## Programming examples

Stop, preset, and enable the timer:

```c
#include "auriga_soc_regs.h"

#define MMIO32(address) (*(volatile uint32_t *)(uintptr_t)(address))

MMIO32(AURIGA_TIMER_CONTROL_ADDR) = 0u;
MMIO32(AURIGA_TIMER_COUNT_ADDR) = 0u;
MMIO32(AURIGA_TIMER_COMPARE_ADDR) = 1600u;
MMIO32(AURIGA_TIMER_CONTROL_ADDR) = 1u;
```

At a 40 MHz `clk_i`, the compare level is reached after 1600 counter increments,
or 40 us, subject to bus-write completion and the exact count edge ordering.

Measure a short operation:

```c
uint32_t start;
uint32_t elapsed;

MMIO32(AURIGA_TIMER_CONTROL_ADDR) = 0u;
MMIO32(AURIGA_TIMER_COUNT_ADDR) = 0u;
MMIO32(AURIGA_TIMER_CONTROL_ADDR) = 1u;
start = MMIO32(AURIGA_TIMER_COUNT_ADDR);

operation();

elapsed = MMIO32(AURIGA_TIMER_COUNT_ADDR) - start;
MMIO32(AURIGA_TIMER_CONTROL_ADDR) = 0u;
```

When software needs the level to remain below the RISC-V timer interrupt line,
disable the timer before choosing a compare value, then re-enable it:

```c
MMIO32(AURIGA_TIMER_CONTROL_ADDR) = 0u;
MMIO32(AURIGA_TIMER_COUNT_ADDR) = 0u;
MMIO32(AURIGA_TIMER_COMPARE_ADDR) = limit;
MMIO32(AURIGA_TIMER_CONTROL_ADDR) = 1u;
```

The SoC interrupt firmware demonstrates clearing a machine timer interrupt by
writing zero to `CONTROL`:
[`../../../../sw/simple/auriga_soc_irq.c`](../../../../sw/simple/auriga_soc_irq.c).

## Reset behavior

Assertion of `arst_ni` asynchronously resets:

- `COUNT` to `0x00000000`;
- `COMPARE` to `0x00000000`;
- `ENABLE` to `0`;
- pending TileLink response state;
- `timer_interrupt` deasserts after the combinational enable reset.

In the SoC, the timer has its own clock and reset domain. A timer or peripheral
reset therefore stops and clears the timer independently of the rest of the
system; disabling its clock freezes the count, with accesses denied meanwhile.

## Known implementation limits

- The timer has no prescaler and always counts every cycle of its clock.
- The elapsed counter and PWM share `COMPARE`: an independent PWM duty register
  is not available.
- There is no prescaler, capture input, one-shot, auto-reload, or dead time.
- The 4 KiB SoC window contains only three implemented offsets. Because the RTL
  decodes `address[7:0]`, addresses separated by `0x100` inside that window
  alias the same register, for example `0x40001000`, `0x40001100`,
  `0x40001200`, and `0x40001300` all decode as `COUNT`.
  Software should use the generated base-plus-offset addresses.
- Partial writes are accepted by byte lane. The RTL does not require a
  size-specific mask pattern beyond the word-sized TileLink transfer, and a
  write with no selected lanes is still acknowledged without changing state.
- There is no hardware support for atomic compare and interrupt acknowledgement;
  software must manage the level condition explicitly.
- PWM and timer behavior now have a focused directed testbench, but no formal
  property suite.

## Verification

Focused and integration commands:

```sh
make -C hw/peripherals/timer test
make -C hw/system/verilator_tb soc-smoke
make -C hw/system/verilator_tb soc-irq
```

`soc-smoke` programs `COMPARE`, enables counting, and waits until
`timer_interrupt` is asserted.

`soc-irq` additionally verifies the complete machine-interrupt path: it enables
`MTIE`, programs `COMPARE = 200`, enables the timer, enters the machine timer
trap, and clears the level condition by writing zero to `CONTROL`.

The focused timer test verifies a 25% period, output inversion, 100%, 50% and
0% duty, `PERIOD = 0`, register readback and independent timer-interrupt
operation.

Verified in this repository with:

```text
TIMER_PWM_PASS
AURIGA_SOC_SMOKE_PASS
AURIGA_SOC_IRQ_PASS cycles=2408
```

These tests cover enabling, count/compare progression, interrupt assertion,
direct `mtip` routing, and software clearing. They do not cover the full
register alias range, wraparound, every byte-lane combination, corrupt
requests, or all denied-access cases; report those areas as unverified unless
new focused tests are added.
