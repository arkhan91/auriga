# Core verification

The verification tree contains two complementary flows:

- [`uvm/`](uvm/) is a Verilator-compatible UVM testbench for directed functional,
  backpressure, load-use, M-extension, and debug scenarios.
- [`compliance/`](compliance/) adapts RISC-V ACT4 self-checking ELF tests to the
  core testbench memory and completion mechanism. ACT4 and Sail are external
  prerequisites.

Build and run the UVM regressions with an Accellera UVM source checkout:

```sh
make -C hw/core/verify/uvm UVM_HOME=/path/to/uvm
```

The configured architectural profile is RV32IM only. Compressed-instruction
and privileged-mode certification are not claimed. Refer to each subdirectory's
README for setup and run instructions.

To generate ACT4 ELFs and run them after installing the ACT4 dependencies:

```sh
make -C hw/core/verify compliance \
  ACT_REPO=/path/to/riscv-arch-test UVM_HOME=/path/to/uvm
```
