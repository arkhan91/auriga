# SPI UVM verification

This testbench verifies both `spi_master_tlul` and `spi_slave`. It uses a UVM
sequencer/driver/monitor/scoreboard environment, with the master driven through
its TileLink-UL register interface and both serial interfaces observed by a
passive monitor.

## Build and run

From this directory, run:

```sh
make test UVM_HOME=/path/to/uvm
```

The Makefile searches `.deps/uvm-core` and common system locations for UVM.
Alternatively set `UVM_HOME` to the Accellera UVM source root containing
`src/uvm_pkg.sv`. Verilator must support timing and UVM and be available as
`verilator` (or set `VERILATOR`). The `smoke` test checks
slave MSB-first transmit, master transmit and receive bytes, baud-divider
programming, RX/STATUS reads, and enabled completion IRQ. Logs and coverage
data are written under `results/`.

Useful targets are `build`, `smoke`, `coverage`, `wave`, `view-wave`, `clean`,
and `clean-results`. `make wave` writes `results/spi_uvm_tb.vcd`; `make
view-wave` runs the smoke test and opens the generated VCD in GTKWave (which
must be installed in WSL).
The RTL is the source of truth: the current slave has no receive behavior and
the master currently implements SPI mode 0 only.
