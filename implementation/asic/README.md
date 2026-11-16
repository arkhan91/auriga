# ASIC RTL-to-GDS with LibreLane

This directory configures the `Chip` LibreLane flow for the
[`auriga_asic_wrapper`](../../hw/auriga/auriga_asic_wrapper.sv), targeting the
SkyWater SKY130A process and `sky130_fd_sc_hd` standard-cell library. The
configuration is a physical-design bring-up baseline, not a tapeout-ready
chip, verified timing target, or area estimate.

## 1. Prerequisites

Use Ubuntu 22.04+ or WSL2 with Docker available. Native Windows execution is
not supported by this flow. Install the RISC-V toolchain and Verilator if you also want to run the RTL
smoke checks. The selected Sky130A PDK must include the
`sky130_sram_macros` views.

Install LibreLane in an isolated Python environment and test its Docker setup:

```sh
python3 -m venv ~/.venvs/librelane
source ~/.venvs/librelane/bin/activate
python3 -m pip install --upgrade pip librelane
python3 -m librelane --dockerized --smoke-test
```

LibreLane's default Dockerized mode uses Ciel/Volare to install and select the
PDK. Alternatively, point to an existing PDK root:

```sh
make -C implementation/asic check-config
make -C implementation/asic run PDK_ROOT=/path/to/pdk/root
```

`PDK_ROOT` should contain a `sky130A/` directory. When it is provided, the
Makefile passes `--manual-pdk`; without it, LibreLane's Ciel-managed PDK
selection is used. The run setup locates the SRAM LEF in the current user's
Ciel cache or another user's home under `/home`, which also supports invoking
`make` as root when the PDK was installed by a non-root user.

## 2. Check the RTL and configuration

From the repository root, first verify all declared RTL sources and both
SDC paths:

```sh
make -C implementation/asic check-config
```

Run the integrated wrapper test before physical implementation:

```sh
make -C implementation/asic sim
make -C hw/system/verilator_tb wrapper-smoke
make -C hw/system/verilator_tb asic-wrapper-smoke
make -C hw/peripherals/verilator_tb test
```

The test uses generated firmware to exercise RAM, GPIO, timer, UART, SPI, and
DMA/TCM integration. The ASIC wrapper smoke also exercises the GPIO-multiplexed
JTAG/UART pads. These are RTL simulation checks, not physical-design signoff
tests. `make -C implementation/asic sim-all` runs the full system Verilator
test target.

## 3. Run RTL checks and synthesis

With the LibreLane Python environment active:

```sh
make -C implementation/asic lint
make -C implementation/asic synth
```

`lint` runs the Chip flow's Verilator and RTL checker steps. `synth` runs
those checks plus Yosys/Slang synthesis and synthesis consistency checks.
These commands stop early and do not produce a routed layout.

## 4. Run the complete RTL-to-GDS flow

```sh
make -C implementation/asic rtl2gds
```

For incremental bring-up, use the stage targets:

```sh
make -C implementation/asic floorplan RUN_TAG=auriga-bringup
make -C implementation/asic pdn RUN_TAG=auriga-bringup
make -C implementation/asic cts RUN_TAG=auriga-bringup
make -C implementation/asic route RUN_TAG=auriga-bringup
make -C implementation/asic timing RUN_TAG=auriga-bringup
```

Each target runs from the beginning of the Chip flow through its named
checkpoint. To resume an existing run, use the same `RUN_TAG` and explicit
LibreLane step IDs, for example:

```sh
make -C implementation/asic resume \
  RUN_TAG=auriga-bringup \
  FROM_STEP=OpenROAD.CTS \
  TO_STEP=OpenROAD.GlobalRouting
```

`make -C implementation/asic stage TO_STEP=<step-id>` exposes any other
LibreLane checkpoint. Keep the run directory to preserve the state required
for resuming.

The flow runs the configured SKY130A/HD library and executes the Chip
sequence, including:

1. Verilator lint and RTL timing-construct checks.
2. Slang-based SystemVerilog elaboration, Yosys synthesis, and unmapped-cell
   and synthesis checks.
3. SDC and SRAM macro checks, then pre-placement static timing analysis.
4. Floorplanning, SKY130 I/O pad-ring placement, tap/endcap insertion,
   power-grid generation, and global/detailed placement.
5. Clock-tree synthesis, global routing, antenna checks/repair, and detailed
   routing.
6. Fill insertion, parasitic extraction, post-route timing, and IR-drop
   reporting.
7. KLayout and Magic GDS stream-out, DRC, XOR, LVS, and timing/electrical
   signoff checks.

To select a run tag and limit parallel work:

```sh
make -C implementation/asic run RUN_TAG=auriga-sky130-bringup JOBS=4
```

The design uses four 256 x 32 Sky130 SRAM macros for each of the 1024-word
main RAM and TCM. The ROM stays as initialized RTL logic so a firmware image
can be included in synthesis. Supply the image as a repository-accessible
Verilog hex file:

```sh
make -C implementation/asic rtl2gds \
  BOOT_ROM_INIT_FILE=sw/simple/hello_world_ld.mem
```

