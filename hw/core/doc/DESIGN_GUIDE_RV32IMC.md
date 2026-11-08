# Auriga RISC-V Core
## Architecture and Implementation Notes

> This guide includes historical and target-architecture material. Instruction
> lists and pipeline estimates below are not compliance evidence. The active
> top-level interface and focused regression coverage are described in
> `hw/core/README.md` and `hw/core/doc/RV32IMCSR_SPEC.md`.

---

## 1. Overview

This document describes the **32-bit Auriga core project**, targeting:
- **I**: Base integer instruction set
- **M**: Integer multiply/divide extension
- **C**: Compressed instructions (planned)
- **S**: Supervisor mode extension
- **C**: Compressed instruction extension

The active top-level is implemented in SystemVerilog with a five-stage
pipeline. Performance and complete ISA compliance have not been established by
the focused regression tests.

---

## 2. Architecture Overview

### 2.1 Pipeline Stages

```
┌─────────────┬─────────────┬──────────────┬─────────────┬──────────────┐
│   FETCH     │   DECODE    │   EXECUTE    │   MEMORY    │  WRITEBACK   │
├─────────────┼─────────────┼──────────────┼─────────────┼──────────────┤
│ • Instr Mem │ • Reg Read  │ • ALU Ops    │ • Load/Store│ • Reg Write  │
│ • PC Update │ • Imm Decode│ • Branching  │ • Load/Store│ • MUX Select │
│ • Valid     │ • Reg Read  │ • Fwd Select │ • Memory IF │ • Bus IF     │
└─────────────┴─────────────┴──────────────┴─────────────┴──────────────┘
```

### 2.2 Key Components

| Module | Purpose |
|--------|---------|
| `core.sv` | Top-level core instantiation and pipeline control |
| `core_fetch.sv` | **FETCH stage** - PC management, fetch-valid tracking, and branch redirects |
| `core_decoder_rv32m.sv` | **DECODE stage** - Instruction decoding with M-extension support |
| `core_regfile.sv` | Register file (32 × 32-bit) |
| `core_execution.sv` | **EXECUTE stage** - ALU operations and forwarding |
| `alu.sv` | Arithmetic Logic Unit with shift, comparison, branch evaluation |
| `mul_div_unit.sv` | **M-Extension unit** - Optimized multiply/divide pipeline |
| `core_mem.sv` | **MEMORY stage** - External load/store interface and data alignment |
| `core_writeback.sv` | **WRITEBACK stage** - Result multiplexing |
| `forwarding_unit.sv` | Data forwarding network |
| `hazard_detection_unit.sv` | Hazard/stall detection logic |

---

## 3. Instruction Set Details

### 3.1 RV32I Base Instructions

#### Arithmetic & Logic
```
ADDI rd, rs1, imm[11:0]     # Add immediate
ADD rd, rs1, rs2             # Add
SUB rd, rs1, rs2             # Subtract
ANDI rd, rs1, imm            # AND immediate
AND rd, rs1, rs2             # AND
ORI rd, rs1, imm             # OR immediate  
OR rd, rs1, rs2              # OR
XORI rd, rs1, imm            # XOR immediate
XOR rd, rs1, rs2             # XOR
SLTI rd, rs1, imm            # Set less than (signed)
SLT rd, rs1, rs2             # Set less than
SLTIU rd, rs1, imm           # Set less than (unsigned)
SLTU rd, rs1, rs2            # Set less than (unsigned)
```

#### Shifts
```
SLLI rd, rs1, shamt          # Shift left logical immediate
SLL rd, rs1, rs2             # Shift left logical
SRLI rd, rs1, shamt          # Shift right logical immediate
SRL rd, rs1, rs2             # Shift right logical
SRAI rd, rs1, shamt          # Shift right arithmetic immediate
SRA rd, rs1, rs2             # Shift right arithmetic
```

#### Load/Store
```
LB rd, offset(rs1)           # Load byte
LH rd, offset(rs1)           # Load half-word
LW rd, offset(rs1)           # Load word
LBU rd, offset(rs1)          # Load byte unsigned
LHU rd, offset(rs1)          # Load half-word unsigned
SB rs2, offset(rs1)          # Store byte
SH rs2, offset(rs1)          # Store half-word
SW rs2, offset(rs1)          # Store word
```

