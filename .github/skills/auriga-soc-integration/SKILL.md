---
name: auriga-soc-integration
description: [SoC-level] Compose Auriga RTL subsystems into the SoC, keep the address map, interrupt numbers and file lists generated and consistent, and keep the design separate from the ASIC pad ring; reset/clock topology, interrupts, DMA, memory, firmware boot and system verification.
---

# auriga-soc-integration

## Scope

Use this skill for changes above the isolated module boundary:

- `auriga_soc`, `auriga_chip` and `auriga_tlul_soc` composition.
- The address map, interrupt numbers and filelists.
- TileLink host/device inventories and external master/device ports.
- System controller (`auriga_syscon`, `auriga_reset_ctrl`) reset/clock policy.
- Interrupt controller wiring and the core's interrupt inputs.
- DMA, cache, memory subsystem and core data-flow interactions.
- Pad-vector, I/O mux, ASIC wrapper or package integration.
- Firmware boot and end-to-end system verification.

Use module-level skills for a single peripheral or datapath change. Use this
skill when the change affects how modules interact or how the global system is
configured.

## The hierarchy and who owns what

```text
auriga_asic_wrapper      auriga-impl asic/rtl     pad cells, supply pads only (separate repository)
`-- auriga_chip          hw/auriga                pad vectors, no pad cells
    |-- auriga_io_mux                             which function drives each pad
    `-- auriga_soc                                slots and interrupt numbers
        |-- auriga_tlul_soc  (hw/system)          platform: policy and composition
        |   |-- auriga_core_complex               core, bridge, ITCM/DTCM (optional), dcache, JTAG
        |   |-- auriga_syscon + auriga_reset_ctrl slot 0
        |   |-- auriga_irq_ctrl                   slot 1
        |   `-- tlul_interconnect                 crossbar
        |-- auriga_memory_subsystem               boot ROM, main RAM, scratch RAM ("TCM")
        |-- auriga_peripheral_subsystem           GPIO, timer, UART, SPI
        `-- tlul_dma
```

- The platform owns policy and parameterized composition; it takes external device
  windows as arrays and does not know the Auriga address map.
- `auriga_soc` connects blocks to slots using the generated
  `auriga_soc_map_pkg`; it holds no addresses.
- `auriga_chip` and everything below it contain no pad cell and no technology name.
- The ASIC wrapper adds only pad cells, supply pads and the Sky130 RAM array.

Do not hide address-map policy inside individual modules, and do not put a pad cell
or macro name in `hw/`.

## Required workflow

### 1. Establish the system contract

Inspect `hw/auriga/data/auriga_soc.json`, the generated package, the platform and
SoC RTL, the system testbenches and `doc/SOC_ARCHITECTURE.md`.

Record: clock and reset domains; host inventory; internal and external devices;
base/mask rules; interrupt sources and routes; DMA ownership and cache policy;
JTAG/debug cross-domain behavior; pads; firmware boot image.

### 2. Change the address map, interrupts or peripherals in the JSON, not in RTL

1. Edit `hw/auriga/data/auriga_soc.json` (and the register-map JSON of a device).
2. `python3 tools/socgen/gen_soc_top.py` rewrites the peripheral subsystem, the
   `gen_soc_top` regions of `auriga_soc.sv`, `auriga_soc_map_pkg.sv`,
   `sw/include/auriga_soc_regs.h` and `hw/auriga/doc/address_map.md`.
3. `gen_soc_top.py --check` (or `scripts/check_bus_matrix.py`) must pass; never
   hand-edit the generated files or regions.
4. A new peripheral needs only its module in a filelist and a `"generate": true`
   entry (see `tools/README.md`, "SoC wiring"); wire its pins in `auriga_chip` and
   board wrappers by hand. Other devices are wired in `auriga_soc` with their
   `*_INDEX`.
5. `python3 tools/tilelink_soc_generator/test_generate_tilelink_soc.py` also checks
   that the `OFF_*` register offsets in RTL equal the register-map JSON.

### 3. Keep the file lists consistent

Each block has a `.f` filelist; flows compose them (`hw/system/platform_sim.f`,
`hw/auriga/auriga_sim.f`; an implementation repository adds its own, such as the
ASIC list in `auriga-impl`). A file is listed
once. The implementation repository keeps its own `config.json` in step with its list
(`make -C asic sync-filelist` there). `python3 tools/filelist/test_filelist.py`
fails if a design file mentions a technology.

### 4. Verify routing and map consistency

Check:

