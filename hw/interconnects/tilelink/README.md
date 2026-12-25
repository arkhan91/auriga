# TileLink-UL infrastructure

Auriga's TileLink-UL package, crossbar, register adapter, core bridge and focused
testbenches. The implementation supports the limited single-beat profile in
[`doc/TILELINK_UL_PROFILE.md`](doc/TILELINK_UL_PROFILE.md); it is not a complete
TileLink implementation. How the SoC uses it:
[`doc/SOC_ARCHITECTURE.md`](../../../doc/SOC_ARCHITECTURE.md) and
[`doc/TILELINK_SOC_GUIDE.md`](../../../doc/TILELINK_SOC_GUIDE.md).

The profile includes a crossbar data-flow figure and request/response timing
waveforms. The editable architecture source is
[`doc/figures/tlul_crossbar.drawio`](doc/figures/tlul_crossbar.drawio); rendered
SVGs are embedded in
[`doc/TILELINK_UL_PROFILE.md`](doc/TILELINK_UL_PROFILE.md).
WaveDrom sources for all master/slave communication scenarios are in
[`doc/wavedrom/`](doc/wavedrom). Regenerate the committed SVGs from the
repository root with:

```sh
python3 tools/core_docs/render_waveforms.py
```

## RTL

[`tilelink.f`](tilelink.f) lists the sources in compile order.

| Source | Module | Purpose |
| --- | --- | --- |
| `rtl/tlul_pkg.sv` | `tlul_pkg` | Request/response types and opcode constants; compile first |
| `rtl/tlul_reg_adapter.sv` | `tlul_reg_adapter` | TileLink device to one-cycle register bus, with protocol checks and side-effect gating |
| `rtl/tlul_interconnect.sv` | `tlul_interconnect` | Crossbar: per-host address decode, per-device round-robin arbitration, parallel transfers, denied response for unmapped addresses |
| `rtl/tlul_core_bridge.sv` | `tlul_core_bridge` | Core instruction and data ports to two TileLink hosts; `flush_i` drops held responses and discards the response of a request in flight when the core is reset |

Memories, peripherals, the DMA and the platform are in `hw/memory/`,
`hw/peripherals/`, `hw/dma/` and `hw/system/`.

## Integration

The crossbar's host and device array order must match the base/mask arrays, and
every device window must be unique. Build with the filelist:

```sh
verilator --lint-only -F hw/interconnects/tilelink/tilelink.f --top-module tlul_interconnect
```

A custom composition can generate its fabric wrapper from JSON (named master and
device ports around `tlul_interconnect`), and the same description can generate an
address-map package, a C header and a Markdown map; see
[`doc/GENERATOR.md`](doc/GENERATOR.md):

```sh
python3 tools/tilelink_soc_generator/generate_tilelink_soc.py \
  hw/interconnects/tilelink/examples/auriga_custom_soc.json \
  --output build/auriga_custom_tlul_fabric.sv \
  --driver-header build/auriga_custom_tilelink_regs.h
```

For a master, connect its `tl_h2d_t` request to `master_<name>_tl_i` and
`master_<name>_tl_o` to its response. For a device, connect `device_<name>_tl_o`
to its request and its response to `device_<name>_tl_i`. The generator creates the
bus wrapper, not the module instances or a complete SoC top; `auriga_tlul_soc` and
`auriga_soc` are the worked example.

## Verification

```sh
make -C hw/memory/verilator_tb test
```

Runs the interconnect (routing, denied responses, parallel transfers, response
isolation, round-robin fairness), the register adapter, the core bridge, the
generated fabric and the generator unit tests, plus the memory tests. Build output
goes to `hw/memory/verilator_tb/build/`.
