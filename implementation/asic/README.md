# ASIC RTL-to-GDS with LibreLane

This directory configures the `Classic` LibreLane flow for the
[`auriga_soc_wrapper`](../../hw/auriga/auriga_soc_wrapper.sv), targeting the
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

From the repository root, first verify all 31 declared RTL sources and both
SDC paths:

```sh
make -C implementation/asic check-config
```

Run the integrated wrapper test before physical implementation:

```sh
make -C hw/system/verilator_tb wrapper-smoke
```

The test uses generated firmware to exercise RAM, GPIO, timer, UART, SPI, and
DMA/TCM integration. It is an RTL simulation check, not a physical-design
signoff test.

## 3. Run RTL checks and synthesis

With the LibreLane Python environment active:

```sh
make -C implementation/asic lint
make -C implementation/asic synth
```

`lint` runs the Classic flow's Verilator and RTL checker steps. `synth` runs
those checks plus Yosys/Slang synthesis and synthesis consistency checks.
These commands stop early and do not produce a routed layout.

## 4. Run the complete RTL-to-GDS flow

```sh
make -C implementation/asic rtl2gds
```

The flow runs the configured SKY130A/HD library and executes the Classic
sequence, including:

1. Verilator lint and RTL timing-construct checks.
2. Slang-based SystemVerilog elaboration, Yosys synthesis, and unmapped-cell
   and synthesis checks.
3. SDC and SRAM macro checks, then pre-placement static timing analysis.
4. Floorplanning, tap/endcap insertion, power-grid generation, I/O placement,
   and global/detailed placement.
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
- [`constraints/auriga.sdc`](constraints/auriga.sdc) constrains `clk_i` to
  25 ns, uses a provisional 100 ns JTAG clock, marks those clocks
  asynchronous, and applies placeholder interface delays. Replace these
  assumptions with requirements for the actual chip and interface protocol.
  The asynchronous clock grouping is not a CDC verification result.
- `CLOCK_PERIOD=25` ns and the fixed initial floorplan are bring-up values only. The
  input/output delay values and JTAG rate in the SDC are also placeholders.
  Do not cite timing or area from this configuration as a product guarantee.
- The main RAM and TCM each use four 256 x 32 SRAM macros; the ROM is
  synthesized from the supplied image. The macro timing views are characterized
  at a limited set of corners and voltage/temperature conditions, so the
  resulting timing reports are for implementation bring-up, not signoff.
- The wrapper is a core-level digital top: there is no pad ring, ESD network,
  package/pin assignment, or foundry I/O-cell integration. Add and verify
  these in a chip-level integration before fabrication.
- Validate the production ROM image, SRAM behavior, macro power integrity,
  placement, routing, DRC, and LVS before any implementation release.
- Interrupt outputs are exposed, but the current core does not consume
  interrupt inputs. The peripheral clock-enable is a control output, not a
  generated or gated clock.

For the address map and subsystem composition, see
[`../../docs/TILELINK_SOC_GUIDE.md`](../../docs/TILELINK_SOC_GUIDE.md).
