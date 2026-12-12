# ASIC RTL-to-GDS with LibreLane

This directory configures the LibreLane `Chip` flow for the
[`auriga_asic_wrapper`](rtl/auriga_asic_wrapper.sv), targeting the
SkyWater SKY130A process and `sky130_fd_sc_hd` standard-cell library. The
wrapper is the ASIC top: it holds the Sky130 pad cells around the
technology-independent [`auriga_chip`](../../hw/auriga/rtl/auriga_chip.sv), which
lives with the design in `hw/auriga/`. Nothing under `hw/` mentions a technology;
the two technology-specific RTL files are in [`rtl/`](rtl/) here. The
configuration is a physical-design bring-up baseline, not a verified timing
target or implementation signoff.

| Technology RTL | Role |
|---|---|
| [`rtl/auriga_asic_wrapper.sv`](rtl/auriga_asic_wrapper.sv) | Pad ring: Sky130 EF I/O pad cells, six supply pads, behavioral pad models without `AURIGA_USE_SKY130_IO` |
| [`rtl/auriga_ram_array_sky130.sv`](rtl/auriga_ram_array_sky130.sv) | `auriga_ram_array` built from four 256 x 32 SRAM macros; replaces the behavioral file of the same module name |

[`auriga_asic.f`](auriga_asic.f) lists the design filelists plus those two files and
is the source of truth for `VERILOG_FILES` in `config.json`
(`make sync-filelist` updates it, `make check-config` fails if they differ).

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

## 2. Systematic implementation gates

The flow follows the staged: keep design inputs,
constraints, hard macros, implementation stages, and signoff outputs explicit;
advance only after checking each stage's reports. Auriga is a standalone
harness and inspire by Opensource Implementation Strategies.

| Gate | What is checked or produced | Make target / acceptance note |
| --- | --- | --- |
| 0. Define the die interface | ASIC top, pad instances, power pins, pin-edge assignments, macro list, and floorplan in `config.json` | Review the wrapper and package/pad mapping before implementation; this project's package bond map is not yet qualified. |
| 1. Establish tools and PDK | LibreLane version, Docker/Ciel or manual PDK root, Sky130 standard-cell and I/O libraries, SRAM views | `check-config`; use the same tool/PDK versions for comparable runs. PDK-dependent files are resolved by LibreLane, not this local preflight. |
| 2. Validate RTL and constraints | Declared RTL and workspace-local `dir::` inputs exist, top-level ports are assigned once, and the clock period agrees with the PnR SDC | `check-config`, then `sim` and `asic-wrapper-smoke`. This does not replace CDC/RDC analysis. |
| 3. Lint and synthesize | Verilator/RTL checks, elaboration, synthesis, macro mapping, and synthesis consistency | `lint`, then `synth`; review warnings and confirm the intended SRAM macros are present. |
| 4. Floorplan and pad ring | Die/core geometry, macro locations, I/O pad placement, tap/endcap and placement legality | `floorplan`; run `auriga-padring-rail-order-fix` passes pad-ring generation. |
| 5. Power delivery | Core ring, standard-cell rails, macro power connections, and power-grid checks | `pdn`; current run still reports 3,550,489 PSM grid violations and failed connectivity checks on all six rails. |
| 6. Clock tree and routing | CTS, global/detailed routing, antenna handling, and route completion | `cts`, `route`; default global routing fails on residual congestion (8 overflow tracks); an override-only diagnostic reaches detailed routing with 4 route DRC errors. |
| 7. Physical signoff | Extracted parasitics, setup/hold, IR drop, DRC, LVS, XOR, and GDS stream-out | Not reached; no signoff DRC/LVS, XOR, or final GDS has been verified. |
| 8. Review and archive | Final GDS/DEF, reports, run config, source revision, ROM image, tool versions, and PDK revision | Preserve the complete run directory and record open waivers and unresolved risks. |

The helper scripts are grouped by their role; the stage implementation itself
is defined declaratively in LibreLane's `Chip` flow:

```text
implementation/asic/
├── constraints/                 SDC and I/O ordering
├── macros/                      SRAM and Sky130 I/O macro models
├── rtl/                         pad-ring wrapper and Sky130 RAM array (technology RTL)
├── tb/                          ASIC-top smoke testbench
├── scripts/
│   ├── preflight/                RTL/config/constraint checks
│   ├── configuration/            run-local config, SRAM LEF preparation, filelist sync
│   └── padring/                  multi-domain pad-filler rail hookup
├── auriga_asic.f                 filelist: design + technology RTL
├── config.json                   design, macros, pad ring, floorplan, flow settings
└── Makefile                      named gates and full-flow entry point
```

