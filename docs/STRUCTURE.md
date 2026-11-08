# Auriga RV32IMC RISC-V Core - Project Structure Guide

## Directory Organization

```
auriga/
├── README.md                      # Main project documentation
├── LICENSE                        # Project license (MIT)
├── .gitignore                     # Git ignore rules
├── Makefile                       # Top-level build system
│
├── doc/                           # Documentation (2500+ lines)
│   ├── README.md                  # Documentation index
│   ├── DESIGN_GUIDE_RV32IMC.md   # Architecture & ISA (2000 lines)
│   ├── IMPLEMENTATION_SUMMARY.md  # Feature summary
│   ├── QUICKSTART.md              # Quick start guide
│   └── specs/                     # Technical specifications
│       ├── ISA_SPEC.md
│       └── MEMORY_MAP.md
│
├── sw/                            # Software (C programs, benchmarks)
│   ├── Makefile                   # Software build system
│   ├── common/                    # Shared utilities
│   │   ├── crt0.s                 # C runtime startup
│   │   ├── link.ld                # Linker script
│   │   └── sys.h                  # System definitions
│   │
│   ├── simple/                    # Hello World & simple tests
│   │   ├── Makefile
│   │   ├── hello_world.c
│   │   ├── hello_world_ld.c
│   │   └── README.md
│   │
│   ├── benchmarks/                # Performance benchmarks
│   │   ├── core_benchmark.c
│   │   ├── core_perf_params.c
│   │   ├── drystone_nostd.c
│   │   └── README.md
│   │
│   ├── tests/                     # Functional tests
│   │   ├── test_*.c               # Feature-specific tests
│   │   └── README.md
│   │
│   └── build/                     # Build artifacts
│       └── .gitkeep
│
├── emulator/                      # Verilator simulation
│   ├── Makefile                   # Verilator build
│   ├── README.md                  # Emulator documentation
│   │
│   ├── src/                       # Emulator C++ source
│   │   ├── auriga.cpp             # Main testbench
│   │   └── trace_utils.cpp        # Tracing utilities
│   │
│   ├── include/                   # Headers
│   │   └── *.h
│   │
│   ├── waves/                     # Waveform save files
│   │   └── .gitkeep
│   │
│   └── build/                     # Build & output
│       ├── obj_dir/               # Verilator generated
│       ├── Vauriga                # Executable
│       ├── trace.fst              # FST trace output
│       └── .gitkeep
│
├── sim/                           # ModelSim simulation
│   ├── Makefile
│   ├── work/                      # ModelSim work library
│   ├── scripts/                   # Simulation scripts
│   │   ├── modelsim.do
│   │   └── wave.do
│   └── .gitkeep
│
├── scripts/                       # Build & utility scripts
│   ├── build.sh                   # Full build automation
│   ├── clean.sh                   # Clean build artifacts
│   ├── hex_to_mem.py              # Binary to .mem converter
│   ├── generate_mem.sh            # Memory file generation
│   └── README.md
│
├── tools/                         # SoC-wide development utilities
│   └── README.md                  # Tool categories and placement guidance
│
├── implementation/                # Separate physical implementation flows
│   ├── asic/                      # LibreLane RTL-to-GDS (SKY130A starter)
│   ├── fpga/xilinx/               # Vivado project generator and XDC template
│   └── legacy_genus/               # Archived former syn/ files
│
├── hw/                            # Hardware (RTL)
│   ├── auriga/                    # Integrated Auriga SoC wrapper
│   │   ├── auriga_soc_wrapper.sv
│   │   └── tb/                    # Integrated wrapper testbench
│   │       └── tb_auriga_soc_wrapper.sv
│   ├── debug/jtag/                # JTAG TAP/DTM and RISC-V debug module
│   ├── core/                      # Core CPU (20 modules)
│   │   ├── rtl/                   # RTL source
│   │   │   ├── core.sv            # Top-level core
│   │   │   ├── core_pkg.sv        # Package definitions
│   │   │   ├── core_fetch.sv
│   │   │   ├── core_decoder*.sv
│   │   │   ├── core_execution.sv
│   │   │   ├── core_mem.sv
│   │   │   ├── core_writeback.sv
│   │   │   ├── alu.sv
│   │   │   ├── mul_div_unit.sv
│   │   │   ├── rvc_decoder.sv
│   │   │   ├── csr_unit.sv
│   │   │   ├── forwarding_unit.sv
│   │   │   └── hazard_detection_unit.sv
│   │   │
│   │   ├── tb/                    # Testbenches
│   │   │   ├── core_tb.sv
│   │   │   ├── core_perf_tb.sv
│   │   │   └── rv32imc_tb.sv
│   │   │
│   │   └── doc/                   # Core documentation
│   │       └── README.md
│   │
│   ├── interconnects/tilelink/    # TileLink-UL package, fabric, bridge, tests, and profile specification
│   │   ├── rtl/                   # Shared package, interconnect, and core bridge
│   │   ├── tb/                    # Interconnect and core bridge testbenches
│   │   └── doc/                   # TileLink-UL implementation profile and documentation index
│   ├── dma/                       # TileLink-UL memory-copy DMA, specification, and tests
│   │   ├── rtl/                   # DMA master and control-register device
│   │   ├── tb/                    # DMA transfer testbench
│   │   └── doc/                   # DMA register map and transfer specification
│   ├── memory/                    # TileLink RAM, ROM, TCM, cache, and tests
│   ├── peripherals/               # TileLink GPIO, timer, UART, and SPI
│   └── system/                    # Configurable SoC top, CRU, and tests
│
├── test/                          # High-level tests
│   ├── functional/                # Functional tests
│   │   └── README.md
│   ├── performance/               # Performance analysis
│   │   └── README.md
│   └── regression/                # Regression test suite
│       └── README.md
│
├── tools/                         # External tools & setup
│   ├── riscv-gnu-toolchain/      # Cross-compiler
│   ├── oss-cad-suite/            # Open source tools
│   └── README.md
│
├── docs/                          # Additional documentation
│   ├── STRUCTURE.md               # This file - project organization
│   ├── BUILD.md                   # Build instructions
│   ├── TILELINK_SOC_GUIDE.md      # Configurable TileLink SoC integration
│   ├── CONTRIBUTING.md            # Contribution guidelines
│   └── API.md                     # API reference
│
└── build/                         # Global build artifacts
    ├── emulator/                  # Emulator outputs
    ├── sim/                       # Simulation outputs
    ├── synth/                     # Synthesis outputs
    └── .gitkeep
```

