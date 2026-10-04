# RV32IMCSR Core Specification

## Overview
This document describes the Auriga RV32IMC processor core specification and use cases. It complements the RTL implementation and verification artifacts.

### Target ISA
- Base: RV32I
- Extensions: M (Multiply/Divide), C (Compressed), S/R/U (System/CSR)
- Goal: full 32-bit RISC-V compliance (`RV32IMCSR`) for integer workloads.

### Key Features
- 5-stage pipeline: Fetch, Decode, Execute, Memory, Writeback
- Compressed instruction decode path (via `core_decoder_rv32m`) and `rvc_decoder` logic
- Static not-taken branch policy; taken branches redirect fetch and flush younger pipeline stages
- Nonblocking forwarding and hazard logic
- CSR interface + exception traps (ECALL/EBREAK/MRET/SRET)
- M extension via `mul_div_unit` with multiply/divide and `mul_busy` stall path

## Module Interfaces
- `core.sv` top module exposes separate instruction and data request/grant memory interfaces.
- Data addresses are byte addresses. Loads consume aligned 32-bit read data and select/extend byte or halfword values using the address offset. Stores use `data_mem_wstrb_o[3:0]` for byte lanes.
- `core_pkg.sv` defines types: `alu_ctrl_t`, `core_ctrl_t`, `csr_op_t`, `mul_op_t`, `exc_cause_t`.
- `core_decoder_rv32m.sv` decodes and classifies instructions.
- `core_execution.sv` performs ALU/CSR/M operations and raises traps.

## ISA Mapping (decoded in `core_decoder_rv32m`)
- `LOAD_TYPE`, `STORE_TYPE`: `LW`, `SW`, `LH`, `LB`, `LHU`, `LBU`, `SH`, `SB`
- `OP_IMM_TYPE`: `ADDI`, `SLTI`, `SLTIU`, `XORI`, `ORI`, `ANDI`, shift immediates
- `OP_TYPE`: `ADD`, `SUB`, `SLL`, `SLT`, `SLTU`, `XOR`, `SRL`, `SRA`, `OR`, `AND` + M subset
- `BRANCH_TYPE`: `BEQ`, `BNE`, `BLT`, `BGE`, `BLTU`, `BGEU`
- `JAL_TYPE`, `JALR_TYPE`
- `LUI`, `AUIPC`
- `SYSTEM_TYPE`: `ECALL`, `EBREAK`, `MRET`, `SRET`, `CSR{RW,RS,RC,I}`
- `FENCE`

## Exceptions
Decoder sets `core_ctrl_t.illegal_inst` for unsupported opcodes. Core raises `EXC_ILL_INSTR`.
`core_execution` handles `ECALL`, `EBREAK`, `MRET`, `SRET` and sets `exception_o`, `exc_cause_o`, `mret_o`, `sret_o`.

## Performance benchmarks
- `hw/core/tb/core_perf_tb.sv` runs a bounded RV32IM arithmetic and memory workload, checks its results, and reports cycles, valid writeback-stage instruction count, IPC, and CPI.
- The reported metrics apply only to this testbench workload; they are not general core performance guarantees.
- A Dhrystone software source is not itself evidence of a verified RTL-level Dhrystone run.

## Use Cases
### 1. Functional verification
- `core_tb.sv` checks ADDI register writes, word and byte loads/stores, and taken-branch flushing against local instruction/data memories.
- `rvc_decoder_tb.sv` for C instruction decompression
- `mul_div_unit_tb.sv` for M extension operations

### 2. Performance evaluation
- `core_perf_tb.sv`: RV32IM arithmetic and memory workload with result assertions and simulation metrics
- `drystone.c`: standard microbenchmark for whole-core hotspot

### 3. Formal coverage
- `core_decoder_rv32m.sv` has `#ifdef FORMAL` asserts and covers for all main opcode types

## Cleanup policy
- Legacy decoder archive: `core_decoder_legacy.sv` (removed from default compile path)
- Only one active decoder is referenced by core (`core_decoder_rv32m.sv`).
