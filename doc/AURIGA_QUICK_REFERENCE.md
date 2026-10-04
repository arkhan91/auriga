# Auriga RV32IMCS - Quick Reference Card

## Program Compilation Chain

```
C Code
  ↓
riscv64-unknown-elf-gcc -march=rv32imc -mabi=ilp32 -ffreestanding -nostdlib -O2
  ↓
ELF Executable
  ↓
riscv64-unknown-elf-objcopy -O binary
  ↓
Binary Image
  ↓
[Python: 4-byte words → little-endian hex, one per line]
  ↓
.mem File (Simulation Format)
  ↓
$readmemh() in Verilator
  ↓
Instruction Memory (0x0000_0000)
```

## Directory Map

| What | Where | Purpose |
|------|-------|---------|
| RTL Code | `hw/core/rtl/` | SystemVerilog processors modules |
| Testbenches | `hw/core/tb/` | `core_tb.sv` (core/memory/branch checks), `core_perf_tb.sv` (workload metrics) |
| Benchmarks | `sw/simple/` | C programs: core_benchmark.c, drystone_nostd.c, etc. |
| Verilator Sim | `emulator/` | Primary simulator; Makefile runs compile/build/run |
| ModelSim Sim | `build/` | Alternative simulator setup |
| Docs | root/ | README.md, QUICKSTART.md, DESIGN_GUIDE_RV32IMC.md |

## Memory Layout

```
Instruction Memory (external)   Data Memory (external)
0x00000000 ← Reset entry        Byte-addressed load/store ports
Instructions selected by PC     Capacity depends on attached memory
                                Reads return aligned 32-bit words
```

## Quick Build & Run

**Build a benchmark:**
```bash
cd hardware/auriga/sw/simple
./benchmark_runner.sh --all                  # Build all
./benchmark_runner.sh --run core_benchmark   # Build & set default
```

**Run simulator:**
```bash
cd hardware/auriga/emulator
make clean && make   # Clean, compile, build, run
make run             # Run only (skip compile if unchanged)
gtkwave trace.fst    # FST when LZ4 development headers are available
gtkwave trace.vcd    # Automatic fallback otherwise
```

## Software Examples

| Program | Purpose | Size | Runtime |
|---------|---------|------|---------|
| core_benchmark.c | Basic ops (ADD/SUB/MUL/DIV/XOR/AND/OR) | 1K iter | ~5-10K cycles |
| core_perf_params.c | Advanced (branching, memory) | 200K+ iter | ~500K-1M cycles |
| drystone_nostd.c | Standard benchmark (Dhrystone) | 500K loop | ~5M-10M cycles |
| benchmark.S | Assembly-level test | - | - |

## Entry Point & Startup

```c
// Reset vector: 0x00000000
// PC jumps to _start (compiler-generated if not defined)

void _start(void) {
    main();
    while(1) asm volatile("wfi");  // Wait for interrupt
}

int main(void) {
    // Your code here
    benchmark_operations();
    
    // Must not return
    while(1) { }
    return 0;  // Unreachable
}
```

## Compilation Flags Breakdown

```bash
riscv64-unknown-elf-gcc \
  -march=rv32imc           # RV32I (base) + M (mul/div) + C (compressed)
  -mabi=ilp32              # 32-bit integers, longs, pointers
  -ffreestanding           # No OS-provided includes
  -nostdlib                # No standard library
  -O2                      # Balanced optimization
  core_benchmark.c -o out.elf
```

## Core Memory Interface

The core has separate instruction and data request/grant ports. Both addresses
are byte addresses. The instruction memory returns the instruction associated
with an accepted fetch using `inst_valid_i`. The data memory returns an aligned
32-bit word; the core uses the address's low bits to select and extend the
requested byte or halfword.

For writes, `data_mem_wstrb_o[3:0]` selects byte lanes and `data_mem_wdata_o`
contains the lane-positioned data. A memory model should commit a request only
when `data_mem_req_o`, `data_mem_valid_o`, and `data_mem_grnt_i` are all high;
`data_mem_ren_o` and `data_mem_wen_o` distinguish reads and writes.

## ISA Summary

