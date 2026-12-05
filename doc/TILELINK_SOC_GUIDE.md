# Configurable TileLink-UL SoC Guide

Auriga's new SoC fabric uses a small, uncached, single-beat TileLink-UL
profile. The fabric can connect the CPU instruction and data ports, optional
DMA masters, memories, and memory-mapped peripherals without APB or AHB
bridges. Devices are selected by configurable base/mask address windows.
For the package, fabric, and core bridge interfaces and their protocol details,
see the [TileLink-UL implementation profile](../hw/interconnects/tilelink/doc/TILELINK_UL_PROFILE.md).
For a JSON-driven fabric wrapper and C driver register header that users can
connect to custom master and device modules, see the
[TileLink SoC generator guide](../hw/interconnects/tilelink/doc/GENERATOR.md),
the [generator script](../tools/tilelink_soc_generator/generate_tilelink_soc.py),
and its [example configuration](../hw/interconnects/tilelink/examples/auriga_custom_soc.json).

## Implemented blocks

| Block | RTL | Behavior |
| --- | --- | --- |
| TileLink-UL types | `hw/interconnects/tilelink/rtl/tlul_pkg.sv` | 32-bit A and D channels, 4-bit source, byte mask, denied response |
| Address-routing fabric | `hw/interconnects/tilelink/rtl/tlul_interconnect.sv` | Round-robin host selection, one global outstanding request, address decode |
| Clock/reset controller | `hw/system/rtl/auriga_cru.sv` | TileLink-programmable core reset pulse, peripheral reset, and peripheral clock-enable request |
| Core bridge | `hw/interconnects/tilelink/rtl/tlul_core_bridge.sv` | Adapts the core's instruction/data request interfaces to two TileLink hosts |
| SoC top | `hw/system/rtl/auriga_tlul_soc.sv` | Core, CRU, optional data cache, configurable DMA host slots and device ports |
| Memory-copy DMA | `hw/dma/rtl/tlul_dma.sv` | Word-aligned TileLink-UL memory copy engine with a TileLink control register interface and interrupt |
| RAM | `hw/memory/ram/rtl/tlul_ram.sv` | Byte-writeable RAM; optional hex initialization |
| ROM | `hw/memory/ram/rtl/tlul_rom.sv` | Read-only memory; writes return `denied` |
| TCM | `hw/memory/tcm/rtl/tlul_tcm.sv` | Low-latency, byte-writeable tightly-coupled RAM |
| Cache | `hw/memory/cache/rtl/tlul_cache.sv` | Direct-mapped, read-allocate, write-through data cache |
| GPIO/timer/UART/SPI | `hw/peripherals/*/rtl/` | TileLink-UL register interfaces |
| JTAG debug | `hw/debug/jtag/rtl/` | Single-hart JTAG DTM/DM with halt/resume and abstract integer-register access |

See the [JTAG debug block guide](../hw/debug/jtag/README.md) for the supported
DMI features, current limitations, and SoC pin wiring.

For a complete RTL integration that instantiates memories, GPIO, timer, UART,
SPI master, DMA, JTAG, and the CRU, see
[`auriga_soc_wrapper.sv`](../hw/auriga/rtl/auriga_soc_wrapper.sv). The wrapper
uses the following 4 KiB windows:

| Block | Base address |
| --- | --- |
| Boot ROM | `0x0000_0000` |
| Main RAM | `0x0000_1000` |
| TCM | `0x0000_2000` |
| GPIO | `0x4000_0000` |
| Timer | `0x4000_1000` |
| UART | `0x4000_2000` |
| SPI master | `0x4000_3000` |
| DMA control registers | `0x4000_4000` |
| CRU (internal) | `0xF000_0000` |

The wrapper starts with 4 KiB each of inferred ROM, RAM, and TCM. The ROM
initialization parameter defaults to an empty string; supply a firmware image
for a real boot configuration. Interrupts are exposed as wrapper outputs
because the current core has no interrupt inputs. The data cache is disabled
in this wrapper because it is not coherent with DMA. For ASIC implementation,
these inferred memories are a bring-up model and should be replaced by
technology SRAM/ROM macros before signoff; see
[`implementation/asic/README.md`](../implementation/asic/README.md).