Do not treat the table as signoff evidence. Replace provisional SDC values,
review macro timing/power views, and obtain package, ESD, power-integrity,
multi-corner, and foundry signoff appropriate to the intended fabrication.

### Power-domain mapping and current physical status

The `auriga-padring-rail-order-fix` run passes lint, synthesis, floorplanning,
pad-ring placement, manual macro placement, tap/endcap insertion, PDN
generation, and global placement. The GPIO pad placement hook keeps pad pins
inside the die. The wrapper keeps the two Sky130 AMUXBUS nets separate and
preserves independent core, I/O, and analog supply domains.

The run is not signoff-clean. LibreLane's power-grid checker reports 3,550,489
PSM violations, including `PSM-0069` connectivity failures on `VPWR`, `VGND`,
`vdda`, `vssa`, `vddio`, and `vssio`. `ERROR_ON_PDN_VIOLATIONS=false` was used
only as a command-line diagnostic override; these power-grid failures remain
visible and unresolved. The flow checker notes these may be ignored only if
LVS passes, but LVS has not been run or verified.

Default global routing has not been accepted because PDN fails first. The prior
diagnostic continuation failed global routing with `GRT-0116`: 8 overflow tracks remain after
50 iterations (3 on met2, 3 on met3, and 2 on met4). A separate diagnostic
continuation used the command-line-only `GRT_ALLOW_CONGESTION=true` override;
it completed detailed routing but recorded 4 remaining route DRC errors.
All four are `met4` shorts between `VPWR`/`VGND` and
`u_soc.device_host_o[536]`/`u_soc.device_host_o[537]`, around
`(855.47–886.78, 730.07–733.29)` µm. This override does not clear the
congestion and is not an acceptance setting.
No signoff DRC/LVS, XOR, or final GDS has been produced. Continue from the
latest run reports and resolve these failures before calling `rtl2gds`
complete.

An earlier run using raw FD pad cells reported `PDN-0179` (96 unresolved
`met1` channels) and 60 unconnected I/O supply pins (`PDN-0189`); those results
predate the current Sky130 I/O macro mapping and do not validate the current configuration.

The wrapper keeps core (`VCCD`/`VSSD`), I/O (`VDDIO`/`VSSIO`), and analog
(`VDDA`/`VSSA`) domains separate. Its core pad pins and standard-cell/SRAM grid
use `VPWR`/`VGND`; these are the primary entries in `VDD_NETS` and `GND_NETS`.
The analog and I/O rail pairs are listed as secondary domains. The custom
`PAD_CFG` retains the project-specific GPIO placement offset and leaves global
power registration to LibreLane's version-matched implementation. The current
LibreLane/OpenROAD combination does not provide a validated multi-rail
filler-abutment solution for this pad order. The top-level uses the
`sky130_ef_io__gpiov2_pad_wrapped` GPIO wrapper and clamped Sky130 macros for
each supply bond pad. Synthesis black-box
declarations preserve these macro instances for physical implementation. The
two AMUXBUS pins are shared across the pad cells. The auxiliary rail connections are:

- `VDDIO_Q` / `VSSIO_Q` follow `VDDIO` / `VSSIO`.
- `VSWITCH` follows `VDDIO`; `VCCHIB` follows core `VCCD` (`VPWR`).
- HVC clamp pins reference the matching high/low pair (`VDDIO`/`VSSIO` or
  `VDDA`/`VSSA`); the core pads use the Sky130 low-voltage clamp pad cells and
  their corresponding clamp connections.

These are pad-cell wiring conventions, not package or ESD signoff. Keep the
three supply domains isolated and resolve the remaining PDN and routing
failures. Do not claim a final GDS until the complete flow succeeds.

## 3. Check the RTL and configuration

From the repository root, first verify all declared RTL sources and both
SDC paths:

```sh
make -C implementation/asic check-config
```

Run the integrated tests before physical implementation:

```sh
make -C implementation/asic sim                      # ASIC top with behavioral pads
make -C hw/system/verilator_tb soc-smoke soc-irq     # the SoC itself
```

