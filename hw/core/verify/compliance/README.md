# RISC-V Architectural Certification Tests

This directory adapts the RISC-V Architectural Certification Tests (ACT4) to
the Auriga core testbench. ACTs are certification tests, not a substitute for
microarchitectural verification. The current core top supports a 32-bit
instruction/data address space in this testbench; the test image is linked at
address zero and must fit within 256 KiB.

## Scope and prerequisites

The initial DUT profile is RV32IM and excludes privilege-mode tests. It does
not claim RV32C support: the compressed decoder is not integrated into the
`core` top. ACT4, its documented Python/Ruby/UDB tools, RISC-V GCC/binutils,
and `sail_riscv_sim` are external prerequisites. No ACT4/Sail installation is
vendored here.

Before using the flow, review `auriga-rv32im.yaml` against the exact RTL and
update the profile as the core's implemented and tested behavior changes.
The framework's generated tests are only as accurate as this DUT description.

## Generate and run

From this directory, with an ACT4 checkout and its dependencies installed:

```sh
make generate ACT_REPO=/path/to/riscv-arch-test
make -C ../uvm build UVM_HOME=/path/to/uvm
make run ACT_ELF_DIR=/path/to/riscv-arch-test/work/auriga-rv32im/elfs
```

ACT4 generates self-checking ELF tests under
`<ACT_REPO>/work/auriga-rv32im/elfs`. The runner converts each ELF to
Verilator-compatible Verilog hex, obtains `tohost` from the ELF symbols, and runs it with the
`core_act_test` UVM test. A nonzero simulator result stops the run and reports
the failing ELF. Tool paths can be overridden with `OBJCOPY`, `NM`, and
`UVM_SIM`.

The fixed 256 KiB harness memory, `link.ld`, and `sail.json` must stay in sync.
The framework's current flow also expects the Sail configuration to be present
beside `test_config.yaml`; this directory supplies a minimal 32-bit RAM model.
Tests that require unsupported memory-mapped devices, privilege features, interrupts,
compressed instructions, or addresses outside this RAM are out of scope.

For official ACT4 setup and caveats, see the
[RISC-V Architectural Certification Tests](https://github.com/riscv/riscv-arch-test)
documentation.