#### Control Flow
```
BEQ rs1, rs2, offset         # Branch if equal
BNE rs1, rs2, offset         # Branch if not equal
BLT rs1, rs2, offset         # Branch if less than
BGE rs1, rs2, offset         # Branch if greater or equal
BLTU rs1, rs2, offset        # Branch if less than (unsigned)
BGEU rs1, rs2, offset        # Branch if greater or equal (unsigned)
JAL rd, offset               # Jump and link
JALR rd, rs1, offset         # Jump and link register
```

#### Upper Immediate
```
LUI rd, imm[19:0]            # Load upper immediate
AUIPC rd, imm[19:0]          # Add upper immediate to PC
```

### 3.2 RV32M Extension

The M extension adds hardware support for multiplication and division.

```
MUL rd, rs1, rs2             # Multiply (lower 32 bits)
MULH rd, rs1, rs2            # Multiply high (signed × signed)
MULHSU rd, rs1, rs2          # Multiply high (signed × unsigned)
MULHU rd, rs1, rs2           # Multiply high (unsigned × unsigned)

DIV rd, rs1, rs2             # Divide (signed)
DIVU rd, rs1, rs2            # Divide (unsigned)
REM rd, rs1, rs2             # Remainder (signed)
REMU rd, rs1, rs2            # Remainder (unsigned)
```

**Features:**
- 2-cycle pipeline for multiply operations
- Direct path for divide operations
- Graceful handling of division by zero (returns -1 for signed, max for unsigned)
- No stall penalties for dependent operations due to forwarding

### 3.3 RVC Compressed Instructions

The C extension provides 16-bit encoded versions of common instructions.

#### Stack-Based ABI Instructions (Main supported subset)
```
C.ADDI rd, nzimm             # Add immediate (rd != x0)
C.ADDI4SPN rd', nzuimm       # Add immediate (4-byte aligned)
C.ADDI16SP nzimm             # Add immediate to SP (16-byte aligned)
C.LI rd, imm                 # Load immediate (to x0)
C.LUI rd, nzimm              # Load upper immediate
C.ADD rd, rs2                # Add register
C.MV rd, rs2                 # Move register
C.AND rd', rs2'              # AND register
C.OR rd', rs2'               # OR register
C.XOR rd', rs2'              # XOR register
C.SUB rd', rs2'              # Subtract register
C.SLLI rd, shamt             # Shift left logical immediate
C.SRLI rd', shamt            # Shift right logical immediate
C.SRAI rd', shamt            # Shift right arithmetic immediate
C.ANDI rd', imm              # AND immediate

C.LW rd', offset(rs1')       # Load word
C.SW rs2', offset(rs1')      # Store word
C.LWSP rd, offset(sp)        # Load word (SP-relative)
C.SWSP rs2, offset(sp)       # Store word (SP-relative)

C.BEQ rs1', rs2', offset     # Branch if equal
C.BNEZ rs1', offset          # Branch if not equal zero
C.BEQZ rs1', offset          # Branch if equal zero
C.J offset                   # Jump
C.JAL offset                 # Jump and link (RV32 only)
C.JR rs1                     # Jump register
C.JALR rs1                   # Jump and link register
```

**Benefits:**
- 16-bit encoding reduces code size by ~30%
- Commonly called in ABI-compatible code
- Decompressed to standard 32-bit instructions in fetch stage
- Transparent to rest of pipeline

---

## 4. Implementation Details

### 4.1 FETCH Stage (`core_fetch.sv`)

The active fetch module tracks instruction validity and associates the fetched
instruction with its PC. It uses a static not-taken policy; taken branches
redirect the PC and flush younger work. Compressed instruction decompression is
not verified through the current top-level.

**Responsibilities:**
- Fetch 32-bit instruction words from instruction memory
- Detect and decompress compressed (16-bit) instructions
- Manage program counter for both 16-bit and 32-bit instructions
- Handle branch redirection and exception flushing
- Maintain instruction buffer for word-aligned compressed pairs

**Key Features:**
```
┌──────────────────────────────────────┐
│ Instruction Word (32 bits)           │
├──────────────┬──────────────────────┤
│  Upper 16b   │   Lower 16 bits      │
├──────────────┼──────────────────────┤
│   instr[31:16]│  instr[15:0]        │
└──────────────┴──────────────────────┘
 
If instr[1:0] ≠ 11: Compressed (16-bit)
If instr[1:0] = 11: Standard (32-bit)
```

