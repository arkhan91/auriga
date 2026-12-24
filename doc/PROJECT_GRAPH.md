# Auriga Project Graph

This graph summarizes the current RTL integration and the main firmware
verification paths. It is based on the instantiated modules in
`hw/system/rtl/auriga_tlul_soc.sv`; the core's focused regressions do not
establish complete ISA compliance.

## Core pipeline

```mermaid
flowchart LR
    IF["Fetch<br/>core_fetch"] --> ID["Decode<br/>core_decoder_rv32m"]
    ID --> EX["Execute<br/>core_execution"]
    EX --> MEM["Memory<br/>core_mem"]
    MEM --> WB["Writeback<br/>core_writeback"]
    BP["core_branch_predictor"] -. "prediction" .-> IF
    EX -. "outcome, redirect" .-> BP
    EX --> ALU["alu"]
    EX --> MD["mul_div_unit"]
    ID -. "register operands" .-> EX
    FWD["forwarding_unit"] -. "operand forwarding" .-> EX
    HAZ["hazard_detection_unit"] -. "stall control" .-> ID
    HAZ -. "stall control" .-> IF
    CSR["csr_unit"] <--> EX
    CSR -. "trap / return control" .-> IF
    MEM --> DPORT["Data-memory port"]
    IF --> IPORT["Instruction-memory port"]
```

`core` instantiates these pipeline stages and control units. The branch predictor is
built when `BTB_ENTRIES` is not zero (the `medium` profile and above); execute checks
every prediction and redirects fetch when one is wrong. The legacy
compressed-decoder, branch-predictor and pipeline-manager sources were removed;
the core has no compressed instruction path.

## SoC integration

The module hierarchy, bus topology, interrupt and reset flow are drawn in
[SOC_ARCHITECTURE.md](SOC_ARCHITECTURE.md); this page keeps the core pipeline
and the verification paths.

```mermaid
flowchart LR
    subgraph CPU["auriga_core_complex"]
        CORE["core"]
        JTAG["auriga_jtag_debug"]
        CORE <-->|"halt / resume / step, GPR and CSR access"| JTAG
        BRIDGE["tlul_core_bridge"]
        CACHE["tlul_cache<br/>(optional data path)"]
        CORE -->|"instruction"| BRIDGE
        CORE -->|"data"| SELECT{"ENABLE_DCACHE"}
        SELECT -->|"disabled"| BRIDGE
        SELECT -->|"enabled"| CACHE
    end

    BRIDGE -->|"host 0 instruction, host 1 data"| FABRIC["tlul_interconnect<br/>(crossbar)"]
    CACHE -->|"host 1, with cache"| FABRIC
    DMA["tlul_dma host port"] -->|"host 2"| FABRIC

    FABRIC -->|"slot 0"| SYSCON["auriga_syscon"]
    FABRIC -->|"slot 1"| IRQ["auriga_irq_ctrl"]
    SYSCON -->|"core / system / peripheral reset"| CORE
    SYSCON -->|"software interrupt"| CORE
    IRQ -->|"machine external interrupt"| CORE
    FABRIC <-->|"slots 2.. external devices"| DEVS["memory subsystem,<br/>peripheral subsystem,<br/>DMA control"]
```

`auriga_tlul_soc` (the platform) owns the core complex, the system controller,
the interrupt controller and the crossbar. `auriga_soc` adds the memory
subsystem, the peripheral subsystem and the DMA in their device slots, using the
generated address map; `auriga_chip` adds the pin-function mux and presents pad
vectors; the ASIC top, which holds the pad cells, is in the
[`auriga-impl`](https://github.com/arkhan91/auriga-impl) repository. The crossbar lets transfers between different
host/device pairs run in parallel, with one request outstanding per host and per
device. The cache stays disabled because it is not coherent with DMA.

## Firmware and verification paths

```mermaid
flowchart LR
    SRC["C / assembly firmware"] --> GCC["RISC-V GCC + linker"]
    GCC --> ELF["ELF"]
    ELF --> OBJCOPY["objcopy"]
    OBJCOPY --> BIN["Binary image"]
    BIN --> CONV["hex_to_mem.py"]
    CONV --> IMAGE[".mem image"]

    IMAGE --> EMU["Verilator emulator / core harness"]
    IMAGE --> PLAT_TB["tb_auriga_soc_smoke<br/>(platform + testbench RAM)"]
    PLAT_TB --> PLAT["auriga_tlul_soc"]
    IMAGE --> SOC_TB["tb_auriga_soc<br/>+test=smoke / +test=irq"]
    SOC_TB --> SOC["auriga_soc"]
    SOC --> ONCHIP["ROM / RAM / scratch RAM, peripherals,<br/>DMA, interrupt controller<br/>(core-local ITCM/DTCM inside the core complex)"]
    IMAGE --> CHIP_TB["tb_auriga_chip"]
    CHIP_TB --> CHIP["auriga_chip<br/>(pad vectors)"]
    CORE_TB["core testbenches and ISA tests"] --> CORE["core with testbench memories"]
```

The emulator harness and the SoC testbenches are separate verification paths. The
platform smoke testbench supplies a `tlul_ram` and loads a firmware image through
`+firmware`; `tb_auriga_soc` runs firmware on the full SoC and `+test=irq` runs
the interrupt firmware (DMA through the interrupt controller, machine timer and
software interrupts). The chip test runs the SoC smoke firmware through the
`auriga_chip` pad vectors and checks the JTAG/UART pad routing.

## Source map

| Area | Main source location |
| --- | --- |
| Core pipeline | `hw/core/rtl/` |
| Platform, core complex, system controller, interrupt controller | `hw/system/rtl/` |
| SoC, chip, I/O mux, generated address map and testbench | `hw/auriga/` |
| ASIC and FPGA flows, pad ring, technology RAM array, constraints | separate [`auriga-impl`](https://github.com/arkhan91/auriga-impl) repository |
| TileLink-UL package, crossbar, register adapter and core bridge | `hw/interconnects/tilelink/rtl/` |
| Memories, cache and memory subsystem | `hw/memory/` |
| JTAG debug | `hw/debug/jtag/rtl/` |
| DMA | `hw/dma/rtl/` |
| Peripherals and peripheral subsystem | `hw/peripherals/` |
| Address-map generator and filelist tool | `tools/` |
| Firmware examples, generated register header and linker script | `sw/simple/`, `sw/include/` |
| Emulator harness | `emulator/` |
| SoC and core testbenches | `hw/system/tb/`, `hw/auriga/tb/`, `hw/core/tb/` |

For build commands, see [BUILD.md](BUILD.md). For the TileLink interface,
address mapping, and SoC composition details, see
[TILELINK_SOC_GUIDE.md](TILELINK_SOC_GUIDE.md). For RTL-to-GDS and FPGA
implementation, see [IMPLEMENTATION_INTERFACE.md](IMPLEMENTATION_INTERFACE.md)
and the separate [`auriga-impl`](https://github.com/arkhan91/auriga-impl) repository.
