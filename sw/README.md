# Software for the Auriga core

Bare-metal C programs for the Auriga RV32IM core and SoC. Everything is built from
[simple/](simple) with its `Makefile`.

```
sw/
|-- include/
|   `-- auriga_soc_regs.h   Device base addresses, register offsets and interrupt numbers,
|                           generated from hw/auriga/data/auriga_soc.json
|-- benchmarks/             Self-checking kernels, CoreMark port and benchmark guidelines
|                           (see benchmarks/README.md; third-party benchmarks are fetched, not stored)
`-- simple/
    |-- link.ld             Linker script: code at 0x0000 (4 KB), data and stack at 0x1000 (4 KB)
    |-- core_smoke.S        Startup shared by most programs: sets sp, calls main()
    |-- core_smoke.c        RV32I smoke test: stores 0x5A to 0x1000
    |-- hello_world_ld.c    Own startup (copies .data, clears .bss), the default emulator program
    |-- hello_world.c       Minimal example without a linker script (not loadable by the emulator)
    |-- sum_demo.c          Worked example used by emulator/README.md
    |-- core_benchmark.c, core_perf_params.c, drystone_nostd.c   Timing loops
    |-- auriga_soc_smoke.c  One operation on every SoC device
    |-- auriga_soc_irq.c    Interrupt handlers and the interrupt controller
    |-- auriga_soc_tcm.c    Core-local ITCM/DTCM: code copied to and run from the ITCM, stack in the DTCM
    |-- link_tcm.ld         Linker script for it (ROM, main RAM, ITCM at 0x10000000, DTCM at 0x10010000)
    |-- auriga_soc_tcm_prog.c  Program the debugger loads into the ITCM (tcm_prog.mem)
    `-- Makefile
```

## Build

Needs `riscv64-unknown-elf-gcc`, `objcopy`, `objdump` and Python 3 (WSL or Linux):

```bash
cd sw/simple
make core_smoke.mem hello_world_ld.mem   # RV32I smoke test, default emulator program
make bench                               # core_benchmark, core_perf_params, drystone_nostd, sum_demo
make soc_smoke.mem soc_irq.mem           # SoC firmware
make soc_tcm.mem tcm_prog.mem            # core-local TCM firmware and the debugger-loaded ITCM program
make help                                # all targets
```

`*.mem` files are git-ignored; build them before running. The pipeline is

```
C -> gcc -> .elf -> objcopy -O binary -> .bin -> scripts/hex_to_mem.py -> .mem
```

with `-march` chosen by `CORE_PROFILE` (default `performance`, `rv32im_zicsr`; the core has no
compressed instructions). `make CORE_PROFILE=small ...` builds for the profiles listed in
`scripts/core_profiles.py`; programs that need CSRs do not build for `smallest`.

By hand:

```bash
riscv64-unknown-elf-gcc -march=rv32im_zicsr -mabi=ilp32 -O2 -ffreestanding -nostdlib \
    -Wall -Wextra -Tlink.ld -o my_prog.elf core_smoke.S my_prog.c
riscv64-unknown-elf-objcopy -O binary my_prog.elf my_prog.bin
python3 ../../scripts/hex_to_mem.py my_prog.bin my_prog.mem
```

Programs that bring their own `_start` (`hello_world_ld.c`) are compiled without `core_smoke.S`.

## Memory layout (`link.ld`)

| Region | Address | Content |
|--------|---------|---------|
| IMEM | `0x0000_0000`, 4 KB | `.text`, `.rodata`; the reset vector is `0x0` |
| DMEM | `0x0000_1000`, 4 KB | `.data`, `.bss`, stack (grows down from `0x2000`) |

`.data` has its load address in IMEM; the startup must copy it. `core_smoke.S` does not, so keep
globals zero-initialised there, or start from `hello_world_ld.c`.

## Run

| What | Command |
|------|---------|
| Core only (emulator) | `make -C emulator smoke` or `make -C emulator run SIM_ARGS="+mem=../sw/simple/<name>.mem +trace"` |
| Whole SoC | `make -C sw/simple run_soc_smoke`, `run_soc_irq` and `run_soc_tcm` (use the SoC testbench) |
| Debug over JTAG | [hw/debug/doc/debug_guide.md](../hw/debug/doc/debug_guide.md) |

The emulator guide, including how the harness works and how to analyse waveforms, is in
[emulator/README.md](../emulator/README.md).

## Using the core-local TCMs

The SoC can fit an instruction TCM at `0x1000_0000` and a data TCM at `0x1001_0000`
(`CORE_ITCM_WORDS`, `CORE_DTCM_WORDS`; both are 0 by default, so firmware must not assume
them). Code linked into section `.itcm` runs from the ITCM, data in `.dtcm` and the stack live
in the DTCM. The addresses are `AURIGA_ITCM_BASE_ADDR`, `AURIGA_DTCM_BASE_ADDR` in
`sw/include/auriga_soc_regs.h`. The reset vector is the boot ROM, so the ROM image must carry the
ITCM code and copy it with ordinary stores before calling it: `link_tcm.ld` places the load
image (`AT(...)` in the ROM) and `auriga_soc_tcm.c` shows the copy loop, the timing with
`mcycle`, a function patched in the ITCM and run again (no `fence.i` needed), and byte/halfword
accesses in the DTCM. DMA cannot fill a TCM; a JTAG debugger can (system bus access). Run it
with `make -C hw/system/verilator_tb soc-tcm`; details and timing are in
[hw/memory/doc/README.md](../hw/memory/doc/README.md).
## Common errors

| Error | Cause and fix |
|-------|---------------|
| `Missing riscv64-unknown-elf-gcc` | Install `gcc-riscv64-unknown-elf` and `binutils-riscv64-unknown-elf` |
| `$readmem file not found` | The `.mem` file was not built (`make <name>.mem`) |
| `undefined reference to main` | The program has no `main`, or `core_smoke.S` was not linked |
| Image truncated to 4 KB | The program is larger than IMEM; reduce it |
| Illegal instruction in the trace | Wrong `-march` (compressed or unsupported extension for the profile) |

## See also

- [simple/LINKER_SCRIPT_GUIDE.md](simple/LINKER_SCRIPT_GUIDE.md) and [simple/QUICK_REFERENCE.md](simple/QUICK_REFERENCE.md)
- [../doc/BUILD.md](../doc/BUILD.md)
