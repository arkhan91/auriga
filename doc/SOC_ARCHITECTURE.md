# Auriga SoC architecture

This is the reference for how the Auriga SoC is put together: the module
hierarchy, what each level owns, how the bus, interrupts and resets work, and how
the design is kept separate from the pad ring and from any technology. Behavior
of individual blocks is specified beside their RTL; this page links to those.

Status of every claim is simulation only (Verilator) unless stated otherwise. No
timing, area, power or silicon result is implied.

## Block diagram

The usual view of the SoC: bus masters on top, one TileLink-UL crossbar in the
middle, every device on a slot below it. The processor (instruction and data
ports), the debug system bus access and the DMA engine are hosts; memories,
the system controller, the interrupt controller and the peripherals are
devices. The core's own memories (optional ITCM and DTCM, teal) sit inside the core complex on
the core ports, not on the bus. Pins are grey, interrupt sources orange and the machine
interrupts into the core magenta; the debug monitor only observes.

![Auriga SoC block diagram](figures/soc_block_diagram.svg)

The figure follows the RTL, not the other way round. Where each connection comes from:

| Connection in the figure | RTL |
| --- | --- |
| Host 0, 1 (core fetch and data), host 2 (DMA), JTAG access host last | `host_i[0..]` in [`auriga_tlul_soc.sv`](../hw/system/rtl/auriga_tlul_soc.sv); `auriga_core_complex` outputs `inst_tl_o`, `data_tl_o`, `sba_tl_o` |
| Slots 0 and 1 are SYSCON and the IRQ controller (inside the platform); slots 2 to 9 are the memories, GPIO, timer, UART, SPI and the DMA control port | `fabric_device_*` in `auriga_tlul_soc.sv`; `dev_host[..]` in [`auriga_soc.sv`](../hw/auriga/rtl/auriga_soc.sv) |
| DMA is both host 2 and slot 9 (one module, `u_dma`) | `dma_host_o` and `control_host_i` of `tlul_dma` |
| Interrupt sources 1 to 4 (UART tx/rx, SPI, DMA) and four external pins into the IRQ controller | `irq_source` in `auriga_soc.sv` |
| MEIP from the IRQ controller, MTIP from the timer (not through the controller), MSIP from SYSCON `SW_IRQ` | `irq_external`, `irq_timer_i`, `irq_software` into `auriga_core_complex` |
| ITCM and DTCM inside the core complex; the JTAG access reaches them through their debug ports | `gen_itcm`, `gen_dtcm`, `itcm_dbg_*`, `dtcm_dbg_*` and the `sba_req`/`sba_rsp` router in [`auriga_core_complex.sv`](../hw/system/rtl/auriga_core_complex.sv) |
| Debug monitor: watches all host and device links, the two access-error flags and the optional retirement trace; its registers are read through the SYSCON window | `u_debug_monitor` ports in `auriga_tlul_soc.sv`; `debug_reg_*` of `auriga_syscon` |
| Resets from SYSCON: core complex (core and system), memories, DMA, IRQ controller, crossbar and monitor (system), GPIO/timer/UART/SPI (peripheral) | `arst_ni` connections of every instance |

| Host (fabric index) | Source |
| --- | --- |
| 0 CPU instruction fetch, 1 CPU load/store | `auriga_core_complex` through `tlul_core_bridge` |
| 2 DMA | `tlul_dma` master port |
| 3 JTAG debug system bus access | `auriga_core_complex` (always the last host; external hosts, if any, sit between the DMA and it) |

| Device (slot) | Window | Interrupt |
| --- | --- | --- |
| 0 SYSCON, 1 IRQ controller | `0xF000_0000`, `0xF000_1000` | SYSCON `SW_IRQ` drives MSIP; the controller drives MEIP |
| 2 boot ROM, 3 main RAM, 4 scratch RAM ("TCM") | `0x0000_0000`, `0x0000_1000`, `0x0000_2000` | none |
| 5 GPIO, 6 timer, 7 UART, 8 SPI, 9 DMA control | `0x4000_0000` to `0x4000_4000`, 4 KiB apart | timer: MTIP directly; UART 1 and 2, SPI 3, DMA 4 |

The addresses and slot numbers come from the generated
[address map](../hw/auriga/doc/address_map.md); the diagram must be updated by
hand when `auriga_soc.json` changes. Figure files in [`figures/`](figures):

