# Auriga memory

TileLink-UL memories and the memory subsystem. Simulation only; no timing, area or
macro-level result is claimed.

| Block | File | Role |
| --- | --- | --- |
| `tlul_ram` | [`ram/rtl/tlul_ram.sv`](../ram/rtl/tlul_ram.sv) | TileLink front end: request checking and response, in front of an array |
| `tlul_rom` | [`ram/rtl/tlul_rom.sv`](../ram/rtl/tlul_rom.sv) | `tlul_ram` with `READ_ONLY`; writes are denied |
| `tlul_tcm` | [`tcm/rtl/tlul_tcm.sv`](../tcm/rtl/tlul_tcm.sv) | `tlul_ram` used as a second scratch RAM on the bus (called "TCM" for historical reasons: it is reached through the crossbar, so it is not tightly coupled) |
| `auriga_core_tcm` | [`tcm/rtl/auriga_core_tcm.sv`](../tcm/rtl/auriga_core_tcm.sv) | Core-local tightly coupled memory (ITCM or DTCM) inside `auriga_core_complex`: no bus, fixed latency, plus a debug port for JTAG |
| `auriga_ram_array` | [`ram/rtl/auriga_ram_array.sv`](../ram/rtl/auriga_ram_array.sv) | Technology-replaceable RAM primitive (behavioral here) |
| `auriga_rom_array` | [`ram/rtl/auriga_rom_array.sv`](../ram/rtl/auriga_rom_array.sv) | ROM primitive, preloaded from a `$readmemh` file |
| `auriga_memory_subsystem` | [`subsystem/rtl/auriga_memory_subsystem.sv`](../subsystem/rtl/auriga_memory_subsystem.sv) | Boot ROM, main RAM and the scratch "TCM" (bus devices) with window checks |
| `tlul_cache` | [`cache/rtl/tlul_cache.sv`](../cache/rtl/tlul_cache.sv) | Direct-mapped, read-allocate, write-through data cache (optional, in `auriga_core_complex`); not coherent with DMA |

## Where memories live

Memories that belong to the core sit in the core complex, next to its instruction and
data ports; memories that belong to the system sit on the bus.

| Memory | Where | Reached by | Latency |
| --- | --- | --- | --- |
| ITCM, DTCM (`auriga_core_tcm`) | `auriga_core_complex` | the core, and the JTAG system bus access through a debug port | fixed: fetch 1 word/cycle after one wait cycle, load 1 wait cycle, store none |
| Data cache (`tlul_cache`) | `auriga_core_complex` | the core's data port (optional) | hit: none; miss: bus latency |
| Boot ROM, main RAM, scratch "TCM" | `auriga_memory_subsystem` on the crossbar | every host: core, DMA, JTAG access | bus latency, about 3 cycles per access |

This is the usual split (the core-local memory is part of the core subsystem, as
with the instruction and data TCMs of other cores). The first two rows are
configured in `auriga_core_complex`; the third is sized in `auriga_memory_subsystem`.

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
for boot ROM `0x0000_0000`, main RAM `0x0000_1000` and the scratch TCM `0x0000_2000`, backed by
1024 words each.

## Core-local TCM

`auriga_core_tcm` is one memory with the core's two ports on it. The core complex
instantiates it up to twice:

| Instance | Parameters of `auriga_core_complex` | Core instruction port | Core data port |
| --- | --- | --- | --- |
| ITCM | `ITCM_WORDS` (0 = absent), `ITCM_BASE`, `ITCM_INIT_FILE` | fetch | load, store |
| DTCM | `DTCM_WORDS` (0 = absent), `DTCM_BASE`, `DTCM_INIT_FILE` | not executable | load, store |

`WORDS` is a power of two and the base is aligned to the size (checked at
elaboration, as is an ITCM/DTCM overlap). `auriga_soc` and `auriga_tlul_soc` pass
them as `CORE_ITCM_WORDS`/`CORE_DTCM_WORDS` and the like; the windows come from the
`core_local_memories` section of `auriga_soc.json` (ITCM `0x1000_0000`, DTCM
`0x1001_0000`, up to 64 KiB each). Both are 0 words by default, so a default build is
unchanged.

**Routing.** The core complex decides per port, from the address alone, whether an
access is a TCM hit. A hit is answered inside the core complex and never reaches the
bridge, the data cache or the crossbar; everything else takes the usual path. The
crossbar does not know the TCMs, so DMA cannot reach them (an address in a TCM window is
"unmapped" for it) and the debug monitor does not see TCM accesses. Software fills a TCM
with ordinary stores (see `sw/simple/auriga_soc_tcm.c` and the generated `tcm.ld` and `crt0.S`: code linked for the
ITCM is stored in the ROM image and copied at start-up). Contents survive a core reset (only
control state is reset).

