# Auriga ASIC Wrapper

[`auriga_asic_wrapper`](../rtl/auriga_asic_wrapper.sv) is the Sky130 ASIC-facing top
module. It wraps the existing [`auriga_soc_wrapper`](../rtl/auriga_soc_wrapper.sv)
and connects its clock, active-low reset, GPIO, and SPI-flash signals through
[`auriga_pinpads`](../rtl/auriga_pinpads.sv). JTAG and UART are multiplexed onto
GPIO[6:0]. The Sky130 pad-cell instances reside directly in
`auriga_asic_wrapper` so the bidirectional package pads remain at the ASIC
top-level boundary.

## Digital pad map

The top level has 30 digital pads (24 GPIO, four flash SPI, clock, and reset)
and six supply pads. JTAG and UART do not have dedicated package pads.

| Pad | Function | Direction |
|---|---|---|
| `gpio_pad_io[23:0]` | GPIO bits 23:0; alternate JTAG/UART functions on bits 0-6 | Bidirectional |
| `flash_sck_pad_io` | SPI flash serial clock | Output |
| `flash_mosi_pad_io` | SPI flash data in | Output |
| `flash_miso_pad_io` | SPI flash data out | Input |
| `flash_cs_n_pad_io` | SPI flash chip select | Output |
| `clk_pad_io` | External system clock | Input |
| `reset_n_pad_io` | External asynchronous active-low reset | Input |

JTAG and UART share GPIO pads 0 through 6, selected as a group by GPIO
alternate-function register bit 0:

| GPIO pad | Alternate function | Direction |
|---|---|---|
| `gpio_pad_io[0]` | JTAG TCK | Input |
| `gpio_pad_io[1]` | JTAG TMS | Input |
| `gpio_pad_io[2]` | JTAG TDI | Input |
| `gpio_pad_io[3]` | JTAG TRST_N | Input |
| `gpio_pad_io[4]` | JTAG TDO | Output/tri-state |
| `gpio_pad_io[5]` | UART RX | Input |
| `gpio_pad_io[6]` | UART TX | Output |

The mux register is at GPIO base + `0x04` (`0x40000004`): bit 0 set selects
JTAG/UART, while bit 0 clear selects GPIO outputs on all 24 GPIO pads. It
resets to 1 so JTAG and UART are available before firmware starts; firmware
must clear it before using GPIO output bits 0 through 6. The GPIO peripheral
remains output-only, and GPIO register bits 31 through 24 are not bonded out.

The flash is an external SPI slave controlled by Auriga's existing SPI master.
This wrapper does not implement an SPI slave or an on-chip flash controller.

## Supply pads

The wrapper exposes six supply pads:

| Pad | Domain |
|---|---|
| `vdda_pad_io`, `vssa_pad_io` | Analog supply and return |
| `vccd_pad_io`, `vssd_pad_io` | Core digital supply and return |
| `vddio_pad_io`, `vssio_pad_io` | I/O supply and return |

These are package-level power connections, not logic controls. Board-level
voltage values, sequencing, decoupling, ESD qualification, and the final power
grid must be defined for the target package and board. The RTL does not create
or regulate any supply.

## ASIC and simulation builds

The ASIC flow selects `auriga_asic_wrapper` as `DESIGN_NAME` and defines
`AURIGA_USE_SKY130_IO`, which instantiates `sky130_fd_io` pad cells. Ordinary
RTL simulation leaves that define unset and uses simple behavioral tri-state
pad models.

```sh
make -C implementation/asic check-config
make -C implementation/asic lint
make -C implementation/asic synth
make -C hw/system/verilator_tb asic-wrapper-smoke
```

The RTL pad-cell instances are not a completed pad ring or physical layout.
Final implementation still requires pad/corner/filler placement, power-ring
integration, package pin mapping, and electrical/ESD signoff for the selected
SKY130A PDK and package.
