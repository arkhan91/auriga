# SPI UVM verification

This testbench verifies `spi_engine` in both `MASTER_MODE=1` and
`MASTER_MODE=0` configurations. It uses one UVM sequencer/driver/monitor/
scoreboard environment, with separate TileLink-UL endpoints for master and
slave register access. A passive monitor observes serial pins and the
scoreboard checks MOSI/MISO behavior.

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
The RTL implements 8-bit full-duplex transfers and CPOL/CPHA control. The
master is memory-mapped through TileLink-UL. The slave is memory-mapped in
the unified mode and exposes synchronized external SPI pins.
