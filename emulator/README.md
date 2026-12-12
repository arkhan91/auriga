# Emulator - Auriga RV32IM (Verilator)

Verilator-based C++ emulator for the Auriga RISC-V core with waveform tracing.

## Overview

This directory contains a high-performance C++ emulator built with Verilator that:
- ✅ Simulates the complete Auriga RV32IM core
- ✅ Supports FST and VCD waveform output
- ✅ Achieves 100K+ instructions per second
- ✅ Provides detailed signal visibility
- ✅ Integrates with GTKWave for waveform viewing

## Quick Start

```bash
# Build emulator
make compile    # Compile with Verilator
make build      # Build C++ executable

# Or one command
make all        # Full compile + build

# Run simulation
make run

# View waveforms
gtkwave trace.fst   # FST when LZ4 headers are installed
gtkwave trace.vcd   # VCD fallback otherwise
```

## Structure

```
emulator/
├── Makefile              # Build configuration
├── README.md             # This file
├── harness.sv            # SystemVerilog testbench
│
├── src/                  # C++ source
│   ├── auriga.cpp        # Main emulator loop
│   └── trace_utils.cpp   # Trace utilities
│
├── include/              # C++ headers
│   └── *.h
│
├── waves/                # Waveform files
│   └── *.gtkw           # GTKWave save files
│
└── build/                # Build artifacts
    ├── obj_dir/         # Verilator output
    ├── Vauriga          # Executable
    ├── trace.fst        # FST trace file, when LZ4 headers are available
    ├── trace.vcd        # VCD trace fallback
    └── .gitkeep
```

## Build Targets

### Compilation Stages

```bash
make compile     # Run Verilator (generates C++ from Verilog)
                 # Output: obj_dir/Vauriga_harness.mk

make build       # Compile C++ into executable
                 # Output: Vauriga (executable)

make all         # compile + build

make clean       # Remove obj_dir and Vauriga
```

### Execution

```bash
make run         # Execute simulator
                 # Shows PC trace
                 # Generates trace.fst or trace.vcd

make test        # Same as: make all then make run
```

### Cleanup

```bash
make clean       # Remove generated files
                 # Keeps source code intact
```

## Configuration

### Verilator Options

Edit `Makefile` to customize:

```makefile
# Threading
THREADS = 1              # Parallel threads (increase for speed)

# Optimization
OPTLVL = -O3             # Compiler optimization
OPTASS =                 # Assertions

# Tracing
# Default FST when lz4.h exists, otherwise VCD; override with make TRACE_TYPE=...
```

### Common Customizations

**Enable parallel compilation (faster builds):**
```makefile
THREADS = 8              # Use 8 threads
```

**Use VCD instead of FST (for older tools):**
```makefile
make clean && make all TRACE_TYPE=VCD
```

FST tracing needs the LZ4 development headers. On Debian/Ubuntu/WSL, install
them with `sudo apt install liblz4-dev`. Without `lz4.h`, the default build
prints a warning and uses VCD; an explicit `TRACE_TYPE=FST` request fails with
an install hint.

**Add assertions (for debugging):**
```makefile
OPTASS = --assert        # Enable SystemVerilog assertions
```

## Memory Files

### Loading Program Code

The emulator loads memory from `.mem` files via `harness.sv`:

```systemverilog
// In harness.sv - currently loads:
$readmemh("../sw/simple/hello_world_ld.mem", instruction_memory);
```

### Changing the Program

1. Build your program: `cd ../sw/simple && make mem_ld`
2. Edit `harness.sv` line ~137 to change the .mem file path
3. Rebuild emulator: `make all`
4. Run: `make run`

### Creating Custom .mem Files

```bash
# From sw/simple directory
python3 ../scripts/hex_to_mem.py my_program.bin my_program.mem

# Then update harness.sv to load it
```

## Waveform Analysis

### View the Generated Trace

```bash
# After running simulation
make run

# Open the generated format
gtkwave trace.fst  # or trace.vcd when the Makefile selected VCD

# Or with saved layout
gtkwave trace.fst -a waves/auriga.gtkw  # or trace.vcd for VCD
```

### Decode Instruction and Data Vectors

[`../scripts/vcd_translate.py`](../scripts/vcd_translate.py) translates GTKWave
vector values without changing the waveform database. From WSL, make the script
executable once:

```bash
chmod +x ../scripts/vcd_translate.py
```

In GTKWave, add and highlight a 32-bit instruction signal such as
`TOP.auriga_harness.u_core.instruction`. Set **Edit -> Data Format ->
Hexadecimal**, then select **Edit -> Data Format -> Translate Filter Process ->
Enable and Select**. Choose **Add Proc Filter to List**, select
`scripts/vcd_translate.py` in the repository, select it in the list, and click
**OK**. The filter expects hexadecimal input; keep the trace in hexadecimal
format. It works with both VCD and FST waveforms opened by GTKWave.

The filter understands the implemented RV32I, M, Zicsr, system and Xauriga
encodings and prints ABI register names. Add `--numeric-registers` to display
`x0` through `x31` when running the script directly. The encoding definitions are in
[`../hw/core/doc/isa_reference.md`](../hw/core/doc/isa_reference.md).
The decoder identifies instruction encodings, not whether an instruction is
enabled in the simulated core profile or whether a CSR access traps. Check the
corresponding valid signal when interpreting pipeline bubbles.

