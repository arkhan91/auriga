# Core UVM testbench

The testbench follows a component-oriented UVM layout:

```text
uvm/
├── agents/        # Driver, monitor, agent, and bus transaction
├── coverage/      # Memory transaction covergroups/subscribers
├── env/           # Environment wiring
├── interfaces/    # DUT pins and behavioral memories
├── pkg/           # Package and component include order
├── scoreboards/   # Architectural checks
├── scripts/       # Test launcher and result capture
├── sequences/     # Program item and sequence
├── tb/            # DUT/testbench top
├── tests/         # Directed UVM tests
├── vp/            # Verification plan and coverage closure matrix
├── results/       # Ignored simulation logs and coverage data
└── Makefile        # Build, regression, and cleanup targets
```

Build and run all directed tests with Verilator and Accellera UVM:

```sh
make test UVM_HOME=/path/to/uvm
```

Individual targets are `smoke`, `memory-stall`, `load-use`, `subword-memory`,
`m-extension`, `debug`, and `act`. Each run writes a UVM log and Verilator
coverage data into `results/` and fails on any `UVM_ERROR`/`UVM_FATAL`
([`scripts/run_test.sh`](../../../../scripts/run_test.sh)); `make coverage` runs
the directed regression, prints a merged Verilator summary, writes
`results/merged.coverage.dat`, `results/coverage.info` and an HTML report with a
test ranking in `results/coverage_html/` (`make coverage-report` rebuilds it from
existing data). The build is incremental
([`scripts/uvm.mk`](../../../../scripts/uvm.mk)). The functional coverage
subscriber also reports program-scenario and accepted-memory-transaction
coverage in each UVM log.
Use `make act ACT_PLUSARGS="+ACT_IMAGE=... +TOHOST_ADDR=..."` to run a manually
supplied ACT image. See [`vp/verification_plan.md`](vp/verification_plan.md) for
the verification requirements and closure criteria. `make clean` removes
generated build files; `make clean-results` removes generated logs and
coverage data.

The ACT4 integration and its ELF runner are documented in
[`../compliance/README.md`](../compliance/README.md).

For the testbench architecture, component responsibilities, existing tests,
and instructions for adding a test, see
[`doc/UVM_VERIFICATION_GUIDE.md`](doc/UVM_VERIFICATION_GUIDE.md).
