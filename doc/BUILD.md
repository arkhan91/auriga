# Build Guide - Auriga RV32IM

Complete build instructions for all components.

## Table of Contents

1. [Prerequisites](#prerequisites)
2. [Quick Build](#quick-build)
3. [Detailed Build](#detailed-build)
4. [Component-Specific Builds](#component-specific-builds)
5. [Build Customization](#build-customization)
6. [Troubleshooting](#troubleshooting)

---

## Prerequisites

### Required Tools

```bash
# Ubuntu/Debian/WSL
sudo apt-get update
sudo apt-get install verilator python3 build-essential \
  gcc-riscv64-unknown-elf binutils-riscv64-unknown-elf

# macOS
brew install verilator python3

# Check installations
verilator --version                    # 4.100+
python3 --version                      # 3.6+
riscv64-unknown-elf-gcc --version      # RISC-V GCC
riscv64-unknown-elf-objcopy --version  # ELF-to-binary conversion
riscv64-unknown-elf-nm --version       # ISA-test symbol lookup
```

### RISC-V Toolchain Installation

Auriga uses the GNU RISC-V bare-metal ELF toolchain. The repository scripts
default to the `riscv64-unknown-elf-` executable prefix. Despite the `64` in
the prefix, this does not mean Auriga requires RV64 GCC or an RV64 ELF target.
The prefix is the common GNU toolchain/distribution triplet for a bare-metal
RISC-V toolchain that provides RV32 multilib support. Auriga is explicitly
32-bit; firmware uses `-march=rv32i`, `rv32im`, `rv32e`, or the relevant Z
extension, and `-mabi=ilp32` or `-mabi=ilp32e`.

Install GCC and the Binutils utilities together. GCC provides
`riscv64-unknown-elf-gcc`; Binutils provides `objcopy`, `nm`, `objdump`, and
the remaining ELF utilities.

Option 1: **Ubuntu/Debian/WSL packages (recommended when available)**
```bash
sudo apt-get update
sudo apt-get install gcc-riscv64-unknown-elf binutils-riscv64-unknown-elf

for tool in gcc objcopy nm objdump; do
  command -v "riscv64-unknown-elf-$tool"
done
```

Option 2: **Pre-built binaries**
```bash
# Download from releases
# https://github.com/riscv-collab/riscv-gnu-toolchain/releases
tar xzf riscv64-unknown-elf-gcc-*.tar.gz
export PATH="$(pwd)/riscv64-unknown-elf-gcc/bin:$PATH"
```

Option 3: **Build from source**
```bash
git clone https://github.com/riscv-collab/riscv-gnu-toolchain
cd riscv-gnu-toolchain
./configure --prefix=/opt/riscv --with-arch=rv32im_zicsr --with-abi=ilp32
make -j $(nproc)
export PATH="/opt/riscv/bin:$PATH"
```

Option 4: **Alternative prefix**
```bash
# Software builds can use another installed triplet:
make -C sw/simple CROSS_COMPILE=riscv32-unknown-elf- check_toolchain
```

Using a different prefix is only supported if it provides the same GCC and
Binutils commands and supports the profile requested by `-march` and `-mabi`.
The ISA runners accept explicit tool paths, for example
`python3 scripts/run_core_isa_tests.py --gcc /path/to/riscv64-unknown-elf-gcc`
and `make -C hw/core/verify isa GCC=/path/...` is not supported: pass tools to
the Python runner through `ISA_ARGS`, as in
`make -C hw/core/verify isa ISA_ARGS="--gcc /path/to/riscv64-unknown-elf-gcc"`.

---

## Quick Build (5 Minutes)

### Full Build

```bash
cd auriga
make all              # Build emulator + software
```

### Just Emulator

```bash
cd auriga/emulator
make all              # Compile + build
make run              # Execute
```

### Just Software

```bash
cd auriga/sw/simple
make all              # Build all programs
make mem_ld           # Generate .mem file
```

---

## Detailed Build

### 1. Build Emulator (Step-by-Step)

#### Step 1.1: Enter Emulator Directory
```bash
cd auriga/emulator
```

#### Step 1.2: Verilator Compilation
```bash
make compile          # Runs: verilator --cc --exe ...
```

**What happens:**
- Verilator reads all `.sv` files
- Generates C++ code in `obj_dir/`
- Creates C++ model of the design

**Output:**
```
Compiling...
[Verilator output...]
✓ Compilation complete
```

#### Step 1.3: C++ Compilation
```bash
make build            # Compiles C++ with g++
```

**What happens:**
- Compiles generated C++ from obj_dir/
- Compiles custom testbench (src/auriga.cpp)
- Links everything into `Vauriga` executable

**Output:**
```
Building...............
[g++ output...]
mv obj_dir/Vauriga .
✓ Verilator model built
```

#### Step 1.4: Run Simulation
```bash
make run              # Executes ./Vauriga
```

**Output:**
```
Executing model..................
Time    Clock   Reset   PC      Inst    ALU Result
0       0       1       00000000 00000000 00000000
...
Done.
```

### 2. Build Software (Step-by-Step)

#### Step 2.1: Enter Software Directory
```bash
cd auriga/sw/simple
```

#### Step 2.2: Compile C to ELF
```bash
make hello_ld         # Runs: riscv64-unknown-elf-gcc ...
```

**What happens:**
- Compiles C source with RISC-V GCC
- Links using the generated linker script (`build/ld/ram.ld`)
- Produces ELF binary

**Output:**
```
[LINKER] Compiling hello_world_ld.c with ram.ld...
[LINKER] Output: hello_world_ld.elf
```

#### Step 2.3: Convert to Binary
```bash
make hello_world_ld.bin
```

**What happens:**
- Extracts raw binary from ELF
- Used for further conversions

#### Step 2.4: Generate Memory File
```bash
make mem_ld           # Runs: python3 scripts/hex_to_mem.py ...
```

**What happens:**
- Converts binary to hex format
- 32-bit little-endian words
- Pads to 4KB

**Output:**
```
[HEX_TO_MEM] Input: hello_world_ld.bin (165 bytes)
[HEX_TO_MEM] Output: hello_world_ld.mem
✓ Complete
```

---

## Component-Specific Builds

### TileLink-UL SoC and peripheral tests

Run the self-checking TileLink memory, cache, fabric, system controller,
interrupt controller, DMA and SoC regressions with:

```bash
make -C hw/memory/verilator_tb test
make -C hw/dma/verilator_tb test
make -C hw/system/verilator_tb test
```

The DMA also has a module-level UVM bench (needs an Accellera UVM source tree):
`make -C hw/dma/verify/uvm test UVM_HOME=/path/to/uvm`, described in
[hw/dma/verify/uvm/README.md](../hw/dma/verify/uvm/README.md).

SoC firmware images come from `sw/simple` (`make soc_smoke.mem soc_irq.mem`) and
need `riscv64-unknown-elf-gcc`. See [SOC_ARCHITECTURE.md](SOC_ARCHITECTURE.md) for
the hierarchy and [TILELINK_SOC_GUIDE.md](TILELINK_SOC_GUIDE.md) for the supported
protocol subset, address-window configuration and adding a device. RTL source
order is kept in the `.f` filelists next to each block.

### Emulator Only

```bash
make emulator         # Top-level target
# or
cd emulator && make all
```

### Software Only

```bash
make software         # Top-level target
# or
cd sw && make all
```

### ModelSim Simulation (if available)

```bash
make sim              # Build ModelSim simulation
cd sim && vsim work.auriga_harness
```

### Specific Program

```bash
cd sw/simple
make hello_simple      # Simple approach (no linker script)
make hello_ld          # Linker script approach (recommended)
```

### Benchmark Programs

```bash
cd sw/benchmarks
# Edit Makefile to select benchmark, then rebuild emulator
```

---

## Build Customization

### Enable Parallel Compilation

```bash
# In emulator/Makefile
THREADS = 16          # Default: 1

# Then rebuild
make clean && make all
```

### Build and Run RISC-V Firmware

From `sw/simple/`, `make mem_ld` cross-compiles the linker-script firmware
with `riscv64-unknown-elf-gcc` and converts the resulting binary to the
Verilator memory image. `make run_ld` builds that image and runs it in the
emulator. Override `CROSS_COMPILE` to use a differently prefixed toolchain.
`make run_smoke` builds a small RV32I C program and reports
`RISCV_SMOKE_PASS` only when the emulated core stores its expected result word.

### Use VCD Instead of FST

```bash
cd emulator
make clean && make all TRACE_TYPE=VCD
```

By default, FST is selected only when `lz4.h` is available; otherwise the
Makefile warns and falls back to VCD. On Debian/Ubuntu/WSL, install
`liblz4-dev` to enable FST. An explicit FST request without the headers reports
the missing prerequisite.

### Enable Assertions

```bash
# In emulator/Makefile
OPTASS = --assert     # Default: (empty)
```

### Optimization Levels

```bash
# In emulator/Makefile
OPTLVL = -O3          # Default: (empty)
```

### Custom RISC-V Flags

```bash
# In sw/simple/Makefile (for all programs)
CFLAGS = -march=rv32im_zicsr -mabi=ilp32 -O2 -ffreestanding -nostdlib

# Add custom flags:
CFLAGS += -g          # Debug symbols
CFLAGS += -DDEBUG     # Preprocessor definition
```

---

## Build Outputs

### Emulator Outputs

```
emulator/
├── Vauriga          # Executable simulator
├── trace.fst        # FST when LZ4 development headers are available
├── trace.vcd        # VCD fallback when headers are unavailable
├── obj_dir/         # Verilator generated files (intermediate)
└── build/           # Optional build artifacts
```

### Software Outputs

```
sw/simple/
├── hello_world.elf              # Simple version
├── hello_world.bin              # Simple binary
├── hello_world.mem              # Simple memory file
├── hello_world_ld.elf           # Linker script version
├── hello_world_ld.bin           # Linker binary
└── hello_world_ld.mem           # Linker memory file
```

### Global Build Directory

```
build/
├── emulator/        # Emulator artifacts
├── software/        # Software artifacts
└── sim/             # Simulation artifacts
```

---

## Typical Build Sequence

### From Scratch

```bash
cd auriga

# 1. Clean everything
make clean

# 2. Build emulator
make emulator

# 3. Build software
make software

# 4. Update harness to load software
# Edit: emulator/harness.sv, line 137
# Change: ../sw/simple/hello_world_ld.mem

# 5. Rebuild emulator with new software
cd emulator && make clean && make all

# 6. Run
make run

# 7. View waveforms
gtkwave trace.fst    # or trace.vcd when the default build fell back to VCD
```

### Quick Rebuild (No Clean)

```bash
cd auriga
make all              # Rebuilds changed files only
make emulator-run
```

### After HDL Changes

```bash
cd emulator
make clean            # Clean generated files
make compile          # Recompile with Verilator
make build            # Build C++ model
make run              # Execute
```

### After Software Changes

```bash
cd sw/simple
make clean
make all
make mem_ld

# Update harness.sv if needed
cd ../../emulator
make clean && make build
make run
```

---

## Troubleshooting

### Problem: Verilator not found

**Solution:**
```bash
sudo apt-get install verilator    # Ubuntu/Debian
brew install verilator             # macOS
verilator --version                # Verify
```

### Problem: RISC-V Compiler not found

**Solution:**
```bash
# Check if installed
which riscv64-unknown-elf-gcc

# If not, install (see Prerequisites section)
# Or add to PATH:
export PATH=$PATH:/path/to/riscv/bin
```

### Problem: Permission denied on scripts

**Solution:**
```bash
chmod +x scripts/*.sh
./scripts/build.sh -a
```

### Problem: Parallel build fails

**Solution:**
```bash
# Use single thread
make clean
make all -j1          # Single job
```

### Problem: Trace file not generated

**Solution:**
```bash
# Check Makefile setting
grep TRACE_TYPE emulator/Makefile

# Verify which trace was generated
ls -lh emulator/trace.fst emulator/trace.vcd

# Check simulation actually ran
emulator/Vauriga 2>&1 | head -20
```

### Problem: .mem file not generated

**Solution:**
```bash
# Check binary exists
ls -lh sw/simple/hello_world_ld.bin

# Check scripts/hex_to_mem.py
python3 scripts/hex_to_mem.py sw/simple/hello_world_ld.bin sw/simple/hello_world_ld.mem

# Verify .mem created
ls -lh sw/simple/hello_world_ld.mem
```

---

## Advanced Build Options

### Build with Coverage

```bash
cd emulator
COVERAGE=1 make clean && make all && make run
# Coverage data in trace.vcd
```

### Build for Release

```bash
make clean
OPTLVL="-O3 -DNDEBUG" THREADS=16 make all
# Optimized, multi-threaded build
```

### Verbose Build (for debugging)

```bash
make all V=1          # Shows all commands
```

### Build with Custom Flags

```bash
cd emulator
make clean
VERILATOR_FLAGS="--trace-structs --coverage" make all
```

---

## CI/CD Integration

### GitHub Actions

```yaml
name: Build and Test
on: [push]
jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v2
      - run: sudo apt-get install -y verilator
      - run: cd auriga && make all && make status
```

### Local Pre-commit Hook

```bash
#!/bin/bash
# .git/hooks/pre-commit

cd auriga
make check-tools
make all > /tmp/build.log 2>&1
if [ $? -ne 0 ]; then
    cat /tmp/build.log
    exit 1
fi
```

---

## Performance Metrics

### Build Times (Typical)

| Component | Time |
|-----------|------|
| Verilator compile | 30-60 sec |
| C++ build | 10-30 sec |
| Full emulator | 1-2 min |
| Software build | 1-5 sec |
| Full project | 2-3 min |

### Simulation Performance

| Aspect | Performance |
|--------|-------------|
| Clock frequency | 100K+ cycles/sec |
| Instructions/sec | 10K-100K |
| Memory trace | 100MB/sec |
| FST generation | 1M signals/sec |

---

## See Also

- [IMPLEMENTATION_INTERFACE.md](IMPLEMENTATION_INTERFACE.md) - what ASIC and FPGA implementation repositories consume
- [auriga-impl](https://github.com/arkhan91/auriga-impl) - ASIC and FPGA implementation flows (separate repository)
- [README.md](../README.md) - Main project README
- [STRUCTURE.md](./STRUCTURE.md) - Project organization
- [emulator/README.md](../emulator/README.md) - Emulator docs
- [sw/README.md](../sw/README.md) - Software docs
