# Auriga skill categories

The Auriga skills are organized by hardware scope. Choose the narrowest skill
that matches the task and escalate to SoC skills when cross-block behavior is
part of the change.

## Module-level skills

Use these for one isolated block, its local interfaces, its local registers,
or its focused verification environment.

| Skill | Responsibility |
| --- | --- |
| `auriga-module-bringup` | Coordinate a block from contract through RTL, focused DV, and documentation |
| `auriga-rtl-design` | Implement or review synthesizable SystemVerilog for one module |
| `auriga-module-regmap-dv` | Synchronize JSON registers, bus RTL, software headers, and focused DV |
| `auriga-module-dv` | Build or run an isolated module-level RTL/UVM environment |
| `auriga-docs` | Document module behavior and module-level verification |

## SoC-level skills

Use these when multiple blocks, global address maps, clocks/resets, wrappers,
pads, firmware boot, or system verification are involved.

| Skill | Responsibility |
| --- | --- |
| `auriga-soc-integration` | Compose and verify the SoC: hierarchy, generated address map and interrupts, file lists, clocks/resets, DMA, pads, and the design/implementation-repository split |
| `auriga-uvm-verify` | Build SoC or module UVM environments; use explicit cross-block scope for system tests |
| `auriga-docs` | Document system composition, boot, and implementation status |

## Routing rule

- A peripheral, core block, datapath, or register only: use a module skill.
- Multiple blocks or a top/wrapper: use `auriga-soc-integration`.
- UVM for one DUT: use `auriga-module-dv` and optionally `auriga-uvm-verify`.
- UVM across the SoC or firmware: use `auriga-soc-integration` plus
  `auriga-uvm-verify`.
- Documentation only: use `auriga-docs`, with module or SoC structure selected
  by the target.
