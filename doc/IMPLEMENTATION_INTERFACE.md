# Implementation interface

Auriga keeps the design technology independent. ASIC and FPGA implementation
lives in a separate repository,
[`auriga-impl`](https://github.com/arkhan91/auriga-impl), which checks this
repository out as a submodule at `auriga/` and builds on the contract below. This
page lists what the implementation side may rely on. Anything not listed here is
internal and may change.

Status: the contract is checked here by simulation and by
`python3 tools/filelist/test_filelist.py`. The implementation flows are verified in
their own repository, not here.

## What an implementation consumes

| Item | Where | Notes |
| --- | --- | --- |
| Chip top | `auriga_chip` in [`hw/auriga/rtl/`](../hw/auriga/rtl/auriga_chip.sv) | Pad vectors `pad_in_i`, `pad_out_o`, `pad_oe_ni_o` (active-low output enable); parameter `BOOT_ROM_INIT_FILE` |
| Pad list | [`auriga_chip_pkg`](../hw/auriga/rtl/auriga_chip_pkg.sv) | `NUM_PADS` (30) and the `PAD_*` indices; power pads are not in the vectors |
| SoC top | `auriga_soc` | Plain signal ports, for an FPGA board wrapper that does not need the pad vectors |
| Design filelists | `hw/*/…/*.f`, composed in [`hw/auriga/auriga.f`](../hw/auriga/auriga.f) and the lists it sits beside | One list per block, paths relative to the list, `-F` includes |
| Simulation / FPGA list | [`hw/auriga/auriga_sim.f`](../hw/auriga/auriga_sim.f) | The whole chip with the behavioral RAM array |
| Replaceable primitive | `auriga_ram_array` | Behavioral version in [`hw/memory/ram/rtl/`](../hw/memory/ram/rtl/auriga_ram_array.sv) listed only by [`memory_sim.f`](../hw/memory/memory_sim.f); [`memory.f`](../hw/memory/memory.f) leaves it out |
| Filelist expander | [`tools/filelist/filelist.py`](../tools/filelist/filelist.py) | Importable `expand()`; rejects missing, duplicated and looping entries |
| Firmware images | `sw/simple/*.mem` (built there) | For `BOOT_ROM_INIT_FILE` and testbenches |
| Chip-level testbench | [`hw/auriga/tb/tb_auriga_chip.sv`](../hw/auriga/tb/tb_auriga_chip.sv) | A model for how to resolve the pad vectors in an implementation testbench |

## What an implementation adds

- A **pad ring or board wrapper** that connects pad `n` to vector bit `n`, drives
  `pad_in_i`, and honours `pad_oe_ni_o`. Pad cells, supply pads and package mapping
  belong to the implementation.
- Optionally its own **`auriga_ram_array`** with the same module name, parameters
  and ports as the behavioral one, listed instead of `memory_sim.f`. Macro
  contents cannot be preloaded. The core-local TCMs (`auriga_core_tcm`, off by default) use
  the same primitive, once per fitted TCM with `DEPTH` = the TCM word count, so the Sky130
  array (1024 words, no init file) limits a TCM there to 1024 words.
- Constraints, floorplan, tool configuration and run outputs.

An implementation filelist therefore lists the design lists (the ones
`auriga_sim.f` includes, with `memory.f` rather than `memory_sim.f`), its RAM array
and its wrapper, in that order.

## Rules for this repository

- No pad cell, macro or technology name in `hw/`; no `ifdef` for a technology.
  `test_filelist.py` fails if a design source mentions `sky130`.
- Changing a pad index, an `auriga_ram_array` parameter or port, the name of a
  filelist, or the `auriga_chip`/`auriga_soc` ports is an interface change: update
  this page and the implementation repository in the same change.
- Implementation flows, run directories and tool outputs are not stored here.

## Using it from an implementation repository

```sh
git submodule add https://github.com/arkhan91/auriga auriga
git submodule update --init
```

Reference the design through the submodule, for example
`-F ../auriga/hw/interconnects/tilelink/tilelink.f` in a list under `asic/`. Pin
the submodule to a commit that passes `make -C hw/system/verilator_tb test` and
`python3 tools/filelist/test_filelist.py` here, and record the commit with every
implementation run.
