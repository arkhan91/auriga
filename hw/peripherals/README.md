# Auriga peripherals

Peripherals are standalone SystemVerilog blocks with TileLink-UL register
interfaces where applicable. Module source, documentation, register data, and
focused verification should remain beside the module.

| Module | Source | Documentation |
| --- | --- | --- |
| GPIO | `gpio/rtl/gpio.sv` | TileLink GPIO output and alternate-function register |
| Timer | `timer/rtl/timer.sv` | Count, compare, and interrupt registers |
| UART | `uart/rtl/uart_tlul.sv` | UART TX/RX, status, control, and baud registers |
| I2C | `i2c/rtl/i2c_tlul.sv` | I2C master bus, command, status, and register interface |
| SPI | `spi/rtl/spi.sv` | `spi_engine` master/slave implementation and register interface |

## Verification layout

Keep module-specific DV under `verify/dv/` when it needs protocol-aware UVM.
The common [peripheral Verilator testbench](tb/tb_tlul_peripherals.sv) is for
cross-peripheral TileLink regression and should remain independent of module
UVM environments.

Run:

```sh
make -C hw/peripherals/verilator_tb test
make -C hw/peripherals/i2c/verify/dv smoke
make -C hw/peripherals/spi/verify/dv smoke
```

Generated build directories, UVM dependencies, logs, coverage, and waveforms
must remain ignored and are not source deliverables.
