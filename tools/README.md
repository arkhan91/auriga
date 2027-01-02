# Auriga SoC Tools

This directory is the home for utilities that support workflows across the
Auriga SoC, rather than one specific hardware or software subsystem.

Organize tools by purpose:

- `tilelink_soc_generator/` generates, from one SoC JSON description, the
  address-map package, the C register header, a Markdown address map and an
  optional TileLink fabric wrapper (and checks they are current).
- `filelist/` expands the Verilator-style `.f` filelists that every flow shares,
  and rejects missing, duplicated or looping entries. The lists are generated from
  `filelist/filelists.json` by `../scripts/gen_sv_filelist.py`.
- `reggen/` works from the `*_regs.json` register specs; see [Register tools](#register-tools).
- `core_docs/` generates the instruction and CSR boxes of the core reference pages
  (`hw/core/doc/isa_reference.md`, `csr_reference.md`) from one table and checks every
  encoding against the GNU assembler (`gen_reference.py`), and renders the WaveDrom
  sources in `hw/core/doc/wavedrom/` and
  `hw/interconnects/tilelink/doc/wavedrom/` to SVG (`render_waveforms.py`).
- Add other SoC-wide tools in similarly named directories when needed.

## Register tools

```bash
python3 tools/reggen/gen_regs.py hw/dma/data/dma_regs.json --validate-only
python3 tools/reggen/gen_regs.py hw/dma/data/dma_regs.json --rtl-dir build/reg/rtl --doc-dir build/reg/doc --sw-dir build/reg/sw
python3 tools/reggen/inspect_regs.py hw/system/data/syscon_regs.json --search reset --base 0xF0000000
python3 tools/reggen/merge_soc_map.py --out-dir build/soc_map --ipxact
python3 tools/reggen/test_reggen.py
```

- `gen_regs.py` validates a spec against `reggen.schema.json` and the checks in
  `regspec.py` (offsets, overlaps, field ranges, reset values, access rules,
  generated-name collisions) and writes nothing if anything is wrong. It emits a
  TileLink register block (on `tlul_reg_adapter`), JSON, IP-XACT, Markdown and a C
  header.
- Access types are `RO`, `RW`, `WO`, `W1C`/`RW1C` (write 1 to clear; hardware sets,
  set wins) and `W1S` (write 1 to set; hardware clears, software wins). The block's
  hardware interface is described at the top of `gen_regs.py`.
- The RTL in the repository still has hand-written registers; the generated blocks
  are not instantiated by the SoC.
- `inspect_regs.py` shows a spec as `--format table|md|json`, filtered by `--reg`
  or `--search`, with absolute addresses when `--base` is given.
- `merge_soc_map.py` combines `hw/auriga/data/auriga_soc.json` with every register
  map into `soc_map.json`, `soc_map.md`, `soc_map.h` and, with `--ipxact`,
  `soc_map_ipxact.xml`.

Keep generated outputs in the existing build directories, not alongside tool
sources. Add a short README beside tools when their usage or dependencies need
explanation.

Existing general build and maintenance scripts remain in the repository's
`scripts/` directory. Tools that generate SoC infrastructure belong here;
subsystem RTL, examples, and protocol documentation remain with their
subsystems.
