# Core CPU - Auriga RV32IM

The Auriga SystemVerilog processor core targets RV32IM. The focused core tests
documented here are regression checks, not proof of full ISA compliance.

## Architecture Overview

### 5-Stage Pipeline

```
┌─────────┐    ┌────────┐    ┌─────────┐    ┌────────┐    ┌────────────┐
│  FETCH  │───▶│ DECODE │───▶│ EXECUTE │───▶│ MEMORY │───▶│ WRITEBACK  │
└─────────┘    └────────┘    └─────────┘    └────────┘    └────────────┘
```

### Key Features

- ✅ **RV32I** - Base integer ISA (59 instructions)
- ✅ **M-Extension** - Multiply/Divide (8 operations)
- **C-Extension** - Compressed-instruction support is not verified through the current `core` top-level
- ✅ **Branch Handling** - Static not-taken policy with redirect and flush for taken branches
- ✅ **Advanced Forwarding** - 3-level data forwarding
- ✅ **Hazard Detection** - RAW dependencies, load-use

### External Memory Interfaces

`core` uses separate instruction and data request/grant interfaces. The instruction
memory returns an instruction with `inst_valid_i`. The data interface exposes
`data_mem_req_o`, `data_mem_valid_o`, `data_mem_ren_o`, and `data_mem_wen_o`;
`data_mem_wstrb_o[3:0]` selects the byte lanes written by SB, SH, and SW.
Data addresses are byte addresses, and read data is supplied as an aligned
32-bit word for the core to select and extend according to the load address.
`hw/interconnects/tilelink/rtl/tlul_core_bridge.sv` adapts these two ports to
the TileLink-UL SoC fabric. The testbenches in `tb/` provide local
instruction/data memories. See
[`docs/TILELINK_SOC_GUIDE.md`](../../docs/TILELINK_SOC_GUIDE.md) for the
configurable SoC integration.

The core also exposes a debug halt/resume interface used by the JTAG debug
block. Custom integrations should connect the halt/resume and GPR access
signals to a debug module, and drive `debug_fetch_busy_i` from the instruction
bridge's outstanding-transaction status. When debug is unused, tie the debug
request/write inputs and `debug_fetch_busy_i` low; the debug read outputs may
be left unconnected.

## Module Organization

### RTL Sources (`rtl/`)

```
rtl/
├── core_pkg.sv                    # Package: constants, types
├── core.sv                        # Top-level CPU core
│
├── core_fetch.sv                  # Fetch stage (PC management)
├── core_decoder_rv32m.sv          # Decode stage (RV32IM)
├── rvc_decoder.sv                 # Standalone RVC decompressor (not integrated)
│
├── core_execution.sv              # Execute stage (ALU, branches)
├── alu.sv                         # Arithmetic Logic Unit
├── mul_div_unit.sv                # M-extension multiplier/divider
│
├── core_mem.sv                    # Memory stage (load/store)
├── core_writeback.sv              # Writeback stage (register update)
│
├── core_regfile.sv                # 32×32 register file
├── csr_unit.sv                    # Control/Status Registers
├── BranchPredictionUnit.sv        # Branch predictor
│
├── forwarding_unit.sv             # Data forwarding network
├── hazard_detection_unit.sv       # Hazard detection
│
└── [other modules]                # Additional support modules
```

#### Module Count: 20 total
- **Pipeline Stages:** 5 (fetch, decode, exec, memory, writeback)
- **Support Modules:** 11 (ALU, CSR, branch pred, hazard, etc.)
- **Decoders:** 2 (RV32M, RVC)
- **Utilities:** 2 (forwarding, registers)

## Module Descriptions

### Stage Modules

| Module | Purpose | Lines |
|--------|---------|-------|
| `core_fetch.sv` | Instruction fetch, PC management, branch targets | 300 |
| `core_decoder_rv32m.sv` | Instruction decode, register naming, RV32M support | 400 |
| `core_execution.sv` | ALU operations, branch evaluation, forwarding | 350 |
| `core_mem.sv` | Data memory interface, load/store operations | 200 |
| `core_writeback.sv` | Register file updates, result multiplexing | 150 |

### Function Modules

| Module | Purpose | Features |
|--------|---------|----------|
| `alu.sv` | Arithmetic Logic Unit | ADD/SUB, AND/OR/XOR, SHL/SHR, comparison |
| `mul_div_unit.sv` | Multiply/Divide | MUL/MULH(S/U), DIV/REMU |
| `rvc_decoder.sv` | Compressed instruction decoder | 16→32 bit expansion |
| `core_regfile.sv` | 32×32 register file | Dual-port read with a halted-core debug access port |
| `csr_unit.sv` | Control/Status Registers | CSR access (read/write/modify) |
| `BranchPredictionUnit.sv` | Legacy predictor module; the core currently uses static not-taken fetch |

