# Auriga documentation

Use this index to find project-wide guides. Subsystem READMEs and specifications
remain the authoritative references for RTL behavior, interfaces, and verification.

## Choose a task

| I want to... | Start with |
| --- | --- |
| Understand the repository | [Project overview](../README.md) |
| Locate files and documentation | [Repository structure](STRUCTURE.md) |
| Build or run a simulation | [Build guide](BUILD.md) |
| Understand the SoC architecture | [SoC architecture](SOC_ARCHITECTURE.md) |
| Use or extend the TileLink fabric | [TileLink SoC guide](TILELINK_SOC_GUIDE.md) |
| Trace RTL, firmware, and test relationships | [Project graph](PROJECT_GRAPH.md) |
| Integrate or modify hardware | [Core README](../hw/core/README.md), [system README](../hw/system/doc/README.md), or [subsystem index](../hw/) |
| Review verification scope | [Core verification specification](../hw/core/doc/verify_spec.md) |
| Run software or firmware | [Software README](../sw/README.md) and [emulator README](../emulator/README.md) |
| Prepare ASIC or FPGA implementation | [Implementation interface](IMPLEMENTATION_INTERFACE.md) and the [`auriga-impl`](https://github.com/arkhan91/auriga-impl) repository |
| Contribute changes | [Contributing guide](CONTRIBUTING.md) |

## Core and SoC references

- Core: [integration README](../hw/core/README.md),
  [design specification](../hw/core/doc/riscv_spec.md),
  [instruction set](../hw/core/doc/isa_reference.md), [CSRs](../hw/core/doc/csr_reference.md),
  and [verification specification](../hw/core/doc/verify_spec.md)
- SoC: [architecture](SOC_ARCHITECTURE.md), [chip and pad map](../hw/auriga/doc/README.md),
  [generated address map](../hw/auriga/doc/address_map.md),
  [system controller and interrupt controller](../hw/system/doc/README.md),
  and [memory](../hw/memory/doc/README.md)
- TileLink: [implementation README](../hw/interconnects/tilelink/README.md),
  [protocol profile](../hw/interconnects/tilelink/doc/TILELINK_UL_PROFILE.md),
  and [generator guide](../hw/interconnects/tilelink/doc/GENERATOR.md)
- DMA: [DMA README](../hw/dma/doc/README.md) and
  [programming specification](../hw/dma/doc/TLUL_DMA_SPEC.md)
- Implementation: [interface to implementation repositories](IMPLEMENTATION_INTERFACE.md);
  the ASIC and FPGA flows are in [`auriga-impl`](https://github.com/arkhan91/auriga-impl)

## Documentation rules

- Put subsystem interfaces and behavior in a README or `doc/` directory beside
  the relevant source.
- Keep [BUILD.md](BUILD.md) for repository-wide setup and reproducible commands.
- Link to source-backed status and test evidence; do not duplicate it.
- Move superseded reports to [archive/](archive/) and label them as historical.
- Generated build outputs and implementation artifacts are not source
  documentation.

## Archived material

Older implementation reports and quick references remain in
[archive/](archive/) for provenance. They are not maintained guidance and must
not override the subsystem documentation linked above.