The script also formats other signals in offline mode:

```bash
python3 ../scripts/vcd_translate.py --vcd trace.vcd \
  --signal instruction_pc --mode hex
python3 ../scripts/vcd_translate.py --vcd trace.vcd \
  --signal TOP.auriga_harness.u_core.core_ctrl_dec.addr.rs1_addr --mode register
```

It can also inspect a VCD directly and print timestamp, raw value and decoded
value:

```bash
python3 ../scripts/vcd_translate.py --vcd trace.vcd --list-signals
python3 ../scripts/vcd_translate.py --vcd trace.vcd \
  --signal TOP.auriga_harness.u_core.instruction --mode instruction
python3 ../scripts/vcd_translate.py --help
```

Offline modes include `hex`, `signed`, `unsigned`, `ascii` (little-endian
bytes), and `register`. An unambiguous signal suffix is accepted instead of
the full hierarchy. Timestamps are in the VCD's declared timescale.

### FST vs VCD

| Format | Speed | Size | Compatibility |
|--------|-------|------|----------------|
| FST | Very Fast | Small | Modern (GTKWave 3.3+) |
| VCD | Slower | Large | Universal |

FST is recommended for large traces.

## Simulation Output

### Console Output (trace.log equivalent)

The simulator prints PC trace:
```
Time    Clock   Reset   PC      Inst    ALU Result
0       0       1       00000000 00000000 00000000
0       0       1       00000004 00000000 00000000
0       1       1       00000008 04800713 00000000
...
```

Shows:
- **Time** - Simulation time step
- **Clock** - Clock signal (0 or 1)
- **Reset** - Active high reset
- **PC** - Program counter
- **Inst** - Current instruction
- **ALU Result** - ALU output

## Debugging Techniques

### 1. Inspect PC Sequence

```bash
make run 2>&1 | head -100   # Show first 100 cycles
make run 2>&1 | tail -20    # Show last 20 cycles
make run 2>&1 | grep PC     # Find PC changes
```

### 2. Generate Detailed Trace

Enable more signals in `harness.sv`:
- Register file reads/writes
- Memory access details
- CSR operations
- Pipeline stage signals

### 3. Add Print Statements

In `auriga.cpp`:
```cpp
// Add custom debugging
if (top->PC == target_pc) {
    printf("Reached target: 0x%x\n", target_pc);
}
```

Rebuild: `make clean && make all && make run`

## Performance Tuning

### Speed Optimization

**Faster compilation (parallel):**
```bash
make clean
THREADS=16 make all
```

**Disable tracing (fastest):**
Edit Makefile, remove `TRACE_OPTS` flags

**Use aggressive optimization:**
```makefile
OPTLVL = -O3 -march=native
```

### Typical Performance

- **Small programs** (< 1MB code): 100K+ instructions/sec
- **Large programs** (> 10MB code): 10K+ instructions/sec
- **With tracing enabled**: 10-100x slower for waveform generation

## Common Issues

| Issue | Cause | Solution |
|-------|-------|----------|
| `Terator not found` | Not installed | `apt-get install verilator` |
| `Build fails` | Missing dependencies | `make check-tools` |
| `Slow simulation` | Threading disabled | Set `THREADS=N` |
| `Trace file huge` | Too many signals | Enable FST, reduce tracing |
| `gtkwave not found` | Not installed | `apt-get install gtkwave` |

## Customizing the Emulator

### Add a Signal to Trace

1. Edit `harness.sv`:
   ```systemverilog
   output logic [31:0] my_signal;
   assign my_signal = u_core.internal_signal;
   ```

2. Rebuild:
   ```bash
   make clean && make compile && make build
   ```

3. View in GTKWave (auto-detected)

### Change Memory Size

1. Edit `harness.sv`:
   ```systemverilog
   logic [31:0] instruction_memory [0:8191];  // 8K words
   logic [31:0] data_memory [0:8191];         // 8K words
   ```

2. Update linker script: `sw/common/link.ld`
3. Rebuild

### Customize Testbench

Edit `auriga.cpp` to:
- Load multiple test programs
- Inject stimulus
- Check results per cycle
- Analyze performance metrics

## Advanced Features

### Coverage Analysis

```bash
# Enable coverage during build
COVERAGE=1 make clean && make all && make run

# View coverage report in GTKWave
```

### Multi-Program Testing

Modify `harness.sv` load_instructions() task:
```systemverilog
case (test_number)
    0: $readmemh("test1.mem", instruction_memory);
    1: $readmemh("test2.mem", instruction_memory);
    ...
endcase
```

### Batch Simulation

Script for running multiple tests:
```bash
#!/bin/bash
for test in tests/*.mem; do
    cp "$test" test.mem
    make run > "result_$(basename $test).log"
done
```

## Integration with CI/CD

### GitHub Actions Example

```yaml
name: Emulator Tests
on: [push]
jobs:
  test:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v2
      - run: sudo apt-get install verilator
      - run: cd emulator && make clean && make all && make run
```

## See Also

- [README.md](../README.md) - Main project README
- [../doc/BUILD.md](../doc/BUILD.md) - Build documentation
- [../sw/README.md](../sw/README.md) - Software documentation
- [../doc/BUILD.md](../doc/BUILD.md) - Repository build guide
- [Verilator Docs](https://verilator.org/) - Official documentation
