# UART Peripheral

## Purpose and status

`uart_tlul` is an implemented byte-oriented UART with TileLink-UL register
access. It provides one transmit pin, one receive pin, separate transmit/receive
interrupt outputs, a writable baud divider and basic 8N1 serial framing.

Authoritative sources:

- RTL: [`../rtl/uart_tlul.sv`](../rtl/uart_tlul.sv)
- Register description: [`../data/uart_regs.json`](../data/uart_regs.json)
- Testbench: [`../tb/tb_uart_tlul.sv`](../tb/tb_uart_tlul.sv)
- SoC integration: [`../../../auriga/rtl/auriga_soc.sv`](../../../auriga/rtl/auriga_soc.sv)
- Generated SoC address map: [`../../../auriga/doc/address_map.md`](../../../auriga/doc/address_map.md)

## SoC integration

| Property | Value |
| --- | --- |
| SoC base address | `0x40002000` |
| SoC window | `0x40002000` to `0x40002FFF` (4 KiB) |
| TileLink device slot | Generated `UART_INDEX`; currently slot 5 in the external-device array |
| Clock | Main system `clk_i` |
| Reset | UART domain reset supplied to `auriga_peripheral_subsystem` |
| Serial pins | `RX` input, `TX` output |
| Interrupt outputs | `IRQ_TX`, `IRQ_RX` |

In the integrated SoC, `IRQ_TX` and `IRQ_RX` feed external interrupt-controller
sources 1 and 2. On the FPGA wrapper, `TX` and `RX` are brought to Pmod JA
after the asynchronous receive input passes through a two-flop synchronizer.

## TileLink interface

| Port | Direction | Width/type | Meaning |
| --- | --- | --- | --- |
| `clk_i` | input | 1 | UART and register clock |
| `arst_ni` | input | 1 | Active-low asynchronous reset |
| `host_i` | input | `tl_h2d_t` | TileLink A request and D-ready |
| `device_o` | output | `tl_d2h_t` | TileLink A-ready and D response |
| `RX` | input | 1 | Serial receive line, idle high |
| `TX` | output | 1 | Serial transmit line, idle high |
| `IRQ_TX` | output | 1 | Level: TX interrupt enabled and transmitter idle |
| `IRQ_RX` | output | 1 | Level: RX interrupt enabled and byte ready |

The device accepts one TileLink request while no D response is pending:
`device_o.a_ready = !d_valid_q`. The D response preserves request `size` and
`source` and remains stable until `host_i.d_ready`.

Supported operations are:

- `Get` -> `AccessAckData`
- `PutFullData` -> `AccessAck`
- `PutPartialData` -> `AccessAck`

The following accesses are denied:

- unknown opcode, corrupt request, non-word size, or misaligned address;
- writes to read-only `RX` or `STATUS`;
- writes to `TX` while the transmitter is busy;
- address offsets outside the implemented register set.

A denied access does not update UART state. A denied read returns zero data.

## Register map

| Offset | Register | Access | Reset | Description |
| --- | --- | --- | --- | --- |
| `0x00` | `TX` | RW | `0x00000000` | Write byte 0 to start a frame; reads the last latched TX byte |
| `0x04` | `RX` | RO | `0x00000000` | Last received byte; reading clears RX ready |
| `0x08` | `STATUS` | RO | `0x00000000` | Bit 0 RX ready, bit 1 TX busy |
| `0x0C` | `CONTROL` | RW | `0x00000000` | Bit 0 TX interrupt enable, bit 1 RX interrupt enable |
| `0x10` | `BAUD` | RW | `0x00000010` | Bits 15:0 contain the bit-period divider |

### `TX` (`0x00`)

| Bits | Field | Access | Reset | Behavior |
| --- | --- | --- | --- | --- |
| `31:8` | Reserved | R | `0` | Read as zero |
| `7:0` | `DATA` | RW | `0` | Last latched transmit byte |

A valid word-sized write with byte lane 0 selected and `TX_BUSY = 0` latches
`DATA[7:0]` and starts one 8N1 frame. A `PutPartialData` that does not select
lane 0 is acknowledged but does not start a frame.