The firmware tests exercise RAM, GPIO, timer, UART, SPI, DMA/TCM and the interrupt
path. The ASIC-top smoke runs the same firmware through the wrapper's behavioral
pad models and checks the GPIO-multiplexed JTAG/UART pad routing. These are RTL
simulation checks, not physical-design signoff tests. `make -C implementation/asic
sim-all` runs the full system Verilator test target.

## 4. Run RTL checks and synthesis

With the LibreLane Python environment active:

```sh
make -C implementation/asic lint
make -C implementation/asic synth
```

`lint` runs the Chip flow's Verilator and RTL checker steps. `synth` runs
those checks plus Yosys/Slang synthesis and synthesis consistency checks.
These commands stop early and do not produce a routed layout.

## 5. Run the complete RTL-to-GDS flow

```sh
make -C implementation/asic rtl2gds
```

For incremental bring-up, use the named stage targets. Each target runs the
flow through its checkpoint and keeps all generated databases, netlists,
reports, and logs in `runs/<RUN_TAG>/`:

```sh
make -C implementation/asic rtl_lint       RUN_TAG=auriga-bringup
make -C implementation/asic synthesis      RUN_TAG=auriga-bringup
make -C implementation/asic pre_pnr        RUN_TAG=auriga-bringup
make -C implementation/asic padring        RUN_TAG=auriga-bringup
make -C implementation/asic macro_place    RUN_TAG=auriga-bringup
make -C implementation/asic pdn            RUN_TAG=auriga-bringup
make -C implementation/asic placement      RUN_TAG=auriga-bringup
make -C implementation/asic cts            RUN_TAG=auriga-bringup
make -C implementation/asic global_route   RUN_TAG=auriga-bringup
make -C implementation/asic detailed_route RUN_TAG=auriga-bringup
make -C implementation/asic post_route_timing RUN_TAG=auriga-bringup
```

`route` is an alias for `detailed_route`; `timing` is an alias for
`post_route_timing`. `signoff` is equivalent to `rtl2gds` and runs the full
LibreLane flow, including extraction, antenna checks, timing, DRC/LVS, XOR,
and Magic/KLayout GDS stream-out when the selected flow version enables them.
The flow stops at the first failing gate; a generated intermediate DEF or GDS
must not be treated as signoff.

The first stage target starts a run; subsequent stage targets with the same
`RUN_TAG` continue from the latest completed step and stop at their named
checkpoint. Keep that tag while advancing through the flow. To resume at an
explicit LibreLane step range, use:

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
only defined after software writes them. The macros enter the design only through
`auriga_ram_array_sky130.sv`, which the ASIC filelist lists instead of the
behavioral array; there is no `ifdef` and no macro name in the design RTL. It
requires 1024-word RAMs, and a preloaded image is rejected.

Each run's database, logs, intermediate results, reports, and final views are
written under `implementation/asic/runs/<RUN_TAG>/` by default. Set `RUNS_DIR`
to choose a different parent directory. Preserve the run directory when
debugging or comparing results. `RUN_TAG` defaults to a timestamp; provide one
explicit tag when advancing through staged targets, and a new unique tag for
an independent run.

## 6. Inspect and qualify the results

Review the run summary, synthesis statistics, floorplan and placement
reports, setup and hold reports, DRC/LVS results, and final GDS/DEF views.
Resolve all reported errors and investigate warnings; a generated GDS alone
does not establish manufacturability or correctness. Repeat the run after any
RTL, constraint, PDK, or configuration change, and keep the exact run tag and
tool/PDK versions with any reported PPA.

## Configuration and constraints

- [`config.json`](config.json) defines the top, the RTL list (generated from
  `auriga_asic.f`, package first), SKY130A
  run settings, the SRAM macro timing/physical views and placements, Slang
  frontend, absolute floorplan, explicit PnR/signoff SDC files, and the custom
  PDN configuration. The SCL is `sky130_fd_sc_hd`.
- Before each run, the Makefile writes a run-local config and normalizes the
  SRAM LEF's `m3`/`m4` pin-layer names to the `met3`/`met4` routing layers used
  by the Sky130A technology LEF. The PDK's original files are left untouched.
- `PDN_CFG` points to `pdn_cfg.tcl`, which delegates to LibreLane's maintained
  Sky130 PDN implementation so its OpenROAD API and ring/rail ordering stay
  version-matched.
