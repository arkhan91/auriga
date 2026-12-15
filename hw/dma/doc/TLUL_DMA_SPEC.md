# TileLink-UL Memory-to-Memory DMA Specification

## Implementation and verification status

RTL implemented. Verified in simulation only (Verilator 5.053): the directed bench and
the UVM bench pass (`make -C hw/dma/verify/uvm test`, seed 1; `dma_random_test` also
passed seeds 2 to 6 with 300 iterations). No synthesis, timing or silicon results.

## Purpose and scope

`tlul_dma` copies 32-bit words between two address ranges using one TileLink-UL
host. Software programs a source, a destination and a byte length through the
DMA's TileLink-UL control device interface and starts the transfer. The engine
performs an ordered Get followed by a PutFullData for each word. Either side can
keep a fixed address, so a peripheral data register can be the source or the
destination.

The module does not own memory, queue descriptors, buffer a whole transfer, or
provide cache coherency. There is at most one outstanding TileLink request at a
time. Transfers are word-sized and word-aligned; lengths are nonzero multiples of
four bytes. Unaligned or empty requests complete immediately with the error status
set and no memory requests.

## Module interface

| Port | Direction | Type | Description |
| --- | --- | --- | --- |
| `clk_i` | input | `logic` | Bus clock |
| `arst_ni` | input | `logic` | Asynchronous active-low reset |
| `control_host_i` | input | `tl_h2d_t` | Request to the DMA control registers |
| `control_device_o` | output | `tl_d2h_t` | Control-register response |
| `dma_host_o` | output | `tl_h2d_t` | DMA-generated memory requests |
| `dma_device_i` | input | `tl_d2h_t` | DMA memory response and A-ready |
| `irq_o` | output | `logic` | Level interrupt: enabled and done, error or aborted |

`SOURCE_ID` is the 4-bit TileLink source of the DMA's requests (default `4'd2`).
It must be a value no other host uses and the DMA checks that every response
carries it. In the SoC it is the DMA's host index from the generated address map.
The crossbar routes responses by ownership, not by source; the check is a protocol
consistency check.

Connect `control_host_i` / `control_device_o` as a TileLink device with a window of
its own, and `dma_host_o` / `dma_device_i` as a separate fabric host. The control
port is a [`tlul_reg_adapter`](../../interconnects/tilelink/rtl/tlul_reg_adapter.sv):
accesses must be aligned 32-bit Get, PutFullData or PutPartialData; corrupt
requests, other sizes, bad masks, unsupported opcodes and unknown offsets get a
denied response and change nothing.

## Register map

Offsets are local to the control window. The machine-readable copy is
[`data/dma_regs.json`](../data/dma_regs.json); a unit test keeps it equal to the RTL.

| Offset | Register | Access | Reset | Description |
| --- | --- | --- | --- | --- |
| `0x00` | `SRC` | RW while idle | 0 | Source byte address |
| `0x04` | `DST` | RW while idle | 0 | Destination byte address |
| `0x08` | `LENGTH` | RW while idle | 0 | Bytes to copy |
| `0x0C` | `CTRL` | RW while idle | 0 | see below |
| `0x10` | `STATUS` | RO / W1C | 0 | see below |
| `0x14` | `REMAINING` | RO | 0 | Words not yet copied |

`CTRL`:

| Bit | Name | Description |
| --- | --- | --- |
| 0 | `START` | Write 1 to start (self-clearing, reads 0) |
| 1 | `IRQ_ENABLE` | Enable the interrupt output |
| 2 | `SRC_FIXED` | Keep the source address constant |
| 3 | `DST_FIXED` | Keep the destination address constant |
| 4 | `ABORT` | Write 1 while busy to stop after the word in flight (self-clearing) |

`CTRL` reads back bits 1 to 3. A write while idle sets those bits (also when it
starts the transfer); a write while busy is denied unless it carries the abort bit,
in which case only the abort is acted on.

`STATUS`:

| Bits | Name | Description |
| --- | --- | --- |
| 0 | `BUSY` | A transfer is running |
| 1 | `DONE` | The last word was written; write 1 to clear |
| 2 | `ERROR` | The transfer failed or was rejected; write 1 to clear (also clears the code) |
| 3 | `ABORTED` | The transfer was aborted; write 1 to clear |
| 11:8 | `ERROR_CODE` | `0` none, `1` configuration, `2` denied or corrupt response to a read, `3` denied or corrupt response to a write, `4` wrong opcode, size or source in a response |

Byte-lane writes (PutPartialData) update only the selected lanes of `SRC`, `DST`
and `LENGTH`; `CTRL` and `STATUS` act on byte lane 0. Writes to `SRC`, `DST`,
`LENGTH` and to `CTRL` other than the abort bit are denied while busy, as is any
write to `REMAINING`; reads are always available. `STATUS` can be cleared while a
transfer runs.

Starting a transfer clears `DONE`, `ABORTED` and the error. If the configuration is
invalid (empty, not a multiple of four, misaligned, or a range past `0xFFFF_FFFF`;
a fixed side is checked only for alignment) the command is accepted but the engine
stays idle, sets `ERROR` with code 1, clears `REMAINING` and issues no memory
request. A valid start loads `REMAINING` with `LENGTH / 4`.

`REMAINING` counts the words whose write has not completed. It is `0` after a
completed transfer and after a rejected start; after a failure or an abort it keeps
the number of words not copied. The word that failed is still counted.

Register accesses take effect in the clock cycle that accepts the request and read
the state from before that cycle; the response follows one cycle later. If a memory
response and a register access are accepted in the same cycle, the engine's update
is applied last: a completion, error or abort is never lost to a `STATUS` clear
accepted in that cycle, and an `ABORT` accepted in the cycle of a word's write
response takes effect after the next word (if the word was the last, the transfer
completes normally).

## Transfer and TileLink behavior

For each word the engine issues:

1. A 32-bit Get (`size=2`, `mask=4'b1111`) at the current source address.
2. After a successful AccessAckData with the right `SOURCE_ID`, a 32-bit
   PutFullData at the current destination address.
