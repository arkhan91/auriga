# TileLink-UL Infrastructure

This directory contains Auriga's TileLink-UL package, shared interconnect,
core bridge, and focused testbenches. The implementation supports the limited
single-beat profile described in [`doc/TILELINK_UL_PROFILE.md`](doc/TILELINK_UL_PROFILE.md);
it is not a complete TileLink implementation.

## RTL modules

| Source | Module | Purpose |
| --- | --- | --- |
| `rtl/tlul_pkg.sv` | `tlul_pkg` | Shared request/response types and opcode constants. Compile this first. |
| `rtl/tlul_interconnect.sv` | `tlul_interconnect` | Address decode, round-robin host arbitration, and response routing. |
| `rtl/tlul_core_bridge.sv` | `tlul_core_bridge` | Converts the core's instruction and data memory ports into two TileLink hosts. |
| [`tools/tilelink_soc_generator/generate_tilelink_soc.py`](../../../tools/tilelink_soc_generator/generate_tilelink_soc.py) | `generate_tilelink_soc.py` | Validates a JSON SoC description and generates a named-port fabric wrapper and optional C driver register header. |

TileLink memory devices, peripherals, the optional cache, and the integrated
SoC top are maintained in their respective directories:
`hw/memory/`, `hw/peripherals/`, `hw/dma/`, and `hw/system/`.

## Integration

Compile `rtl/tlul_pkg.sv` before modules that use `tlul_pkg` types. A minimal
fabric build then includes `rtl/tlul_interconnect.sv` and the selected device
RTL. The interconnect's host and device array order must match the corresponding
configuration arrays. Each device address window must be unique.

### Generate a configurable fabric

Describe each bus master and device in
[`examples/auriga_custom_soc.json`](examples/auriga_custom_soc.json). A master
entry records its module, instance, and bus role. A device entry additionally
records its TileLink request/response port names, base/size window, module
parameters, and optional register map.
Generate a SystemVerilog wrapper with named TileLink master and device ports,
and a C header with device base addresses and register offsets:

```sh
python3 tools/tilelink_soc_generator/generate_tilelink_soc.py \
  hw/interconnects/tilelink/examples/auriga_custom_soc.json \
  --output build/auriga_custom_tlul_fabric.sv \
  --driver-header build/auriga_custom_tilelink_regs.h
```

Compile the package, interconnect, generated wrapper, and the RTL for the
selected master/device modules. For a master, connect its outgoing
`tl_h2d_t` request to `master_<name>_tl_i` and connect
`master_<name>_tl_o` to its incoming `tl_d2h_t` response. For a device, connect
`device_<name>_tl_o` to its incoming `tl_h2d_t` request and connect its outgoing
`tl_d2h_t` response to `device_<name>_tl_i`. The JSON describes module
instances and register maps for the integrator; the generator creates the bus
wrapper, not arbitrary user modules, peripheral register RTL, or a complete
SoC top. The optional driver header contains device base addresses and
register offsets; each peripheral RTL remains responsible for implementing
its registers.

The generator rejects overlapping or misaligned address windows, invalid
register offsets, duplicate names, unsupported bus widths, and configurations
outside the interconnect's 1-16 master/device limits. See
[`doc/GENERATOR.md`](doc/GENERATOR.md) for the configuration reference and
integration example.

For a processor-based system, include `rtl/tlul_core_bridge.sv` and connect its
instruction and data TileLink ports as separate hosts to the fabric. For the
complete core, cache, CRU, and device-port wiring, see
[`hw/system/rtl/auriga_tlul_soc.sv`](../../system/rtl/auriga_tlul_soc.sv) and
the [SoC integration guide](../../../docs/TILELINK_SOC_GUIDE.md).

## Verification

The focused TileLink tests are run from the memory test Makefile, which also
tests the TileLink RAM, ROM, TCM, and cache:

```sh
make -C hw/memory/verilator_tb tb_tlul_interconnect
make -C hw/memory/verilator_tb tb_tlul_core_bridge
make -C hw/memory/verilator_tb test
python3 tools/tilelink_soc_generator/test_generate_tilelink_soc.py
```

Build outputs are kept under `hw/memory/verilator_tb/build/`.