- **Buffer Management:** Stores upper 16 bits of 32-bit word when lower half is processed
- **PC Increment:** +2 for compressed, +4 for standard instructions
- **Decompression:** Routes to RVC decoder

### 4.2 RVC Decoder (`rvc_decoder.sv`)

**Decompression Strategy:**
Maps 16-bit encodings to 32-bit equivalents by:
1. Extracting compressed fields
2. Sign-extending immediates
3. Expanding to full instruction format
4. Routing to standard decoder

**Supported Quadrants:**
- **Q0** (opcode[1:0]=00): Loads, stores, arithmetic (ADDI4SPN, LW, SW)
- **Q1** (opcode[1:0]=01): Register-register, branches, jumps (ADD, BEQZ, JAL, LUI, ANDI)
- **Q2** (opcode[1:0]=10): Stack-relative, jumps, register moves (LWSP, SWSP, JR, JALR, MV)

**Immediate Encoding Examples:**
```
C.ADDI rd, imm[5:0]        → ADDI rd, rd, {{26{imm[5]}}, imm[5:0]}
C.LW rd', imm[6:2](rs1')   → LW rd', {{25{0}}, imm[6:2], 2'b00}(rs1')
C.BEQZ rs1', imm[8:0]      → BEQ rs1', x0, {{23{imm[8]}}, imm[8:0]}
```

### 4.3 DECODE Stage (`core_decoder_rv32m.sv`)

**Enhancements for RV32IMC:**
1. **M-Extension Detection:** Checks `funct7[6:0] = 0000001` and opcode = 0110011
2. **Immediate Decoding:** Handles all RISC-V immediate types (I, S, B, U, J)
3. **Compressed Support:** Accepts pre-decompressed 32-bit instructions
4. **Control Signals:** Generates optimized control for each instruction class

**Decoding Matrix:**
```
Opcode          | funct7    | funct3    | Operation
─────────────────────────────────────────────────────
0110011 (OP)    | 0000000   | 000       | ADD
0110011 (OP)    | 0100000   | 000       | SUB
0110011 (OP)    | 0000001   | 000-111   | MUL, MULH, MULHSU, MULHU, DIV, DIVU, REM, REMU (M)
0010011 (OP_IMM)| -         | 000       | ADDI
0010011 (OP_IMM)| -         | 001       | SLLI
```

### 4.4 EXECUTE Stage & ALU (`alu.sv`)

**Operations Supported:**
- **Arithmetic:** ADD, SUB (via invert control)
- **Logical:** AND, OR, XOR
- **Shifts:** SLL, SRL, SRA (with dynamic amounts)
- **Comparison:** SLT, SLTU (used by BLT, BGE, etc.)
- **Branch Evaluation:** All 6 branch types
- **Branch Target:** PC + sign-extended immediate

**Signal Distribution:**
```
Operands (op_a, op_b) → ALU ──→ {alu_out, zero, compare, branch_taken}
Program Counter (PC)  ─────→ Branch target calculation
```

### 4.5 M-Extension Unit (`mul_div_unit.sv`)

**Architecture:**
```
┌─────────────────────────────────────┐
│ Cycle N: Input operands A, B        │
├─────────────────────────────────────┤
│ Cycle N+1: Multiply/Divide logic    │
│  • 64-bit partial products          │
│  • Signed/unsigned variants         │
│  • Division by zero detection       │
├─────────────────────────────────────┤
│ Cycle N+2: Result output valid      │
│  • Lower 32 bits (MUL)              │
│  • Upper 32 bits (MULH/MULHU)       │
│  • Quotient (DIV/DIVU)              │
│  • Remainder (REM/REMU)             │
└─────────────────────────────────────┘
```

**Latency:** 2 cycles (including forward path)
**Throughput:** Can accept new operation every cycle via pipelining

### 4.6 MEMORY Stage (`core_mem.sv`)

- Address computation verification (catch misaligned accesses)
- Memory request/grant handshaking
- Read/write data multiplexing
- Sign extension for LB, LH, LBU, LHU

### 4.7 WRITEBACK Stage (`core_writeback.sv`)