3. After a successful AccessAck: finish if it was the last word, otherwise advance
   each non-fixed address by four and repeat.

The A fields stay stable until `a_valid && a_ready`; `d_ready` is asserted while
waiting for the response. A denied, corrupt or protocol-violating D response stops
the transfer, clears busy and sets `ERROR` and the code. A completed final write
clears busy and sets `DONE`. An **abort** takes effect after the write of the word
in flight (so the destination is never left with a half-written word): the engine
stops, sets `ABORTED`, and `REMAINING` holds the words not copied. If the abort
arrives with the last word, the transfer completes normally.

The interrupt output is high while `IRQ_ENABLE` is set and `DONE`, `ERROR` or
`ABORTED` is set; it is level-sensitive and drops when the status is cleared.

The DMA is a fabric host; the crossbar lets it run in parallel with the CPU as long
as they use different devices. It does not rely on cache coherence: if the CPU has
cached the source or destination, software must clean or invalidate as required.
The data cache is disabled in the Auriga SoC.

## Clock, reset and invariants

All logic is clocked by `clk_i`. `arst_ni` is an asynchronous active-low reset. Reset
clears every register, drops any transfer in progress (no further request is issued)
and clears `irq_o`. A TileLink device must discard a response that is still pending
when the DMA is reset; the DMA does not accept one while idle.

The RTL carries concurrent assertions (checked when simulating with Verilator
`--assert`) for: `a_valid` and the A fields stay stable until `a_ready`; `STATUS.BUSY`
equals "engine not idle"; `REMAINING` is between 1 and `LENGTH / 4` while busy; no abort
request survives the end of a transfer; `STATUS.ERROR` is set exactly when
`ERROR_CODE` is not zero.

## Verification

Two independent benches check the module. Neither covers the SoC; integration with the
interrupt controller and firmware is in the SoC smoke tests.

### Directed regression

```sh
make -C hw/dma/verilator_tb test
```

The self-checking testbench runs the DMA between a RAM and the fabric and checks:
programmed copies, completion status and interrupt, alignment rejection, every
error code (configuration, denied read, denied write, unmapped read), fixed-source
and fixed-destination copies, `REMAINING` and its write protection, denied register
writes while busy, abort between words with a copy that matches `REMAINING`, and
interrupt clearing. At SoC level the `soc-smoke` and `soc-irq` firmware tests use
the DMA with and without the interrupt controller.

The firmware tests do not exercise every mode: fixed-address transfers and abort are
checked only in the module benches.

### UVM module bench

```sh
make -C hw/dma/verify/uvm test UVM_HOME=/path/to/uvm     # all tests
make -C hw/dma/verify/uvm dma_error_test UVM_HOME=...    # one test
make -C hw/dma/verify/uvm coverage UVM_HOME=...          # tests + merged coverage
```

The bench drives the control port with a TileLink-UL agent and answers the DMA host
port with a reactive memory agent (configurable stalls, latency and injected faults).
The scoreboard holds an independent reference model written from this specification;
it checks every register response and the `irq_o` level at the cycle the access is
accepted, every memory request (opcode, address, size, mask, source, data) and the
final memory contents. The [verification plan](../verify/uvm/vp/verification_plan.md)
lists the requirements, the tests that close them and the coverage; the
[README](../verify/uvm/README.md) describes the environment.

| Test | Scope |
| --- | --- |
| `dma_reset_test` | Reset values, register map before and after a reset |
| `dma_register_test` | Read/write registers, byte lanes, `CTRL`, `STATUS` W1C, read-only `REMAINING`, every denied access form |
| `dma_copy_test` | Sizes up to 256 words, interrupt on and off, back-to-back, overlapping ranges, five memory timing profiles |
| `dma_fixed_test` | Fixed source, fixed destination, both; address-space limits |
| `dma_error_test` | Every configuration error, every response fault in both directions on first, middle and last word, recovery |
| `dma_abort_test` | Abort at chosen points, with the last word, under latency, with an error, writes while busy |
| `dma_reset_transfer_test` | Reset while idle, mid-transfer, with a response outstanding, with a request waiting |
| `dma_random_test` | Random transfers, timing, faults, aborts and register traffic (`+verilator+seed+<n>`, `+DMA_ITERATIONS=<n>`) |
| `dma_checker_selfcheck_test` | Injects wrong predictions and a stray write; passes only if the scoreboard flags each |

## Known limitations

- There is no timeout. If the device never answers, the DMA waits and an abort does
  not take effect (it waits for the word in flight); only reset recovers it.
- A write to memory that fails after the data was accepted (a corrupt or malformed
  acknowledgement) is not rolled back; software must treat the destination as partly
  written.
- Same-cycle ordering between a register access and a memory response (see above) is
  modelled by the UVM reference but is only hit by the random test, not by a directed
  test.
- No cache coherence, descriptors, scatter-gather or sub-word transfers.
