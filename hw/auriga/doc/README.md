# Auriga chip and SoC

`hw/auriga/` holds the technology-independent top of the design. The ASIC pad
ring is **not** here: it lives in the separate
[`auriga-impl`](https://github.com/arkhan91/auriga-impl) repository (`asic/rtl/`). Overall structure:
[`doc/SOC_ARCHITECTURE.md`](../../../doc/SOC_ARCHITECTURE.md). What an implementation
repository consumes: [`doc/IMPLEMENTATION_INTERFACE.md`](../../../doc/IMPLEMENTATION_INTERFACE.md). Address map:
[`address_map.md`](address_map.md) (generated).

| Module | File | Role |
| --- | --- | --- |
| `auriga_chip` | [`rtl/auriga_chip.sv`](../rtl/auriga_chip.sv) | I/O mux + SoC, presented as `pad_in_i` / `pad_out_o` / `pad_oe_ni_o` vectors |
| `auriga_io_mux` | [`rtl/auriga_io_mux.sv`](../rtl/auriga_io_mux.sv) | Which function drives each pad |
| `auriga_chip_pkg` | [`rtl/auriga_chip_pkg.sv`](../rtl/auriga_chip_pkg.sv) | The pad list (indices) |
| `auriga_soc` | [`rtl/auriga_soc.sv`](../rtl/auriga_soc.sv) | Platform, memory, peripherals and DMA, each in its slot. `CORE_PROFILE` (default `performance`), `CORE_RV32E_EN` and `CORE_TRAP_ADDR` select the core configuration ([`hw/core/doc/configuration.md`](../../core/doc/configuration.md)); `ENABLE_DEBUG_SBA` (default 1), `ENABLE_DEBUG_MONITOR` (default 1) and `TRACE_DEPTH` (default 0) select the debug features ([debug guide](../../debug/doc/debug_guide.md)) |
| `auriga_soc_map_pkg` | [`rtl/auriga_soc_map_pkg.sv`](../rtl/auriga_soc_map_pkg.sv) | Generated: windows, indices, interrupt numbers |

## Pads

The chip has 30 digital pads and no pad cells; power and ground pads belong to the
implementation wrapper. Vector bit `n` is pad `n`; `pad_oe_ni_o[n]` is an
active-low output enable (0 drives the pad).

| Pad index | Function | Direction |
| --- | --- | --- |
| 0..23 | GPIO 23:0; JTAG and UART share 0..6 | bidirectional |
| 24 | SPI flash SCK | output |
| 25 | SPI flash MOSI | output |
| 26 | SPI flash MISO | input |
| 27 | SPI flash CS_N | output |
| 28 | system clock | input |
| 29 | asynchronous active-low reset | input |

JTAG and UART share pads 0 to 6, selected together by GPIO register `ALT_FUNC`
bit 0 (offset `0x04`, `0x4000_0004`):

| Pad | Alternate function | Direction |
| --- | --- | --- |
| 0 | JTAG TCK | input |
| 1 | JTAG TMS | input |
| 2 | JTAG TDI | input |
| 3 | JTAG TRST_N | input |
| 4 | JTAG TDO | output / tri-state |
| 5 | UART RX | input |
| 6 | UART TX | output |

`ALT_FUNC` bit 0 resets to 1, so JTAG and UART are available before firmware runs;
firmware clears it before using GPIO outputs 0 to 6, which turns all 24 pads into
GPIO outputs. With it clear the JTAG inputs are held at inactive levels inside the
chip. GPIO is output-only; GPIO register bits 31:24 are not bonded out. The flash
is an external SPI slave driven by Auriga's SPI master; there is no on-chip flash
controller.

## Wrappers

Anything that connects the chip to the physical world is an implementation
wrapper around `auriga_chip`:

| Wrapper | Where | Notes |
| --- | --- | --- |
| `auriga_asic_wrapper` | [`auriga-impl`](https://github.com/arkhan91/auriga-impl) `asic/rtl/` | Sky130 pad ring plus six supply pads. Without `AURIGA_USE_SKY130_IO` it uses behavioral tri-state pad models for simulation |
| FPGA | [`auriga-impl`](https://github.com/arkhan91/auriga-impl) `fpga/` | Uses `auriga_soc` directly (plain signals); a board wrapper maps the pins |
| Testbench | [`tb/tb_auriga_chip.sv`](../tb/tb_auriga_chip.sv) | Resolves the pad vectors of `auriga_chip` and runs the smoke firmware |
| Testbench | [`tb/tb_auriga_soc.sv`](../tb/tb_auriga_soc.sv) | Drives `auriga_soc` with firmware |
| Testbench | [`tb/tb_auriga_soc_debug.sv`](../tb/tb_auriga_soc_debug.sv) | Debugs `auriga_soc` over its JTAG pins: system bus access, halt/step, debug monitor |

The supply pads (`vdda`, `vssa`, `vccd`, `vssd`, `vddio`, `vssio`) are package-level
power connections, not logic. Voltage values, sequencing, decoupling, ESD
qualification and the power grid are defined by the package and board; the RTL
creates and regulates no supply, and nothing here is electrical signoff.

## Build and test

```sh
make -C hw/system/verilator_tb soc-smoke soc-irq chip-smoke soc-debug-test
make -C hw/system/verilator_tb generate        # after editing data/auriga_soc.json
make -C hw/system/verilator_tb check-generated
```

`soc-smoke` and `soc-irq` run firmware from `sw/simple` on `auriga_soc`; `soc-debug-test`
runs the smoke firmware while a JTAG driver debugs the SoC (system bus access, single step,
debug monitor);
`chip-smoke` runs the same firmware through `auriga_chip` on its pad vectors
(no pad cells) and checks the JTAG/UART pad routing. The pad ring, its simulation
with pad models, and the ASIC/FPGA checks are in the implementation repository.
The RTL pad instances there are not a
completed pad ring or physical layout: pad, corner and filler placement, power-ring
integration, package pin mapping and electrical/ESD signoff are still required for
the selected SKY130A PDK and package.
