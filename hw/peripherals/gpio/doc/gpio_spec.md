# GPIO Peripheral

## Purpose and status

`gpio` is an implemented output-only GPIO register block with a shared
alternate-function selector. It controls a 32-bit internal output vector and
one pin-function control bit over TileLink-UL.

Authoritative sources:

- RTL: [`../rtl/gpio.sv`](../rtl/gpio.sv)
- Register description: [`../data/gpio_regs.json`](../data/gpio_regs.json)
- Pin-function multiplexer: [`../../../auriga/rtl/auriga_io_mux.sv`](../../../auriga/rtl/auriga_io_mux.sv)
- Chip pad assignment: [`../../../auriga/rtl/auriga_chip_pkg.sv`](../../../auriga/rtl/auriga_chip_pkg.sv)
- SoC address map: [`../../../auriga/doc/address_map.md`](../../../auriga/doc/address_map.md)

The block itself has no data-direction, input-value, interrupt, pull, drive or
open-drain registers. Physical pad cells and input synchronization are
implementation-wrapper concerns.

## SoC integration

| Property | Value |
| --- | --- |
| SoC base address | `0x40000000` |
| SoC window | `0x40000000` to `0x40000FFF` (4 KiB) |
| TileLink device slot | Generated `GPIO_INDEX`; currently slot 3 in the external-device array |
| Clock | Main system `clk_i` |
| Reset | GPIO domain reset supplied to `auriga_peripheral_subsystem` |
| Output data width | 32 bits |
| Bonded GPIO pads at chip level | 24 (`gpio_out[23:0]`) |
| Direction | Output-only |
| Alternate-function scope | Pads 0 to 6 as one group |

The GPIO module produces `gpio_out[31:0]` and `gpio_altfunc_o`; it does not
instantiate pad cells. In the chip-level SoC, `auriga_io_mux` maps bits 23:0 to
the GPIO pads. Bits 31:24 remain internal outputs and are not bonded out.

## TileLink interface

| Port | Direction | Width/type | Meaning |
| --- | --- | --- | --- |
| `clk_i` | input | 1 | Register clock |
| `arst_ni` | input | 1 | Active-low asynchronous reset |
| `host_i` | input | `tl_h2d_t` | TileLink A request and D-ready |
| `device_o` | output | `tl_d2h_t` | TileLink A-ready and D response |
| `gpio_out` | output | 32 | Registered GPIO output data |
| `gpio_altfunc_o` | output | 1 | Shared GPIO/alternate-function selection |

The device supports one outstanding TileLink request. `device_o.a_ready` is
high while no D response is pending, and a response remains held until
`host_i.d_ready`.

Supported operations are:

- `Get` -> `AccessAckData`
- `PutFullData` -> `AccessAck`
- `PutPartialData` -> `AccessAck`

The request is denied when:

- the opcode is unsupported;
- the request is marked corrupt;
- `size` is not `2'd2` (four bytes);
- the address is not word-aligned;
- the decoded offset is not `0x00` or `0x04`.

A denied write does not change GPIO state. A denied read returns zero D data.

## Register map

| Offset | Register | Access | Reset | Description |
| --- | --- | --- | --- | --- |
| `0x00` | `OUT` | RW | `0x00000000` | GPIO output value |
| `0x04` | `ALT_FUNC` | RW | `0x00000001` | Selects alternate functions on shared pads |

### `OUT` (`0x00`)

| Bits | Field | Access | Reset | Behavior |
| --- | --- | --- | --- | --- |
| `31:0` | `DATA` | RW | `0x00000000` | Registered output value |

`OUT` drives `gpio_out` continuously. A valid `PutPartialData` updates only
the byte lanes selected by `host_i.a.mask`; unselected bytes retain their
previous values. `PutFullData` normally uses mask `1111`.

Reads return the complete registered 32-bit value. A write with no selected
lane is acknowledged without changing the register.

### `ALT_FUNC` (`0x04`)

| Bits | Field | Access | Reset | Behavior |
| --- | --- | --- | --- | --- |
| `31:1` | Reserved | R | `0` | Read as zero |
| `0` | `ENABLE` | RW | `1` | `1`: alternate functions; `0`: GPIO outputs |

Only a write with byte lane 0 selected updates `ENABLE`. Other lanes and
reserved bits do not update it. Reads return `{31'b0, gpio_altfunc_q}`.

The alternate-function selection is group-based, not per pin.

## Pin-function behavior

At the chip boundary, GPIO uses pads 0 to 23. `ALT_FUNC` affects only pads 0
to 6; pads 7 to 23 remain GPIO outputs in both modes.

