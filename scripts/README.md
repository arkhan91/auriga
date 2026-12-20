# Auriga Build & Utility Scripts

This directory contains build automation and utility scripts for the Auriga project.

## Build Scripts

### `build.sh`
Automated build script with options for selective building.

**Usage:**
```bash
./build.sh -a              # Build everything
./build.sh -e              # Build emulator only
./build.sh -s              # Build software only
./build.sh -a -c           # Clean and rebuild everything
./build.sh -j 8            # Build with 8 parallel jobs
```

**Options:**
- `-a, --all` - Build everything (emulator + software)
- `-e, --emulator` - Build Verilator emulator only
- `-s, --software` - Build software only
- `-c, --clean` - Clean before building
- `-v, --verbose` - Enable verbose output
- `-j N` - Number of parallel jobs
- `-h, --help` - Show help

### `clean.sh`
Deep clean script for removing build artifacts.

**Usage:**
```bash
./clean.sh -a              # Full clean
./clean.sh -e              # Clean emulator only
./clean.sh -s              # Clean software only
./clean.sh -d              # Distribution clean (aggressive)
```

## Utility Scripts

### `hex_to_mem.py`
Convert binary files to `.mem` format for simulation.

**Location:** `scripts/hex_to_mem.py`

**Usage:**
```bash
python3 scripts/hex_to_mem.py input.bin output.mem
```

**Features:**
- Converts raw binary to hex format
- 32-bit little-endian words
- Pads to 4KB (4096 words)
- Used by software build system

### `generate_mem.sh`
Generate memory files from compiled binaries.

```bash
./generate_mem.sh hello_world_ld.elf
```

## Comparison with Make

| Method | When to Use |
|--------|------------|
| `make all` | Standard build (recommended) |
| `./build.sh -a` | Build with custom parallelism |
| `make clean` | Standard clean |
| `./clean.sh -d` | Aggressive clean (distribution prep) |

## Advanced Usage

### Building with custom job count
```bash
./build.sh -a -j 16        # Use 16 jobs
```

### Verbose build for debugging
```bash
./build.sh -a -v           # Full output
```

### Clean and rebuild specific component
```bash
./clean.sh -e && ./build.sh -e
```

## Extending Scripts

Scripts use standard shell conventions and can be easily extended for:
- Custom build configurations
- Performance profiling
- Automated testing
- Continuous integration (CI)
- Remote deployment

Edit `build.sh` to add new build targets or options.

## Verification runners

Runners that drive module verification live here, not inside the module they test. Each
works on paths relative to the repository root, so it can be called from any directory
(the module Makefiles call them).

| Script | Purpose | Called by |
|---|---|---|
| `run_core_isa_tests.py` | Builds and runs riscv-tests and the Auriga directed tests on the core or the SoC, with wait-state profiles, parameter variants (`--core-param`) and a non-zero boot address (`--boot-addr`) | `make -C hw/core/verify isa` / `isa-soc` / `isa-tcm` (`--dut soc-tcm`: the test runs from the core-local ITCM) |
| `run_core_act.py` | Runs ACT4 ELF images in the core UVM testbench | `hw/core/verify/compliance/Makefile` |
| `run_core_uvm_test.sh` | Runs one core UVM test and keeps its log and coverage file | `hw/core/verify/uvm/Makefile` |
| `run_dma_uvm_test.sh` | Runs one DMA UVM test, keeps its log and coverage file, and fails unless the log reports `DMA_TEST_PASSED` | `hw/dma/verify/uvm/Makefile` |
| `run_spi_uvm_test.sh` | Runs one SPI UVM test | `hw/peripherals/spi/verify/dv/Makefile` |
| `hex_to_mem.py` | Converts a raw binary to a `.mem` image | `sw/simple/Makefile` |

Documentation and SoC-wide generators are in [`../tools/`](../tools/README.md).

## See Also
- `../Makefile` - Top-level build system
- `../doc/BUILD.md` - Detailed build documentation
- `../doc/STRUCTURE.md` - Project organization
