# TileLink SoC Generator

`tools/tilelink_soc_generator/generate_tilelink_soc.py` turns a JSON
description of the bus endpoints, address map, and optional registers into a
SystemVerilog wrapper around `tlul_interconnect`. It can also generate a C
driver header with device base addresses, sizes, and register offsets. It
creates the fabric connection shell, not the arbitrary master/device RTL
instances, peripheral register RTL, or complete system top.

## Generate the wrapper

From the repository root:

```sh
python3 tools/tilelink_soc_generator/generate_tilelink_soc.py \
  hw/interconnects/tilelink/examples/auriga_custom_soc.json \
  --output build/auriga_custom_tlul_fabric.sv \
  --driver-header build/auriga_custom_tilelink_regs.h
```

The output module name is `<soc.name>_tlul_fabric`. If `--output` is omitted,
the generator writes `<soc.name>_tlul_fabric.sv` to the current directory.
Generated source is deterministic for a given configuration and may be
re-created at any time; edit the JSON source, not the generated RTL.

## Configuration fields

The example file is the canonical complete configuration. The same register
metadata drives the fabric's address windows and the optional C header.

| Field | Required | Description |
| --- | --- | --- |
| `schema_version` | yes | Currently `1`. |
| `soc.name` | yes | SystemVerilog identifier used to name the generated fabric module. |
| `soc.description` | no | Human-readable description. |
| `soc.clock` | yes | Clock metadata; currently requires `port: "clk_i"` and a positive integer `frequency_hz`. |
| `soc.reset` | yes | Reset metadata; currently requires asynchronous active-low `port: "arst_ni"`. |
| `bus.protocol` | yes | Must be `TileLink-UL`. |
| `bus.data_width` | yes | Must be 32 for the current RTL. |
| `bus.source_width` | yes | Must be 4 for the current RTL. |
| `masters[]` | yes | One to sixteen named hosts. Each entry has `name`, `module`, `instance`, `tilelink.request_port`, and `tilelink.response_port`; `role` and `parameters` are optional. |
| `slaves[]` | yes | One to sixteen devices. Each entry has `name`, `module`, `instance`, `tilelink.request_port`, `tilelink.response_port`, `base`, and `size`; `description`, `parameters`, and `registers` are optional. |
| `slaves[].registers[]` | no | Optional register metadata: unique `name`, aligned `offset`, and non-empty `access` string. Offsets are relative to the device base. |

Address and size values can be JSON integers or quoted strings in decimal or
`0x` hexadecimal notation. Device windows must have a power-of-two size of at
least four bytes, be aligned to their size, fit in the 32-bit address space,
and not overlap. Register offsets must be word-aligned and fit completely
inside their device's window. Parameters are metadata for the user to apply
when instantiating the module; the generated fabric does not interpret module
parameter values.

Every `name`, `module`, and `instance` is checked as a SystemVerilog
identifier. Endpoint names must be unique within their respective master or
device lists. Master and device names may match each other.

## Generated connections

The generated top has `clk_i` and active-low asynchronous `arst_ni` inputs.
For every master called `cpu_instruction`, it exposes:

```systemverilog
input  tlul_pkg::tl_h2d_t master_cpu_instruction_tl_i,
output tlul_pkg::tl_d2h_t master_cpu_instruction_tl_o
```

For every device called `main_ram`, it exposes:

```systemverilog
output tlul_pkg::tl_h2d_t device_main_ram_tl_o,
input  tlul_pkg::tl_d2h_t device_main_ram_tl_i
```

Here `_tl_i` carries the endpoint's outgoing request (A channel and D-ready),
and `_tl_o` carries its incoming response (A-ready and D channel). This
direction follows the endpoint: master requests enter the fabric, while
device requests leave it.

For a `tlul_core_bridge` instance, connect `inst_tl_o` to the generated
instruction master `_tl_i` and the instruction master `_tl_o` to `inst_tl_i`.
Connect the data TileLink pair in the same way. For a TileLink RAM or
peripheral, connect its `host_i` to the generated device `_tl_o` and its
`device_o` to the generated device `_tl_i`.

Compile in dependency order:

```sh
verilator --lint-only --top-module auriga_custom_tlul_fabric \
  hw/interconnects/tilelink/rtl/tlul_pkg.sv \
  hw/interconnects/tilelink/rtl/tlul_interconnect.sv \
  build/auriga_custom_tlul_fabric.sv
```

Then include the master and device RTL sources when compiling the user's
system top. Use `auriga_tlul_soc` when the built-in core, CRU, optional cache,
and standard DMA/device-array integration is desired; use the generated
fabric wrapper when assembling a custom module composition.

Validate the example and the generator's rejection cases with:

```sh
python3 tools/tilelink_soc_generator/test_generate_tilelink_soc.py
```
