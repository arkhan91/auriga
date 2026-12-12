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

`core` instantiates these pipeline stages and control units. The legacy
compressed-decoder, branch-predictor and pipeline-manager sources were removed;
the core has no compressed or predicted-branch path.

## SoC integration

```mermaid
flowchart LR
    subgraph CPU["RV32IM core"]
        CORE["core"]
        JTAG["auriga_jtag_debug"]
        CORE <-->|"halt / resume, PC and GPR access"| JTAG
    end

    subgraph HOSTS["TileLink-UL host side"]
        BRIDGE["tlul_core_bridge"]
        CACHE["tlul_cache<br/>(optional data path)"]
        DMA["External DMA master ports"]
    end

    CORE -->|"instruction request / response"| BRIDGE
    CORE -->|"data request / response"| SELECT{"ENABLE_DCACHE"}
    SELECT -->|"disabled"| BRIDGE
    SELECT -->|"enabled"| CACHE
    BRIDGE -->|"instruction host 0"| FABRIC["tlul_interconnect"]
    BRIDGE -->|"data host 1, no cache"| FABRIC
    CACHE -->|"data host 1, with cache"| FABRIC
    DMA -->|"hosts 2 onward"| FABRIC

    FABRIC -->|"internal device"| CRU["auriga_cru"]
    CRU -->|"core reset"| CORE
    CRU -->|"peripheral reset / clock-enable outputs"| EXTCTRL["External system logic"]
    FABRIC <-->|"configurable device ports"| DEVS["External devices"]
    DEVS --- MEMS["RAM / ROM / TCM"]
    DEVS --- PERI["GPIO / timer / UART / SPI"]
```

`auriga_tlul_soc` owns the core, core bridge, JTAG debug block, optional data
cache, interconnect, and CRU. RAM, ROM, TCM, and peripherals are examples of
modules that a system integrator connects through the external device ports;
they are not instantiated by this SoC top. The fabric serializes transactions
to one outstanding request. Its internal CRU consumes one device slot.

The integrated [`auriga_soc_wrapper`](../hw/auriga/rtl/auriga_soc_wrapper.sv)
connects the core to a 4 KiB boot ROM, 4 KiB main RAM, 4 KiB TCM, GPIO, timer,
UART, SPI master, DMA, JTAG, and CRU. Its DMA master and control-register
device interfaces are connected internally. The cache remains disabled
because it is not coherent with DMA. Interrupt outputs are exposed externally
because the current core does not accept interrupt inputs. The wrapper and its
[integration testbench](../hw/auriga/tb/tb_auriga_soc_wrapper.sv) are
colocated under `hw/auriga/`.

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
    IMAGE --> SOC_TB["tb_auriga_soc_smoke<br/>(when invoked with +firmware=...)"]
    SOC_TB --> SOC["auriga_tlul_soc"]
    SOC --> RAM["Testbench-connected tlul_ram"]
    IMAGE --> WRAPPER_TB["tb_auriga_soc_wrapper"]
    WRAPPER_TB --> WRAPPER["auriga_soc_wrapper"]
    WRAPPER --> ONCHIP["ROM / RAM / TCM and peripherals"]
    CORE_TB["core testbenches"] --> CORE["core with testbench memories"]
```

The emulator harness and the SoC smoke testbench are separate verification
paths. The smoke testbench supplies a `tlul_ram` and loads a firmware image
through its `+firmware` argument; it is not the emulator harness's top module.
The wrapper smoke test exercises the integrated memories and peripherals.

## Source map

| Area | Main source location |
| --- | --- |
| Core pipeline | `hw/core/rtl/` |
| SoC top and clock/reset controller | `hw/system/rtl/` |
| Integrated SoC wrapper and testbench | `hw/auriga/` |
| TileLink-UL package, fabric, and core bridge | `hw/interconnects/tilelink/rtl/` |
| Memories and optional cache | `hw/memory/` |
| JTAG debug | `hw/debug/jtag/rtl/` |
| DMA | `hw/dma/rtl/` |
| Peripherals | `hw/peripherals/` |
| Firmware examples and linker script | `sw/simple/` |
| Emulator harness | `emulator/` |
| SoC and core testbenches | `hw/system/tb/`, `hw/core/tb/` |

For build commands, see [BUILD.md](BUILD.md). For the TileLink interface,
address mapping, and SoC composition details, see
[TILELINK_SOC_GUIDE.md](TILELINK_SOC_GUIDE.md). For RTL-to-GDS and FPGA
implementation, see [implementation/README.md](../implementation/README.md).
