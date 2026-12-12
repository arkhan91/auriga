# FPGA implementation

The FPGA flow builds the same technology-independent design as simulation, from the
same filelist ([`hw/auriga/auriga_sim.f`](../../hw/auriga/auriga_sim.f)), with its top
at [`auriga_soc`](../../hw/auriga/rtl/auriga_soc.sv). It uses the behavioral memory
arrays, which a Vivado flow infers as block RAM, and none of the ASIC pad ring or
SRAM macro files. FPGA project files and constraints belong under this directory;
they must not be mixed with LibreLane runs or ASIC PDK configuration.

The initial FPGA target is Xilinx Vivado, in preparation for a future Zynq or
Artix design. No board, part number, clock source, or package pinout has been
selected, so the template intentionally does not assign physical I/O pins or
claim a bitstream is ready for hardware. The project generator has not been run in
this environment.

## Create a Vivado project

From the repository root, supply the exact FPGA part. An optional second
argument selects the project directory:

```sh
vivado -mode batch \
  -source implementation/fpga/xilinx/create_project.tcl \
  -tclargs <part-number> [project-directory]
```

The generator reads the filelist, adds the files in order and sets `auriga_soc` as
the top. It uses a 25 ns clock constraint as a placeholder. Replace the period with
the actual board clock and add a separate board-specific XDC with package-pin
assignments and electrical standards before implementation.

## Integration notes

- `auriga_soc` has plain signal ports (JTAG, GPIO, UART, SPI, four external
  interrupt inputs and the interrupt and status outputs). A board wrapper maps them
  to pins; `auriga_chip` and its pad vectors are for pad-ring flows and are not
  needed here.
- The ROM, RAM and TCM are 4 KiB each, inferred from RTL. Check that these infer
  FPGA block RAM as intended; adjust depths and memory inference if required by the
  selected device. The boot image enters through the `BOOT_ROM_INIT_FILE` parameter.
- DMA is connected as a TileLink host and can access the shared memories. The data
  cache is disabled because it is not coherent with DMA.
- Peripheral and DMA interrupts reach the core through the interrupt controller, the
  timer interrupt directly, and a software interrupt from the system controller.
- A Zynq processing system is not instantiated. For Zynq, integrate the
  processing system and board-specific reset/clock and pin constraints in a
  higher-level Vivado design. Artix uses the SoC directly as programmable
  logic, subject to the selected board's pinout and clocking resources.
