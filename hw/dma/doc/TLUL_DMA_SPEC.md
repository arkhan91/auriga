# TileLink-UL Memory-to-Memory DMA Specification

## Purpose and scope

`tlul_dma` copies data between two memory-mapped address ranges using one
TileLink-UL host. Software programs one source, one destination, and a byte
length through the DMA's TileLink-UL control device interface. The engine
performs an ordered Get followed by PutFullData for each 32-bit word.

The module does not allocate or own memory, arbitrate multiple descriptors,
buffer a full transfer, or provide cache coherency. There is at most one
outstanding TileLink request at a time. The implementation supports word-sized,
word-aligned copies only. Lengths must be nonzero multiples of four bytes;
unaligned or zero-length requests complete immediately with the error status
set and no memory requests issued.

## Module interface

| Port | Direction | Type | Description |
| --- | --- | --- | --- |
| `clk_i` | input | `logic` | Bus clock |
| `arst_ni` | input | `logic` | Asynchronous active-low reset |
| `control_host_i` | input | `tl_h2d_t` | Host request to the DMA control registers |
| `control_device_o` | output | `tl_d2h_t` | Control-register response |
| `dma_host_o` | output | `tl_h2d_t` | DMA-generated memory requests |
| `dma_device_i` | input | `tl_d2h_t` | DMA memory response and A-ready |
| `irq_o` | output | `logic` | Level interrupt: enabled and done or error |

`SOURCE_ID` is a 4-bit parameter for the DMA's TileLink request source and
defaults to `4'd2`. Configure this to a source value accepted by connected
devices. The Auriga fabric serializes requests globally and routes by its
internal owner state; it does not use the source field for routing.

Connect `control_host_i` / `control_device_o` as a TileLink device at a
dedicated decoded address window, and `dma_host_o` / `dma_device_i` as a
separate fabric master. Both interfaces use `tlul_pkg::tl_h2d_t` and
`tlul_pkg::tl_d2h_t`.

## Register map

The register offsets are local to the DMA control device's decoded window.
Register accesses must be aligned 32-bit TileLink Get, PutFullData, or
PutPartialData operations. Get and PutFullData use mask `4'b1111`; PutPartialData
requires a nonzero mask. Corrupt requests, unsupported opcodes, other sizes,
misaligned addresses, and unknown offsets receive a denied response.

| Offset | Register | Access | Reset | Description |
| --- | --- | --- | --- | --- |
| `0x00` | `SRC` | RW while idle | `0` | Source byte address |
| `0x04` | `DST` | RW while idle | `0` | Destination byte address |
| `0x08` | `LENGTH` | RW while idle | `0` | Number of bytes to copy |
| `0x0C` | `CTRL` | RW while idle | `0` | Write bit 0 to start; bit 1 enables IRQ |
| `0x10` | `STATUS` | RO/W1C | `0` | Bit 0 busy, bit 1 done, bit 2 error |

PutPartialData accesses update only byte lanes selected by the mask for SRC,
DST, and LENGTH. CTRL bit 1 is written when byte lane 0 is enabled. Writing
one to STATUS bit 1 clears `done`; writing one to bit 2 clears `error` (byte
lane 0 must be enabled). STATUS may be cleared while a transfer is active.
Writes to SRC, DST, LENGTH, or CTRL while busy are denied; register reads
remain available while busy.

Writing CTRL bit 0 as one starts a transfer using the programmed values. The
start bit is self-clearing. If the source/destination alignment, nonzero
length, multiple-of-four length, or 32-bit address-range check fails, the
command is accepted but the engine remains idle, clears `done`, sets `error`,
and issues no memory requests.

## Transfer and TileLink behavior

For each word, the engine issues:

1. A 32-bit Get (`size=2`, `mask=4'b1111`) at the current source address.
2. After receiving a successful AccessAckData response with matching
   `SOURCE_ID`, a 32-bit PutFullData (`size=2`, `mask=4'b1111`) at the current
   destination address.
3. After receiving a successful AccessAck response with matching `SOURCE_ID`,
   either finish or increment source and destination by four and repeat.

The A fields remain stable until `a_valid && a_ready`. The engine asserts
`d_ready` while waiting for the corresponding response. A denied, corrupt,
wrong-opcode, or wrong-source D response aborts the transfer, clears busy, and
sets error. A completed final write clears busy and sets done. `done` and
`error` remain set until cleared by software or until the next accepted start
command clears them.

The IRQ output is asserted while `CTRL.irq_enable` is one and either done or
error is set. It is level-sensitive and deasserts when the enabled status
condition is cleared.

Transfers must not rely on cache coherence. If the CPU has cached source or
destination memory, software/system logic must clean or invalidate the relevant
cache state as required before or after DMA access.

## Verification

The self-checking testbench checks programmed memory copying, status and IRQ,
bad alignment rejection, and TileLink denied-response handling:

```sh
make -C hw/dma/verilator_tb test
```
