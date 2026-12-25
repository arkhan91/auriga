# Auriga RV32IM RISC-V Core

![Status](https://img.shields.io/badge/Status-Work%20in%20Progress-orange)
[![Status](https://img.shields.io/badge/status-not%20working-critical)](https://github.com/OWNER/REPO/issues)

A SystemVerilog RISC-V SoC project (RV32IM) with software-toolchain and
simulation support. The core passes the riscv-tests `rv32ui` and `rv32um` suites
and takes machine traps and interrupts (see
[`hw/core/doc/verify_spec.md`](hw/core/doc/verify_spec.md)); illegal-instruction
exceptions and the compressed extension are not implemented, so full ISA
compliance is not claimed. The SoC architecture is described in
[`doc/SOC_ARCHITECTURE.md`](doc/SOC_ARCHITECTURE.md).

## 🎯 Features

### Architecture
- ✅ **RV32I** - 32-bit integer base ISA (riscv-tests `rv32ui` passing)
- ✅ **M-Extension** - Hardware multiply and divide (riscv-tests `rv32um` passing)
- **C-Extension** - Not implemented
- ✅ **5-Stage Pipeline** - Fetch → Decode → Execute → Memory → Writeback
- ✅ **32 x 32-bit Register File** - $x0-$x31, + PC tracking
- ✅ **Branch Handling** - Dynamic branch prediction (BTB with 2-bit counters, `medium` profile and above); mispredictions redirect fetch and flush younger pipeline work
- ✅ **Advanced Forwarding** - 3-level data forwarding (EX→EX, MEM→EX, WB→EX)
- ✅ **Hazard Detection** - RAW dependencies, one-bubble load-use handling
- **SoC architecture** - Technology-independent chip (`auriga_chip`, pad vectors) with the pad ring left to the implementation repository; TileLink-UL crossbar with parallel transfers, system controller (reset, ID, scratch, software interrupt), PLIC-style interrupt controller, DMA with fixed-address and abort, memory subsystem with a technology-replaceable RAM array; address map generated from one JSON file

### Performance
- **CPI/IPC:** Reported by the core performance testbench for its specific simulated workload; not a silicon performance guarantee
- **Area and throughput:** Not established by the current core regression tests

### Hardware Verification
- **RTL inventory:** See `hw/core/rtl/`; module count is not a verification claim
- ✅ **Core Verification** - Standalone testbenches, riscv-tests ISA compliance, UVM suite, JTAG debug regression
- ✅ **SoC Debug** - JTAG halt/step/registers/CSRs, system bus access to every block and a debug monitor, verified on the full SoC in simulation ([debug guide](hw/debug/doc/debug_guide.md))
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
open doc/BUILD.md           # Build and run guide
open hw/core/doc/riscv_spec.md  # Core architecture
```

---

## 📚 Documentation

| Document | Purpose |
|----------|---------|
| [Build guide](doc/BUILD.md) | Prerequisites and reproducible build commands |
| [SoC architecture](doc/SOC_ARCHITECTURE.md) | Module hierarchy, TileLink fabric, system controller, interrupts, DMA, memory, generated files, verification |
| [Core integration guide](hw/core/README.md) | Core port wiring, memory contract, and debug integration |
| [Core design specification](hw/core/doc/riscv_spec.md) | Authoritative core behavior, interface contract and pipeline figures |
| [Instruction set reference](hw/core/doc/isa_reference.md), [CSR reference](hw/core/doc/csr_reference.md) | Encodings, latencies, Xauriga custom instructions, CSRs and performance monitors |
| [Core verification specification](hw/core/doc/verify_spec.md) | Verification flow, ISA compliance evidence, requirements and results |
| [doc/BUILD.md](doc/BUILD.md) | Detailed build instructions |
| [doc/PROJECT_GRAPH.md](doc/PROJECT_GRAPH.md) | RTL, SoC, and firmware verification graph |
| [doc/IMPLEMENTATION_INTERFACE.md](doc/IMPLEMENTATION_INTERFACE.md) | What an ASIC or FPGA implementation repository consumes from this design |
| [auriga-impl](https://github.com/arkhan91/auriga-impl) | ASIC (SKY130A LibreLane) and FPGA (Xilinx Vivado) implementation flows, in a separate repository |
| [doc/TILELINK_SOC_GUIDE.md](doc/TILELINK_SOC_GUIDE.md) | TileLink-UL fabric: address map, composing a SoC, adding a device |
| [hw/auriga/doc/address_map.md](hw/auriga/doc/address_map.md) | Generated address map and interrupt numbers |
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
├── doc/                  # Project-wide documentation (start with SOC_ARCHITECTURE.md)
│
├── hw/                   # Hardware RTL (technology independent)
│   ├── auriga/           # Chip and SoC top: auriga_chip, auriga_io_mux, auriga_soc, generated map
│   │   ├── rtl/          # Design files; no pad cells, no technology
│   │   ├── data/         # auriga_soc.json: address map and interrupts (source of truth)
│   │   ├── doc/          # Chip documentation and the generated address map
│   │   └── tb/           # SoC firmware testbench
│   ├── core/             # RV32IM core, verification and compliance tests
│   ├── debug/jtag/        # JTAG transport and RISC-V debug module
│   ├── dma/              # TileLink DMA
│   ├── interconnects/tilelink/ # TileLink-UL package, crossbar, register adapter, core bridge
│   ├── memory/           # TileLink RAM, ROM, core-local TCM, cache, memory subsystem
│   ├── peripherals/      # GPIO, timer, UART, SPI master, peripheral subsystem
│   └── system/           # Platform top, core complex, system controller, interrupt controller
├── (implementation)       # ASIC/FPGA flows live in the separate auriga-impl repository,
│                          # which checks this repository out as a submodule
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

The core regressions (standalone testbenches, riscv-tests ISA compliance on the
core and through the TileLink bridge, UVM, debug) run with
`make -C hw/core/verify regress UVM_HOME=/path/to/uvm`; see
[`hw/core/verify/README.md`](hw/core/verify/README.md). They do not establish
complete ISA compliance (no illegal-instruction, RV32C or Zifencei coverage).

### TileLink SoC tests

```bash
make -C hw/memory/verilator_tb test    # fabric, memories, register adapter, generator
make -C hw/dma/verilator_tb test
make -C hw/dma/verify/uvm test UVM_HOME=/path/to/uvm   # DMA UVM bench (module level)
make -C hw/system/verilator_tb test    # system/interrupt controller, SoC firmware, chip pad vectors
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
- **Branch Handling** - Dynamic prediction with redirect and pipeline flush on a misprediction (static not-taken when `BTB_ENTRIES = 0`)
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
- **RISC-V GNU GCC/Binutils toolchain** - `riscv64-unknown-elf-gcc` (RV32-capable
  bare-metal toolchain despite its common `riscv64` executable prefix),
  `riscv64-unknown-elf-objcopy`, `riscv64-unknown-elf-nm`, and
  `riscv64-unknown-elf-objdump`
- **Python 3.6+** - Utility scripts
- **Python 3 libraries** - (numpy, scipy for analysis)

### Documentation
- **Markdown renderer** - For `.md` files
- **GTKWave** - For waveform viewing (optional)

### Installation
```bash
# Ubuntu/Debian/WSL
sudo apt-get install verilator python3 build-essential \
  gcc-riscv64-unknown-elf binutils-riscv64-unknown-elf

# macOS
brew install verilator python3

# RISC-V toolchain
# From: https://github.com/riscv-collab/riscv-gnu-toolchain/releases
```

---

## 📄 License

This project is licensed under the Apache License 2.0 - see [LICENSE](LICENSE) and [NOTICE](NOTICE) for details. The license includes an express patent grant from each contributor (Section 3) for the contributions they submit.

---

## 👥 Contributing

Contributions welcome! Please see [doc/CONTRIBUTING.md](doc/CONTRIBUTING.md) for:
- Code style guidelines
- Testing requirements
- Pull request process
- Development setup

**AI contributor:** GitHub Copilot contributes to this repository (RTL fixes,
verification, documentation) and is credited as author or co-author on the
commits it helped write; see
[AI-assisted contributions](doc/CONTRIBUTING.md#ai-assisted-contributions).

---

## 📞 Support

For issues, questions, or suggestions:
1. Check [doc/BUILD.md](doc/BUILD.md) for common build issues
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
