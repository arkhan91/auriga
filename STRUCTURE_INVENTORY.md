# Auriga RISC-V Core - Project Structure Inventory & Analysis

> Historical snapshot; several paths and interface descriptions below have
> since changed. The active TileLink-UL architecture and current directory
> layout are documented in [`docs/STRUCTURE.md`](docs/STRUCTURE.md) and
> [`docs/TILELINK_SOC_GUIDE.md`](docs/TILELINK_SOC_GUIDE.md).

**Project Location**: `/mnt/968ACA688ACA4489/Development/hardware/auriga/`  
**Type**: 32-bit RISC-V Processor (RV32IMC) with HDL, Software, & Emulation  
**Generated**: March 27, 2026

---

## 📁 Directory Structure Overview

```
auriga/
├── .git/                  # Git repository
├── .vscode/               # VSCode settings
├── build/                 # HDL simulation (ModelSim)
├── debugger/              # [EMPTY] Placeholder for debug tools
├── doc/                   # Documentation (comprehensive) ✓
├── emulator/              # Verilator simulator + harness ✓
├── obj_dir/               # Verilator-generated C++ output
├── hw/                    # HDL source organized by subsystem ✓
├── sw/                    # Software & benchmarks ✓
├── implementation/        # Current ASIC/FPGA flows; legacy Genus archived here
└── test/                  # [EMPTY] Should contain tests
```

---

## 1️⃣ ROOT LEVEL ANALYSIS

### Files Present
```
auriga/
├── .git/                  ✓ Version control initialized
└── .vscode/               ✓ Project workspace config
```

### Files MISSING (Issues)
- ❌ **No root Makefile** - Build entry points fragmented
- ❌ **No .gitignore** - Likely exposing build artifacts & traces
- ❌ **No README.md** - Main docs in `doc/` (less discoverable)
- ❌ **No .gitattributes** - Line-end handling not specified

### Impact
Users must know to `cd build/` or `cd emulator/` to start building. Creates friction for new developers.

---

## 2️⃣ CORE STRUCTURE BREAKDOWN

### DOC/ - Documentation ✅ EXCELLENT
```
doc/
├── README.md                              # Main documentation
├── QUICKSTART.md                          # Integration guide
├── DESIGN_GUIDE_RV32IMC.md               # Comprehensive (2300+ lines)
├── IMPLEMENTATION_SUMMARY.md             # Change summary
├── AURIGA_PROJECT_EXPLORATION.md         # In-depth overview
├── AURIGA_QUICK_REFERENCE.md             # Quick ref guide
├── DELIVERABLES.md                       # Project completion report
├── LICENSE                               # License file
├── config.json                           # Config metadata
└── core/
    ├── RV32IMCSR_SPEC.md                # ISA specification
    └── alu_top.png                      # Block diagram
```
**Status**: 📊 Professional, comprehensive documentation (~4,000 lines total)

---

### SRC/ - HDL Source (ORGANIZED BY SUBSYSTEM) ✅ GOOD STRUCTURE

#### **hw/core/** - RISC-V Processor Core (Primary Focus)
```
hw/core/
├── rtl/                    [20 RTL modules]
│   ├── ALU & Arithmetic
│   │   ├── alu_pkg.sv
│   │   ├── alu.sv
│   │   └── mul_div_unit.sv
│   │
│   ├── Memory & Storage
│   │   ├── core_regfile.sv          # 32×32-bit register file
│   │   └── cache.sv
│   │
│   ├── Pipeline Stages
│   │   ├── core_fetch.sv            # Fetch stage
│   │   ├── core_execution.sv        # Execute stage
│   │   ├── core_mem.sv              # Memory stage
│   │   └── core_writeback.sv        # Writeback stage
│   │
│   ├── Control & Decode
│   │   ├── core_pkg.sv
│   │   ├── core_decoder_rv32m.sv    # Main decoder
│   │   ├── core_decoder_legacy.sv   # [DEPRECATED - reference only]
│   │   ├── core_if.sv               # Interface definitions
│   │   ├── csr_unit.sv              # Control/Status Registers
│   │   └── BranchPredictionUnit.sv
│   │
│   ├── Pipeline Management
│   │   ├── core.sv                  # Top-level module
│   │   ├── pipelinemanager.sv
│   │   ├── forwarding_unit.sv       # Data forwarding (3-level)
│   │   └── hazard_detection_unit.sv # RAW hazard detection
│   │
│   └── [Total: 20 files, ~5,000+ lines]
│
├── tb/                     [3 Testbenches]
│   ├── core_tb.sv          # Main testbench (ModelSim)
│   ├── core_perf_tb.sv     # Performance testbench
│   └── rv32imc_tb.sv       # RV32IMC-specific tests
│
└── doc/
    └── [Documentation snippets]
```