### Optimization Modules

| Module | Purpose |
|--------|---------|
| `forwarding_unit.sv` | 3-level data forwarding (EX→EX, MEM→EX, WB→EX) |
| `hazard_detection_unit.sv` | RAW dependency & load-use detection |

## RTL and Verification Status

The RTL directory contains legacy/support modules in addition to the modules
used by `core`. Presence of a module or instruction decoder does not establish
that the feature is integrated or fully verified. The core testbenches below
are focused regressions, not comprehensive ISA compliance, exception, or
coverage suites.

## Testbenches (`tb/`)

```
tb/
├── core_tb.sv               # Core functionality tests
├── core_perf_tb.sv          # Performance / CPI tests
├── rv32imc_tb.sv            # Legacy tests; C is not integrated in `core`
└── [helper modules]
```

### Testbench Features

- **Functional verification**: Arithmetic, word/byte memory transfers, LUI/AUIPC address generation, and branch flushing
- **Performance analysis**: Workload-specific cycle, IPC, and CPI reporting
- **Waveform trace**: `core_tb.sv` writes `wave.vcd`

### Running Testbenches

```bash
RTL_SOURCES="hw/core/rtl/core_pkg.sv \
hw/core/rtl/core_regfile.sv hw/core/rtl/alu.sv \
hw/core/rtl/core_decoder_rv32m.sv hw/core/rtl/core_execution.sv \
hw/core/rtl/core_fetch.sv hw/core/rtl/BranchPredictionUnit.sv \
hw/core/rtl/core_mem.sv hw/core/rtl/core_writeback.sv \
hw/core/rtl/forwarding_unit.sv hw/core/rtl/hazard_detection_unit.sv \
hw/core/rtl/mul_div_unit.sv hw/core/rtl/csr_unit.sv hw/core/rtl/core.sv"

verilator --binary --timing -Wno-fatal --top-module core_tb \
  -Mdir obj_dir/core_tb $RTL_SOURCES hw/core/tb/core_tb.sv
./obj_dir/core_tb/Vcore_tb

verilator --binary --timing -Wno-fatal --top-module core_perf_tb \
  -Mdir obj_dir/core_perf_tb $RTL_SOURCES hw/core/tb/core_perf_tb.sv
./obj_dir/core_perf_tb/Vcore_perf_tb
```

Run the commands from the repository root. The functional test checks
arithmetic, word/byte memory accesses, LUI/AUIPC address generation, and
taken-branch flushing. The
performance test checks its bounded arithmetic/memory workload and reports
workload-specific IPC/CPI.

## Core verification

The self-checking UVM environment and optional RISC-V ACT4 integration live in
[`verify/`](verify/README.md). Run the UVM regression with Verilator and an
Accellera UVM source installation:

```sh
make -C hw/core/verify/uvm UVM_HOME=/path/to/uvm
```

ACT4 requires its external framework, Sail reference model, and RISC-V
toolchain. See [`verify/compliance/README.md`](verify/compliance/README.md).
The ACT profile does not claim support for compressed instructions or
privileged-mode certification.

## Core documentation

The core-specific interface and behavior specification is in
[`doc/RV32IMCSR_SPEC.md`](doc/RV32IMCSR_SPEC.md). Project-wide guides and
setup documentation are maintained in the repository's top-level `doc/`
folder.

## Key Implementation Details

### Instruction Set Support

**RV32I (59 instructions):**
- Load/Store: LW, LH, LB, LHU, LBU, SW, SH, SB
- ALU: ADD, ADDI, SUB, AND, ANDI, OR, ORI, XOR, XORI
- Shift: SLL, SLLI, SRL, SRLI, SRA, SRAI
- Comparison: SLT, SLTI, SLTU, SLTIU, SEQ, SNE
- Branching: BEQ, BNE, BLT, BGE, BLTU, BGEU
- Jump: JAL, JALR, RET
- System: ECALL, EBREAK, FENCE, NOP

**M-Extension (8 instructions):**
- Multiply: MUL, MULH, MULHSU, MULHU
- Divide: DIV, DIVU, REM, REMU

**C-Extension:** `rvc_decoder.sv` is present as a standalone module, but is not
connected to the `core` top level and is not included in its supported ISA.

### Pipeline Characteristics

**Normal Operation (No Stalls):**
```
Cycle: 1   2   3   4   5   6   7   8
Instr1 F-→D-→E-→M-→W-→
Instr2    F-→D-→E-→M-→W-→
Instr3       F-→D-→E-→M-→W-→
```
Ideal pipeline diagrams do not guarantee measured throughput; see the bounded
workload results from `core_perf_tb.sv`.

