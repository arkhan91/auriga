# Common RTL Verilator Tests

This directory contains standalone Verilator testbenches for the modules in
`../rtl`. It is separate from `../tb`, which contains the ModelSim test suite.

## Requirements

- Verilator with timing support
- GNU Make

## Run

From this directory:

```sh
make test
```

Run all tests with `make test`, or use a module selector to run the testbench
that covers one module:

```sh
make test MODULE=mux
make test MODULE=sync_ff
```

Equivalent `make test_mux` and `make test_sync_ff` targets are also available.
Run `make modules` to list current per-module coverage or `make help` for all
targets. Run a test and open its VCD waveform in GTKWave with:

```sh
make wave MODULE=mux
```

Each bench writes `wave.vcd` into its own directory under `build/`. GTKWave
must be installed and available on `PATH` (or set `GTKWAVE=/path/to/gtkwave`).
The Makefile registers behavioral test targets for every distinct module
defined in `../rtl`. Several related modules share a testbench; `make modules`
lists the module names and `make test MODULE=<module>` runs the bench covering
the selected module.

`make build` compiles all testbench executables without running them. Generated
executables and intermediate files are written to `build/`; remove them with
`make clean`.
