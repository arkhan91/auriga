# ISA and architectural compliance

Two flows live here. The first is runnable out of the box and is the evidence
used in [`../../doc/verify_spec.md`](../../doc/verify_spec.md). The second adapts
the external ACT4 framework and has not been run in this repository.

## 1. riscv-tests and directed tests (`isa/`)

Runs the standard self-checking `rv32ui` and `rv32um` tests, plus the Auriga
tests in [`isa/directed/`](isa/directed), on the core with a RISC-V toolchain and
Verilator. No UVM is needed.

```sh
make -C .. isa                  # core, wait-state profiles 0:0, 3:3, 7:5
make -C .. isa-soc              # core behind tlul_core_bridge in auriga_tlul_soc
```

Direct use of the runner ([`scripts/run_core_isa_tests.py`](../../../../scripts/run_core_isa_tests.py), run from the repository root):

```sh
python3 scripts/run_core_isa_tests.py --suites ui,um,au --waits 0:0,3:3,7:5
python3 scripts/run_core_isa_tests.py --only add,lw --waits 0:0 --trace --itrace
python3 scripts/run_core_isa_tests.py --dut soc --suites au
python3 scripts/run_core_isa_tests.py --list-asm      # disassemble the built tests
```

| Option | Meaning |
|---|---|
| `--dut core\|soc` | Bare core with a unified memory, or the SoC with the real bridge |
| `--suites ui,um,au` | riscv-tests integer, riscv-tests multiply/divide, Auriga directed |
| `--waits I:D,...` | Maximum random wait states for instruction and data ports; one run per pair |
| `--seed`, `--max-cycles` | Reproducibility and timeout |
| `--trace`, `--itrace` | VCD dump and per-cycle pipeline trace |
| `--profile P`, `--rv32e` | Core configuration under test: `smallest`, `small`, `medium`, `performance` or `full` (default `full` for the core, `performance` for the SoC), and the 16-register base. The runner assembles for the matching base ISA, runs only the tests that apply and checks that the RTL resolved the same configuration as `scripts/core_profiles.py` |
| `--core-param NAME=VALUE` | Override a core knob on top of the profile: `ZICSR_EN`, `ZICNTR_EN`, `IRQ_EN`, `M_LEVEL`, `MULDIV_STYLE`, `XAURIGA_EN`, `HPM_COUNTERS`, `REGFILE_RESET`, `TRAP_ADDR` or `HART_ID` (core DUT; repeatable) |
| `--boot-addr ADDR` | Link the tests at `ADDR` and set `BOOT_ADDR` (core DUT) |
| `--riscv-tests`, `--riscv-tests-rev` | Existing checkout, or the pinned revision to fetch |

The riscv-tests revision is pinned in the runner
(`61d7d4863db26c864aeeb84c8381b614b762085e`). `fence_i` and `ma_data` are
excluded because the core has no Zifencei and no misaligned-access support; the
runner prints the exclusions on every run.

**Pass/fail protocol.** `isa/env/riscv_test.h` replaces the riscv-tests
environment. A test stores `1` to `tohost` to pass or `(testnum << 1) | 1` to
fail. The memory image is linked at address 0 (`isa/link.ld`, 256 KiB). Add a
directed test by dropping a `.S` file using the riscv-tests macros into
`isa/directed/`; avoid `x3` (test number) and `x7` (used by `TEST_CASE`).

**Interrupt model.** The core testbench `isa/tb_core_isa.sv` lets a test control
three interrupt lines (external, timer, software) by storing into a 64-byte window
at `0x0003_FF00`: a store of `d` to `+8n` raises line `n` after `d` cycles, a store
to `+8n+4` lowers it. `directed/trap_irq.S` uses it. The SoC testbench has no such
model, so `trap_irq` is excluded from `--dut soc`; the SoC interrupt path is tested
by `make -C hw/system/verilator_tb soc-irq`.

**Configuration words.** The core testbench writes the wait-state settings and the
core parameters into memory at `0x0003_FF80` (`+0` iwait, `+4` dwait, `+8` `HART_ID`,
`+12` `M_LEVEL`, `+16` `XAURIGA_EN`, `+20` `HPM_COUNTERS`, `+24` `BOOT_ADDR`, `+28`
the magic `0x43464721`, `+32` `RV32E_EN`, `+36` `ZICSR_EN`, `+40` `ZICNTR_EN`, `+44` `IRQ_EN`,
`+48` `TRAP_ADDR`, `+52` `MULDIV_STYLE`). `config.S`, `timing.S` and `hpm.S` read them to adapt, and are
therefore excluded from `--dut soc`. The directed tests are described in
[`../../doc/verify_spec.md`](../../doc/verify_spec.md) Section 5.2.

**Trace checks.** The core is built with `TRACE_EN = 1` and every run checks the
retirement trace against the memory image and a shadow register file
([`../../doc/verify_spec.md`](../../doc/verify_spec.md) Section 5.3). Run the built model
with `+tracefile=<file>` or `+tracestdout` for the disassembled log, and `+bustrace`
for a per-cycle print of both ports.

Results are written to `isa/work/` (git-ignored), including `results.json`.

## 2. ACT4 (`Makefile`, [`scripts/run_core_act.py`](../../../../scripts/run_core_act.py))

The ACT4 adapter targets the same RV32IM profile (`auriga-rv32im.yaml`,
`test_config.yaml`, `sail.json`). ACT4, its Python/Ruby/UDB tools, the RISC-V
toolchain and `sail_riscv_sim` are external prerequisites and are not vendored.
Review `auriga-rv32im.yaml` against the RTL first.

```sh
make generate ACT_REPO=/path/to/riscv-arch-test
make -C ../uvm build UVM_HOME=/path/to/uvm
make run ACT_ELF_DIR=/path/to/riscv-arch-test/work/auriga-rv32im/elfs
```

The runner converts each ELF to a Verilog hex, reads `tohost` from the symbols
and runs it in the `core_act_test` UVM test. The 256 KiB memory, `link.ld` and
`sail.json` must stay in sync. Tests needing devices, privilege features,
interrupts, compressed instructions or addresses outside this RAM are out of
scope. See the
[RISC-V architectural certification tests](https://github.com/riscv/riscv-arch-test).
