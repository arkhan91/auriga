# Auriga implementation guide

This directory contains the implementation flows kept outside the shared RTL
under [`../hw/`](../hw/). It separates RTL simulation, lint, FPGA project
generation, and ASIC physical design so each flow has explicit inputs and
signoff boundaries.

## Implementation status

| Flow | Entry point | Current status |
|---|---|---|
| RTL simulation | [`hw/system/verilator_tb/`](../hw/system/verilator_tb/) | System wrapper smoke and targeted subsystem tests |
| RTL lint | [`rtl_quality/`](rtl_quality/) | Verible baseline and Slang elaboration/synthesis checks |
| FPGA project | [`fpga/xilinx/`](fpga/xilinx/) | Vivado project generator; no board or physical pinout selected |
| ASIC physical design | [`asic/`](asic/) | SKY130A LibreLane bring-up; PDN/routing/signoff work remains open |

These are not interchangeable acceptance levels. A passing RTL or synthesis
check does not establish FPGA timing closure or ASIC manufacturability.

## Directory map

```text
implementation/
├── asic/              LibreLane RTL-to-GDS and SKY130A bring-up
├── fpga/xilinx/       Vivado project generator and clock constraint template
├── rtl_quality/       Verible lint and Slang elaboration/synthesis checks
└── legacy_genus/      Historical, inactive synthesis files
```

The integration source top is
[`auriga_soc_wrapper`](../hw/auriga/rtl/auriga_soc_wrapper.sv). It contains
the TileLink fabric, CPU, boot ROM, main RAM, TCM, GPIO, timer, UART, SPI,
DMA, JTAG debug, and clock/reset controller. It remains the RTL source of truth
for simulation and for the ASIC/FPGA top wrappers.

## RTL verification

Run the system test targets from the repository root:

```sh
make -C hw/system/verilator_tb test
make -C hw/system/verilator_tb wrapper-smoke
make -C hw/system/verilator_tb soc-smoke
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

The Vivado generator uses `auriga_soc_wrapper` and a placeholder 25 ns clock.
Before generating a bitstream, select a real Xilinx part and board constraints:

```sh
vivado -mode batch \
  -source implementation/fpga/xilinx/create_project.tcl \
  -tclargs <part-number> [project-directory]
```

The supplied ROM, RAM, and TCM are inferred RTL arrays. Confirm that synthesis
maps them to the intended FPGA memory resources and replace or constrain them
for the selected device. See [`fpga/README.md`](fpga/README.md).

## ASIC

The ASIC flow targets the standalone
[`auriga_asic_wrapper`](../hw/auriga/rtl/auriga_asic_wrapper.sv) and is a
physical-design bring-up baseline, not implementation signoff:

```sh
make -C implementation/asic check-config
make -C implementation/asic sim
make -C implementation/asic lint
make -C implementation/asic synth
```

Before a full physical run, read [`asic/README.md`](asic/README.md). The
current open items include power-grid diagnostics, routing congestion,
post-route signoff, and package/pad qualification.

## Memory and interrupt scope

The ROM, RAM, and TCM RTL arrays are functional placeholders. Before ASIC
signoff, replace or characterize the memories with suitable physical views,
including functional, timing, LEF/physical, and power information. Peripheral
interrupt outputs are exposed by the wrapper, but the current core does not
consume them.

`legacy_genus/` is retained only as an inactive historical record. Its file
list and setup scripts are incomplete and must not be used as the active
implementation flow.
