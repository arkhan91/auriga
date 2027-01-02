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
| `run_test.sh` | Runs one UVM test and keeps its log and coverage file; fails on a simulator error, any `UVM_ERROR`/`UVM_FATAL`, or a missing `--pass-marker` | the core, DMA and SPI UVM Makefiles |
| `uvm.mk` | Shared UVM build and coverage rules: incremental build (`--MMD`), `coverage`, `coverage-report` | the same Makefiles |
| `coverage_html.py` | Merges Verilator coverage and writes an HTML report with a test ranking (UVM and Verilator sources excluded) | `uvm.mk` |
| `hex_to_mem.py` | Converts a raw binary to a `.mem` image | `sw/simple/Makefile` |

## Checks and reports

Run from the repository root.

| Script | Purpose |
|---|---|
| `check_bus_matrix.py [--sim]` | Checks the address map, register specs, fabric limits, RTL host/slot order and wiring, and that the generated files are current; `--sim` drives every window edge from every host through `tlul_interconnect` |
| `gen_sv_filelist.py [--check]` | Generates every `.f` file from `tools/filelist/filelists.json`; fails on missing, duplicated or unlisted RTL |
| `parse_perf.py [NAME=]LOG...` | Reads benchmark, testbench, CoreMark and board logs (cycles, instret, CPI, checksum, `hpm_*`); `--save-baseline`, `--baseline` (exit 1 on regression), `--history`, `--markdown` |
| `dump_disasm_stats.py ELF...` | Section sizes, memory use, stack headroom, largest functions and static instruction mix; memories from `auriga_soc.json` or `--region NAME:BASE:SIZE` |
| `build_dashboard.py [--run]` | One release report (HTML and Markdown in `build/release/`): runs `release_suite.json`, records each exit status with the source state, adds UVM coverage, benchmarks against a baseline and firmware size. Verdict `READY`, `BLOCKED` or `INCOMPLETE` |

```bash
python3 scripts/build_dashboard.py --run                 # whole release suite
python3 scripts/build_dashboard.py --run --only Checks   # some steps or groups again
python3 scripts/build_dashboard.py --save-baseline       # accept these benchmark results
```

`--save-baseline` writes `scripts/perf_baseline.json`; commit it to gate later releases on
performance. Steps whose tools are missing (for example no UVM source) are `SKIPPED`, and any
skipped, missing, stale or uncommitted result makes the verdict `INCOMPLETE`.

```bash
python3 scripts/check_bus_matrix.py --sim
make -C sw/benchmarks report > perf.log
python3 scripts/parse_perf.py suite=perf.log --save-baseline perf.json   # later: --baseline perf.json
python3 scripts/dump_disasm_stats.py sw/simple/soc_tcm.elf
python3 scripts/test_scripts.py                                          # tests of these scripts
```

Documentation and SoC-wide generators are in [`../tools/`](../tools/README.md).

## See Also
- `../Makefile` - Top-level build system
- `../doc/BUILD.md` - Detailed build documentation
- `../doc/STRUCTURE.md` - Project organization