#### **hw/common/** - [MOSTLY EMPTY]
```
hw/common/
└── src/                    # Placeholder subdirectory
```
**Status**: ⚠️ Stub - intended for shared utilities but not used

#### **hw/interconnects/** - Bus Protocols
```
hw/interconnects/
├── ahb/                    # AHB protocol stub
└── apb/                    # APB protocol stub
```
**Status**: ⚠️ Structure exists but no RTL files

#### **hw/memory/** - Memory Subsystem
```
hw/memory/
├── ram/                    # RAM module
├── rom/                    # ROM module
└── tcm/                    # Tightly Coupled Memory
```
**Status**: ⚠️ Directories exist but no RTL

#### **hw/peripherals/** - I/O Peripherals
```
hw/peripherals/
├── JTAG/
├── gpio/
│   ├── doc/
│   └── rtl/
├── i2c/
│   ├── doc/
│   ├── gui/
│   ├── rtl/
│   └── tb/
├── spi/
│   ├── doc/
│   ├── gui/
│   ├── rtl/
│   └── tb/
├── timer/
├── uart/
│   ├── doc/
│   ├── rtl/
│   └── tb/
```
**Status**: ⚠️ Mixed - Some have `doc/`, `rtl/`, `tb/` directories but most are empty

#### **hw/system/** - System Level
```
hw/system/
├── boot/                   # [EMPTY]
├── irq_controller/         # [EMPTY]
└── rtc/                    # [EMPTY]
```
**Status**: ⚠️ All empty placeholders

#### **hw/controller/** - Bus Controller
```
hw/controller/
└── [EMPTY]
```

#### **hw/dma/** - DMA Controller
```
hw/dma/
└── [EMPTY]
```

#### **hw/auriga/** - Top Level
```
hw/auriga/
└── auriga.sv               # Top-level system interconnect
```

---

### BUILD/ - HDL Simulation Environment
```
build/
├── Makefile                # ModelSim build system
├── fileslist.f             # Source files list
├── modelsim.ini            # ModelSim configuration
├── transcript              # Last run output
├── build/                  # Build artifacts subdirectory
├── work/                   # ModelSim work library
└── workspace/              # Additional workspace files
```
**Status**: ✅ Functional ModelSim setup but not cleaned

### EMULATOR/ - Verilator C++ Simulator
```
emulator/
├── Makefile                # Verilator build system (FST tracing enabled)
├── Vauriga                 # Compiled simulator binary
├── harness.sv              # SystemVerilog test harness
├── harness.sv-             # Backup version
├── bench_workload.mem      # Benchmark memory image
├── trace.fst               # Last simulation trace (FST format)
│
├── build/                  # Build artifacts
├── obj_dir/                # ~30 Verilator-generated C++ files
├── include/                # C++ headers
└── src/                    # C++ testbench code
```
**Status**: ✅ Fully functional emulator with advanced FST tracing

