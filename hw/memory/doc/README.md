# Auriga memory

TileLink-UL memories and the memory subsystem. Simulation only; no timing, area or
macro-level result is claimed.

| Block | File | Role |
| --- | --- | --- |
| `tlul_ram` | [`ram/rtl/tlul_ram.sv`](../ram/rtl/tlul_ram.sv) | TileLink front end: request checking and response, in front of an array |
| `tlul_rom` | [`ram/rtl/tlul_rom.sv`](../ram/rtl/tlul_rom.sv) | `tlul_ram` with `READ_ONLY`; writes are denied |
| `tlul_tcm` | [`tcm/rtl/tlul_tcm.sv`](../tcm/rtl/tlul_tcm.sv) | `tlul_ram` as tightly coupled memory |
| `auriga_ram_array` | [`ram/rtl/auriga_ram_array.sv`](../ram/rtl/auriga_ram_array.sv) | Technology-replaceable RAM primitive (behavioral here) |
| `auriga_rom_array` | [`ram/rtl/auriga_rom_array.sv`](../ram/rtl/auriga_rom_array.sv) | ROM primitive, preloaded from a `$readmemh` file |
| `auriga_memory_subsystem` | [`subsystem/rtl/auriga_memory_subsystem.sv`](../subsystem/rtl/auriga_memory_subsystem.sv) | Boot ROM, main RAM and TCM with window checks |
| `tlul_cache` | [`cache/rtl/tlul_cache.sv`](../cache/rtl/tlul_cache.sv) | Direct-mapped, read-allocate, write-through data cache; not coherent with DMA |

## TileLink behavior

`tlul_ram` accepts one request at a time and answers in the following cycle. It
supports byte, halfword and word Get, PutFullData and PutPartialData. A request is
denied, with no array access and zero read data, if it is outside
`[BASE_ADDR, BASE_ADDR + 4 * DEPTH)`, misaligned, has an unsupported size or
opcode, an inconsistent mask (Get and PutFullData need the exact lane mask for
their size, PutPartialData a non-empty subset), is corrupt, or writes a read-only
device. There is no address wrap-around.

## Array primitives and technology

The arrays have a registered read: data of a read access is valid from the cycle
after the access and held until the next read.

```
ce_i     access enable for one cycle
we_i     1 write (byte lanes by be_i), 0 read
rdata_o  last read data
```

`auriga_ram_array` is the single point where a technology enters. Simulation and
FPGA flows use the behavioral file (inferred block RAM); the ASIC flow (in the
[`auriga-impl`](https://github.com/arkhan91/auriga-impl) repository) lists its own
`asic/rtl/auriga_ram_array_sky130.sv`
instead, which has the same module name and ports and builds a 1024-word RAM from
four 256 x 32 Sky130 SRAM macros. To target another technology, add a file with
this module name and interface to that flow's filelist. Macro contents are
undefined after power-up and cannot be preloaded; the ROM stays behavioral so a
boot image can be synthesized into logic. `hw/memory/memory.f` deliberately does
not list the RAM array, so no flow gets two definitions.

## Memory subsystem

`auriga_memory_subsystem` takes the word counts, base addresses and decode window
sizes. At elaboration it fails unless each memory fits a naturally aligned
power-of-two window and no two windows overlap. In the SoC the windows come from
the generated map ([`address_map.md`](../../auriga/doc/address_map.md)): 4 KiB each
for boot ROM `0x0000_0000`, main RAM `0x0000_1000` and TCM `0x0000_2000`, backed by
1024 words each.

## Verification

```sh
make -C hw/memory/verilator_tb test
```

- `tb_tlul_memory`: RAM byte masks, ROM write denial, TCM, cache fill/hit/write-through.
- `tb_auriga_memory_subsystem`: each region at its own window, ROM write denied and
  harmless, independent RAM and TCM, byte and halfword stores keeping neighbours,
  denial inside a window but beyond the depth (no wrap), misaligned and
  inconsistent-mask requests.
- `tb_tlul_interconnect`, `tb_tlul_core_bridge`, `tb_tlul_reg_adapter`,
  `tb_tlul_generated_fabric` and the generator tests run from the same Makefile.
