# Benchmarks for the Auriga core

Self-checking kernels, a CoreMark port, and guidelines for running other well-known RISC-V core
benchmarks in the emulator ([emulator/README.md](../../emulator/README.md)). Everything here
measures the **core** with ideal zero-wait-state memories; see [Interpreting results](#interpreting-results).

## Contents

1. [Quick start](#1-quick-start)
2. [Included kernels](#2-included-kernels)
3. [CoreMark](#3-coremark)
4. [Other well-known benchmarks](#4-other-well-known-benchmarks)
5. [Methodology guidelines](#5-methodology-guidelines)
6. [Interpreting results](#6-interpreting-results)
7. [Adding a kernel](#7-adding-a-kernel)
8. [Licensing](#8-licensing)

## 1. Quick start

From `sw/benchmarks` in WSL or Linux (needs `riscv64-unknown-elf-gcc`, Python 3, Verilator):

```bash
make -C ../../emulator build           # once: emulator with 4 KiB memories
make host-check                        # kernels natively: verifies the expected checksums
make report                            # run every kernel on the core, print a table
make run BENCH=qsort                   # one kernel; prints BENCH_PASS cycles=... instret=...
make run BENCH=qsort MAX_CYCLES=50000  # bound the run
```

To look at one kernel in detail, run it with the retirement log and open the waveform:

```bash
cd ../../emulator
./Vauriga +bench +trace +mem=../sw/benchmarks/build/4k/crc32.mem | head -50
```

## 2. Included kernels

All kernels are original, small, deterministic (fixed seeds) and verify their own result: the
checksum computed on the core must equal the one produced by the same source compiled natively
(`make host-check`). They fit the default 4 KiB + 4 KiB memories.

| Kernel | What it stresses |
|--------|------------------|
| `vvadd` | Streaming loads/stores, loop overhead |
| `memcpy` | Word and byte copies, sub-word load/store |
| `median` | Data-dependent branches (3-point median filter) |
| `qsort` | Unpredictable branches, recursion, stack |
| `rsort` | Radix sort: histogram read-modify-write, scattered stores |
| `towers` | Towers of Hanoi: deep call/return, many short memory accesses |
| `matmul` | 12x12 integer matrix multiply: multiplier, address arithmetic |
| `crc32` | Bit-serial CRC-32: shifts, xor, a branch per bit (cross-checked with zlib) |
| `sieve` | Sieve of Eratosthenes: strided byte stores |
| `fib` | Recursive Fibonacci: pure call/return and branches |
| `listwalk` | Pointer chasing: load-use latency and the data-port round trip |
| `muldiv` | mul/mulh/mulhu/div/divu/rem/remu latency (M-extension unit) |

How a kernel reports: it reads `mcycle`/`minstret` around the kernel function and writes a
16-byte result block at the start of data memory (`status`, `cycles`, `instret`, `checksum`,
described in [bench.h](bench.h)). The emulator started with `+bench` prints `BENCH_PASS` or
`BENCH_FAIL` when the status word is written and stops. The measured region is the kernel call
only; the two counter reads add a few instructions.

Example (default emulator core, 4 KiB memories, GCC 14.2 `-O2`, `-march=rv32im_zicsr`):

| kernel | cycles | instret | CPI |
|--------|-------:|--------:|----:|
| vvadd | 10896 | 10589 | 1.03 |
| memcpy | 6254 | 6048 | 1.03 |
| median | 15021 | 11380 | 1.32 |
| qsort | 15672 | 12790 | 1.23 |
| rsort | 23589 | 22332 | 1.06 |
| towers | 80408 | 70159 | 1.15 |
| matmul | 19045 | 16453 | 1.16 |
| crc32 | 18222 | 17174 | 1.06 |
| sieve | 25523 | 24408 | 1.05 |
| fib | 108486 | 95931 | 1.13 |
| listwalk | 20014 | 18963 | 1.06 |
| muldiv | 8602 | 7310 | 1.18 |

Numbers change with the RTL, compiler and flags: re-run `make report` rather than quoting them.

## 3. CoreMark

[CoreMark](https://github.com/eembc/coremark) (EEMBC) measures list processing, matrix
operations, state machines and CRC. It is **not stored in this repository**: `coremark.sh`
fetches an unmodified checkout at a pinned commit into `external/` (git-ignored) and builds it
with the port in [ports/coremark/](ports/coremark) (own code: timing from `mcycle`, console
output through the emulator's console address).

```bash
./coremark.sh                           # 32 KiB memories, 1 iteration (needs network for the clone)
MEM_KB=64 ITERATIONS=3 ./coremark.sh
```

The script builds the program and the emulator for the right memory size, runs without a
waveform (`+notrace`), checks the CRCs and prints

```
CoreMark/MHz (simulation, 1 iteration(s), 372287 cycles): 2.686
```

This is a simulation figure derived from the cycle counter, with the reference clock fixed at
1 MHz (so ticks equal cycles). CoreMark prints "ERROR! Must execute for at least 10 secs" for
such short runs; that message is expected and ignored by the script, which only fails on CRC
errors. Do not present the number as an official CoreMark score (see
[Licensing](#8-licensing)).

CoreMark needs about 12 KB of code and 2 KB of data, hence the default `MEM_KB=32`. `MEM_KB`
sets the size of both memories; the emulator must be built with the same value
(`make -C ../../emulator build MEM_KB=32`; the scripts here do it for you and
`emulator/.mem_kb` records the current build).

## 4. Other well-known benchmarks

These are not included. The table gives where to get them, how they fit the emulator and under
which terms. Check the license in the version you fetch.

| Benchmark | Measures | Fit for the emulator | License of the source | Status here |
|-----------|----------|----------------------|-----------------------|-------------|
| CoreMark | Integer core performance (CoreMark/MHz) | Yes, MEM_KB >= 32 | Apache-2.0 source; name and logo under the EEMBC acceptable use agreement | Port + fetch script |
| Dhrystone 2.1 | Integer/string performance (DMIPS/MHz) | Yes, needs a small `strcpy`/`strcmp`, printf and a timer | Original by R. Weicker; copies in other projects carry their own terms | Guide only |
| riscv-tests `benchmarks/` (`dhrystone`, `median`, `qsort`, `rsort`, `towers`, `vvadd`, `multiply`, `mm`, `spmv`, `mt-*`) | Small kernels used in RISC-V core papers | Kernels port easily; the build assumes the HTIF/`tohost` environment | BSD-3-Clause (UC Berkeley) | Guide only (the kernels above are independent, same spirit) |
| Embench-IoT | 19 embedded kernels, speed and size, relative to a reference | Mostly yes, `MEM_KB` 16-64; needs a board support port (`start_trigger`/`stop_trigger`) | GPL-3.0 repository (individual benchmarks may differ) | Guide only; keep it out of this repository |
| MiBench, Malardalen WCET | Embedded application kernels / timing analysis | Partly (libc needs) | Each has its own terms | Guide only |
| riscv-arch-test, riscv-tests ISA tests | Functional compliance, not performance | Yes | See each repository | Already used: `make -C hw/core/verify isa` |
| Whetstone, Linpack, SPEC CPU | Floating point / proprietary | No: the core has no F/D; SPEC is licensed and cannot be redistributed | Proprietary or n/a | Not used |

### Porting any benchmark: checklist

1. **Memory.** Code, `.rodata` and the `.data` image must fit program memory, and
   `.data` + `.bss` + stack must fit data memory. Pick `MEM_KB` (16, 32, 64, ...), rebuild the
   emulator with it and build the program with `make MEM_KB=<n>` flags (same `-DDMEM_BASE`,
   linker script from `bench.ld.in`, startup `bench_crt0.S`, which copies `.data` and clears `.bss`).
2. **ISA.** `-march=rv32im_zicsr -mabi=ilp32` (the core has no compressed instructions and no
   F/D). For a core profile without M, link `-lgcc`.
3. **Libc.** Build freestanding (`-ffreestanding -nostdlib`). Provide the few functions needed
   (`memcpy`, `memset`, `strcpy`, `strcmp`, a tiny `printf`). Console output: a byte store to
   `0xF0000000` prints a character in the emulator (see `ports/coremark/core_portme.c`).
4. **Timer.** Read `mcycle` (`csrr rd, mcycle`) and `minstret`. Do not use wall-clock time.
5. **Finish.** Return from `main`: `bench_crt0.S` publishes the result block and the emulator's
   `+bench` stops. Check the benchmark's own validation output.
6. **Speed.** Use `+notrace` for long runs; a waveform of millions of cycles is huge.
7. **Relaxation.** Keep `-mno-relax -Wl,--no-relax`; there is no global pointer setup.

### Dhrystone

Run it for a fixed number of loops (for example 1000), measured with `mcycle`:

```
Dhrystones per second at f MHz = runs * f * 1e6 / cycles
DMIPS/MHz = (runs / cycles * 1e6) / 1757
```

Use the usual flags (`-O2`, no function inlining across the measured units: `-fno-inline` or
`-fno-inline-functions`), report them, and report the compiler version. 1757 is the VAX 11/780
reference (1757 Dhrystones/s = 1 DMIPS). `sw/simple/drystone_nostd.c` is only a Dhrystone-style
loop, not the real benchmark; do not compare its result with published DMIPS figures.

### Embench-IoT

Clone `https://github.com/embench/embench-iot`, add a board directory using this repository's
startup, linker script and `mcycle` for `start_trigger`/`stop_trigger`, and run its
`benchmark_speed.py` with a custom run command that calls the emulator with `+mem=<image>
+notrace`. Keep the clone outside this repository, and publish results with its reference
normalisation unchanged.

Status: the kernels and the CoreMark flow were run on the emulator. The Dhrystone and
Embench-IoT notes are guidance and have not been run here.

## 5. Methodology guidelines

- **Same everything when comparing.** Same compiler and version, flags, source, input data,
  core profile (`CORE_PROFILE`), memory model and RTL revision. Record them with the result.
- **Counters, not time.** Use cycles (`mcycle`) and retired instructions (`minstret`); derive
  CPI = cycles/instret and time = cycles / clock. State the clock when you convert.
- **Fixed inputs.** Use fixed seeds and sizes; a benchmark must be checksum-verified so an RTL
  bug cannot silently produce a fast, wrong result. Every kernel here checks its checksum
  against a native run.
- **Warm-up and loop count.** There are no caches in the emulator memory model and the
  core's branch predictor starts empty after reset,
  so one run is repeatable (the result is identical every time). For hardware or caches, repeat
  and discard the first run.
- **Several programs, one number is not enough.** Look at CPI per kernel: `muldiv` shows the
  M-extension cost, `listwalk` the load-use latency, `fib`/`towers` call/return, `median`/`qsort`
  branch cost, `sieve`/`memcpy` byte accesses.
- **Compare against a baseline.** Re-run the kernels before and after an RTL change and compare
  cycles and instret: instret should not change unless the compiler output does; cycles
  show the microarchitectural effect. Also look at the pipeline in the waveform
  ([emulator/README.md](../../emulator/README.md#6-waveform-analysis)).
- **Area and frequency.** Performance per MHz says nothing about timing or area; report the
  FPGA/ASIC results next to it (see `auriga-impl-fpga`, `auriga-impl-asic`).
- **Do not mix profiles.** A `small` (no M) build runs different code than `performance`.

## 6. Interpreting results

The emulator memory model returns every instruction and data word in the same cycle. Real SoC
memories (TileLink fabric, caches, bus bridges, peripherals) add wait states, so CPI measured
here is a lower bound for the core, not a system figure. For system behaviour use the SoC
testbench in `hw/system/verilator_tb` or the FPGA flow. The core also runs here with its full
default profile; the cycle counts of profile-dependent features (for example the serial divider)
change with `PROFILE`/`MULDIV_STYLE`.

## 7. Adding a kernel

1. Copy a file in `kernels/` (for example `crc32.c`); keep it freestanding, deterministic, with no
   initialised globals (use `static` arrays filled at run time) and a checksum return value.
2. Add the name to `KERNELS` in the [Makefile](Makefile).
3. `make host-check` prints the checksum; put it in `EXPECTED`, and cross-check the algorithm
   independently if you can (for example `zlib.crc32` for `crc32`).
4. `make run BENCH=<name>`; make sure it fits (`make size`).

## 8. Licensing

This repository is Apache-2.0 ([LICENSE](../../LICENSE)). Every file in this directory carries
`SPDX-License-Identifier: Apache-2.0`.

- **Kernels, startup, linker script, runner:** original code written for this project. The
  algorithms are textbook ones (sorting, CRC, sieve, Hanoi, matrix multiply, Fibonacci); no source
  text from a third-party benchmark was copied.
- **CoreMark port (`ports/coremark/`):** original code that implements CoreMark's porting
  interface; it contains no CoreMark source. CoreMark itself is fetched at build time by
  `coremark.sh` from EEMBC's repository and is never committed here (`external/` is git-ignored).
  Its source is Apache-2.0 licensed, and the **CoreMark name and logo are an EEMBC trademark**
  governed by EEMBC's Acceptable Use Agreement (`LICENSE.md` in the CoreMark repository). In
  particular only unmodified CoreMark runs under the rules of the agreement may be published as
  a "CoreMark score". The figure printed by `coremark.sh` is a simulation result with a short
  run, so call it "CoreMark-style simulation result" and do not publish it as a CoreMark score.
- **Dhrystone, Embench-IoT, riscv-tests, MiBench, Malardalen:** nothing from them is included.
  If you fetch them, keep them outside the repository (or under the git-ignored `external/`) and
  follow their licenses: Embench-IoT is GPL-3.0, so do not copy its files into Apache-2.0
  sources; riscv-tests is BSD-3-Clause, which requires keeping its copyright notice when files
  are redistributed.
- **SPEC CPU** and other proprietary suites cannot be redistributed and are not used.
- When you publish results, name the benchmark and its version, state that it was run in
  simulation with the deviations above, and respect the trademark rules of each suite.
