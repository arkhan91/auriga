# FPGA implementation

The FPGA flow shares the same SystemVerilog RTL and the
[`auriga_soc_wrapper`](../../hw/auriga/rtl/auriga_soc_wrapper.sv) top as the
ASIC flow. FPGA project files and constraints belong under this directory;
they must not be mixed with LibreLane runs or ASIC PDK configuration.

The initial FPGA target is Xilinx Vivado, in preparation for a future Zynq or
Artix design. No board, part number, clock source, or package pinout has been
selected, so the template intentionally does not assign physical I/O pins or
claim a bitstream is ready for hardware.

## Create a Vivado project

From the repository root, supply the exact FPGA part. An optional second
argument selects the project directory:

```sh
vivado -mode batch \
  -source implementation/fpga/xilinx/create_project.tcl \
  -tclargs <part-number> [project-directory]
```

The project generator adds the shared RTL in dependency order and sets
`auriga_soc_wrapper` as the top. It uses a 25 ns clock constraint as a
placeholder. Replace the period with the actual board clock and add a separate
board-specific XDC with package-pin assignments and electrical standards
before implementation.

## Integration notes

- The top includes a 4 KiB ROM, 4 KiB RAM, and 4 KiB TCM inferred from RTL.
  Check that these infer FPGA block RAM as intended; adjust depths and memory
  inference if required by the selected device.
- The wrapper exports GPIO, UART, SPI, JTAG, and peripheral interrupt signals.
- DMA is connected as a TileLink host and can access the shared memories.
  The data cache is disabled because it is not coherent with DMA.
- The current core does not consume peripheral interrupt inputs. The wrapper
  exports the interrupt outputs for external logic.
- A Zynq processing system is not instantiated. For Zynq, integrate the
  processing system and board-specific reset/clock and pin constraints in a
  higher-level Vivado design. Artix uses the wrapper directly as programmable
  logic, subject to the selected board's pinout and clocking resources.
