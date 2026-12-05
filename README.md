# Auriga RV32IMC RISC-V Core

![Status](https://img.shields.io/badge/Status-Production%20Ready-brightgreen)
![License](https://img.shields.io/badge/License-MIT-blue)
![HDL](https://img.shields.io/badge/HDL-SystemVerilog-red)

An in-progress SystemVerilog RISC-V processor project targeting RV32IMC, with
software-toolchain and simulation support. The focused core regressions do not
establish complete ISA compliance.

## 🎯 Features

### Architecture
- ✅ **RV32I** - 32-bit integer base ISA (~100 instructions)
- ✅ **M-Extension** - Hardware multiply and divide (8 operations)
- **C-Extension** - Compressed-instruction support is not verified through the current core top-level
- ✅ **5-Stage Pipeline** - Fetch → Decode → Execute → Memory → Writeback
- ✅ **32 x 32-bit Register File** - $x0-$x31, + PC tracking
- ✅ **Branch Handling** - Taken branches redirect fetch and flush younger pipeline work (static not-taken policy)
- ✅ **Advanced Forwarding** - 3-level data forwarding (EX→EX, MEM→EX, WB→EX)
- ✅ **Hazard Detection** - RAW dependencies, load-use detection
- **Configurable SoC fabric** - TileLink-UL with RAM, ROM, TCM, optional cache, DMA host slots, TileLink peripherals, and a programmable clock/reset controller

### Performance
- **CPI/IPC:** Reported by the core performance testbench for its specific simulated workload; not a silicon performance guarantee
- **Area and throughput:** Not established by the current core regression tests

### Hardware Verification
- **RTL inventory:** See `hw/core/rtl/`; module count is not a verification claim
- ✅ **Focused Core Testbenches** - Arithmetic, byte/word memory, branch-flush, and benchmark workload checks
- **Simulation:** Verilator emulator/harness and standalone Verilator core tests
- ✅ **Timing Analysis** - FST trace format for detailed inspection
- **Coverage Tracking** - Coverage instrumentation is available in supported simulator flows; the focused core tests are not full ISA coverage

### Software Toolchain
- ✅ **RISC-V GCC Cross-Compiler** - Full C/C++ support
- ✅ **Custom Linker Script** - Proper IMEM/DMEM memory layout
- ✅ **Hello World** - "Hello World!" and linker script examples
- ✅ **Benchmarks** - Core performance (1K iterations), extended perf (200K), Dhrystone
- ✅ **Testing Framework** - Functional and performance tests

### Documentation
- **Core design guide** - Architecture notes are maintained with the core RTL in `hw/core/doc/`
- ✅ **ISA Specification** - Full instruction encoding and operation
- ✅ **Quick Start** - Get running in minutes
- ✅ **Build Guide** - Detailed compilation instructions
- ✅ **Implementation Summary** - Feature completeness report

---

## 📦 Quick Start (2 Minutes)

### 1. Check Prerequisites
```bash
# Required tools
command -v verilator              # Verilator simulator
command -v riscv64-unknown-elf-gcc # RISC-V compiler
command -v riscv64-unknown-elf-objcopy # Binary image converter
command -v python3                 # Python for utilities
```

### 2. Build Emulator
```bash
cd auriga
make emulator
```

### 3. Run Simulation
```bash
make emulator-run
```

Expected output shows PC advancing through Hello World program:
```
Time    Clock   Reset   PC      Inst    ALU Result
0       0       1       00000000 00000000 00000000
0       0       1       00000004 00000000 00000000
...
✓ Simulation complete
```

### 4. Verify compiled firmware on the core
```bash
cd sw/simple
make run_smoke
```

This builds a RISC-V program with `riscv64-unknown-elf-gcc`, runs it in the
Verilator harness, and checks for `RISCV_SMOKE_PASS`.

### 5. View Documentation
```bash
open doc/QUICKSTART.md      # Quick reference
open hw/core/doc/RV32IMCSR_SPEC.md  # Core architecture
```

---

## 📚 Documentation

| Document | Purpose |
|----------|---------|
| [QUICKSTART.md](doc/QUICKSTART.md) | Historical setup notes (see warning in document) |
| [Core integration guide](hw/core/README.md) | Core port wiring, memory contract, and debug integration |
| [Core design specification](hw/core/doc/RV32IMCSR_SPEC.md) | Authoritative core behavior and interface contract |
| [Core verification specification](hw/core/doc/CORE_VERIFICATION_SPEC.md) | Verification scope, commands, requirements, and current evidence |
| [IMPLEMENTATION_SUMMARY.md](doc/IMPLEMENTATION_SUMMARY.md) | Feature summary & status |
| [doc/BUILD.md](doc/BUILD.md) | Detailed build instructions |
| [doc/PROJECT_GRAPH.md](doc/PROJECT_GRAPH.md) | RTL, SoC, and firmware verification graph |
| [implementation/README.md](implementation/README.md) | ASIC LibreLane and FPGA implementation setup |
| [implementation/asic/README.md](implementation/asic/README.md) | SKY130A RTL-to-GDS flow and limitations |
| [implementation/fpga/README.md](implementation/fpga/README.md) | Xilinx Vivado project setup |
| [doc/TILELINK_SOC_GUIDE.md](doc/TILELINK_SOC_GUIDE.md) | Configurable TileLink-UL SoC integration |
| [doc/STRUCTURE.md](doc/STRUCTURE.md) | Project organization |
| [sw/simple/LINKER_SCRIPT_GUIDE.md](sw/simple/LINKER_SCRIPT_GUIDE.md) | Linker script explanation |

---

## 🛠️ Build System

### Top-Level Make Targets
```bash
make all                  # Build emulator + software
make emulator             # Build Verilator emulator
make emulator-run         # Run emulation
make software             # Build C programs
make clean                # Clean all artifacts
make help                 # Show all targets
make status               # Check build status
```

### Or Use Build Scripts
```bash
./scripts/build.sh -a     # Full build with options
./scripts/clean.sh -d     # Deep clean
```

---

## 📂 Project Structure

```
auriga/
├── Makefile              # Top-level build system
├── README.md             # This file
├── .gitignore            # Git ignore rules
│
├── doc/                  # Project-wide documentation and navigation
│
├── hw/                   # Hardware RTL
│   ├── auriga/           # Integrated Auriga SoC wrapper
│   │   ├── auriga_soc_wrapper.sv
│   │   └── tb/            # Wrapper integration testbench
│   │       └── tb_auriga_soc_wrapper.sv
│   ├── core/             # CPU core
│   ├── debug/jtag/        # JTAG transport and RISC-V debug module
│   ├── interconnects/tilelink/ # TileLink-UL package, fabric, core bridge, and documentation
│   ├── memory/           # TileLink RAM, ROM, TCM, cache and tests
│   ├── peripherals/      # TileLink GPIO, timer, UART and SPI
│   └── system/           # Configurable SoC top, CRU, and tests
├── implementation/       # Separate ASIC and FPGA implementation flows
│   ├── asic/             # LibreLane SKY130A configuration
│   ├── fpga/xilinx/      # Vivado project generator
│   └── legacy_genus/     # Archived former syn/ setup
│
├── sw/                   # Software (C programs)
│   ├── simple/           # Hello World & examples
│   ├── benchmarks/       # Performance benchmarks
│   └── tests/            # Functional tests
│
├── emulator/             # Verilator C++ emulator
│   ├── src/              # C++ testbench
│   ├── include/          # Headers
│   └── build/            # Build artifacts
│
├── sim/                  # ModelSim simulation
├── scripts/              # Build automation scripts
├── tools/                # SoC-wide development utilities
└── build/                # Global build outputs
```

See [doc/STRUCTURE.md](doc/STRUCTURE.md) for repository organization.

---

## 🚀 Common Workflows

### Develop & Simulate
```bash
# Build emulator and run
make clean && make all && make emulator-run

# Just rebuild emulator after HDL changes
cd emulator && make clean && make all

# Run with custom test (change harness.sv to load different .mem)
make emulator-run
```

### Build & Run Software
```bash
cd sw/simple
make all                  # Build both simple and linker script versions
make run_ld              # Build linker script version
make analyze_ld          # Show ELF structure
```

### View Waveforms
```bash
cd emulator
gtkwave trace.fst        # FST when LZ4 development headers are installed
gtkwave trace.vcd        # VCD fallback otherwise
```

### Run Benchmarks
```bash
cd sw/benchmarks
# Edit Makefile to select benchmark
# Then rebuild emulator with new .mem file
```

---

## 🧪 Verification

### Hardware Tests
```bash
# Compile the emulator RTL and harness
cd emulator
make compile_rtl
```

The standalone `hw/core/tb/core_tb.sv` checks arithmetic, byte/word memory
operations, and taken-branch flushing. `core_perf_tb.sv` checks its RV32IM
arithmetic and memory workload and reports measured cycles, IPC, and CPI.
These focused tests are not a complete ISA-compliance suite.

### TileLink SoC tests

```bash
make -C hw/memory/verilator_tb test
make -C hw/peripherals/verilator_tb test
make -C hw/dma/verilator_tb test
```

The supported protocol profile, configurable address map, register maps, and
SoC composition are documented in
[doc/TILELINK_SOC_GUIDE.md](doc/TILELINK_SOC_GUIDE.md).
For TileLink module interfaces, source ordering, and the implemented protocol
profile, see [hw/interconnects/tilelink/README.md](hw/interconnects/tilelink/README.md)
and its [local specification](hw/interconnects/tilelink/doc/TILELINK_UL_PROFILE.md).
The TileLink memory-copy engine's register map and transfer behavior are
documented in [hw/dma/doc/TLUL_DMA_SPEC.md](hw/dma/doc/TLUL_DMA_SPEC.md).

### Software Tests
```bash
cd sw/tests
make all                 # Build and run all tests
```

### Compile the Emulator RTL
```bash
cd emulator
make compile_rtl         # Compile RTL and emulator harness
```

---

## 📊 Architecture Highlights

### Instruction Decode
- Supports all RV32I base instructions (59 types)
- M-extension operations (8 types)
- Compressed instruction format (50+ opcodes)
- Dynamic instruction expansion (RVC → RV32I)

### Execution Pipeline
```
Stage 1: FETCH    - Instruction fetch, PC management
Stage 2: DECODE   - Instruction decode, register read
Stage 3: EXECUTE  - ALU operations, branch evaluation
Stage 4: MEMORY   - Data memory access (load/store)
Stage 5: WRITEBACK- Register file update
```

### Performance Optimizations
- **Forwarding Network** - Reduce register dependencies
- **Branch Handling** - Static not-taken fetch with redirect and pipeline flush for taken branches
- **Load-Use Detection** - Automatic stall insertion
- **Barrel Shifter** - Single cycle shift operations
- **Hardware Multiply/Divide** - 2-cycle MUL, variable DIV

---

## 📈 Verification Results

| Metric | Result | Status |
|--------|--------|--------|
| **Instructions Supported** | See qualified core scope | Not fully verified |
| **Synthesis Area** | Not measured | — |
| **Max Frequency** | Not measured | — |
| **CPI** | Workload-dependent; see `core_perf_tb.sv` | Measured in simulation |
| **Code Compression** | Not verified through current core top-level | Not measured |
| **Test Coverage** | Focused core regressions | Not full ISA coverage |

---

## 🔧 Development

### Adding a New Instruction
1. Add opcode to `core_pkg.sv`
2. Extend decoder in `core_decoder_rv32m.sv`
3. Add execution logic in `core_execution.sv`
4. Create testcase in `hw/core/tb/`
5. Verify with `make emulator && make emulator-run`

### Debugging
```bash
# Enable trace output (FST format - view with GTKWave)
cd emulator
make all
gtkwave trace.fst

# Or convert to VCD
verilator --trace-fst=false trace.vcd
```

---

## 📋 Requirements

### Hardware Simulation
- **Verilator >= 4.100** - C++ emulator generation
- **SystemVerilog 2017** - HDL language
- **Optional: ModelSim** - RTL simulation

### Software Development
- **RISC-V GCC Toolchain** - `riscv64-unknown-elf-gcc`
- **Python 3.6+** - Utility scripts
- **Python 3 libraries** - (numpy, scipy for analysis)

### Documentation
- **Markdown renderer** - For `.md` files
- **GTKWave** - For waveform viewing (optional)

### Installation
```bash
# Ubuntu/Debian
sudo apt-get install verilator python3

# macOS
brew install verilator python3

# RISC-V toolchain (pre-built recommended)
# From: https://github.com/riscv-collab/riscv-gnu-toolchain/releases
```

---

## 📄 License

This project is licensed under the MIT License - see [LICENSE](LICENSE) file for details.

---

## 👥 Contributing

Contributions welcome! Please see [doc/CONTRIBUTING.md](doc/CONTRIBUTING.md) for:
- Code style guidelines
- Testing requirements
- Pull request process
- Development setup

---

## 📞 Support

For issues, questions, or suggestions:
1. Check [doc/QUICKSTART.md](doc/QUICKSTART.md) for common issues
2. Review [doc/BUILD.md](doc/BUILD.md) for build problems
3. See [doc/STRUCTURE.md](doc/STRUCTURE.md) for project organization

---

## 🎓 Educational Value

This project is excellent for learning about:
- RISC-V instruction set architecture
- CPU pipeline design
- Hazard detection and forwarding
- Hardware design verification
- Cross-compiler toolchain integration
- Simulation-based debugging

---

## 🏆 Key Metrics Summary

- **RTL inventory:** See `hw/core/rtl/`
- **Core regressions:** Focused arithmetic, memory, and branch-flush checks
- **Supported Instructions:** Targeted by the project; complete coverage is not established
- **Compression Ratio:** Not measured
- **CPI:** Workload-dependent; measured by the RTL performance testbench
- **Production Ready:** Not claimed

---

## 🔗 References

- [RISC-V Specification](https://riscv.org/technical/specifications/)
- [Verilator Documentation](https://verilator.org/)
- [GCC RISC-V Toolchain](https://github.com/riscv-collab/riscv-gnu-toolchain)

---

**Last Updated:** October 2026
**Status:** Focused core regressions available; broader verification remains
**Version:** 1.0.0
