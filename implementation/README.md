# Auriga implementation flows

The shared RTL is under `hw/`. Implementation-specific configuration and
generated projects are kept here so ASIC physical design and FPGA builds do
not modify or fork the functional design.

```text
implementation/
├── asic/              LibreLane RTL-to-GDS setup (SKY130A starter; see [ASIC implementation gates](asic/README.md))
├── fpga/xilinx/       Vivado project generator and clock constraint template
├── rtl_quality/       Verible lint setup and CDC/RDC guidance
└── legacy_genus/      Preserved, inactive files moved from the old syn/
```

The integration top is
[`auriga_soc_wrapper`](../hw/auriga/rtl/auriga_soc_wrapper.sv). It connects the
core, TileLink-UL fabric, 4 KiB boot ROM, 4 KiB main RAM, 4 KiB TCM, GPIO,
timer, UART, SPI master, DMA, JTAG debug, and the clock/reset controller.

## RTL smoke test

From the repository root, run the system suite, including its wrapper test:

```sh
make -C hw/system/verilator_tb test
```

This path needs Verilator and the RISC-V GCC/binutils toolchain. The RTL smoke
test is independent of the ASIC PDK and FPGA vendor tools.

## RTL lint and CDC/RDC

Install Verible and run the RTL style/syntax lint with:

```sh
make -C implementation/rtl_quality lint
```

Verible does not analyze clock-domain or reset-domain crossings. See
[`rtl_quality/README.md`](rtl_quality/README.md) for Verible installation,
tool scope, and the CDC/RDC analysis requirements.

The supplied ROM/RAM/TCM arrays are inferred memories for simulation and
bring-up. They are not a production ASIC memory implementation. Before
physical signoff, replace them with suitable SRAM/ROM macros (including timing,
LEF, Liberty, and GDS views), or otherwise justify the standard-cell area and
power of the inferred arrays. The peripheral interrupt outputs are exposed at
the wrapper; the current CPU core does not yet consume interrupt inputs.

`legacy_genus/` is retained only as a record of the previous proprietary
Genus-oriented files. Its old file list and referenced setup scripts are
incomplete; do not use it as the active synthesis flow.