| Pad | `ALT_FUNC = 0` | `ALT_FUNC = 1` |
| ---: | --- | --- |
| 0 | `GPIO_OUT[0]` | JTAG `TCK` input |
| 1 | `GPIO_OUT[1]` | JTAG `TMS` input |
| 2 | `GPIO_OUT[2]` | JTAG `TDI` input |
| 3 | `GPIO_OUT[3]` | JTAG `TRST_N` input |
| 4 | `GPIO_OUT[4]` | JTAG `TDO` output; tri-stated when not enabled |
| 5 | `GPIO_OUT[5]` | UART `RX` input |
| 6 | `GPIO_OUT[6]` | UART `TX` output |
| 7..23 | `GPIO_OUT[7:23]` | `GPIO_OUT[7:23]` |

When `ALT_FUNC` is zero:

- all 24 GPIO pads are outputs;
- pads 0 to 6 are driven from `OUT[6:0]`;
- the JTAG inputs are forced internally to inactive values;
- UART RX is forced internally high.

When `ALT_FUNC` is one:

- shared pads 0, 1, 2, 3 and 5 are released as inputs;
- pad 4 is driven only while the JTAG output-enable signal permits;
- pad 6 is always driven by UART TX;
- pads 7 to 23 continue to show their GPIO output values.

`pad_oe_ni_o` is active-low in `auriga_io_mux`: `0` enables the output driver,
and `1` releases the pad.

## Programming examples

Use pads 0 to 6 as ordinary GPIO outputs:

```c
#include "auriga_soc_regs.h"

#define MMIO32(address) (*(volatile uint32_t *)(uintptr_t)(address))

MMIO32(AURIGA_GPIO_ALT_FUNC_ADDR) = 0u;
MMIO32(AURIGA_GPIO_OUT_ADDR) = 0x0000005Au;
```

Update one byte without disturbing the other three:

```c
volatile uint8_t *out = (volatile uint8_t *)AURIGA_GPIO_OUT_ADDR;
out[2] = 0xA5u;  // updates OUT[23:16] on a 32-bit byte-oriented access path
```

Use the generated 32-bit MMIO definitions for normal software. Byte-lane behavior
depends on the CPU and bridge generating the expected TileLink byte strobes.

On a chip reset, `ALT_FUNC` is one so JTAG and UART are available before
firmware runs. Firmware intending to use GPIO pads 0 to 6 must clear
`ALT_FUNC` first.

## Reset behavior

Assertion of `arst_ni` asynchronously resets:

- `OUT` to `0x00000000`;
- `ALT_FUNC.ENABLE` to `1`;
- pending TileLink response state.

Therefore, during reset the GPIO vector is all zero, but the chip pin mux selects
JTAG/UART functions because `ALT_FUNC` resets to one. The exact physical pad
state also depends on the implementation's pad-cell reset behavior.

In the SoC, GPIO has its own clock and reset domain. Its reset (or the
all-peripherals hold) clears `OUT` and restores alternate functions while the
rest of the SoC can remain running; disabling its clock keeps the outputs.

## Known implementation limits

- GPIO is output-only; it has no input register, direction register or sampled
  pad value.
- There is no GPIO interrupt, edge detector, debounce, pull control or drive
  strength configuration.
- Only 24 of the 32 output bits are bonded at the chip level; output bits 31:24
  are still readable and writable internally.
- `ALT_FUNC` controls JTAG and UART together; it cannot select individual
  functions per pad.
- The 4 KiB SoC window is decoded through `address[7:0]`, so offsets separated
  by `0x100` alias the same register. Software should use generated addresses.
- A `PutPartialData` with no selected lane is acknowledged without changing
  state.
- This block does not instantiate synchronizers, I/O buffers or output
  enables; those belong to `auriga_io_mux` and the implementation wrapper.

## Verification

There is no standalone GPIO testbench. GPIO is verified through the SoC and
chip-level flows:

```sh
make -C hw/system/verilator_tb soc-smoke
make -C hw/system/verilator_tb soc-irq
make -C hw/system/verilator_tb chip-smoke
make -C hw/system/verilator_tb soc-debug-test
```

These tests cover:

- firmware writes to `ALT_FUNC` and `OUT`;
- the expected `0x5A` SoC output value;
- GPIO output use for pass/fail reporting;
- System Bus Access writing the GPIO output;
- reset-time `ALT_FUNC = 1`;
- JTAG and UART alternate-function pad routing at chip level;
- GPIO 23:0 output after the alternate functions are cleared.

Verified in this repository with:

```text
AURIGA_SOC_SMOKE_PASS
AURIGA_SOC_IRQ_PASS cycles=2408
AURIGA_CHIP_SMOKE_PASS
AURIGA_SOC_DEBUG_PASS
```

Cases not covered by a focused GPIO test include every partial-write lane
combination, corrupt requests, denied offsets, alignment errors, reset during
a TileLink request, address-alias behavior, and physical pad electrical
characteristics.
