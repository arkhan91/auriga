# AURIGA Common RTL Library

`hw/common/rtl/` contains reusable SystemVerilog blocks for synchronization,
storage, datapaths, control, and SoC interconnect. Module interfaces,
parameters, and implementation details are documented in each RTL source file.
This page is the quick reference to the library and its test entry points.

## Build and test

The Verilator testbenches live beside the ModelSim benches:

```sh
make -C hw/common/verilator_tb test
make -C hw/common/verilator_tb test MODULE=cdc_gray_ptr
make -C hw/common/verilator_tb wave MODULE=cdc_gray_ptr
make -C hw/common/verilator_tb modules
```

`make test` builds and runs the complete Verilator suite. Each module selector
executes the bench that exercises that module; related modules may share a
bench. `make wave` runs the selected bench and opens its VCD in GTKWave.
Generated files are placed under `hw/common/verilator_tb/build/`.

The ModelSim-compatible testbenches and their Makefile are in `tb/`.

## Module reference

| Module | Description |
| --- | --- |
| `address_decoder` | Decodes addresses against the built-in slave map and produces chip-select, match status, and local offset. |
| `apb_interconnect_lite` | APB-oriented interconnect wrapper that routes peripheral transactions through the common bus fabric. |
| `async_ff` | Transfers a held multi-bit value from a write clock domain into a read clock domain using a request/acknowledge handshake. |
| `async_ff_en` | Samples an enabled data stream across two clock domains. |
| `async_ff_en_ack` | Enabled data-stream crossing with an acknowledgement output. |
| `async_fifo` | Dual-clock FIFO with independent read and write interfaces and synchronized pointers. |
| `bin_to_gray` | Converts a binary value to its Gray-code representation. |
| `bus_interconnect` | Selects and routes requests between bus masters and addressed slave interfaces. |
| `bus_sync` | Transfers a data word between clock domains using a request-toggle and return-acknowledge handshake. |
| `cdc_data_stable` | Captures source data after a synchronized valid indication and a destination-domain stabilization interval. |
| `cdc_gray_ptr` | Converts a binary write pointer to Gray code and synchronizes pointer values across clock domains. |
| `cdc_handshake` | Synchronizes a request and response level around a multi-bit data transfer. |
| `cdc_pulse_sync` | Stretches a source event, synchronizes it, and emits a destination-domain pulse. |
| `clk_switch` | Selects between two clocks using a controlled switching circuit. |
| `clock_mux` | Selects one clock from a parameterized vector of clock inputs. |
| `counter` | Configurable-width up/down counter with synchronous load and overflow output. |
| `counter_up` | Enabled up-counter with configurable width and wrap behavior. |
| `counter_val` | Counter with configurable terminal depth, direction, and load input. |
| `crc` | Combinational MSB-first CRC update for one configurable-width data word and polynomial. |
| `demux` | Routes one input value to the selected output lane. |
| `demux_pipe` | Registers a demultiplexed data-and-valid result for a configurable latency. |
| `dp_memory` | Synchronous dual-port memory with independent access ports. |
| `edge_detector` | Synchronizes an input and indicates rising edges, falling edges, or transitions. |
| `fifo_scd` | Single-clock FIFO with write/read controls and status outputs. |
| `gray_to_bin` | Converts a Gray-coded value back to binary. |
| `instruction_buffer` | Small addressable storage block for instruction or data buffering. |
| `lfsr` | Polynomial-parameterized Fibonacci LFSR with configurable seed, output width, enable, and asynchronous reset. |
| `multi_address_decoder` | Compares an address against run-time supplied base addresses and masks. |
| `mux` | Combinationally selects one input lane. |
| `mux_controller` | Arbitrates valid input lanes and routes the granted data and ready handshake. |
| `mux_pipe` | Selects a data lane and registers the result for a configurable latency. |
| `parity_checker` | Generates the expected even/odd parity bit and flags a received parity mismatch. |
| `priority_arbiter` | Generates a grant for active requests using fixed-priority or round-robin arbitration. |
| `pulse_sync` | Transfers a pulse between clock domains using a toggle-based synchronization scheme. |
| `reset_sync` | Asserts reset asynchronously and synchronizes reset release independently in each clock domain. |
| `rv_pipeline` | Configurable-depth elastic ready/valid data pipeline with backpressure support. |
| `sram` | Synchronous single-port RAM with parameterized data and address widths. |
| `sync_ff` | Synchronizes a single-bit signal through a configurable flip-flop chain. |

## Testbench coverage

The Verilator suite groups tests by behavior rather than compiling every RTL
source into every test:

| Bench | Main coverage |
| --- | --- |
| `tb_datapath` | Binary/Gray conversion, mux, and demux selection |
| `tb_sequential` | Counter enable/wrap and synchronizer reset/latency |
| `tb_async_ff` | Asynchronous data transfer and reset behavior |
| `tb_cdc_modules` | Gray-pointer synchronization, counted pulse delivery, request/response handshake, and stable-data capture |
| `tb_sync_modules` | Dual-clock data transfer, synchronizer latency, and one-cycle edge events |
| `tb_control_extra` | Terminal counter, clock selection/switching, pulse sync, and reset release |
| `tb_buffer_extra` | Pipelined mux/demux, mux arbitration, and buffer read/write |
| `tb_cdc_extra` | Enabled CDC streams, acknowledgment, and bus handshake |
| `tb_memory_extra` | Async FIFO, single-clock FIFO, SRAM, and dual-port memory |
| `tb_apb_extra` | APB-style request routing and ready response |
| `tb_arbiter_extra` | Up/down/load/overflow counter behavior and fixed-priority grant selection |
| `tb_soc_extra` | Static and run-time configurable address decoding |
| `tb_utility_extra` | LFSR reset state and sequence advancement |
| `tb_crc_parity_pipeline` | CRC-8/ATM reference vector, parity fault detection, and elastic pipeline latency/backpressure/order |

All benches use self-checking assertions and write `wave.vcd` when tracing is
enabled. Run a focused test with `make test MODULE=<module>` or
`make test_<module>`. Use `make clean` to remove generated build files.
