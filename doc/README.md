# Auriga RISC-V Core

Auriga is a 5-stage pipelined RISC-V processor core implementing the **RV32IMCS** ISA:
- **RV32I**: Base Integer ISA
- **RV32M**: Integer Multiply/Divide extension
- **RV32C**: Compressed Instructions (planned)
- **RV32S**: Supervisor mode extension

## Features

- **5-stage pipeline**: Fetch → Decode → Execute → Memory → Writeback
- **Privilege levels**: Machine (M) and Supervisor (S) modes
- **CSR support**: Full Control and Status Register implementation
- **Trap handling**: Exception and interrupt support
- **Data forwarding**: 3-level hazard resolution
- **Branch prediction**: Simple predictor unit
- **Memory hierarchy**: Configurable caches

## Architecture Overview

### Pipeline Stages
1. **Fetch**: Instruction retrieval with branch prediction
2. **Decode**: Instruction decoding and register file access
3. **Execute**: ALU operations, CSR access, branch resolution
4. **Memory**: Load/store operations with data alignment
5. **Writeback**: Result writeback to register file

### Supported Instructions
- All RV32I base instructions
- RV32M multiply/divide operations (MUL, MULH, MULHSU, MULHU, DIV, DIVU, REM, REMU)
- System instructions (ECALL, EBREAK, MRET, SRET)
- CSR operations (CSRRW, CSRRS, CSRRC, CSRRWI, CSRRSI, CSRRCI)

### CSRs Implemented
**Machine-mode CSRs:**
- mstatus, misa, mie, mtvec, mscratch, mepc, mcause, mtval, mip, mcycle, minstret, mhartid

**Supervisor-mode CSRs:**
- sstatus, sie, stvec, sscratch, sepc, scause, stval, sip, satp

## Emulator build & run (Verilator)

1. Open terminal in `hardware/auriga/emulator`
2. `make clean`
3. `make`  # this runs `build` + `run` by default
4. `make run`  # to run existing executable without recompiling
5. `make test` # alias for compile+run (same as `make`)

### Common targets

- `make compile`   - run Verilator compile only
- `make build`     - compile C++ into `Vauriga`
- `make run`       - execute the simulator
- `make clean`     - remove `obj_dir`, `Vauriga`, traces
- `make help`      - print this help text

### Notes

- Trace file output: `trace.fst` (default in Makefile with FST mode)
- To disable FST and use VCD, set `TRACE_TYPE = VCD` in Makefile
- Benchmark includes CSR access, privilege mode testing, and M-extension operations

### Quick validation

```
cd hardware/auriga/emulator
make clean && make
# expected output ends with:
#  Executing model..................
#  Starting simulation...
#  Done.
#
#  Test complete.
```

## Benchmark

The emulator includes a built-in benchmark that tests:
- Basic arithmetic operations
- CSR read/write operations
- M-mode and S-mode CSR access
- Multiply/divide operations
- System calls and trap handling

The benchmark runs automatically when executing `make test`.
### New benchmark manager

A dedicated benchmark folder and runner script has been added to support structured workload publishing and performance parameter tracking:
- `sw/simple/benchmark_runner.sh`: compiles all benchmark kernels (`drystone.c`, `core_benchmark.c`, `core_perf_params.c`) into ELF/bin/mem artifacts
- `sw/simple/core_perf_params.c`: extended core stress test (arithmetic, branching, memory, result reporting via global variables)
- Update to `emulator/harness.sv`: loads `bench_workload.mem` produced by runner script by default (fallback to DRYSTONE for compatibility)

Usage:
```bash
cd hardware/auriga/sw/simple
./benchmark_runner.sh
cd ../../emulator
make clean && make
./Vauriga
```