If `TX_BUSY` is one, any write to `TX` is denied even when lane 0 is not
selected. Software should poll `STATUS.TX_BUSY` or use `IRQ_TX` before loading
the next byte.

### `RX` (`0x04`)

| Bits | Field | Access | Reset | Behavior |
| --- | --- | --- | --- | --- |
| `31:8` | Reserved | R | `0` | Read as zero |
| `7:0` | `DATA` | RO | `0` | Most recently accepted received byte |

A `Get` from `RX` returns the currently stored byte and clears `RX_READY`.
Writing `RX` is denied.

The register is a single-entry holding register, not a FIFO. It has no
overrun flag. If another frame completes before software reads the previous
byte, the new byte replaces `rx_data_q`.

### `STATUS` (`0x08`)

| Bits | Field | Access | Reset | Behavior |
| --- | --- | --- | --- | --- |
| `31:2` | Reserved | R | `0` | Read as zero |
| `1` | `TX_BUSY` | RO | `0` | `1` until the complete stop-bit time has elapsed |
| `0` | `RX_READY` | RO | `0` | `1` after a frame with a valid stop bit |

Writing `STATUS` is denied.

### `CONTROL` (`0x0C`)

| Bits | Field | Access | Reset | Behavior |
| --- | --- | --- | --- | --- |
| `31:8` | Reserved | R | `0` | Read as zero |
| `7:0` | Interrupt controls | RW | `0` | Stored control byte |
| `1` | `IRQ_RX_EN` | RW | `0` | Enables the receive-ready interrupt output |
| `0` | `IRQ_TX_EN` | RW | `0` | Enables the transmitter-idle interrupt output |

Only a write with byte lane 0 selected updates `control_q`. Bits 2 to 7 are
stored and returned by reads, but have no current functional effect.

### `BAUD` (`0x10`)

| Bits | Field | Access | Reset | Behavior |
| --- | --- | --- | --- | --- |
| `31:16` | Reserved | R | `0` | Read as zero |
| `15:0` | `DIV` | RW | `0x0010` | UART bit-period divider |

Writes are lane-sensitive across byte lanes 0 and 1. A partial write may
replace only the low or high divider byte. Lanes 2 and 3 are ignored.

The nominal bit time is:

```text
bit clocks = BAUD + 1
baud rate  = clk_i frequency / (BAUD + 1)
```

At 40 MHz:

| `BAUD` | Nominal baud | Bit time |
| ---: | ---: | ---: |
| 16 | 2.352941 MHz | 425 ns |
| 347 | 114,943 baud | 8.7 us |

`BAUD = 347` is about 0.22% below 115,200 baud. Choose a divider from the
integer frequency relationship; the hardware has no fractional accumulator.

Changing `BAUD` while a frame is in progress is not prohibited. The active
transmitter and receiver use the current divider register while they count
their next bit interval, so software must not change it during a frame when a
stable serial rate is required.

## Frame format and transmitter

The transmitter format is fixed at 8N1:

```text
idle: 1
start: 0
8 data bits: least-significant bit first
stop: 1
```

Each frame contains ten bit times. On TX start:

1. `TX` becomes low for the start bit.
2. The byte is shifted out LSB-first.
3. `TX` is high for one full stop bit.
4. `TX_BUSY` falls only after that complete stop-bit interval.

Therefore, software that writes the next byte as soon as `STATUS.TX_BUSY`
drops still produces a non-overlapping 10-bit frame followed by the next start
bit.

There is no parity, framing generation option, flow control, FIFO, break
generation or extra stop-bit setting.

## Receiver

The receive line idles high. When `RX` is low, the receiver starts a start-bit
check after approximately half a bit period:

1. Detects a falling/low `RX` condition while idle.
2. Waits `BAUD >> 1` clocks and samples the start bit.
3. If the line has returned high, treats it as a false start and returns idle.
4. Otherwise samples eight data bits at successive full-bit intervals,
   LSB-first.
5. Samples the stop bit.
6. If the stop bit is high, writes the byte into `RX` and sets `RX_READY`.
7. If the stop bit is low, discards the frame and returns to idle.