| File | Use |
| --- | --- |
| [`soc_block_diagram.svg`](figures/soc_block_diagram.svg) | Vector figure shown above |
| [`soc_block_diagram.png`](figures/soc_block_diagram.png) | Raster copy (2x) for slides and documents |
| [`soc_block_diagram.drawio`](figures/soc_block_diagram.drawio) | Editable source: open it in [diagrams.net](https://app.diagrams.net) or the draw.io desktop app. Arrows are free-standing lines: move them with their boxes. |

The module-level views below (hierarchy, platform, reset, interrupts) are
Mermaid diagrams and render directly on GitHub.

## 1. Hierarchy

The design is layered so that each level has one job. Nothing below the ASIC
wrapper mentions a technology or a pad cell.

```mermaid
flowchart TB
    subgraph IMPL["auriga-impl repository  (physical layer)"]
        WRAP["auriga_asic_wrapper<br/>Sky130 pad cells, power pads,<br/>behavioral pad models for simulation"]
        SRAM["auriga_ram_array (Sky130)<br/>4 x 256x32 SRAM macros"]
    end
    subgraph DESIGN["hw/  (technology independent design)"]
        CHIP["auriga_chip<br/>pad vectors: pad_in / pad_out / pad_oe_n"]
        IO["auriga_io_mux<br/>JTAG, UART and GPIO share pads 0..6"]
        SOC["auriga_soc<br/>address map and interrupt numbers from auriga_soc_map_pkg"]
        PLAT["auriga_tlul_soc  (platform)"]
        MEM["auriga_memory_subsystem<br/>boot ROM, main RAM,<br/>scratch RAM (bus devices)"]
        PER["auriga_peripheral_subsystem<br/>GPIO, timer, UART, SPI master"]
        DMA["tlul_dma"]
    end
    WRAP --> CHIP
    CHIP --> IO
    CHIP --> SOC
    SOC --> PLAT
    SOC --> MEM
    SOC --> PER
    SOC --> DMA
    SRAM -. "replaces behavioral<br/>auriga_ram_array" .-> MEM
```

The platform is where the system policy lives:

```mermaid
flowchart LR
    subgraph PLAT["auriga_tlul_soc"]
        CC["auriga_core_complex<br/>core, tlul_core_bridge,<br/>optional ITCM, DTCM, dcache,<br/>JTAG debug"]
        XB["tlul_interconnect<br/>crossbar"]
        SC["auriga_syscon<br/>+ clock and reset controllers"]
        IC["auriga_irq_ctrl"]
        MON["auriga_debug_monitor"]
    end
    CC -- "host 0 instruction<br/>host 1 data" --> XB
    DMAH["DMA host (external)"] -- "host 2" --> XB
    CC -- "debug system bus access,<br/>last host" --> XB
    XB -. "observed" .-> MON
    MON -- "registers in<br/>syscon window" --> SC
    XB -- "slot 0" --> SC
    XB -- "slot 1" --> IC
    XB -- "slots 2.. external devices" --> DEV["ROM, RAM, scratch RAM, GPIO,<br/>timer, UART, SPI, DMA control"]
    SC -- "clocks and resets" --> CC
    SC -- "software interrupt (MSIP)" --> CC
    IC -- "machine external (MEIP)" --> CC
    TMR["timer"] -- "machine timer (MTIP)" --> CC
    SRC["uart_tx, uart_rx, spi, dma,<br/>4 external inputs"] -- "sources 1..8" --> IC
```

| Level | Module | Owns | Source |
| --- | --- | --- | --- |
| ASIC top | `auriga_asic_wrapper` | Pad cells, supply pads, pad-to-index wiring, the Sky130 RAM macros | [`auriga-impl`](https://github.com/arkhan91/auriga-impl) `asic/rtl/` (not in this repository) |
| Chip | `auriga_chip` | The pad list as three vectors; instantiates the I/O mux and the SoC | [`hw/auriga/rtl/auriga_chip.sv`](../hw/auriga/rtl/auriga_chip.sv) |
| I/O mux | `auriga_io_mux` | Which function drives each pad (JTAG/UART/GPIO), pad polarity | [`auriga_io_mux.sv`](../hw/auriga/rtl/auriga_io_mux.sv) |
| SoC | `auriga_soc` | Connecting every block to its slot and interrupt number; no addresses of its own | [`auriga_soc.sv`](../hw/auriga/rtl/auriga_soc.sv) |
| Platform | `auriga_tlul_soc` | Hosts, internal devices, fabric; takes the external device windows as arrays | [`hw/system/rtl/auriga_tlul_soc.sv`](../hw/system/rtl/auriga_tlul_soc.sv) |
| Core complex | `auriga_core_complex` | Core, TileLink bridge, optional core-local ITCM/DTCM and data cache, JTAG debug (halt/step, registers, CSRs, system bus access host) | [`auriga_core_complex.sv`](../hw/system/rtl/auriga_core_complex.sv) |
| Debug monitor | `auriga_debug_monitor` | Per-host/device link monitors, sticky error flags, retirement history; see the [debug guide](../hw/debug/doc/debug_guide.md) | [`auriga_debug_monitor.sv`](../hw/system/rtl/auriga_debug_monitor.sv) |
| Memory | `auriga_memory_subsystem` | Memory sizes and window checks | [`hw/memory/subsystem/`](../hw/memory/subsystem/rtl/auriga_memory_subsystem.sv) |
| Peripherals | `auriga_peripheral_subsystem` | The four peripherals and their pins/interrupts | [`hw/peripherals/subsystem/`](../hw/peripherals/subsystem/rtl/auriga_peripheral_subsystem.sv) |

Design rules this layering enforces:

- **The chip has no pad cells.** `auriga_chip` exposes `pad_in_i`, `pad_out_o` and
  `pad_oe_ni_o` (active-low output enable), indexed by
  [`auriga_chip_pkg`](../hw/auriga/rtl/auriga_chip_pkg.sv). An FPGA wrapper or a
  testbench connects the same vectors to its own pins.
- **The design has no technology.** A check in
  [`tools/filelist/test_filelist.py`](../tools/filelist/test_filelist.py) fails if
  any design source mentions `sky130`. RAM macros enter through one replaceable
  module (section 6), pads through the wrapper.
- **The address map is not in RTL.** `auriga_soc` imports
  [`auriga_soc_map_pkg`](../hw/auriga/rtl/auriga_soc_map_pkg.sv), generated from
  [`auriga_soc.json`](../hw/auriga/data/auriga_soc.json) (section 7).
- **One file list per block.** Each directory has a `.f` filelist; simulation,
  FPGA and ASIC flows compose the same lists, from the implementation repository
  ([IMPLEMENTATION_INTERFACE.md](IMPLEMENTATION_INTERFACE.md)).

## 2. TileLink fabric

[`tlul_interconnect`](../hw/interconnects/tilelink/rtl/tlul_interconnect.sv) is a
crossbar for the single-beat TileLink-UL profile described in
[`TILELINK_UL_PROFILE.md`](../hw/interconnects/tilelink/doc/TILELINK_UL_PROFILE.md).

- Each host decodes its own address against the device windows
  (`(address & mask) == (base & mask)`).
- Each device has its own round-robin arbiter, so transfers from different hosts
  to different devices proceed **in parallel**: the CPU can fetch from the ROM
  while the DMA copies into the RAM.
- A host has one request in flight and a device has one request in flight;
  responses return in order, routed by ownership rather than by source id.
- A request that matches no window, or more than one, is answered by the fabric
  with a denied response and never reaches a device.
- A grant that is not accepted is held, so the request a device sees stays
  stable until it asserts `a_ready`.
- The path is combinational pass-through; the fabric adds no pipeline latency.
  It assumes a device's `a_ready` does not depend on its own `a_valid`.

Up to 16 hosts and 16 device slots are supported. Devices are written either by
hand or on top of
[`tlul_reg_adapter`](../hw/interconnects/tilelink/rtl/tlul_reg_adapter.sv), which
turns a TileLink access into a one-cycle register access, checks the protocol
(opcode, size, alignment, mask, corrupt), gates side effects on a rejected
access and returns the denied response. The system controller, interrupt
controller and DMA control port use it.

Verification: `make -C hw/memory/verilator_tb test` (routing, error response,
parallel transfers, response isolation, fairness, register adapter, generated
fabric).

## 3. System controller, clocks and resets

[`auriga_syscon`](../hw/system/rtl/auriga_syscon.sv) sits at slot 0
(`0xF000_0000`), with [`auriga_clock_ctrl`](../hw/system/rtl/auriga_clock_ctrl.sv)
gating the clocks and [`auriga_reset_ctrl`](../hw/system/rtl/auriga_reset_ctrl.sv)
sequencing the resets. Registers: `STATUS`, `RESET_CTRL`, `CLOCK_CTRL`,
`RESET_CAUSE`, `SOC_ID` (`0x41555247`, "AURG"), `SOC_VERSION`, `SOC_CONFIG`,
`SW_IRQ`, `SCRATCH0/1`, `CLOCK_EN`, `RESET_HOLD`, `DOMAIN_STATUS`; see
[`hw/system/doc/README.md`](../hw/system/doc/README.md).

```mermaid
flowchart LR
    CLK["clk_i<br/>(always on)"] --> FAB["fabric, syscon,<br/>IRQ controller, debug"]
    CLK --> G0["gate"] --> CORE["core<br/>(stops in WFI)"]
    CLK --> G1["gate"] --> MEM["memory<br/>(bus activity)"]
    CLK --> G2["5 gates"] --> DEV["DMA, GPIO, timer,<br/>UART, SPI<br/>(software)"]
    PIN["arst_ni"] --> SYNC["release<br/>synchronizer"]
    SYNC --> SYSR["1. system reset"]
    SYSR --> DOMR["2. one reset per<br/>device domain"]
    DOMR --> CORER["3. core reset"]
```

- All clocks are gated copies of `clk_i`, so no block needs a synchronizer.
- A domain that is disabled or held in reset is isolated on the bus: accesses are
  denied instead of hanging, and requests already accepted complete first.
- Assertion of the external reset is asynchronous; release is synchronized to
  `clk_i`. A stopped root clock prevents release.
- `RESET_CAUSE` and the scratch registers are reset only by the external reset,
  so firmware can tell a software core reset from a power-on after the core
  restarts. `SCRATCH0/1` carry data across it.
- The core soft reset starts only after the response to the writing request has
  been accepted, so the response is not lost with the requester.

The full contract is in the
[clock and reset specification](soc_clock_reset_and_power_management_specification.md).

## 4. Interrupts

```mermaid
flowchart LR
    subgraph SRC["sources"]
        U1["uart_tx 1"] --- IC
        U2["uart_rx 2"] --- IC
        S3["spi 3"] --- IC
        D4["dma 4"] --- IC
        E5["external 0..3 -> 5..8"] --- IC
    end
    IC["auriga_irq_ctrl<br/>gateways, priority,<br/>threshold, claim/complete"] -- "irq_o" --> MEI["mip.MEIP (cause 11)"]
    TM["timer compare"] --> MTI["mip.MTIP (cause 7)"]
    SW["syscon SW_IRQ"] --> MSI["mip.MSIP (cause 3)"]
    MEI --> CORE["core trap logic"]
    MTI --> CORE
    MSI --> CORE
```

[`auriga_irq_ctrl`](../hw/system/rtl/auriga_irq_ctrl.sv) is a PLIC-style
controller for up to 31 sources with one output. Each source has a gateway (level
or edge), an enable, a priority (reset 1; 0 disables) and a shared threshold.
Reading `CLAIM` returns the highest-priority pending source (lowest number on a
tie), clears its pending bit and marks it in service; writing the number back
completes it. A claim of 0 means nothing is pending, which a handler must
tolerate.

The core takes machine interrupts: a pending, enabled interrupt with
`mstatus.MIE` set preempts the instruction in the decode register. That
instruction is squashed, its address goes to `mepc`, and it runs once after
`mret`. Priority is external, then software, then timer. `mtvec` supports direct
and vectored mode, `mcause[31]` marks an interrupt, and `ecall`/`ebreak`/`mret`
use the same redirect. Details and limits are in
[`riscv_spec.md`](../hw/core/doc/riscv_spec.md).

Verification: `make -C hw/system/verilator_tb irq-ctrl-test soc-irq` and the core
`trap_irq` test (see section 8).

## 5. DMA

[`tlul_dma`](../hw/dma/rtl/tlul_dma.sv) copies 32-bit words between two address
ranges with one request in flight. Beyond the basic copy it supports a fixed
source or destination address (for a peripheral data register), an abort that
stops after the word in flight, a `REMAINING` word count, and a four-bit error
code (configuration, denied read, denied write, protocol). It is host 2 on the
fabric and a device on slot 9; because the fabric is a crossbar it competes with
the CPU only for the device both want. Specification:
[`TLUL_DMA_SPEC.md`](../hw/dma/doc/TLUL_DMA_SPEC.md). The data cache is not
coherent with DMA; it is disabled in this SoC.

## 6. Memory

[`auriga_memory_subsystem`](../hw/memory/subsystem/rtl/auriga_memory_subsystem.sv)
holds the boot ROM, main RAM and the scratch "TCM". It checks at elaboration that every memory
fits a naturally aligned power-of-two window and that windows do not overlap;
requests inside a window but beyond the memory are denied, never wrapped.

The array behind each `tlul_ram` is a separate primitive so that the technology
is replaceable without touching the design:

| Primitive | Used by | Simulation / FPGA | ASIC |
| --- | --- | --- | --- |
| `auriga_rom_array` | boot ROM | behavioral, preloaded from `BOOT_ROM_INIT_FILE` (synthesized as logic) | same |
| `auriga_ram_array` | main RAM, scratch "TCM", core-local ITCM/DTCM | [behavioral](../hw/memory/ram/rtl/auriga_ram_array.sv) (inferred block RAM) | four Sky130 SRAM macros in `auriga-impl` (`asic/rtl/auriga_ram_array_sky130.sv`), same module name and ports |

The ASIC filelist (in `auriga-impl`) lists the Sky130 file and leaves out the behavioral one; no
`ifdef` and no macro name appears in the design. Macro contents are undefined
after power-up and cannot be preloaded. Details:
[`hw/memory/doc/README.md`](../hw/memory/doc/README.md).

### Core-local memories

The core's own memories sit in `auriga_core_complex`, not in this subsystem: an optional
instruction TCM and data TCM ([`auriga_core_tcm`](../hw/memory/tcm/rtl/auriga_core_tcm.sv)) and
the optional data cache. Each core port is routed by address, so a TCM hit is answered inside
the core complex with fixed latency (fetch one word per cycle after one wait cycle, load one
wait cycle, store none) and never touches the bridge or the crossbar, while everything else
takes the bus path. The memory subsystem keeps the system memories; its third RAM at
`0x0000_2000` is still called "TCM" but is a second scratch RAM on the bus (bus latency).

Why this placement: a memory that exists to be close to the pipeline belongs to the core
subsystem, as in cores that configure their instruction and data TCMs, base addresses and sizes
inside the core (the E203 core's `E203_CFG_HAS_ITCM`/`DTCM` and `*_ADDR_BASE` settings) or put
the instruction cache between the bus and the fetch stage (Ibex's optional I-cache). Here it
also keeps the fabric independent of core options, and the sizes are parameters of the core
complex (`CORE_ITCM_WORDS`, `CORE_DTCM_WORDS`, default 0) with windows in the address map
(`core_local_memories` in `auriga_soc.json`: ITCM `0x1000_0000`, DTCM `0x1001_0000`). The
JTAG system bus access reaches the TCMs through a debug port, DMA does not. Details, timing,
measurements and tests: [`hw/memory/doc/README.md`](../hw/memory/doc/README.md).

## 7. Generated files and file lists

One JSON description drives the address map everywhere:

```mermaid
flowchart LR
    JSON["hw/auriga/data/auriga_soc.json<br/>hosts, windows, interrupts"] --> GEN["tools/tilelink_soc_generator"]
    REGS["register maps<br/>(syscon, irq_ctrl, dma, gpio,<br/>timer, uart, spi *.json)"] --> GEN
    GEN --> PKG["auriga_soc_map_pkg.sv<br/>(RTL)"]
    GEN --> HDR["sw/include/auriga_soc_regs.h<br/>(firmware)"]
    GEN --> DOC["hw/auriga/doc/address_map.md<br/>(documentation)"]
    GEN -. "optional" .-> FAB["crossbar wrapper<br/>for custom compositions"]
```

```sh
make -C hw/system/verilator_tb generate          # gen_soc_top.py: SoC wiring, package, header, doc
make -C hw/system/verilator_tb check-generated   # fail if any is stale
python3 tools/tilelink_soc_generator/test_generate_tilelink_soc.py
```

The tests also compare the register offsets in RTL (`OFF_*` constants of the
system controller, interrupt controller and DMA) with their JSON register maps.
The full address map is in [`address_map.md`](../hw/auriga/doc/address_map.md);
generator reference: [`GENERATOR.md`](../hw/interconnects/tilelink/doc/GENERATOR.md).

File lists (`.f`, Verilator `-F` syntax, paths relative to the list):

| List | Contents |
| --- | --- |
| `hw/*/…/*.f` | one list per block: `tilelink.f`, `core.f`, `jtag.f`, `memory.f`, `memory_sim.f`, `dma.f`, `peripherals.f`, `system.f`, `auriga.f` |
| `hw/system/platform_sim.f` | platform with behavioral memories (platform tests, SoC ISA tests) |
| `hw/auriga/auriga_sim.f` | the whole chip for simulation and FPGA |
| `auriga-impl: asic/auriga_asic.f` | the same design (the design lists with `memory.f`, without `memory_sim.f`) plus the Sky130 RAM array and the pad ring; kept in the implementation repository |

[`tools/filelist/filelist.py`](../tools/filelist/filelist.py) expands a list, and
rejects missing, duplicated and looping entries. The `.f` files are generated from
[`tools/filelist/filelists.json`](../tools/filelist/filelists.json) by
[`scripts/gen_sv_filelist.py`](../scripts/gen_sv_filelist.py): edit the manifest,
not the lists.

## 8. Verification

| What | Command | Result |
| --- | --- | --- |
| Core ISA compliance (riscv-tests rv32ui/rv32um + 12 directed incl. traps, interrupts, illegal instructions, CSRs, counters, timing, custom instructions), 3 wait-state profiles | `make -C hw/core/verify isa` | 183 / 183 |
| Same tests through the bridge and fabric (tests that need the core testbench excluded) | `make -C hw/core/verify isa-soc` | 57 / 57 |
| Core unit, debug and UVM | `make -C hw/core/verify unit`, `… uvm UVM_HOME=…` | pass, 6 / 6 |
| Core-local TCM: unit test with reference memory; firmware on the SoC (with and without the data cache); the TCMs debugged over JTAG; the ISA suite running from the ITCM | `make -C hw/memory/verilator_tb tb_auriga_core_tcm`, `make -C hw/system/verilator_tb soc-tcm soc-tcm-debug`, `make -C hw/core/verify isa-tcm` | pass, ISA 55 / 55 and 43 / 43 |
| Fabric, memory, subsystem, register adapter, generated fabric, generator | `make -C hw/memory/verilator_tb test` | pass, 30 generator tests |
| DMA | `make -C hw/dma/verilator_tb test` | pass |
| System controller, interrupt controller, platform, SoC, SoC interrupts, chip pad vectors, JTAG, SoC debug | `make -C hw/system/verilator_tb test` | pass |
| File lists | `python3 tools/filelist/test_filelist.py` | pass |

`soc-irq` runs C firmware on the full SoC: a DMA interrupt through the interrupt
controller, a threshold test that masks and then releases it, a machine timer
interrupt and a machine software interrupt, plus identity, scratch and reset
cause checks. Mutating the DMA interrupt wiring, the controller's threshold or
claim logic, the timer and software routes, the `SW_IRQ` register, the cause
register and the DMA interrupt output each make it fail.

## 9. Limits

- Simulation only. Lint and an elaboration of the Sky130 path with the macro
  blackboxes are clean; no synthesis, timing, power, place-and-route or silicon
  result is claimed for this architecture change. The ASIC flow and its open
  items (power grid, routing) are in the
  [`auriga-impl`](https://github.com/arkhan91/auriga-impl) repository.
- The fabric is a crossbar for one outstanding request per host and per device;
  there are no bursts, atomics or coherence.
- Interrupts are machine-mode only. The core still has no illegal-instruction or
  access-fault exceptions; the interrupt controller has no per-hart contexts.
- The timer interrupt is wired directly to the core, not through the controller.
- The data cache is not coherent with DMA and is disabled.
- The core-local TCMs are off by default, are not reachable by DMA (the JTAG system bus access
  can reach them), do not appear in the debug monitor, and there is no instruction cache.
