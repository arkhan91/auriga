# TileLink SoC generator

[`tools/tilelink_soc_generator/generate_tilelink_soc.py`](../../../../tools/tilelink_soc_generator/generate_tilelink_soc.py)
turns one JSON description of a SoC (hosts, device address windows, register maps
and interrupts) into the pieces that must agree with each other. For Auriga itself,
run [`tools/socgen/gen_soc_top.py`](../../../../tools/README.md#soc-wiring), which
calls this generator and also writes the module instances and top-level wiring.

| Output | Flag | Used by |
| --- | --- | --- |
| Crossbar wrapper with named master/device ports | `--output` | custom compositions (RTL) |
| Address-map package (`<soc>_soc_map_pkg`) | `--package` | RTL: window bases, masks, device indices, interrupt numbers |
| C header | `--driver-header` | firmware: base addresses, register offsets, interrupt numbers |
| Markdown address map | `--doc` | people |
| Freshness check | `--check` | CI: fail if a generated file differs from the file on disk |

Generated files are deterministic; edit the JSON, not the output. It creates the
connection shell and the maps, not the module instances, register RTL or a
complete top.

## Auriga's own map

```sh
make -C hw/system/verilator_tb generate          # rewrite the SoC wiring and the three maps (gen_soc_top.py)
make -C hw/system/verilator_tb check-generated   # fail if any is out of date
```

These run the generator on [`hw/auriga/data/auriga_soc.json`](../../../auriga/data/auriga_soc.json)
and write `hw/auriga/rtl/auriga_soc_map_pkg.sv`, `sw/include/auriga_soc_regs.h` and
`hw/auriga/doc/address_map.md`. A custom SoC can use the same flags, for example:

```sh
python3 tools/tilelink_soc_generator/generate_tilelink_soc.py \
  hw/interconnects/tilelink/examples/auriga_custom_soc.json \
  --output build/auriga_custom_tlul_fabric.sv \
  --package build/auriga_custom_soc_map_pkg.sv \
  --driver-header build/auriga_custom_tilelink_regs.h \
  --doc build/auriga_custom_address_map.md
```

The output module name is `<soc.name>_tlul_fabric`. With no output flags the
generator writes `<soc.name>_tlul_fabric.sv` to the current directory.

## Configuration fields

Two schema versions are accepted. Version 1 is the original fabric description;
version 2 adds the fields marked below. Version 1 files that use a version 2 field
are rejected.

| Field | Required | Description |
| --- | --- | --- |
| `schema_version` | yes | `1` or `2` |
| `soc.name` | yes | Identifier; names the generated module and package |
| `soc.description` | no | Free text |
| `soc.version` | no (2) | `"major.minor.patch"`, each at most 255; becomes `SOC_VERSION` |
| `soc.clock` | yes | `port: "clk_i"` and a positive integer `frequency_hz` |
| `soc.reset` | yes | Asynchronous active-low `port: "arst_ni"` |
| `bus` | yes | `protocol: "TileLink-UL"`, `data_width: 32`, `source_width: 4` |
| `masters[]` | yes | 1-16 hosts, in fabric order: `name`, `module`, `instance`, `tilelink.request_port`, `tilelink.response_port`; optional `role`, `parameters` |
| `slaves[]` | yes | 1-16 devices, in fabric order: the same fields plus `base`, `size`; optional `description`, `parameters`, `registers` |
| `slaves[].internal` | no (2) | `true` for a device owned by the platform (not in the external device arrays) |
| `slaves[].register_map` | no (2) | Path, relative to the SoC file, to a register-map JSON whose `registers` are merged in |
| `slaves[].registers[]` | no | `name`, word-aligned `offset`, non-empty `access`, optional `reset`; optional `count` and `stride` for an array of registers |
| `irqs[]` | no (2) | `name` and exactly one of `id` (a controller source number, 1..31) or `route` (a direct connection); ids must be consecutive from 1 |
| `slaves[].irqs` | no (2) | `{module port: interrupt name}`; a name not in `irqs[]` is appended with the next free id |

`generate`, `pins`, `tie`, `clock_domain` on a slave, `clock_domains` and `irqs[].source`
are read by [`gen_soc_top.py`](../../../../tools/README.md#soc-wiring).

Addresses and sizes are JSON integers or strings in decimal or `0x` hexadecimal.
Windows are power-of-two sized (at least four bytes), aligned to their size, inside
the 32-bit space and non-overlapping across **all** devices, internal and external.
Registers must fit their window, and names and offsets must be unique. Every
`name`, `module` and `instance` is checked as an identifier; names are unique per
list.

## Generated package

For `soc.name = auriga` the package is `auriga_soc_map_pkg` and contains
`SOC_VERSION`, `NUM_HOSTS`, `NUM_INTERNAL_DEVICES`, `NUM_DEVICES` (external),
`NUM_IRQ_SOURCES`; `HOST_<NAME>` indices; for each internal device
`<NAME>_BASE`, `_SIZE`, `_MASK`; for each external device also `<NAME>_INDEX`; the
functions `device_base(index)` and `device_mask(index)` over the external devices;
and `IRQ_<NAME>` for each numbered interrupt. Colliding names are rejected.

## Generated C header

Per device: `<SOC>_<DEVICE>_BASE_ADDR` and `_SIZE`; per register
`..._OFFSET` and `..._ADDR`; for a register array `..._OFFSET`, `..._COUNT` and
`..._STRIDE`; and `<SOC>_NUM_IRQ_SOURCES` and `<SOC>_IRQ_<NAME>`.

## Generated fabric

The wrapper has `clk_i` and `arst_ni`. A master `cpu_instruction` becomes
`master_cpu_instruction_tl_i` (its request) and `_tl_o` (its response); a device
`main_ram` becomes `device_main_ram_tl_o` (its request) and `_tl_i` (its
response). Compile in dependency order and add the master and device RTL:

```sh
verilator --lint-only --top-module auriga_custom_tlul_fabric -F hw/interconnects/tilelink/tilelink.f \
  build/auriga_custom_tlul_fabric.sv
```

## Tests

```sh
python3 tools/tilelink_soc_generator/test_generate_tilelink_soc.py
```

30 tests: the original validation cases, schema 2 features and their rejections,
deterministic output, the committed Auriga outputs being current, `--check`
detecting an edited or missing file, and the register offsets in the system
controller, interrupt controller and DMA RTL (`OFF_*`) being equal to their
register-map JSON.