## Supported protocol profile and limits

The current RTL implements only single-beat 32-bit TileLink-UL Get,
PutFullData, and PutPartialData accesses. The size field supports byte,
halfword, and word transfers; the byte mask identifies the affected lanes.
The D channel returns AccessAck for writes and AccessAckData for reads. A
device must hold D valid and its response stable until the host asserts D
ready.

The interconnect permits one transaction outstanding across the entire
fabric. It arbitrates simultaneous hosts round-robin and holds the winning
route until the D response is accepted. Unmapped or multiply-mapped addresses
receive a denied response. This compact implementation is suitable for
functional SoC integration and low-rate peripherals, not a high-throughput
fabric. It does not implement bursts, TL-C coherence, atomics, multiple
outstanding requests, or separate privilege/security metadata.

## Address map configuration

Each device has a `device_base_i` and `device_mask_i` entry at the SoC top.
An address matches when:

```systemverilog
(address & device_mask_i[device]) == (device_base_i[device] & device_mask_i[device])
```

Use contiguous high-order mask bits for conventional power-of-two windows.
The memory itself is parameterized with its `BASE_ADDR` and `DEPTH` and
returns denied for accesses outside that range. Keep windows disjoint; overlap
is treated as a decode error rather than giving one device priority.

Example 4 KiB windows:

| Device | Base | Mask |
| --- | --- | --- |
| Boot ROM | `32'h0000_0000` | `32'hFFFF_F000` |
| Main RAM | `32'h1000_0000` | `32'hFFFF_F000` |
| TCM | `32'h2000_0000` | `32'hFFFF_F000` |
| Peripheral register block | `32'h4000_0000` | `32'hFFFF_F000` |
| Clock/reset controller | `CRU_BASE_ADDR` (default `32'hF000_0000`) | `CRU_ADDR_MASK` (default `32'hFFFF_F000`) |

For a smaller physical memory, the fabric window can still be larger than
the implemented array; out-of-range requests are explicitly denied by the
memory. Set the fabric window to the actual size when that behavior is not
desired.

## Composing the SoC

`auriga_tlul_soc` reserves host 0 for instruction fetch and host 1 for data
access. `ENABLE_DCACHE` optionally places the TileLink-backed write-through
cache on the data port. Remaining host slots are external masters, such as
DMA engines. Set `NUM_DMA_MASTERS` to zero when none are present; the top
retains a one-entry, unused dummy port for legal SystemVerilog array sizing.
The fabric supports 1-16 actual masters and 1-16 devices, including the
internally connected CRU. Each external device port can be connected to a RAM,
ROM, TCM, or register-mapped peripheral. The device array order must match the
base/mask array order. One fabric device slot is reserved internally for the
CRU, so use at most 15 external device ports.

### Clock and reset control

`auriga_tlul_soc` synchronizes reset release in the CRU and drives the core
from `core_reset_ni_o`. The CRU reset synchronizer asserts asynchronously and
releases synchronously after two input-clock edges. Its internal registers and
the TileLink fabric use the external asynchronous reset directly so the CRU
remains accessible independently of a core software reset.

The CRU is always mapped at `CRU_BASE_ADDR`/`CRU_ADDR_MASK`; reserve that
address window and do not overlap it with an external device. Its 32-bit
registers are:

| Offset | Name | Access and fields |
| --- | --- | --- |
| `0x00` | STATUS | Read-only: bit 0 reset released, bit 1 core reset pending/active, bit 2 peripheral reset asserted, bit 3 peripheral clock enable |
| `0x04` | RESET_CTRL | Read/write: writing bit 0 as 1 requests a one-input-clock core reset pulse after the command response is accepted; bit 1 holds peripheral reset asserted until cleared |
| `0x08` | CLOCK_CTRL | Read/write: bit 0 enables peripheral clock operation; defaults enabled |