Without `BOOT_ROM_INIT_FILE`, the ROM has no defined firmware contents and the
result is only a hardware implementation baseline, not a bootable system. The
SRAM macros are uninitialized, as normal for these SRAMs; their contents are
only defined after software writes them. The macro path is selected for
1024-word, writable `tlul_ram` instances when LibreLane defines
`ASIC_SKY130_SRAM`; the default simulation path remains the behavioral RTL.

Each run's database, logs, intermediate results, reports, and final views are
written under `implementation/asic/runs/<RUN_TAG>/` by default. Set `RUNS_DIR`
to choose a different parent directory. Preserve the run directory when
debugging or comparing results. `RUN_TAG` defaults to a timestamp; provide a
unique value unless you intentionally manage an existing run through LibreLane.

## 5. Inspect and qualify the results

Review the run summary, synthesis statistics, floorplan and placement
reports, setup and hold reports, DRC/LVS results, and final GDS/DEF views.
Resolve all reported errors and investigate warnings; a generated GDS alone
does not establish manufacturability or correctness. Repeat the run after any
RTL, constraint, PDK, or configuration change, and keep the exact run tag and
tool/PDK versions with any reported PPA.

## Configuration and constraints

- [`config.json`](config.json) defines the top, package-first RTL list, SKY130A
  run settings, the SRAM macro timing/physical views and placements, Slang
  frontend, absolute floorplan, and explicit PnR/signoff SDC files. The SCL is
  `sky130_fd_sc_hd`.
- Before each run, the Makefile writes a run-local config and normalizes the
  SRAM LEF's `m3`/`m4` pin-layer names to the `met3`/`met4` routing layers used
  by the Sky130A technology LEF. The PDK's original files are left untouched.
- The PDN macro hookup regex is scoped to the SRAM `u_macro` instances rather
  than every synthesized instance, keeping power-pin connection logs bounded.
- [`constraints/auriga.sdc`](constraints/auriga.sdc) constrains `clk_pad_io` to
  25 ns, uses a provisional 100 ns JTAG clock on `gpio_pad_io[0]`, marks those clocks
  asynchronous, and applies placeholder interface delays. Replace these
  assumptions with requirements for the actual chip and interface protocol.
  The asynchronous clock grouping is not a CDC verification result.
- `clk_i` and active-low asynchronous `arst_ni` are external integration pins.
  Reset deassertion is synchronized to `clk_i` in the CRU; the RTL does not
  generate an internal oscillator, PLL, DLL, or gated clock. See the
  [clock/reset specification](../../hw/system/README.md) for reset sequencing
  and the current clock-enable limitations.
- `CLOCK_PERIOD=25` ns and the fixed initial floorplan are bring-up values only. The
  input/output delay values and JTAG rate in the SDC are also placeholders.
  Do not cite timing or area from this configuration as a product guarantee.
- [`constraints/pin_order.cfg`](constraints/pin_order.cfg) documents a stable
  signal-edge ordering and is checked for complete top-level pin coverage.
  The Chip flow places the pad instances using the `PAD_NORTH`, `PAD_EAST`,
  `PAD_SOUTH`, and `PAD_WEST` assignments in `config.json`; those assignments,
  rather than the pin-order file, determine the physical pad-ring order.
- [`auriga_asic_wrapper`](../../hw/auriga/auriga_asic_wrapper.sv) is the ASIC
  top and directly instantiates SKY130 I/O cells. [`auriga_pinpads`](../../hw/auriga/auriga_pinpads.sv)
  maps SoC signals to GPIO, flash-SPI, clock/reset, and six supply pads. JTAG
  and UART share GPIO[6:0], selected by GPIO register bit 0 at offset `0x04`;
  that bit resets to 1 (JTAG/UART mode). GPIO remains output-only in GPIO mode.
  Auriga is the SPI master for an external flash slave.
- The Sky130 I/O black-box model and `AURIGA_USE_SKY130_IO` define are included
  for ASIC lint/synthesis. The Chip flow includes SKY130 pad-ring, corner, and
  filler placement. Package bond mapping, multi-domain power-ring signoff,
  ESD qualification, and package-specific verification are still required;
  passing this flow alone does not establish tapeout readiness.
- The main RAM and TCM each use four 256 x 32 SRAM macros; the ROM is
  synthesized from the supplied image. The macro timing views are characterized
  at a limited set of corners and voltage/temperature conditions, so the
  resulting timing reports are for implementation bring-up, not signoff.
- The wrapper is a standalone digital die top, not a Caravel user project or
  TinyTapeout submission. The flow places pad-ring cells, but the intended
  package, bond map, power-distribution strategy, ESD qualification, and
  package pinout still require independent verification before fabrication.
  GPIO remains output-only in GPIO mode; the shared JTAG/UART functions use
  input pads where required.
- Validate the production ROM image, SRAM behavior, macro power integrity,
  placement, routing, DRC, and LVS before any implementation release.
- Interrupt outputs are exposed, but the current core does not consume
  interrupt inputs. The peripheral clock-enable is a control output, not a
  generated or gated clock.

For the address map and subsystem composition, see
[`../../docs/TILELINK_SOC_GUIDE.md`](../../docs/TILELINK_SOC_GUIDE.md).