The UART does not synchronize `RX` internally. An asynchronous physical pin must
pass through a synchronizer in the integration before reaching this module.
The SoC FPGA wrapper does this.

There is no framing-error, parity-error, overrun-error, break-detect, or noise
filter status bit.

## Interrupt behavior

The outputs are level-sensitive:

```systemverilog
IRQ_TX = CONTROL[0] && !tx_busy_q;
IRQ_RX = CONTROL[1] && rx_ready_q;
```

`IRQ_TX` means “enabled and ready for another TX byte.” It can assert
immediately after the enable bit is written because the transmitter is idle.
It deasserts when a TX frame starts and reasserts after the stop bit completes.

`IRQ_RX` asserts after a valid frame is accepted and the RX interrupt is
enabled. Reading `RX` clears `RX_READY` and therefore clears `IRQ_RX`.

Writing `CONTROL` does not clear received data or stop an in-progress frame.

The integrated interrupt controller treats these as external sources 1 and 2.
Firmware must clear or mask a level source according to the source's behavior:
for RX, read `RX`; for TX, either write a byte or disable `IRQ_TX`.

## Programming examples

Transmit one byte at approximately 115200 baud on a 40 MHz clock:

```c
#include "auriga_soc_regs.h"

#define MMIO32(address) (*(volatile uint32_t *)(uintptr_t)(address))

MMIO32(AURIGA_UART_BAUD_ADDR) = 347u;
while (MMIO32(AURIGA_UART_STATUS_ADDR) & 2u)
    ;
MMIO32(AURIGA_UART_TX_ADDR) = 0xA5u;
```

Poll for received data:

```c
while ((MMIO32(AURIGA_UART_STATUS_ADDR) & 1u) == 0u)
    ;
uint8_t byte = (uint8_t)MMIO32(AURIGA_UART_RX_ADDR);
```

Enable both interrupt sources:

```c
MMIO32(AURIGA_UART_CONTROL_ADDR) = 3u;
```

## Reset behavior

Assertion of `arst_ni` asynchronously resets:

- `TX` line high and `TX_BUSY` low;
- TX data, bit index and divider state;
- RX data, shift state, bit index and divider state;
- `RX_BUSY`, start sampling and `RX_READY`;
- `CONTROL` and `BAUD` to reset values;
- pending TileLink response state.

In the SoC, the UART has its own clock and reset domain. Its reset (or the
all-peripherals hold) clears UART state while leaving the rest of the system
independently controlled. Wait for the line to be idle before disabling its
clock: a frame in flight freezes.

## Known implementation limits

- The 4 KiB SoC window decodes only the 8 low address bits. Offsets separated by
  `0x100` therefore alias the same register. Software should use generated
  base-plus-offset definitions.
- There is no TX or RX FIFO and no flow-control handshake.
- The receive holding register has no overrun indication.
- No parity, stop-bit-length selection, frame-error flag or break detection is
  implemented.
- Changing the baud register during a frame can alter the remaining interval.
- No request mask/field validation is performed beyond requiring a word-sized
  aligned request. For `TX`, for example, a write selecting only a higher lane
  is acknowledged but does not start a frame.
- The receiver has no internal metastability synchronizer.
- The module has no loopback mode.

## Verification

Run the focused UART simulation:

```sh
make -C hw/peripherals/uart test
```

The testbench:

- programs and reads back `BAUD`;
- transmits six byte values, including `00` and `FF`;
- samples the physical `TX` pin bit by bit;
- checks 8N1 data and a high stop bit;
- checks that consecutive starts are at least ten bit periods apart;
- drives a valid serial frame on `RX`;
- verifies `RX_READY` and the received byte.

The SoC smoke and interrupt integrations additionally exercise output IRQ and
the routed peripheral:

```sh
make -C hw/system/verilator_tb soc-smoke
```

Verified in this repository with:

```text
PASS: UART transmit frames and receive
AURIGA_SOC_SMOKE_PASS
```

These tests do not currently cover false-start rejection, stop-bit framing
failure, receive overrun, partial-write lane combinations, corrupt requests,
denied accesses, interrupt clearing through all software sequences, reset
during an active frame, or the full address-alias range. Treat those cases as
unverified until focused tests are added.
