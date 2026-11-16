# Auriga Project Documentation

This folder contains project-wide documentation for Auriga, including
architecture guides, setup notes, implementation status, and project
references. Module- and subsystem-level specifications live with their
hardware source; for example, the core specification is
[`hw/core/doc/RV32IMCSR_SPEC.md`](../hw/core/doc/RV32IMCSR_SPEC.md).

## Project overview

Auriga is a hardware and software project centered on an in-progress 32-bit
RISC-V core and its SoC integrations, firmware, emulator, and implementation
flows. Core RTL status and verification evidence are described in the
[`hw/core/README.md`](../hw/core/README.md) and its local specification.
Focused core regressions do not establish complete ISA or privileged
architecture compliance.

## Documentation map

| Area | Entry point |
|---|---|
| Project quick start | [QUICKSTART.md](QUICKSTART.md) |
| Architecture and implementation notes | [DESIGN_GUIDE_RV32IMC.md](DESIGN_GUIDE_RV32IMC.md) |
| Project implementation status | [IMPLEMENTATION_SUMMARY.md](IMPLEMENTATION_SUMMARY.md) |
| Core module | [hw/core/README.md](../hw/core/README.md) |
| Core interface and behavior specification | [hw/core/doc/RV32IMCSR_SPEC.md](../hw/core/doc/RV32IMCSR_SPEC.md) |
| SoC and interconnect | [TileLink subsystem](../hw/interconnects/tilelink/README.md) |
| Clock and reset unit | [Auriga clock/reset specification](../hw/system/README.md) |
| ASIC-facing SoC wrapper and pads | [Auriga ASIC wrapper](../hw/auriga/README.md) |
| Emulator | [emulator/README.md](../emulator/README.md) |
| Software and benchmarks | [sw/README.md](../sw/README.md) |
| Build and implementation flows | [Build guide](../docs/BUILD.md), [implementation flows](../implementation/README.md) |

This index covers the project as a whole. Hardware-specific specifications
should be maintained next to their modules or subsystems.

## Core subsystem summary

- **5-stage pipeline**: Fetch → Decode → Execute → Memory → Writeback
- **Privilege/CSR logic**: Partial machine and supervisor CSR/trap implementation
- **Trap handling**: ECALL/EBREAK trap path; external interrupt inputs are tied low
- **Data forwarding**: 3-level hazard resolution
- **Branch handling**: Static not-taken policy; taken branches redirect fetch and flush younger pipeline work
- **Memory interface**: Separate external instruction/data ports; data stores use byte-lane write strobes
- **Memory**: External instruction/data memory interfaces; no cache is integrated

## Core architecture overview

### Pipeline Stages
1. **Fetch**: Instruction retrieval with static not-taken branch handling
2. **Decode**: Instruction decoding and register file access
3. **Execute**: ALU operations, CSR access, branch resolution
4. **Memory**: Load/store operations with data alignment
5. **Writeback**: Result writeback to register file

The data-memory interface uses byte addresses. Read responses provide an
aligned 32-bit word; the core selects and extends bytes/halfwords. Store
requests use `data_mem_wstrb_o[3:0]`. The core does not instantiate a cache or
physical memory; the emulator and testbenches provide memory models.

### ISA Scope
The decoder contains RV32I, M-extension, and system/CSR decode logic. The
focused core regressions do not establish complete instruction-set compliance;
compressed-instruction execution through the current top level is not verified.

### CSR state present in RTL

The CSR unit contains the following state and read paths; this list does not
imply complete privileged-specification behavior or that every register is
fully writable.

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

- Trace output: FST when LZ4 headers are installed; otherwise the Makefile warns and uses VCD
- To choose VCD explicitly: `make clean && make all TRACE_TYPE=VCD`
- To enable FST on Debian/Ubuntu/WSL: install `liblz4-dev`, then run `make clean && make all TRACE_TYPE=FST`
- `make compile_rtl` compiles the RTL and emulator harness; it does not run a core ISA-compliance suite.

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