## Quick Navigation

### For Software Development
```bash
cd sw/
make                    # Build all software
cd simple/
make hello_ld          # Build linker script example
```

### For Simulation
```bash
cd emulator/
make all               # Full compile + build + run
# OR
cd sim/
make                   # ModelSim simulation
```

### For Hardware Development
Edit files in `hw/core/rtl/` and rebuild emulator or simulation.

### For Building Full Project
```bash
make all               # Full build everything
make emulator          # Build emulator only
make sim               # Build ModelSim sim only
make software          # Build software only
make clean             # Clean all artifacts
```

## File Organization By Type

### Documentation Files (30+)
```
doc/                   - Main documentation
hw/*/doc/              - Subsystem-specific docs
docs/                  - Meta documentation
*.md files             - Markdown docs throughout
```

### Build System
```
Makefile               - Top-level (NEW)
sw/Makefile            - Software build
emulator/Makefile      - Verilator build
sim/Makefile           - ModelSim build
scripts/               - Build scripts
tools/                 - SoC-wide development utilities
```

### Source Code
```
hw/core/rtl/*.sv       - HDL (SystemVerilog)
sw/*/.*                - C programs
scripts/*.py           - Python utilities
scripts/*.sh           - Shell scripts
tools/<category>/      - SoC-wide tools grouped by purpose
```

### Build Artifacts
```
build/                 - All build outputs
emulator/build/        - Emulator outputs
sw/build/              - Software outputs
sim/work/              - ModelSim work lib
```

## Folder Organization Principles

### ✅ DO:
- One responsibility per directory
- Group related files together
- Keep source separate from build artifacts
- Use subdirectories for large groups

### ❌ DON'T:
- Mix source code with build artifacts
- Create duplicate copies of tools
- Leave empty placeholder directories
- Put generated files in version control

## Next Steps

1. ✅ **Understand current structure** (done via subagent)
2. ⏭️ **Implement reorganization** (in progress)
3. ⏭️ **Create root Makefile** (next)
4. ⏭️ **Create .gitignore** (next)
5. ⏭️ **Move/update documentation** (next)
6. ⏭️ **Add build scripts** (next)
7. ⏭️ **Create per-folder READMEs** (final)

## See Also
- README.md - Project overview
- PROJECT_GRAPH.md - RTL, SoC, and firmware verification graph
- ../implementation/README.md - ASIC and FPGA implementation flows
- doc/QUICKSTART.md - Quick start guide
- docs/BUILD.md - Detailed build instructions
- docs/CONTRIBUTING.md - Contribution guidelines