**Debugger access.** The JTAG system bus access host reaches both TCMs through a
TileLink-UL **debug port** on `auriga_core_tcm`: `auriga_core_complex` sends a system bus
access whose address is inside a fitted TCM to that port instead of the fabric, so a debugger
can load code into the ITCM and read or write the DTCM without halting the core (and without
the core being able to see the difference, other than a lost cycle). The port takes byte,
halfword and word Get/Put, one request at a time, with the checks and the denied response of
`tlul_ram`; an address in the window but beyond the fitted size is not a hit, goes to the
fabric and is denied there. The debug port has the highest priority on the array and invalidates
read-ahead like a store. Accesses through it do not appear in the debug monitor (they never
use the fabric).

**Timing** (cycles from the first cycle of the request):

| Access | Cycles | Why |
| --- | --- | --- |
| Instruction fetch, straight line | 1 per instruction | the word after the one being served is read ahead |
| Instruction fetch after a jump | one wait cycle, then 1 per instruction | the array has a registered read |
| Load | one wait cycle | the array has a registered read |
| Store | no wait cycle (granted in the request cycle) | the write needs no result |

The array is a single-port `auriga_ram_array`. The data port has priority; the
instruction port uses the cycles the data port leaves free and is otherwise served from
its read-ahead and hold registers. A store invalidates both, so code the core has just
written is the code it fetches next, without a cache or `fence.i`. Measured on the SoC
firmware `auriga_soc_tcm.c` (same loop, 200 iterations): 6235 cycles fetched from the boot
ROM over the bus, 2218 cycles from the ITCM; array code on the DTCM 2480 cycles against
2612 on main RAM over the bus (the data-side gain is small because the code itself was
fetched over the bus in both runs).

**Limits.** The TCMs are not visible on the bus (no DMA fill); the DTCM cannot be
executed; an access that straddles a word is not supported (the core already does not trap
or split misaligned accesses). The memories are behavioral arrays here. In the ASIC flow
the Sky130 `auriga_ram_array` is a 1024-word macro set and cannot be preloaded, so a TCM
there must be 1024 words with no init file, and each adds four SRAM macros.

## Verification

```sh
make -C hw/memory/verilator_tb test                 # includes tb_auriga_core_tcm
make -C hw/system/verilator_tb soc-tcm              # firmware on the SoC with both TCMs
make -C hw/system/verilator_tb soc-tcm-debug        # the TCMs debugged over JTAG
make -C hw/core/verify isa-tcm                      # the ISA suite running from the ITCM
```

- `tb_auriga_core_tcm`: window decode, store/load timing and byte strobes, one-word-per-cycle
  fetch (64 words in 65 cycles), jump cost, repeated grants while the core waits, a store
  invalidating the read-ahead and hold registers, accesses outside the window, a data-only
  instance, the debug port (word/byte/partial access, denied requests, a response held up by
  the debugger, invalidation of read-ahead), and 30000 cycles of the core ports and the debug
  port at once against a reference memory.
- `soc-tcm` (`tb_auriga_soc_tcm`, with and without the data cache): firmware copies code
  to the ITCM, runs it, patches an instruction and runs it again, uses the DTCM for data
  and the stack, and the testbench checks that no TCM address reaches the bus.
- `soc-tcm-debug` (`tb_auriga_soc_tcm_debug`): through JTAG system bus access the debugger loads a
  program into the ITCM and reads it back, fills and reads the DTCM, halts the core, points
  `dpc` into the ITCM, single-steps there, resumes, and reads the word the program wrote into
  the DTCM; the testbench fails if any TCM address reaches the fabric.
- `isa-tcm`: the riscv-tests and directed ISA tests (55 on the performance profile,
  43 on `small`) with the program and its data in the ITCM; the testbench fails on any
  bus access, so every instruction came from the TCM.

- `tb_tlul_memory`: RAM byte masks, ROM write denial, the scratch TCM, cache fill/hit/write-through.
- `tb_auriga_memory_subsystem`: each region at its own window, ROM write denied and
  harmless, independent RAM and TCM, byte and halfword stores keeping neighbours,
  denial inside a window but beyond the depth (no wrap), misaligned and
  inconsistent-mask requests.
- `tb_tlul_interconnect`, `tb_tlul_core_bridge`, `tb_tlul_reg_adapter`,
  `tb_tlul_generated_fabric` and the generator tests run from the same Makefile.