| Extension | Purpose | Instruction Count |
|-----------|---------|------------------|
| RV32I | Base integer | 37 instructions |
| RV32M | Multiply/divide | 8 instructions (MUL, MULH, MULHSU, MULHU, DIV, DIVU, REM, REMU) |
| RV32C | Compressed (16-bit) | 50+ compressed forms |
| RV32S/U | Supervisor/user mode | CSRs, traps, privilege levels |

## Trace File Viewing

```bash
cd hardware/auriga/emulator

# Trace generated automatically after `make`
gtkwave trace.fst        # FST format (requires LZ4 development headers)
# OR
gtkwave trace.vcd        # VCD format (automatic fallback or TRACE_TYPE=VCD)

# In GTKWave:
# - View signals: pc, inst_addr_o, inst_data_i, registers
# - Set breakpoints on waveform
# - Zoom into specific regions
# - Search for signal transitions
```

## Key Signals in Trace

| Signal | Width | Purpose |
|--------|-------|---------|
| `clk_i` | 1 | Clock |
| `arst_ni` | 1 | Async reset (active-low) |
| `inst_addr_o` | 32 | Instruction address (PC) |
| `inst_data_i` | 32 | Instruction data from memory |
| `inst_valid_i` | 1 | Instruction valid flag |
| `data_mem_addr_o` | 32 | Data memory address |
| `data_mem_rdata_i` | 32 | Data read from memory |
| `data_mem_wdata_o` | 32 | Data to write |
| `data_mem_wstrb_o` | 4 | Byte-lane enables for stores |
| `data_mem_req_o` | 1 | Data access request |
| `data_mem_grnt_i` | 1 | Data access grant |
| `data_mem_valid_o` | 1 | Data access valid |
| `data_mem_ren_o` | 1 | Read enable |
| `data_mem_wen_o` | 1 | Write enable |

## Simulation Time Estimates

- **Clock period**: 10 ns (default)
- **Initialization**: ~30 cycles
- **core_benchmark**: ~5-10K cycles = ~50-100 µs
- **core_perf_params**: ~500K-1M cycles = ~5-10 ms
- **drystone_nostd**: ~5M-10M cycles = ~50-100 ms

## Common Issues & Solutions

| Issue | Solution |
|-------|----------|
| `.mem` file not found | Run `./benchmark_runner.sh --all` in `sw/simple/` |
| Simulator doesn't compile | Check `riscv-gnu-toolchain` installed, `verilator` in PATH |
| Program doesn't load | Verify `.mem` file in `emulator/` or check `harness.sv` paths |
| Trace file huge (>1GB) | Use FST format (default) or reduce simulation cycles |
| Want to modify memory size | Edit `instruction_memory [0:4095]` in `emulator/harness.sv` |

## Pipeline Stages

```
┌─────────────┬──────────────┬──────────────┬──────────────┬──────────────┐
│   FETCH     │    DECODE    │   EXECUTE    │    MEMORY    │  WRITEBACK   │
├─────────────┼──────────────┼──────────────┼──────────────┼──────────────┤
│ PC control  │ Instr decode │ ALU ops      │ Load/store   │ Reg write    │
│ Instr valid │ Reg read     │ Branching    │ Memory I/F   │ Result mux   │
│ Static      │ Imm calc     │ Forwarding   │ Load/store   │ Bus I/F      │
│ not-taken   │              │              │ alignment    │              │
└─────────────┴──────────────┴──────────────┴──────────────┴──────────────┘
```

## Performance Features

- **Data forwarding**: EX/MEM/WB priority forwarding; throughput benefit depends on workload
- **Hazard detection**: RAW, load-use, structural hazards
- **M-extension**: 2-cycle pipelined multiply/divide with forwarding
- **Branch handling**: Static not-taken fetch; taken branches redirect and flush younger instructions
- **CPI**: Workload-dependent; use `hw/core/tb/core_perf_tb.sv` for a reproducible RTL measurement

## Files You'll Modify Most

1. **Benchmarks**: `sw/simple/*.c` - Your test programs
2. **Simulation settings**: `emulator/Makefile` - Trace type, cycles, etc.
3. **Program memory**: `emulator/harness.sv` - Load different .mem files
4. **RTL (if needed)**: `hw/core/rtl/*.sv` - Processor modifications

---

**Last Updated**: October 2026
**Core regression status**: Focused arithmetic, memory, and branch tests available
**ISA compliance**: Not established by these core tests
**Documentation**: Comprehensive (2000+ lines) ✅
