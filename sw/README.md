# Software - Auriga RV32IM

This directory contains C programs, benchmarks, and tests for the Auriga core.

## Organization

```
sw/
├── common/              # Shared utilities
│   ├── link.ld         # Linker script for proper memory layout
│   └── crt0.s          # C runtime startup (if needed)
│
├── include/            # Generated headers
│   └── auriga_soc_regs.h  # Device base addresses, register offsets and interrupt
│                          # numbers, generated from hw/auriga/data/auriga_soc.json
│
├── simple/             # Hello World examples and SoC firmware tests
│   ├── hello_world.c   # Simple approach (no linker script)
│   ├── hello_world_ld.c# Professional approach (with linker.ld)
│   ├── auriga_soc_smoke.c  # One operation on every device (make soc_smoke.mem)
│   ├── auriga_soc_irq.c    # Interrupt handlers and the interrupt controller (make soc_irq.mem)
│   └── Makefile
│
├── benchmarks/         # Performance benchmarks
│   ├── core_benchmark.c       # Basic operations (1K iterations)
│   ├── core_perf_params.c     # Extended perf test (200K)
│   ├── drystone_nostd.c       # Dhrystone benchmark
│   └── README.md
│
├── tests/              # Functional tests
│   ├── test_*.c
│   └── README.md
│
└── build/              # Build artifacts (generated)
    └── *.mem files
```

## Quick Build

```bash
# Build all C programs
cd sw/
make all

# Build specific program
cd sw/simple/
make hello_ld

# Generate memory files for emulator
make mem_ld
```

## Available Targets

### From `sw/` directory
```bash
make all              # Build all software
make software         # Same as above
make clean            # Clean build artifacts
```

### From `sw/simple/` directory
```bash
make all              # Build hello_world variants
make hello_simple     # Simple version (no linker script)
make hello_ld         # Linker script version (RECOMMENDED)
make mem_simple       # Generate .mem (simple)
make mem_ld           # Generate .mem (linker script)
make analyze_ld       # Show ELF structure
make compare          # Compare approaches
make clean            # Clean artifacts
```

## Programs

### Hello World (`sw/simple/`)
Two implementations showing software development approaches:

| File | Approach | Status |
|------|----------|--------|
| `hello_world.c` | Simple (minimal) | ⚠️ Limited |
| `hello_world_ld.c` | Professional (linker script) | ✅ Recommended |

**See:** [sw/simple/LINKER_SCRIPT_GUIDE.md](simple/LINKER_SCRIPT_GUIDE.md)

### Benchmarks (`sw/benchmarks/`)
Performance testing programs:

| Program | Purpose | Size | Notes |
|---------|---------|------|-------|
| `core_benchmark.c` | Basic ops | 1K iters | Quick test |
| `core_perf_params.c` | Extended test | 200K iters | More thorough |
| `drystone_nostd.c` | Industry standard | 500K loops | Heavy load |

### Tests (`sw/tests/`)
Functional verification programs (under development):
- Instruction coverage
- Corner cases
- Data hazards
- Branch prediction
- M-extension operations

## Compilation Pipeline

```
C Source → Compiler → ELF → Binary → .mem
  ↓          ↓         ↓       ↓       ↓
hello.c   gcc        .elf   .bin   .mem (for emulator)
```

### Commands

```bash
# Step 1: Compile to ELF
riscv64-unknown-elf-gcc -march=rv32im_zicsr -mabi=ilp32 \
    -ffreestanding -nostdlib -Tlink.ld \
    -o hello_world_ld.elf hello_world_ld.c

# Step 2: Convert to binary
riscv64-unknown-elf-objcopy -O binary \
    hello_world_ld.elf hello_world_ld.bin

# Step 3: Convert to .mem (hex, little-endian)
python3 ../../scripts/hex_to_mem.py hello_world_ld.bin hello_world_ld.mem

# Step 4: Update emulator harness and run
# Edit: emulator/harness.sv
# Change: $readmemh("../sw/simple/hello_world_ld.mem", ...)
make emulator-run
```

## Compilation Flags

### Default Flags
```bash
-march=rv32im_zicsr  # RV32I + Multiply/Divide + CSR instructions (no compressed)
-mabi=ilp32          # 32-bit ABI
-O2                  # Optimization level
-ffreestanding       # Standalone (no OS headers)
-nostdlib            # No C standard library
```

### Optional Flags for Debugging
```bash
-g                   # Debug symbols
-S                   # Assembly output
-E                   # Preprocessor output only
--verbose            # Verbose compilation
```

## Memory Layout

Configured by `sw/common/link.ld`:

```
IMEM (4 KB at 0x00000000):    DMEM (4 KB at 0x00001000):
  .text                         .data
  .rodata                       .bss
  (code & constants)            (initialized & zero data)
  ← CPU starts here! →          Stack ↓
```

## Using with Emulator

### 1. Build program
```bash
cd sw/simple
make hello_ld
make mem_ld
```

### 2. Update emulator
```bash
# Edit emulator/harness.sv:
$readmemh("../sw/simple/hello_world_ld.mem", instruction_memory);
```

### 3. Rebuild and run
```bash
cd ../emulator
make clean && make all
make run
```

## Testing & Debugging

### Analyze ELF structure
```bash
make analyze_ld

# Output shows memory layout:
# Idx Name    Size   VMA        LMA
#  0 .text    0x96   0x00000000 0x00000000  ← Code at reset vector
#  1 .rodata  0xd    0x00000098 0x00000098
#  2 .sbss    0x1    0x00001000 0x000000a5
```

### View disassembly
```bash
riscv64-unknown-elf-objdump -d hello_world_ld.elf | head -50
```

### Check section sizes
```bash
riscv64-unknown-elf-objdump -d hello_world_ld.elf
```

## Tools Required

- **RISC-V GCC Toolchain** - `riscv64-unknown-elf-gcc`
- **Python 3** - For `hex_to_mem.py` conversion
- **Binutils** - For `objcopy`, `objdump`

## Extending Software

### Add a new program

1. Create source file: `sw/programs/my_test.c`
2. Create Makefile in same directory
3. Reference `sw/simple/Makefile` as template
4. Build: `make my_test`
5. Generate .mem: `make my_test.mem`
6. Update emulator harness to load new .mem
7. Test: `make emulator-run`

### Add a benchmark

1. Create `sw/benchmarks/benchmark_name.c`
2. Ensure it uses only `-ffreestanding -nostdlib` features
3. Add to `sw/benchmarks/Makefile`
4. Build and test

## Performance Tips

- Use `-O2` for best performance
- Use `-O3` for maximum optimization
- Avoid `-g` when optimizing
- Use `inline` for small functions
- Avoid dynamic allocation (no malloc)
- Use local variables instead of globals

## Common Errors & Solutions

| Error | Cause | Solution |
|-------|-------|----------|
| `riscv64-unknown-elf-gcc: not found` | Toolchain not installed | Install RISC-V GCC |
| `undefined reference to 'main'` | main() not defined | Add main() to source |
| `.mem` file not generated | Conversion failed | Check Python script |
| `Program doesn't run` | Wrong .mem loaded | Verify harness.sv path |

## See Also
- [README.md](../README.md) - Main project README
- [doc/BUILD.md](../doc/BUILD.md) - Build documentation
- [simple/LINKER_SCRIPT_GUIDE.md](simple/LINKER_SCRIPT_GUIDE.md) - Linker script explanation
- [../doc/BUILD.md](../doc/BUILD.md) - Repository build guide