**With Hazard (RAW dependency):**
```
Cycle: 1   2   3   4   5   6   7   8
Instr1 F-→D-→E-→M-→W-→
Instr2    F-→D-→E-→M-→stall→W-→
```
Performance is workload-dependent; use `tb/core_perf_tb.sv` for a simulation-specific IPC/CPI measurement.

### Forwarding Network

```
         EX Stage      MEM Stage     WB Stage
            ↓             ↓             ↓
Operands ← ─────────────────────────────
          (Forward from: EX/MEM/WB)
```

Reduces register dependencies by forwarding:
- EX→EX: MUL/DIV results
- MEM→EX: Memory read data
- WB→EX: ALU results

### Hazard Detection

```
Cases handled:
1. RAW (Read-After-Write) → Stall or forward
2. WAR (Write-After-Read) → Not applicable (no OOO)
3. WAW (Write-After-Write) → Not applicable (single write port)
4. Load-use → Stall (cannot forward from memory)
```

## Synthesis & Implementation

### Estimated Area
- **Total:** ~15,000 gates
- **Combinational:** ~8,000 gates (logic)
- **Sequential:** ~7,000 gates (registers, latches)

### Frequency
- **Target:** >200 MHz (at 28nm)
- **Achieved:** ~300+ MHz (Verilator simulation)

### Memory Requirements
- **Instruction Memory:** 4 KB (1024 words × 32-bit)
- **Data Memory:** 4 KB (1024 words × 32-bit)
- **Registers:** 1 KB (32 × 32-bit)

## Development Workflow

### 1. Modify RTL
Edit files in `rtl/`:
```bash
vim rtl/core_execution.sv    # Make changes
```

### 2. Compile & Verify
```bash
cd ..
make emulator-build
```

### 3. Run Tests
```bash
make emulator-run
# or
cd tb && make core_tb
```

### 4. View Waveforms
```bash
gtkwave ../emulator/trace.fst
```

## Adding a New Instruction

### Step 1: Define Opcode
Edit `core_pkg.sv`:
```systemverilog
parameter logic [6:0] OPCODE_CUSTOM = 7'b0111011;
```

### Step 2: Update Decoder
Edit `core_decoder_rv32m.sv`:
```systemverilog
OPCODE_CUSTOM: begin
    // Decode instruction
    rd = instr[11:7];
    funct3 = instr[14:12];
    // ...
end
```

### Step 3: Add Execution Logic
Edit `core_execution.sv`:
```systemverilog
case (opcode)
    OPCODE_CUSTOM: begin
        // Implement operation
        result = custom_operation(op1, op2);
    end
endcase
```

### Step 4: Test
Create testcase in `tb/` and verify

## Performance Tuning

### Improving CPI
1. **Add forwarding paths** - Reduce stalls
2. **Optimize multiplier** - Reduce latency
3. **Dynamic branch prediction** - Reduce taken-branch flushes
4. **Instruction prefetch** - Reduce fetch delay

### Reducing Area
1. **Shared ALU modules** - Multiplex operations
2. **ROM-based decoder** - Replace combinational logic
3. **Simplified branch predictor** - Reduce storage
4. **Minimal register ports** - Standard 2R1W

## Known Limitations

- No out-of-order execution
- Static not-taken branch policy with taken-branch redirection
- Fixed 5-stage pipeline (not superscalar)
- No cache support (flat memory)
- Single-threaded operation

## Future Enhancements

- [ ] Floating point (F/D extensions)
- [ ] Memory hierarchy (caches)
- [ ] Interrupts/Exceptions
- [ ] Multiple execution units
- [ ] Dynamic frequency scaling
- [ ] Debug support (RISC-V spec)

## References

- [RISC-V ISA Spec](https://riscv.org/technical/specifications/)
- [RV32I Instruction Set](https://riscv.org/wp-content/uploads/2017/05/riscv-spec-v2.2.pdf)
- [RVC Specification](https://riscv.org/wp-content/uploads/2015/06/compressed-spec.pdf)

## File Locations

| Type | Location |
|------|----------|
| RTL | `rtl/*.sv` |
| Tests | `tb/*.sv` |
| Core docs | `doc/` |
| Top-level | `../emulator/harness.sv` |

## See Also

- [README.md](../../README.md) - Main project README
- [doc/RV32IMCSR_SPEC.md](doc/RV32IMCSR_SPEC.md) - Core interface and behavior specification
- [../doc/DESIGN_GUIDE_RV32IMC.md](../../doc/DESIGN_GUIDE_RV32IMC.md) - Detailed architecture
- [../emulator/README.md](../../emulator/README.md) - Emulator documentation
- [../sw/README.md](../../sw/README.md) - Software documentation