- Windows are naturally aligned powers of two and do not overlap, internal ones
  (system controller `0xF000_0000`, interrupt controller `0xF000_1000`) included.
- `NUM_DEVICES` and the platform's 16-slot limit (two slots are internal).
- Every external host and device is connected once; unused array entries are legal
  and cannot receive traffic.
- Each memory fits its window (`auriga_memory_subsystem` checks at elaboration).
- Reset inputs reach all clocked state in the intended domain; one reset (core,
  peripheral) does not reset the interconnect.
- JTAG TCK and the system clock cross only inside `auriga_jtag_debug`.
- Cache, DMA and shared memory are not silently incoherent.

TileLink integration must preserve ready-valid behavior, response routing,
denied-address behavior and one outstanding request per host and per device.

### 5. Interrupts

Sources 1..8 go to `auriga_irq_ctrl` (`irq_source` in `auriga_soc`, numbers from the
package); the timer goes straight to the core's timer interrupt; the system
controller's `SW_IRQ` is the software interrupt. A handler claims, services, then
completes, and must tolerate a claim of 0. When adding a source, add it to the JSON
`irqs` list; ids must stay consecutive from 1.

### 6. Clock/reset

Document externally supplied clocks, asynchronous assertion, synchronous
deassertion, software reset pulses and peripheral reset/enable behavior. Never gate
a system or peripheral clock with ordinary RTL: `peripheral_clock_enable_o` is a
control request unless a characterized clock gate exists. Do not present a PLL,
oscillator, pad ring or package as verified RTL.

### 7. Technology

Technology enters through exactly two kinds of files, kept in the `auriga-impl`
repository: the pad
ring around `auriga_chip`, and a replacement `auriga_ram_array`. To add another
technology, add files with the same module names to that repository's filelist; do not
add `ifdef`s to `hw/`. The contract is in `doc/IMPLEMENTATION_INTERFACE.md`; changing
a pad index, `auriga_ram_array` port or filelist name is an interface change that
the implementation repository must follow.

### 8. Verify end to end

Test in layers:

- Module regression for changed blocks.
- Fabric and address routing, register adapter, memories.
- System controller and interrupt controller.
- Platform and SoC firmware (smoke and interrupts).
- DMA and cache interaction if changed.
- ASIC or FPGA build only in the implementation repository, for the relevant target.

Exact repository targets:

```sh
make -C hw/memory/verilator_tb test      # fabric, memories, adapter, generator
make -C hw/dma/verilator_tb test
make -C hw/system/verilator_tb test      # syscon, irq ctrl, platform, soc-smoke, soc-irq, chip pad vectors, JTAG, generated files
make -C hw/core/verify isa isa-soc isa-tcm   # when the core, bridge or core-local TCM changed
```

Firmware images come from `sw/simple` (`soc_smoke.mem`, `soc_irq.mem`) and need
`riscv64-unknown-elf-gcc`.

### 9. Document

Update `doc/SOC_ARCHITECTURE.md`, `hw/auriga/doc/README.md`, the generated address
map (regenerate), `hw/system/doc/README.md`, the TileLink guide, the interface document and exact commands. Keep implemented behavior separate from proposals and
from unverified electrical or physical assumptions.

## Review checklist

- [ ] The address map and interrupt numbers come from the JSON; generated files are current.
- [ ] Every block is connected to the intended slot; windows and masks match.
- [ ] Internal windows do not overlap external devices.
- [ ] No pad cell or technology name in `hw/`; technology only in the implementation repository.
- [ ] Reset assertions and releases reach the intended domains.
- [ ] Clock topology is not implemented with illegal RTL gating.
- [ ] Cache/DMA ownership is coherent or explicitly software-managed.
- [ ] Interrupt, denied-access and error outputs are routed intentionally.
- [ ] Pads match `auriga_chip_pkg` and the documentation.
- [ ] Firmware smoke and interrupt tests cover the changed integration.
- [ ] Evidence distinguishes RTL simulation from physical signoff.

## Gotchas

- Do not fix a SoC routing issue by changing only a peripheral module.
- The crossbar runs different host/device pairs in parallel, but one request per
  host and per device; do not assume more.
- Do not claim cache coherence from the presence of a cache and DMA.
- Do not represent package pins or supply pads as electrical signoff.
- Do not duplicate the address map in other files; regenerate instead.
- A rejected access must not change state: register blocks behind `tlul_reg_adapter`
  gate their own side effects with the condition they use for `reg_error`.