### SW/SIMPLE/ - RISC-V Software & Benchmarks
```
sw/simple/
├── Makefile                # RISC-V cross-compile build system
├── LINKER_SCRIPT_GUIDE.md  # Linker script documentation
├── QUICK_REFERENCE.md      # Software quick reference
│
├── Tests & Benchmarks
│   ├── hello_world.c                    # Simple "hello" test
│   ├── hello_world_ld.c                 # Version with linker script
│   ├── drystone.c                       # Drystone benchmark
│   ├── benchmark.S                      # Assembly benchmark
│   ├── core_benchmark.c                 # Performance test
│   ├── core_perf_params.c               # Extended stress test
│   └── benchmark_runner.sh              # Automation script
│
├── Build Outputs (Generated)
│   ├── hello_world.{elf,bin,mem}
│   ├── hello_world_ld.{elf,bin,mem}
│   ├── drystone_nostd.{elf,bin,hex,mem}
│   ├── core_benchmark.{elf,bin,mem}
│   ├── core_perf_params.{elf,bin,mem}
│   └── [Multiple format variations]
│
├── Build Infrastructure
│   ├── link.ld                          # ✨ **RECENTLY MODIFIED**
│   ├── hex_to_mem.py                    # Binary→Memory converter
│   └── verilator_rv_tb_main.cpp         # Verilator harness
```
**Status**: ✅ Well-organized with good tooling

#### link.ld - Linker Script (RECENT UPDATE)
```c
/* Memory Layout */
MEMORY {
    IMEM (rx)  : ORIGIN = 0x00000000, LENGTH = 4K   /* Code + RO data */
    DMEM (rwx) : ORIGIN = 0x00001000, LENGTH = 4K   /* Data + BSS + Stack */
}

SECTIONS {
    .text  : { ... } > IMEM          /* Code section */
    .rodata: { ... } > IMEM          /* Read-only data */
    .data  : AT(...): { ... } > DMEM /* Initialized data */
    .bss   : { ... } > DMEM          /* Zero-initialized data */
    .heap  : { ... } > DMEM
}
```
**Status**: ✅ Properly configured with clear memory layout
- IMEM: 4 KB for code/constants
- DMEM: 4 KB for data/stack
- Well-documented with section explanations
- Entry point: `_start`

### IMPLEMENTATION/ - ASIC and FPGA Infrastructure
```
implementation/
├── asic/                   # LibreLane SKY130A configuration
├── fpga/xilinx/            # Vivado project template
└── legacy_genus/           # Preserved former syn/ files
```
**Status**: Active LibreLane and Xilinx scaffolds; archived Genus sources are
incomplete and not used by current implementation flows.

### DEBUGGER/ & TEST/
```
debugger/                   # [EMPTY] - Future debug infrastructure
test/                       # [EMPTY] - Should contain testbenches
```
**Status**: ⚠️ Both placeholders; testbenches in `hw/core/tb/` instead

---

## 📊 FILE & CODE METRICS

| Category | Count | LOC Estimate | Status |
|----------|-------|--------------|--------|
| **Documentation** | 8 files | ~4,000 | ✅ Excellent |
| **HDL Modules** | 20 files | ~5,000+ | ✅ Active |
| **RTL Test Benches** | 3 files | ~500 | ✅ Good |
| **Software Tests** | 6 main programs | ~1,500 | ✅ Comprehensive |
| **Build Systems** | 3 Makefiles | ~300 | ⚠️ Fragmented |
| **Verilator Output** | ~30 files | ~3,000+ | Generated |
| **Empty Directories** | 8 | - | ⚠️ Clutter |

**Total Active HDL**: ~5,000 lines  
**Total Documentation**: ~4,000 lines  
**Total Software**: ~1,500 lines

---

## 🎯 CURRENT STATE ASSESSMENT

### ✅ STRENGTHS

1. **Excellent Documentation**
   - Comprehensive design guide (2,300+ lines)
   - QUICKSTART, implementation summary
   - ISA specification included

2. **Clean HDL Organization**
   - Organized by subsystem (core, peripherals, interconnects)
   - Clear separation of RTL, testbenches, documentation
   - 20 core modules with logical naming

3. **Dual Simulation Support**
   - ModelSim for traditional RTL verification
   - Verilator for C++ emulation with FST tracing
   - Benchmark automation (`benchmark_runner.sh`)

