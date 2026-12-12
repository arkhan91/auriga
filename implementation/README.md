# Auriga implementation guide

This directory contains the implementation flows kept outside the shared RTL
under [`../hw/`](../hw/). It separates RTL simulation, lint, FPGA project
generation, and ASIC physical design so each flow has explicit inputs and
signoff boundaries.

## Implementation status

| Flow | Entry point | Current status |
|---|---|---|
| RTL simulation | [`hw/system/verilator_tb/`](../hw/system/verilator_tb/) | SoC firmware smoke and interrupt tests, platform, system and interrupt controller tests, ASIC-top smoke |
| RTL lint | [`rtl_quality/`](rtl_quality/) | Verible baseline and Slang elaboration/synthesis checks |
| FPGA project | [`fpga/xilinx/`](fpga/xilinx/) | Vivado project generator from the shared filelist; no board or physical pinout selected |
| ASIC physical design | [`asic/`](asic/) | SKY130A LibreLane bring-up; PDN/routing/signoff work remains open |

These are not interchangeable acceptance levels. A passing RTL or synthesis
check does not establish FPGA timing closure or ASIC manufacturability.

## Directory map

```text
implementation/
├── asic/              LibreLane RTL-to-GDS and SKY130A bring-up
│   ├── rtl/           pad-ring wrapper and the Sky130 RAM array (the only technology RTL)
│   ├── tb/            ASIC-top smoke testbench
│   └── auriga_asic.f  filelist: design + the two files above
├── fpga/xilinx/       Vivado project generator and clock constraint template
├── rtl_quality/       Verible lint and Slang elaboration/synthesis checks
└── legacy_genus/      Historical, inactive synthesis files
```

## Design and implementation are separate

The design under [`hw/`](../hw/) is technology independent. Its top is
[`auriga_chip`](../hw/auriga/rtl/auriga_chip.sv), which presents the pads as
vectors, and [`auriga_soc`](../hw/auriga/rtl/auriga_soc.sv) underneath it. This
directory adds only what a technology needs:

| Flow | What it adds to the design | Filelist |
|---|---|---|
| Simulation, FPGA | Nothing; behavioral memory arrays | [`hw/auriga/auriga_sim.f`](../hw/auriga/auriga_sim.f) |
| ASIC | Pad-ring wrapper `auriga_asic_wrapper` around `auriga_chip`, and a Sky130 `auriga_ram_array` replacing the behavioral one | [`asic/auriga_asic.f`](asic/auriga_asic.f) |

The architecture is described in [`doc/SOC_ARCHITECTURE.md`](../doc/SOC_ARCHITECTURE.md).

## RTL verification

Run the system test targets from the repository root:

```sh
make -C hw/system/verilator_tb test
make -C hw/system/verilator_tb soc-smoke soc-irq
make -C hw/system/verilator_tb asic-wrapper-smoke
```

Verilator and the RISC-V GCC/binutils toolchain are required where firmware
ELFs or generated RAM images are exercised. These commands do not evaluate PDK
models, FPGA timing, ASIC routing, or silicon.

## Lint and cross-domain analysis

Run source checks and Verible lint:

```sh
make -C implementation/rtl_quality check-sources
make -C implementation/rtl_quality lint
make -C implementation/rtl_quality slang-check
```

Verible reports style and parse findings; it does not prove CDC or RDC behavior.
Slang checks the elaborated/synthesized design; it is not simulation or
physical signoff. Follow [`rtl_quality/README.md`](rtl_quality/README.md) for
the exact scope and the separate CDC/RDC signoff requirements.

## FPGA

The Vivado generator reads `hw/auriga/auriga_sim.f` and sets `auriga_soc` as the
top, with a placeholder 25 ns clock. `auriga_soc` has plain signal ports, so a
board wrapper and constraints must assign the physical pins. Before generating a
bitstream, select a real Xilinx part and board constraints:

```sh
vivado -mode batch \
  -source implementation/fpga/xilinx/create_project.tcl \
  -tclargs <part-number> [project-directory]
```

The ROM, RAM, and TCM are inferred behavioral arrays. Confirm that synthesis maps
them to the intended FPGA memory resources and replace or constrain them for the
selected device. See [`fpga/README.md`](fpga/README.md). The project generator has
not been run in this environment.

## ASIC

The ASIC flow targets the standalone
[`auriga_asic_wrapper`](asic/rtl/auriga_asic_wrapper.sv), which holds the pad
cells around `auriga_chip`, and is a physical-design bring-up baseline, not
implementation signoff:

```sh
make -C implementation/asic check-config
make -C implementation/asic sim
make -C implementation/asic lint
make -C implementation/asic synth
```

Before a full physical run, read [`asic/README.md`](asic/README.md). The
current open items include power-grid diagnostics, routing congestion,
post-route signoff, and package/pad qualification. The file arrangement changed with
the architecture work (the pad ring moved out of `hw/`, the RAM macros moved behind
`auriga_ram_array`); the LibreLane flow has not been re-run on it, only the
configuration check, the simulation and a Verilator lint with the macro
blackboxes.

## Memory and interrupt scope

In the ASIC flow the main RAM and TCM are built from four 256 x 32 Sky130 SRAM
macros each, through the replaceable `auriga_ram_array`; the boot ROM is logic
initialized from the boot image. The macro timing views are characterized at a
limited set of corners, and the memories still need the physical views, timing
and power review described in [`asic/README.md`](asic/README.md) before signoff. The
peripheral and DMA interrupts reach the core through the interrupt controller, the
timer interrupt directly, and a software interrupt from the system controller; the
chip ties the four external interrupt inputs low.

`legacy_genus/` is retained only as an inactive historical record. Its file
list and setup scripts are incomplete and must not be used as the active
implementation flow.