- Select final result (ALU output vs. load data)
- Drive register file write-back
- Forward result to earlier stages for data forwarding

---

## 5. Pipeline Hazards & Solutions

### 5.1 Data Hazards

**RAW (Read-After-Write):**
Mitigated via **data forwarding**:
- **EX → EX:** Forward ALU result directly to ALU inputs (0-cycle latency)
- **MEM → EX:** Forward load result to ALU (1-cycle latency)
- **WB → EX:** Forward writeback data (2-cycle latency) 
- **Load-Use Hazard:** Stall when load in EX stage and rs1/rs2 == rd

**Implementation:** `forwarding_unit_enhanced.sv`
```sv
// Priority 1: Forward from Execute (most recent)
if (reg_write_exe && (rs1 == rd_execute))
    forward_a = 2'b01;  // Use result_execute
// Priority 2: Forward from Memory
else if (reg_write_mem && (rs1 == rd_memory))
    forward_a = 2'b10;  // Use result_memory
// Priority 3: Forward from Writeback
else if (reg_write_wb && (rs1 == rd_writeback))
    forward_a = 2'b11;  // Use result_writeback
```

### 5.2 Structural Hazards

**Memory Access Conflict:**
Both EX and MEM trying to access memory → Stall

**M-Extension Pipeline:**
- 2-cycle latency; automatically bypassed
- No stalls needed due to forwarding

### 5.3 Control Hazards

**Branch Mispredictions:**
- Resolved in EX stage
- Flush IF & ID on misprediction
- Target address computed by ALU

**Current behavior:** Static not-taken fetch. A taken branch redirects the PC and flushes younger decode/execute work; this is not dynamic branch prediction.

---

## 6. Performance Characteristics

### 6.1 CPI (Cycles Per Instruction)

The table below is a qualitative pipeline model, not a measured performance
claim. Actual cycles depend on instruction and memory response timing. Use
`hw/core/tb/core_perf_tb.sv` for the current workload-specific simulation
measurement.

| Instruction Class | CPI | Notes |
|-------------------|-----|-------|
| Arithmetic/Logic  | Varies | Depends on dependencies and pipeline flow |
| Loads (dependent) | Varies | Depends on pipeline and memory response timing |
| Stores            | Varies | Depends on memory grant timing |
| Branches (taken)  | Varies | Redirect and flush penalty |
| Multiply/Divide   | Varies | Depends on operation and unit completion |

### 6.2 Throughput

Throughput is workload-dependent. No general throughput or area figure is
claimed by the focused core testbenches.

### 6.3 Area Efficiency

Main contributors:
- Register file (2-port read, 1-port write): ~30%
- ALU & M-extension unit: ~25%
- External memory interface: implementation-dependent
- Pipeline registers & control: ~25%

---

## 7. Memory Interface

### 7.1 Instruction Memory
```sv
output logic         inst_req_o,          // Request
input  logic         inst_grnt_i,         // Grant
output logic [31:0]  inst_addr_o,         // Address
input  logic [31:0]  inst_data_i,         // Data
input  logic         inst_valid_i         // Valid
```

### 7.2 Data Memory
```sv
output logic         data_mem_req_o,      // Request
input  logic         data_mem_grnt_i,     // Grant
output logic [31:0]  data_mem_addr_o,     // Address
input  logic [31:0]  data_mem_rdata_i,    // Read data
output logic [31:0]  data_mem_wdata_o,    // Write data
output logic [3:0]   data_mem_wstrb_o,    // Write byte lanes
output logic         data_mem_valid_o,    // Request valid
output logic         data_mem_ren_o,      // Read enable
output logic         data_mem_wen_o       // Write enable
```

Addresses are byte addresses. The memory returns the aligned 32-bit word for
loads; the core selects and sign/zero-extends a byte or halfword using the
address offset. For stores, the core positions write data into the addressed
lanes and asserts the corresponding `data_mem_wstrb_o` bits. Accept a transfer
when request, valid, and grant are asserted. The external memory is not
instantiated inside `core`.

---

## 8. Testing Strategy

