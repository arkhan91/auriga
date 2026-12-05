# Auriga documentation

This is the single project-wide documentation directory. Start here to find
the overview, build instructions, architecture notes, verification guidance,
and hardware/implementation references. Module-level READMEs next to source
remain the authoritative interface and behavior references for those blocks.

## Start here

| Topic | Document |
| --- | --- |
| Project overview | [Repository README](../README.md) |
| Full build commands and prerequisites | [Build guide](BUILD.md) |
| Core integration instructions | [Core README](../hw/core/README.md) |
| Core architecture and implementation contract | [Core design specification](../hw/core/doc/RV32IMCSR_SPEC.md) |
| Core verification scope and evidence | [Core verification specification](../hw/core/doc/CORE_VERIFICATION_SPEC.md) |
| Historical implementation snapshot | [Implementation summary](IMPLEMENTATION_SUMMARY.md) |
| SoC integration, address map, and bus profile | [TileLink SoC guide](TILELINK_SOC_GUIDE.md) |
| Clock and reset behavior | [System/CRU guide](../hw/system/doc/README.md) |
| DMA interface and programming model | [DMA specification](../hw/dma/doc/TLUL_DMA_SPEC.md) |
| Project directory layout | [Structure guide](STRUCTURE.md) |
| Contribution workflow | [Contributing](CONTRIBUTING.md) |
| RTL, SoC, and firmware relationships | [Project graph](PROJECT_GRAPH.md) |

## Subsystem and flow references

- [Auriga wrapper integration guide](../hw/auriga/doc/README.md)
- [CPU core README](../hw/core/README.md) and [core specification](../hw/core/doc/RV32IMCSR_SPEC.md)
- [TileLink implementation README](../hw/interconnects/tilelink/README.md), [protocol profile](../hw/interconnects/tilelink/doc/TILELINK_UL_PROFILE.md), and [generator guide](../hw/interconnects/tilelink/doc/GENERATOR.md)
- [DMA README](../hw/dma/doc/README.md) and [DMA specification](../hw/dma/doc/TLUL_DMA_SPEC.md)
- [Software README](../sw/README.md)
- [Emulator README](../emulator/README.md)
- [Implementation flows](../implementation/README.md), [ASIC flow](../implementation/asic/README.md), and [FPGA flow](../implementation/fpga/README.md)

Links in this index are relative to this file and point to the checked-in
source documentation. Verification results must be read with the scope and
limitations stated by each test and flow.
