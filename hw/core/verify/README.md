# Core verification

Results, requirements and the full flow are in
[`../doc/verify_spec.md`](../doc/verify_spec.md). This directory holds the
runnable pieces:

| Path | Flow |
|---|---|
| [`compliance/isa/`](compliance/isa/) | riscv-tests `rv32ui`/`rv32um` plus Auriga directed tests, on the bare core and through the TileLink bridge |
| [`uvm/`](uvm/) | Verilator-compatible UVM directed suite with scoreboard and functional coverage |
| [`compliance/`](compliance/) | ACT4 adapter (external ACT4/Sail prerequisites; not run here) |
| [`../tb/`](../tb/) | Standalone testbenches: `core_tb`, `core_perf_tb`, `core_debug_tb` |

Run everything from this directory, inside Linux/WSL with Verilator 5 and a
`riscv64-unknown-elf` toolchain:

```sh
make unit                      # standalone testbenches
make isa                       # ISA tests on the core, 3 wait-state profiles
make isa-soc                   # ISA tests through tlul_core_bridge
make isa-tcm                   # the same tests running from the core-local ITCM (no bus access)
make uvm UVM_HOME=/path/to/uvm
make regress UVM_HOME=/path/to/uvm
make clean
```

The required executables are `riscv64-unknown-elf-gcc`,
`riscv64-unknown-elf-objcopy`, `riscv64-unknown-elf-nm`, and
`riscv64-unknown-elf-objdump`. On Ubuntu/Debian/WSL install them with:

```sh
sudo apt-get install gcc-riscv64-unknown-elf binutils-riscv64-unknown-elf
```

The SoC-level JTAG debug and smoke tests live in `hw/system/verilator_tb`:

```sh
make -C hw/system/verilator_tb jtag-debug-test soc-smoke soc-irq
```

Build output goes to git-ignored `build/` and `compliance/isa/work/`.

The ISA claim is RV32I + RV32M + Zicsr with machine-mode traps, performance
counters and the Xauriga custom instructions. Compressed, supervisor/user and
misaligned/fault behavior are not covered; see the exclusions in the specification.

ACT4 certification (needs an ACT4 checkout):

```sh
make compliance ACT_REPO=/path/to/riscv-arch-test UVM_HOME=/path/to/uvm
```
