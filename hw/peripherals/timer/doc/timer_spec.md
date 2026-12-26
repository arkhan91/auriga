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

The implementation is verified as part of the SoC smoke and interrupt tests;
there is no separate timer-only testbench.

## SoC integration

| Property | Value |
| --- | --- |
| SoC base address | `0x40001000` |
| SoC window | `0x40001000` to `0x40001FFF` (4 KiB) |
| TileLink device slot | Generated `TIMER_INDEX`; currently slot 4 in the external-device array |
| Clock | Main system `clk_i` |
| Reset | Peripheral reset supplied to `auriga_peripheral_subsystem` |
| Output | `timer_interrupt` |
| Interrupt route | Connected directly to the core's machine timer interrupt input (`mtip`); it does not pass through the external interrupt controller |

The module has no external pins and no separate prescaler or generated clock.
One count step is one rising edge of `clk_i` while enabled.

## TileLink interface

| Port | Direction | Width/type | Meaning |
| --- | --- | --- | --- |
| `clk_i` | input | 1 | Counter and request clock |
| `arst_ni` | input | 1 | Active-low asynchronous reset |
| `host_i` | input | `tl_h2d_t` | TileLink A request and D-ready |
| `device_o` | output | `tl_d2h_t` | TileLink A-ready and D response |
| `timer_interrupt` | output | 1 | Level compare interrupt |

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
- decoded offset greater than `0x08`.

A denied access does not change timer state. A denied read returns zero D data.
The timer currently uses `host_i.a.address[7:0]` to decode registers.

## Register map

| Offset | Register | Access | Reset | Description |
| --- | --- | --- | --- | --- |
| `0x00` | `COUNT` | RW | `0x00000000` | Current 32-bit counter value |
| `0x04` | `COMPARE` | RW | `0x00000000` | Comparison value used for the interrupt level |
| `0x08` | `CONTROL` | RW | `0x00000000` | Bit 0 enables the counter |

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
| `31:1` | Reserved | R | `0` | Read as zero |
| `0` | `ENABLE` | RW | `0` | `1` increments the counter; `0` stops it |

Only a write with byte lane 0 selected updates `ENABLE`. Other lanes and
reserved bits do not change it. Reads return `{31'b0, timer_enable_q}`.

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

In the SoC, the timer belongs to the peripheral reset domain. A peripheral
reset therefore stops and clears the timer independently of the rest of the
system.

## Known implementation limits

- The timer has no prescaler and always counts the full system clock.
- There is no compare-at period mode, auto-reload, PWM output, or capture input.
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
- The module has no standalone timer testbench or formal property suite.

## Verification

The current checks are integration-level:

```sh
make -C hw/system/verilator_tb soc-smoke
make -C hw/system/verilator_tb soc-irq
```

`soc-smoke` programs `COMPARE`, enables counting, and waits until
`timer_interrupt` is asserted.

`soc-irq` additionally verifies the complete machine-interrupt path: it enables
`MTIE`, programs `COMPARE = 200`, enables the timer, enters the machine timer
trap, and clears the level condition by writing zero to `CONTROL`.

Verified in this repository with:

```text
AURIGA_SOC_SMOKE_PASS
AURIGA_SOC_IRQ_PASS cycles=2408
```

These tests cover enabling, count/compare progression, interrupt assertion,
direct `mtip` routing, and software clearing. They do not cover the full
register alias range, wraparound, every byte-lane combination, corrupt
requests, or all denied-access cases; report those areas as unverified unless
new focused tests are added.
