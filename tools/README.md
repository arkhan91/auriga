# Auriga SoC Tools

This directory is the home for utilities that support workflows across the
Auriga SoC, rather than one specific hardware or software subsystem.

Organize tools by purpose:

- `tilelink_soc_generator/` generates, from one SoC JSON description, the
  address-map package, the C register header, a Markdown address map and an
  optional TileLink fabric wrapper (and checks they are current).
- `filelist/` expands the Verilator-style `.f` filelists that every flow shares,
  and rejects missing, duplicated or looping entries.
- `core_docs/` generates the instruction and CSR boxes of the core reference pages
  (`hw/core/doc/isa_reference.md`, `csr_reference.md`) from one table and checks every
  encoding against the GNU assembler (`gen_reference.py`), and renders the WaveDrom
  sources in `hw/core/doc/wavedrom/` and
  `hw/interconnects/tilelink/doc/wavedrom/` to SVG (`render_waveforms.py`).
- Add other SoC-wide tools in similarly named directories when needed.

Keep generated outputs in the existing build directories, not alongside tool
sources. Add a short README beside tools when their usage or dependencies need
explanation.

Existing general build and maintenance scripts remain in the repository's
`scripts/` directory. Tools that generate SoC infrastructure belong here;
subsystem RTL, examples, and protocol documentation remain with their
subsystems.