Unsupported offsets, partial writes, unaligned accesses, and unsupported
opcodes return a denied response. Peripheral reset and clock-enable requests
are available as `peripheral_reset_ni_o` and
`peripheral_clock_enable_o` top-level outputs for external IP. The enable is a
control request, not a generated or gated clock. The design passes the input
clock through to the core and fabric; integrate a technology-specific safe
clock-gating/PLL primitive around peripheral clocks if actual clock switching
or frequency scaling is required. Never gate a clock with ordinary
combinational RTL.

The interface is intentionally modular: a SoC configuration can omit unused
devices, add additional device implementations, or connect additional DMA
masters by setting `NUM_DEVICES` and `NUM_DMA_MASTERS`. Each DMA must obey the
same A/D ready-valid handshake and use a unique source value while a request
is outstanding. Because the present fabric serializes all requests, adding
masters increases contention rather than parallel throughput.

The optional cache is not coherent with DMA or other bus masters. Keep it
disabled for shared data, or arrange software ownership/flush and invalidate
behavior outside this cache before a DMA engine accesses cached memory. The
current core does not convert denied bus responses into architectural traps;
`instruction_access_error_o` and `data_access_error_o` on the SoC top expose
denied core accesses to system-level error handling.

`tlul_dma` uses two independent fabric ports: connect its `dma_host_o` /
`dma_device_i` pair to one external master slot and its
`control_host_i` / `control_device_o` pair to one external device slot. Reserve
a non-overlapping device window for its registers. The DMA register map,
transfer restrictions, error handling, and standalone test command are
documented in [`hw/dma/doc/TLUL_DMA_SPEC.md`](../hw/dma/doc/TLUL_DMA_SPEC.md).

The core's existing data interface returns an aligned 32-bit word and uses
byte strobes for writes. `tlul_core_bridge` aligns bus addresses and converts
these signals to full-word TileLink Get or masked Put transactions. The cache
is optional and write-through; stores reach backing memory before the core is
released. Read misses fetch a complete cache line using consecutive word
requests.

### Adding a memory-mapped peripheral

Implement one TileLink A request and one D response at a time:

1. Assert `a_ready` only when the device can accept a request.
2. Capture the A fields on `a_valid && a_ready`.
3. Execute the access and create AccessAck or AccessAckData, preserving `size`
   and `source`.
4. Hold `d_valid` and D fields until `d_ready`.
5. Set `denied` for unsupported opcodes, sizes, offsets, or access types.

Current register blocks use 32-bit aligned accesses. Their offsets are local
to the peripheral's decoded address window:

| Peripheral | Offset | Register |
| --- | --- | --- |
| GPIO | `0x00` | 32-bit output register |
| Timer | `0x00` | Count |
| Timer | `0x04` | Compare |
| Timer | `0x08` | Enable |
| UART | `0x00/04/08/0C/10` | TX, RX, status, control, baud divider |
| SPI | `0x00/04/08/0C/10/14` | Command, TX, RX, status, control, baud divider |

## Verification

Run the self-checking Verilator suites from the repository root:

```sh
make -C hw/memory/verilator_tb test
make -C hw/peripherals/verilator_tb test
make -C hw/system/verilator_tb test
```

The memory/fabric tests cover RAM read/write and byte masks, ROM write denial,
TCM readback, cache fill/hit/write-through, address routing, source
preservation, unmapped-address denial, and core instruction/data bridge
transactions. The system suite boots the RISC-V smoke firmware through the
generic `auriga_tlul_soc` + RAM integration and the complete
`auriga_soc_wrapper`, verifying the result in RAM in both cases. Peripheral tests exercise register read/write
paths and timer, UART, and SPI behavior. The CRU test checks reset sequencing,
register access, software core reset, peripheral reset and clock enable, and
denied accesses. Waveforms are generated in the corresponding `build/`
folders.

## RTL source order

Compile `tlul_pkg.sv` before the modules that use `tlul_pkg` types. Compile
`tlul_interconnect.sv`, `auriga_cru.sv`, and all selected device RTL, followed
by `tlul_core_bridge.sv` and `auriga_tlul_soc.sv`. The core package and its
dependencies must precede the SoC top.
