# TileLink-UL SoC guide

How to use and extend Auriga's TileLink-UL fabric. The overall SoC structure,
interrupts, reset and memory are in [`SOC_ARCHITECTURE.md`](SOC_ARCHITECTURE.md);
the protocol profile (package types, opcodes, bridge) is in the
[TileLink-UL implementation profile](../hw/interconnects/tilelink/doc/TILELINK_UL_PROFILE.md).
Status here is simulation only.

## Blocks

| Block | RTL | Behavior |
| --- | --- | --- |
| Types | [`tlul_pkg.sv`](../hw/interconnects/tilelink/rtl/tlul_pkg.sv) | 32-bit A and D channels, 4-bit source, byte mask, denied response |
| Crossbar | [`tlul_interconnect.sv`](../hw/interconnects/tilelink/rtl/tlul_interconnect.sv) | Per-host decode, per-device round-robin arbitration, parallel transfers, denied response for unmapped addresses |
| Register adapter | [`tlul_reg_adapter.sv`](../hw/interconnects/tilelink/rtl/tlul_reg_adapter.sv) | TileLink to one-cycle register access with protocol checking |
| Core bridge | [`tlul_core_bridge.sv`](../hw/interconnects/tilelink/rtl/tlul_core_bridge.sv) | Core instruction and data ports to two TileLink hosts |
| Platform | [`auriga_tlul_soc.sv`](../hw/system/rtl/auriga_tlul_soc.sv) | Core complex, system controller, interrupt controller, crossbar, device and DMA ports |
| DMA | [`tlul_dma.sv`](../hw/dma/rtl/tlul_dma.sv) | Memory-to-memory copy engine (host and device) |
| Memories | [`hw/memory/`](../hw/memory/doc/README.md) | RAM, ROM, core-local TCM, cache, memory subsystem |
| Peripherals | `hw/peripherals/*/rtl/` | GPIO, timer, UART, SPI master with TileLink register interfaces |
| JTAG debug | [`hw/debug/jtag/`](../hw/debug/jtag/README.md) | Single-hart debug transport: halt, resume, single-step, register/CSR access and system bus access ([debug guide](../hw/debug/doc/debug_guide.md)) |

## Protocol profile and limits

Single-beat 32-bit TileLink-UL Get, PutFullData and PutPartialData with byte,
halfword and word sizes. The D channel returns AccessAck for writes and
AccessAckData for reads; a device holds D valid and its response stable until D
ready.

The crossbar allows one request in flight per host and per device. Transfers
between different host/device pairs run in parallel; two hosts that want the same
device take turns round-robin. Unmapped or multiply-mapped addresses get a denied
response from the fabric. No bursts, TL-C coherence, atomics, multiple
outstanding requests per host, or privilege/security metadata. Adding a host adds
contention only on the devices it shares.

## Address map

The map is not written in RTL. It is generated from
[`hw/auriga/data/auriga_soc.json`](../hw/auriga/data/auriga_soc.json) into
[`address_map.md`](../hw/auriga/doc/address_map.md) (for people),
[`auriga_soc_map_pkg.sv`](../hw/auriga/rtl/auriga_soc_map_pkg.sv) (for RTL) and
[`sw/include/auriga_soc_regs.h`](../sw/include/auriga_soc_regs.h) (for firmware);
see [`GENERATOR.md`](../hw/interconnects/tilelink/doc/GENERATOR.md). A window
matches when

```systemverilog
(address & device_mask_i[device]) == (device_base_i[device] & device_mask_i[device])
```

Windows are naturally aligned powers of two and must not overlap; an overlap is a
decode error, not a priority. A memory smaller than its window denies accesses
beyond its depth.

## Composing a SoC

`auriga_tlul_soc` reserves host 0 for instruction fetch and host 1 for data;
`ENABLE_DCACHE` puts the write-through cache on the data port. The next hosts
are external masters (`NUM_DMA_MASTERS`, may be zero, then `NUM_EXTERNAL_MASTERS`),
and the JTAG debug system bus access host is last (`ENABLE_DEBUG_SBA`, default on). Fabric slots 0 and 1
are the internal system controller and interrupt controller; every other slot is
an external device, so at most 14 external devices fit the 16-slot fabric. The
integrator supplies `device_base_i`/`device_mask_i` and wires `device_host_o` /
`device_host_i`, keeping array order identical; the interrupt sources enter as
`irq_source_i` and the timer interrupt as `irq_timer_i`. `auriga_soc` is the
worked example; its slot indices come from the generated package.

A DMA engine uses two ports: connect `dma_host_o`/`dma_device_i` to a host slot
and `control_host_i`/`control_device_o` to a device slot with a window of its own.

The data cache is not coherent with DMA or other hosts. Keep it disabled for
shared data, or manage ownership and flush/invalidate outside the cache. Denied
core accesses are exposed on `instruction_access_error_o` and
`data_access_error_o`; the core does not turn them into traps.

## Adding a device

Either write the TileLink handshake yourself, or put your registers behind
[`tlul_reg_adapter`](../hw/interconnects/tilelink/rtl/tlul_reg_adapter.sv).

By hand, one request and one response at a time:

1. Assert `a_ready` only when the device can accept a request.
2. Capture the A fields on `a_valid && a_ready`.
3. Execute the access and form AccessAck or AccessAckData, preserving `size`
   and `source`.
4. Hold `d_valid` and the D fields until `d_ready`.
5. Set `denied` for unsupported opcodes, sizes, offsets or access types.

With the adapter, the register block sees one-cycle `reg_we`/`reg_re` pulses with
address, data and byte enables, and returns `reg_rdata` and `reg_error`. The
adapter already rejects corrupt requests, bad opcodes, non-word sizes,
misalignment and bad masks, and it answers rejected accesses with `denied` and
zero data. The register block must not act on an access it rejects itself;
`auriga_syscon` and `auriga_irq_ctrl` show the pattern.

Then add the device to the JSON description, list its registers in a register
map, add the file to the right filelist, regenerate, and wire it in `auriga_soc`.

## Verification

From the repository root:

```sh
make -C hw/memory/verilator_tb test      # fabric, memories, subsystem, adapter, generator
make -C hw/dma/verilator_tb test
make -C hw/system/verilator_tb test      # system controller, interrupt controller, SoC, firmware
```

They cover routing and source preservation, denied responses, parallel transfers
and response isolation, round-robin fairness, the register adapter's protocol
checks and side-effect gating, RAM/ROM/scratch TCM/cache behavior, the generated fabric,
and the full SoC booting C firmware that exercises every device and the interrupt
path.