- `scripts/preflight/check_config.py` validates every workspace-local `dir::`
  file reference, top-level pin assignment, and the clock-period/SDC match.
  `scripts/configuration/prepare_config.py` copies the config into the run and
  normalizes only the copied SRAM LEF.
- The PDN macro hookup regex is scoped to the SRAM `u_macro` instances rather
  than every synthesized instance, keeping power-pin connection logs bounded.
- [`constraints/auriga.sdc`](constraints/auriga.sdc) constrains `clk_pad_io` to
  25 ns, uses a provisional 100 ns JTAG clock on `gpio_pad_io[0]`, marks those clocks
  asynchronous, and applies placeholder interface delays. Replace these
  assumptions with requirements for the actual chip and interface protocol.
  The asynchronous clock grouping is not a CDC verification result.
- `clk_i` and active-low asynchronous `arst_ni` are external integration pins.
  Reset deassertion is synchronized to `clk_i` in the reset controller; the RTL does not
  generate an internal oscillator, PLL, DLL, or gated clock. See the
  [system controller and reset specification](../../hw/system/doc/README.md) for reset sequencing
  and the current clock-enable limitations.
- `CLOCK_PERIOD=25` ns and the fixed initial floorplan are bring-up values only. The
  input/output delay values and JTAG rate in the SDC are also placeholders.
  Do not cite timing or area from this configuration as a product guarantee.
- [`constraints/pin_order.cfg`](constraints/pin_order.cfg) documents a stable
  signal-edge ordering and is checked for complete top-level pin coverage.
  The Chip flow places the pad instances using the `PAD_NORTH`, `PAD_EAST`,
  `PAD_SOUTH`, and `PAD_WEST` assignments in `config.json`; those assignments,
  rather than the pin-order file, determine the physical pad-ring order.
- [`auriga_asic_wrapper`](rtl/auriga_asic_wrapper.sv) is the ASIC
  top and directly instantiates the configured Sky130 I/O macros around
  [`auriga_chip`](../../hw/auriga/rtl/auriga_chip.sv). The chip's
  [`auriga_io_mux`](../../hw/auriga/rtl/auriga_io_mux.sv)
  maps SoC signals to GPIO, flash-SPI, clock/reset pads; the six supply pads belong to the wrapper. JTAG
  and UART share GPIO[6:0], selected by GPIO register bit 0 at offset `0x04`;
  that bit resets to 1 (JTAG/UART mode). GPIO remains output-only in GPIO mode.
  Auriga is the SPI master for an external flash slave.
- The Sky130 I/O black-box model and `AURIGA_USE_SKY130_IO` define are included
  for ASIC lint/synthesis. The Chip flow includes SKY130 pad-ring, corner, and
  filler placement. Package bond mapping, multi-domain power-ring signoff,
  ESD qualification, and package-specific verification are still required;
  passing this flow alone does not establish implementation signoff.
- The main RAM and TCM each use four 256 x 32 SRAM macros; the ROM is
  synthesized from the supplied image. The macro timing views are characterized
  at a limited set of corners and voltage/temperature conditions, so the
  resulting timing reports are for implementation bring-up, not signoff.
- The wrapper is a standalone digital die top. The flow places pad-ring cells, but the intended
  package, bond map, power-distribution strategy, ESD qualification, and
  package pinout still require independent verification before fabrication.
  GPIO remains output-only in GPIO mode; the shared JTAG/UART functions use
  input pads where required.
- Validate the production ROM image, SRAM behavior, macro power integrity,
  placement, routing, DRC, and LVS before any implementation release.
- Interrupts reach the core through the interrupt controller, the timer
  interrupt directly and a software interrupt from the system controller. The
  peripheral clock-enable is a control output, not a generated or gated clock.
- The file arrangement (pad ring outside `hw/`, RAM macros behind
  `auriga_ram_array`, filelist-driven source list) is covered by
  `make check-config`, the ASIC-top simulation and a Verilator lint with the macro
  blackboxes. The numbers and failures quoted in the physical-status section above
  come from runs made before this reorganization and have not been reproduced on
  it.

For the address map and subsystem composition, see
[`../../doc/TILELINK_SOC_GUIDE.md`](../../doc/TILELINK_SOC_GUIDE.md).