### 8.1 Current Core-Level Tests
- `hw/core/tb/core_tb.sv` uses local instruction/data arrays to check arithmetic, word and byte memory transfers, and taken-branch flushing.
- `hw/core/tb/core_perf_tb.sv` checks an arithmetic and memory workload, then reports cycles, valid writeback-stage instructions, IPC, and CPI.
- `emulator/Makefile` provides `make compile_rtl` for compiling the core and emulator harness with Verilator.

These checks are focused regression tests, not complete unit, exception, misalignment, or RISC-V ISA-compliance coverage. Add and run a dedicated test before claiming support for an untested behavior.

---

## 9. Design Improvements & Optimizations

### 9.1 Completed Enhancements
**Compressed Instruction Support:** Not verified through the current top-level
✅ **M-Extension:** Optimized multiply/divide with forwarding
✅ **Enhanced Forwarding:** 3-level priority for data paths
✅ **Improved Hazard Detection:** Structural + data hazard integration
✅ **Modular Architecture:** Clean separation of concerns

### 9.2 Optional Future Enhancements

| Feature | Benefit | Complexity |
|---------|---------|-----------|
| Branch prediction | -25% branch stalls | Medium |
| Instruction cache | Better hit rates | Medium |
| Data cache | Reduced memory latency | High |
| Out-of-order execution | Improved IPC | Very High |
| Floating-point (F/D) | Compute performance | High |
| Atomic (A) extension | Multicore support | Medium |
| Privileged mode | OS support | Medium |

---

## 10. Design Patterns & Best Practices

### 10.1 Code Organization
```
hw/core/
├── rtl/                    # Register-transfer level
│   ├── core.sv            # Top-level module
│   ├── core_fetch.sv       # FETCH stage
│   ├── core_decoder_rv32m.sv
│   ├── core_execution.sv   # EXECUTE stage
│   ├── alu.sv              # ALU definition
│   ├── mul_div_unit.sv     # M-extension unit
│   ├── core_mem.sv         # MEMORY stage
│   ├── core_writeback.sv   # WRITEBACK stage
│   ├── core_regfile.sv     # Register file
│   ├── forwarding_unit.sv
│   ├── hazard_detection_unit.sv
│   ├── core_if.sv          # Interfaces
│   └── core_pkg.sv         # Types & parameters
└── tb/                     # Testbenches
    └── core_tb.sv          # Top-level testbench
```

### 10.2 Interface Design
- **Parameterized:** DATA_WIDTH, REG_ADDR_WIDTH configurable
- **Type-safe:** Enums for opcodes, operations
- **Structured control:** Packed structs for multi-signal bundles
- **Active-low reset:** Asynchronous, across all modules

### 10.3 Assertion Coverage
```systemverilog
// Example: Assert valid ALU operation
assert property (@(posedge clk) (alu_op inside {ADD_SUB, SLL, ...}))
    else $error("Invalid ALU operation");
```

---

## 11. Configuration & Customization

### 11.1 Key Parameters (in `core_pkg.sv`)

```sv
localparam int unsigned REG_ADDR_WIDTH  = 5;    // 32 registers
localparam int unsigned DATA_WIDTH      = 32;   // 32-bit words
localparam int unsigned XLEN            = 32;   // 32-bit ISA
localparam int unsigned CSR_ADDR_WIDTH  = 12;   // CSR address space
```

### 11.2 Enable/Disable Extensions
To disable C extension, comment `rvc_decoder` call in fetch
To disable M extension, remove mul_div_unit instantiation

---

## 12. References

- [RISC-V ISA Manual](https://riscv.org/technical/specifications/)
- [RV32I Base Instruction Set](https://riscv.org/wp-content/uploads/2019/06/riscv-spec.pdf)
- [M Extension Specification](https://riscv.org/wp-content/uploads/2019/06/riscv-spec.pdf)
- [C Extension (Compressed ISA)](https://riscv.org/wp-content/uploads/2019/06/riscv-spec.pdf)

---

## 13. Conclusion

The Auriga core project provides a five-stage RTL pipeline, external memory
interfaces, and focused arithmetic, memory, and branch-flush regressions.
Broader ISA, performance, and implementation claims require additional
verification and measurement.

Further work may include verified compressed-instruction integration, dynamic
branch prediction, caching, and expanded privileged-mode validation.

**Last Updated:** October 2026
**Status:** Focused core regressions available; broader verification remains
**ISA Compliance:** Not established by the current core tests