4. **Complete Software Toolchain**
   - RISC-V cross-compiler setup
   - Multiple test programs (hello, drystone, benchmarks)
   - Properly configured linker script
   - Memory format converters

5. **Version Control**
   - Git repository initialized
   - Ready for collaboration

---

### ⚠️ ISSUES & DISORGANIZATION

#### TIER 1 - CRITICAL ISSUES

**1. No Root-Level Makefile**
- Build entry points scattered: `build/Makefile`, `emulator/Makefile`, `sw/simple/Makefile`
- New users don't know where to start
- No unified "make sim" or "make emu" from root

**2. Missing .gitignore**
- Likely exposing:
  - Build artifacts (`build/`, `obj_dir/`)
  - Simulation traces (`trace.fst`, `trace.vcd`)
  - Binary outputs (`*.bin`, `*.elf`, `*.o`)
  - ModelSim work library
- Creates unnecessary repo bloat

**3. README.md Not in Root**
- README is buried in `doc/` directory
- Less discoverable for new users
- Project root appears inactive

**4. Eight Empty Directories**
```
debugger/               (No files)
test/                   (No files)
controller/             (No files)
dma/                    (No files)
common/                 (Only stub subdirs)
system/boot/            (Empty)
system/irq_controller/  (Empty)
system/rtc/             (Empty)
```
- Creates clutter and confusion
- Should be either removed or clearly marked as "TODO"

#### TIER 2 - STRUCTURAL ISSUES

**5. Fragmented Build System**
- Three independent Makefiles don't communicate
- No dependency management between HDL ↔ Software
- No "build all" or "test all" target

**6. Deprecated/Legacy Files**
- `core_decoder_legacy.sv` - unclear why kept
- `harness.sv-` - backup file in source tree
- No versioning system for old versions

**7. Software Build Outputs in Source**
```
sw/simple/
├── hello_world.elf      ← Generated, not source
├── hello_world.bin
├── hello_world.mem
├── core_benchmark.elf
├── drystone_nostd.hex
└── ...
```
- Clutters directory with build artifacts
- ~15 generated files mixed with sources

**8. Synthesis Workflow Unclear**
- Archived Genus files were originally in `syn/`; they have been moved to
  `implementation/legacy_genus/` and are not an active flow.
  - Not documented in main README
  - Not integrated into build system
  - No clear "make synthesize" flow

**9. Inconsistent Naming**
- `core_decoder_rv32m.sv` vs `core_decoder_legacy.sv` (descriptiveness varies)
- Testbenches: `core_tb.sv`, `core_perf_tb.sv`, `rv32imc_tb.sv` (inconsistent pattern)
- Modules in different cases: CamelCase vs snake_case

**10. Incomplete Peripheral Subsystems**
- `peripherals/`, `memory/`, `interconnects/` have directory structure but:
  - Most subdirectories have `doc/`, `rtl/`, `tb/` but no files
  - Gives false impression of completeness
  - Should indicate "Under Construction"

---

## 🔍 SPECIFIC FILE OBSERVATIONS

### Files Worth Noting

| File | Purpose | Status |
|------|---------|--------|
| `link.ld` | RISC-V linker script | ✅ Recently updated, well-configured |
| `forwarding_unit.sv` | Data hazard resolution | ✅ 3-level forwarding pipeline |
| `mul_div_unit.sv` | M-extension arithmetic | ✅ 2-cycle multiply, variable divide |
| `csr_unit.sv` | CSR implementation | ✅ Full control register support |
| `DESIGN_GUIDE_RV32IMC.md` | Architecture reference | ✅ Comprehensive (2,300+ lines) |
| `benchmark_runner.sh` | Test automation | ✅ Drystone + custom benchmarks |
| `trace.fst` | Simulation waveform | ✅ FST format (efficient) |
| `fileslist.f` | ModelSim source list | ✅ Well-maintained |

---

## 💡 IMPROVEMENT RECOMMENDATIONS

