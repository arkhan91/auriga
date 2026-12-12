# Auriga SoC Tools

This directory is the home for utilities that support workflows across the
Auriga SoC, rather than one specific hardware or software subsystem.

Organize tools by purpose:

- `tilelink_soc_generator/` generates, from one SoC JSON description, the
  address-map package, the C register header, a Markdown address map and an
  optional TileLink fabric wrapper (and checks they are current).
- `filelist/` expands the Verilator-style `.f` filelists that every flow shares,
  and rejects missing, duplicated or looping entries.
- Add other SoC-wide tools in similarly named directories when needed.

Keep generated outputs in the existing build directories, not alongside tool
sources. Add a short README beside tools when their usage or dependencies need
explanation.

Existing general build and maintenance scripts remain in the repository's
`scripts/` directory. Tools that generate SoC infrastructure belong here;
subsystem RTL, examples, and protocol documentation remain with their
subsystems.
