# Auriga repository structure

## Documentation policy

`doc/` is the only project-wide documentation directory at the repository
root. This directory contains project guides and indexes. Source-adjacent
`README.md` files explain their subsystem, while focused specifications may
remain under that subsystem's `doc/` directory. Do not create a second root
documentation folder.

## Main areas

| Path | Contents |
| --- | --- |
| `hw/auriga/` | SoC wrappers and ASIC-facing pad integration |
| `hw/core/` | CPU RTL, focused tests, and core specification |
| `hw/system/` | SoC composition, clock/reset controller, and system tests |
| `hw/interconnects/tilelink/` | TileLink package, interconnect, protocol profile, and generator |
| `hw/memory/` | ROM, RAM, TCM, cache, and tests |
| `hw/peripherals/` | GPIO, timer, UART, and SPI RTL |
| `hw/dma/` | TileLink DMA RTL, tests, and programming specification |
| `hw/debug/jtag/` | JTAG transport and RISC-V debug logic |
| `sw/` | Firmware, software tests, and benchmarks |
| `emulator/` | Verilator-based software/RTL emulator |
| `implementation/asic/` | SKY130 ASIC implementation flow and constraints |
| `implementation/fpga/` | FPGA implementation support |
| `scripts/`, `tools/` | Build and development utilities |

Build outputs and generated implementation results are not documentation
sources. Refer to the relevant README or guide before relying on a generated
artifact or a flow result.

## Navigation

- [Documentation index](README.md)
- [Build guide](BUILD.md)
- [TileLink SoC integration guide](TILELINK_SOC_GUIDE.md)
- [Project graph](PROJECT_GRAPH.md)
- [Contribution guide](CONTRIBUTING.md)