### Priority 1: IMMEDIATE (Critical Path Issues)

1. **Create `.gitignore`** (5 min task)
   ```
   build/
   obj_dir/
   emulator/obj_dir/
   *.o *.a *.so
   *.elf *.bin *.hex *.mem
   *.fst *.vcd
   work/
   transcript
   ```

2. **Create Root Makefile** (15 min task)
   ```makefile
   all: help
   sim:     # ModelSim HDL simulation
   emu:     # Verilator emulation
   sw:      # RISC-V software build
   test:    # Run all tests
   clean:   # Clean all build artifacts
   ```

3. **Move README.md to Root** (2 min task)
   - Copy or relocate `doc/README.md` to project root
   - Keep copy in `doc/` for reference

### Priority 2: SHORT TERM (Organization)

4. **Clean Empty Directories**
   - Create `TOD.md` in each empty subsystem explaining what's needed
   - Remove truly unnecessary directories

5. **Reorganize Software Artifacts**
   ```
   sw/simple/
   ├── src/              (source files)
   ├── build/            (generated outputs)
   └── benchmarks/       (benchmark programs)
   ```

6. **Document Build System**
   - Add `BUILD.md` explaining which Makefile for which purpose
   - Document synthesis workflow

7. **Consolidate Testbench Location** (OPTIONAL)
   - Consider moving `hw/core/tb/` → `test/` for consistency
   - Or update `test/` to be a symlink

### Priority 3: MEDIUM TERM (Polish)

8. **Add `.gitattributes`** - Ensure consistent line endings
9. **Create CI/CD workflow** - GitHub Actions for automated testing
10. **Add Makefile targets** - `make lint`, `make format`, `make analysis`
11. **Implement submodule workflow** - For shared libraries (if needed)

---

## 📁 FILE TREE (COMPLETE)

