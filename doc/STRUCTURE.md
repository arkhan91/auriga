# Auriga repository structure

## Documentation policy

`doc/` contains project-wide guides and the documentation index.
Source-adjacent `README.md` files explain subsystems, and focused specifications
remain under each subsystem's `doc/` directory. Superseded reports belong in
`doc/archive/` rather than in the main navigation.

## Main areas

| Path | Contents |
| --- | --- |
| `hw/auriga/` | Chip and SoC top, I/O mux, generated address map (technology independent; no pad cells) |
| `hw/core/` | CPU RTL, focused tests, and core specification |
| `hw/system/` | Platform top, core complex, system controller, interrupt controller, debug monitor (link monitors, error flags, retirement history), and system tests |
| `hw/interconnects/tilelink/` | TileLink package, interconnect, protocol profile, and generator |
| `hw/memory/` | ROM, RAM, scratch RAM, core-local TCM, cache, and tests |
| `hw/peripherals/` | GPIO, timer, UART, and SPI RTL |
| `hw/dma/` | TileLink DMA RTL, tests, and programming specification |
| `hw/debug/` | JTAG transport, RISC-V debug module (halt, step, registers, system bus access) and the [debug guide](../hw/debug/doc/debug_guide.md) |
| `sw/` | Firmware, software tests, and benchmarks |
| `emulator/` | Verilator-based software/RTL emulator |
| `scripts/`, `tools/` | Build and development utilities; `tools/tilelink_soc_generator/` (address map) and `tools/filelist/` |
| [`auriga-impl`](https://github.com/arkhan91/auriga-impl) (separate repository) | ASIC and FPGA implementation flows; see [IMPLEMENTATION_INTERFACE.md](IMPLEMENTATION_INTERFACE.md) |
| `doc/archive/` | Historical reports retained only for provenance |
| [`doc/soc_clock_reset_and_power_management_specification.md`](soc_clock_reset_and_power_management_specification.md) | Implemented clock/reset behavior and proposed clock-gating and power-management extensions (no RTL for the proposals) |

Build outputs and generated implementation results are not documentation
sources. Refer to the relevant README or guide before relying on a generated
artifact or a flow result.

## Navigation

- [Documentation index](README.md)
- [Build guide](BUILD.md)
- [TileLink SoC integration guide](TILELINK_SOC_GUIDE.md)
- [Project graph](PROJECT_GRAPH.md)
- [Contribution guide](CONTRIBUTING.md)
- [Documentation archive](archive/README.md)