```
auriga/
├── .git/
├── .vscode/
│
├── README.md              ← [MOVE HERE from doc/]
├── Makefile               ← [CREATE]
├── .gitignore             ← [CREATE]
│
├── build/
│   ├── Makefile
│   ├── fileslist.f
│   ├── modelsim.ini
│   ├── build/
│   ├── work/
│   └── workspace/
│
├── doc/
│   ├── README.md
│   ├── QUICKSTART.md
│   ├── DESIGN_GUIDE_RV32IMC.md
│   ├── IMPLEMENTATION_SUMMARY.md
│   ├── AURIGA_PROJECT_EXPLORATION.md
│   ├── AURIGA_QUICK_REFERENCE.md
│   ├── DELIVERABLES.md
│   ├── LICENSE
│   ├── config.json
│   └── core/
│       ├── RV32IMCSR_SPEC.md
│       └── alu_top.png
│
├── emulator/
│   ├── Makefile
│   ├── Vauriga
│   ├── harness.sv
│   ├── harness.sv-
│   ├── bench_workload.mem
│   ├── trace.fst
│   ├── build/
│   ├── obj_dir/
│   ├── include/
│   └── src/
│
├── hw/
│   ├── auriga/
│   │   └── auriga.sv
│   │
│   ├── core/
│   │   ├── rtl/
│   │   │   ├── alu_pkg.sv
│   │   │   ├── alu.sv
│   │   │   ├── mul_div_unit.sv
│   │   │   ├── core_pkg.sv
│   │   │   ├── core_decoder_rv32m.sv
│   │   │   ├── core_decoder_legacy.sv
│   │   │   ├── core_execution.sv
│   │   │   ├── core_fetch.sv
│   │   │   ├── core_if.sv
│   │   │   ├── core_mem.sv
│   │   │   ├── core_regfile.sv
│   │   │   ├── core.sv
│   │   │   ├── core_writeback.sv
│   │   │   ├── forwarding_unit.sv
│   │   │   ├── hazard_detection_unit.sv
│   │   │   ├── csr_unit.sv
│   │   │   ├── cache.sv
│   │   │   ├── pipelinemanager.sv
│   │   │   └── BranchPredictionUnit.sv
│   │   ├── tb/
│   │   │   ├── core_tb.sv
│   │   │   ├── core_perf_tb.sv
│   │   │   └── rv32imc_tb.sv
│   │   └── doc/
│   │
│   ├── common/
│   │   └── src/
│   │
│   ├── controller/
│   │   ├── rtl/
│   │   └── tb/
│   │
│   ├── dma/
│   │   ├── rtl/
│   │   └── tb/
│   │
│   ├── interconnects/
│   │   ├── ahb/
│   │   └── apb/
│   │
│   ├── memory/
│   │   ├── ram/
│   │   ├── rom/
│   │   └── tcm/
│   │
│   ├── peripherals/
│   │   ├── JTAG/
│   │   ├── gpio/
│   │   │   ├── doc/
│   │   │   └── rtl/
│   │   ├── i2c/
│   │   │   ├── doc/
│   │   │   ├── gui/
│   │   │   ├── rtl/
│   │   │   └── tb/
│   │   ├── spi/
│   │   │   ├── doc/
│   │   │   ├── gui/
│   │   │   ├── rtl/
│   │   │   └── tb/
│   │   ├── timer/
│   │   ├── uart/
│   │   │   ├── doc/
│   │   │   ├── rtl/
│   │   │   └── tb/
│   │   └── [others...]
│   │
│   └── system/
│       ├── boot/
│       ├── irq_controller/
│       └── rtc/
│
├── sw/
│   └── simple/
│       ├── Makefile
│       ├── LINKER_SCRIPT_GUIDE.md
│       ├── QUICK_REFERENCE.md
│       ├── benchmark.S
│       ├── benchmark_runner.sh
│       ├── core_benchmark.{c,elf,bin,mem}
│       ├── core_perf_params.{c,elf,bin,mem}
│       ├── drystone.{c,elf,bin,hex,mem}
│       ├── hello_world*.{c,elf,bin,mem}
│       ├── hex_to_mem.py
│       ├── link.ld
│       └── verilator_rv_tb_main.cpp
│
├── implementation/
│   ├── asic/
│   ├── fpga/xilinx/
│   └── legacy_genus/
│   ├── fileslist.f
│   ├── 2_fixsdc.pl
│   └── elab_map.gen
│
├── debugger/  [EMPTY - placeholder]
├── test/      [EMPTY - testbenches in hw/core/tb/ instead]
├── obj_dir/   [Verilator output]
└── [other generated files]
```

---

## 📝 SUMMARY TABLE

| Aspect | Current State | Recommended Action | Priority |
|--------|---------------|-------------------|----------|
| Documentation | ✅ Excellent | Keep as-is | - |
| HDL Organization | ✅ Good | Consider consolidation | Low |
| Software Build | ✅ Good | Move artifacts to build/ | Medium |
| Root Makefile | ❌ Missing | Create unified entry point | HIGH |
| .gitignore | ❌ Missing | Create immediately | HIGH |
| README Location | ⚠️ In doc/ | Move to root | HIGH |
| Empty Directories | ⚠️ 8 Present | Document as TODO or remove | HIGH |
| Build System | ⚠️ Fragmented | Document & link Makefiles | MEDIUM |
| Naming Consistency | ⚠️ Inconsistent | Standardize for new code | Low |
| Synthesis Workflow | ⚠️ Unclear | Add BUILD.md documentation | MEDIUM |

---

## 🎯 FINAL ASSESSMENT

**Project Maturity Score: 3.5/5**

- **Architecture**: 5/5 ✅ (Excellent design)
- **Documentation**: 5/5 ✅ (Comprehensive)
- **Code Quality**: 4/5 ✅ (Good HDL practices)
- **Organization**: 3/5 ⚠️ (Needs cleanup)
- **Build System**: 2/5 ⚠️ (Fragmented)

**Recommendation**: **Project is production-ready for simulation**, but organizational improvements (root Makefile, .gitignore, README placement) would significantly improve usability and maintainability.

---

*Analysis completed: March 27, 2026*
