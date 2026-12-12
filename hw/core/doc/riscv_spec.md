# Auriga RISC-V Core Specification

## 1. Purpose and status

This document specifies the behavior and integration interface of the Auriga
core as implemented by `hw/core/rtl/core.sv` and the modules it instantiates.
It describes what the RTL does today; verification evidence is kept in
[`verify_spec.md`](verify_spec.md).

**Conformance claim.** The core implements RV32I and RV32M with a small CSR subset
and machine-mode traps and interrupts. It passes the pinned riscv-tests `rv32ui`
and `rv32um` suites (excluding `fence_i` and `ma_data`) plus the Auriga directed
tests, which also cover ECALL/EBREAK/MRET and machine interrupts, on the bare core
with randomized memory wait states and through the TileLink bridge in
`auriga_tlul_soc`. It is **not** certified RISC-V compliant: illegal-instruction
exceptions, access faults, misaligned accesses, Zifencei, supervisor/user
privilege and the full CSR set are not implemented or not covered. Section 10
lists the limits.

## 2. Architectural summary

| Property | Implementation |
|---|---|
| ISA | RV32I + RV32M (`misa = 0x40001100`). No C, no A, no F/D, no S-mode execution |
| Integer width | 32 bits; 32 x 32-bit GPRs; `x0` reads as zero and ignores writes |
| Pipeline | Five stages: fetch, decode, execute, memory, writeback |
| Reset | Asynchronous active-low `arst_ni`; fetch PC resets to `0x00000000` |
| Memory ports | Separate instruction and data ports; no cache or memory inside the core |
| Branch policy | No prediction; sequential fetch; taken branches and jumps resolve in execute and squash the two younger instructions |
| Hazards | Full forwarding from execute, memory and writeback; one bubble for a load followed immediately by a consumer |
| Debug | Halt, resume at a chosen PC, GPR read/write while halted |

### 2.1 Pipeline figure

Each box is a registered stage. `R1`-`R4` name the registers at the stage
outputs and are used throughout this document.

```mermaid
flowchart LR
    IMEM[(Instruction<br/>port)] --> F["Fetch<br/>core_fetch<br/>PC, IF/ID register"]
    F --> D["Decode<br/>core_decoder_rv32m<br/>operand select, regfile read"]
    D -- R1 --> X["Execute<br/>core_execution<br/>alu, mul_div_unit, csr_unit"]
    X -- R2 --> M["Memory<br/>core_mem<br/>request, lane format"]
    M -- R3 --> W["Writeback<br/>core_writeback"]
    W -- R4 --> RF[("core_regfile<br/>x0..x31")]
    RF --> D
    M <--> DMEM[(Data<br/>port)]
    X -. "branch_redirect<br/>(from R2)" .-> F
    X -. "R2 alu_out" .-> FWD{{"forwarding_unit"}}
    M -. "R3 result<br/>(load data for loads)" .-> FWD
    W -. "R4 result" .-> FWD
    FWD -. "operands" .-> X
    HZ{{"hazard_detection_unit"}} -. "stall / load_use_stall" .-> F
    HZ -. "stall" .-> D
```

The data-memory request for an instruction is issued from the **R2** register,
that is, in the memory stage, while the instruction sits at the output of
execute.

### 2.2 Architectural state

The integer state is the register file `x0`-`x31`. Reads are combinational;
writes are clocked, suppressed for `x0`. The fetch unit owns the PC. Machine
CSR state is described in Section 8. There is no floating-point, vector or
atomic state. `XLEN`, register count and pipeline depth are fixed by
`core_pkg` and are not top-level parameters.

## 3. Top-level interface

Top module: `core` in `hw/core/rtl/core.sv`. The parameter `DEBUG_REGFILE` is
declared but not propagated to the register file.

### Clock, reset and debug

| Signal | Direction | Meaning |
|---|---|---|
| `clk_i` | In | Rising-edge clock |
| `arst_ni` | In | Asynchronous active-low reset |
| `debug_halt_req_i` | In | Request drain, then halt |
| `debug_resume_i` | In | Resume a halted core |
| `debug_resume_pc_i[31:0]` | In | PC loaded on resume |
| `debug_fetch_busy_i` | In | Instruction fetch is outstanding; halt waits for it to clear |
| `debug_halted_o` | Out | Core has drained and is halted |
| `debug_pc_o[31:0]` | Out | Current fetch PC |
| `debug_gpr_we_i`, `debug_gpr_addr_i[4:0]`, `debug_gpr_wdata_i[31:0]` | In | GPR write, accepted only while halted; `x0` stays zero |
| `debug_gpr_rdata_o[31:0]` | Out | Combinational read of the GPR selected by `debug_gpr_addr_i` |

Without debug, tie the request, resume, write and `debug_fetch_busy_i` inputs low.

### Interrupts

| Signal | Direction | Meaning |
|---|---|---|
| `irq_external_i` | In | Machine external interrupt request, level, active high (`mip.MEIP`, cause 11) |
| `irq_timer_i` | In | Machine timer interrupt request (`mip.MTIP`, cause 7) |
| `irq_software_i` | In | Machine software interrupt request (`mip.MSIP`, cause 3) |

The requests are levels: the source holds a line until software clears it. An
interrupt is taken when it is pending in `mip`, enabled in `mie`, and
`mstatus.MIE` is set. Tie the lines low if unused.

### Instruction memory

| Signal | Direction | Meaning |
|---|---|---|
| `inst_req_o` | Out | Fetch request while fetch is enabled |
| `inst_grnt_i` | In | Request accepted |
| `inst_addr_o[31:0]` | Out | Byte address of the instruction (the fetch PC) |
| `inst_data_i[31:0]` | In | Instruction word |
| `inst_valid_i` | In | Qualifies `inst_data_i` |

The fetch register takes a new instruction only when the core is not stalled,
the request is granted and `inst_valid_i` is high. In every other cycle the
register is invalidated, so an instruction is never executed twice when the
grant is withdrawn. There is no error response.

### Data memory

| Signal | Direction | Meaning |
|---|---|---|
| `data_mem_req_o`, `data_mem_valid_o` | Out | Load/store request |
| `data_mem_grnt_i` | In | Request accepted |
| `data_mem_addr_o[31:0]` | Out | Effective byte address |
| `data_mem_rdata_i[31:0]` | In | Aligned read word |
| `data_mem_wdata_o[31:0]` | Out | Store data, shifted onto its byte lanes |
| `data_mem_wstrb_o[3:0]` | Out | Byte-lane enables (SB: 1, SH: 2 adjacent, SW: 4) |
| `data_mem_ren_o`, `data_mem_wen_o` | Out | Read / write indicators |

**Handshake.** There is no separate response channel. The request is combinational
from the instruction at the R2 register. While `data_mem_req_o` is high and
`data_mem_grnt_i` is low the whole pipeline is frozen. In the cycle where grant
is high, the core samples `data_mem_rdata_i`, extracts the byte, halfword or
word and loads it into `mem_rdata_q` at the clock edge. **Read data must
therefore be valid in the same cycle as the grant.** A multi-cycle memory must
hold grant low until the data is ready; `tlul_core_bridge` does this.

```mermaid
sequenceDiagram
    participant C as core (R2 instruction)
    participant B as bridge / memory
    C->>B: data_mem_req_o=1, addr, wstrb, wdata
    Note over C: memory_stall = req & !grnt, pipeline frozen
    B-->>C: data_mem_grnt_i=0 (waiting)
    B-->>C: data_mem_grnt_i=1, data_mem_rdata_i valid
    Note over C: load data captured into R3, pipeline advances
```

Misaligned accesses and access faults are neither detected nor reported.

## 4. Pipeline and control behavior

### 4.1 Stages

| Stage | Module(s) | Behavior |
|---|---|---|
| Fetch | `core_fetch` | Presents the PC, accepts a granted valid instruction, advances the PC by four. Debug resume, exception redirect and branch redirect take priority over sequential fetch |
| Decode | `core_decoder_rv32m`, `core_regfile` | Decodes, builds immediates, selects operands, reads the GPRs, flags illegal encodings, and produces R1 |
| Execute | `core_execution`, `alu`, `mul_div_unit` | ALU, branch/jump resolution, link address, M operations, CSR access; produces R2 |
| Memory | `core_mem` | Issues the data request from R2, formats byte lanes and load data; produces R3 |
| Writeback | `core_writeback` | Selects load data or ALU result; produces R4, which drives the regfile write |

### 4.2 Stall, bubble and flush

| Control | Source | Effect |
|---|---|---|
| `pipeline_stall` | `mul_div_busy` OR `memory_stall` OR `debug_halted` | Freezes every stage and blocks the regfile write |
| `load_use_stall` | Instruction in the fetch register reads the `rd` of a load in R1 | Holds fetch and the fetch register and inserts a bubble into R1 |
| `branch_redirect` | Taken branch or jump in R2 | Loads the branch target into the PC, clears the fetch register and R1; R2 is also cleared unless the pipeline is stalled |
| `trap_redirect` | `ecall`, `ebreak`, `mret` or a taken interrupt in R1 | Loads `mtvec` (or `mepc` for `mret`) into the PC and clears the fetch register and R1; see Section 8 |
| `irq_take` | Pending interrupt and R1 valid, not stalled, no older branch redirecting | Squashes the instruction in R1 (it becomes a bubble in R2) and takes the trap |

When a redirect coincides with a global stall, the redirecting instruction in R2 is
held until it can advance, because a JAL/JALR must still write its link value.
In the current design this coincidence cannot occur (a halt needs an empty
pipeline, memory stalls come from a load/store in R2, and a wrong-path multiply
is masked by `branch_redirect`), so the hold is a defensive property. By this
analysis a mutation that removes it is equivalent, and none of the tests
distinguishes it.
Wrong-path instructions never reach CSR, exception or multiply logic: those
enables are masked by `branch_redirect`.

### 4.3 Forwarding and load-use

The forwarding unit compares the sources of the instruction in R1 with the
destinations in R2, R3 and R4 and prefers the youngest producer. Loads are
never forwarded from R2 because their data does not exist yet; from R3 on they
forward the loaded data. Store data is forwarded the same way.

```text
cycle           1    2    3    4    5    6    7
lw  x5,0(x1)    IF   ID   EX   MEM  WB
add x6,x5,x5         IF   ID   --   ID   EX   MEM     <- distance 1: one bubble
```

At cycle 3 `add` waits in the fetch register while the load sits in R1; a
bubble enters R1. Once the load reaches R3 the consumer is in R1 and receives
the load data by forwarding. A consumer two or more instructions after the load
needs no stall. A load into `x0` never creates a hazard.

### 4.4 Jumps and branches

```mermaid
flowchart TD
    A["Instruction in R1"] --> B{"opcode"}
    B -- "branch" --> C["compare rs1, rs2 in alu"]
    B -- "JAL" --> D["jump = 1<br/>target = pc + imm"]
    B -- "JALR" --> E["jump = 1, jalr = 1<br/>target = (rs1 + imm) & ~1"]
    C --> F{"taken?"}
    D --> G["alu_out = pc + 4 (link)"]
    E --> G
    F -- yes --> H["branch_taken, target = pc + imm"]
    F -- no --> I["continue sequentially"]
    G --> H2["branch_taken"]
    H --> R["R2 register: branch_redirect"]
    H2 --> R
    R --> S["PC = target; squash fetch register and R1"]
```

`branch_taken = branch_sel && (jump || condition)`. For jumps, `alu_out` carries
`pc + 4`, which is written to `rd`. Link and target use the PC of the jump itself
(carried alongside the instruction), not the current fetch PC. A taken branch or
jump costs two cycles.

### 4.5 Debug halt and resume

```mermaid
stateDiagram-v2
    [*] --> RUNNING
    RUNNING --> DRAINING: halt_req
    DRAINING --> RUNNING: halt_req dropped
    DRAINING --> HALTED: pipeline empty
    HALTED --> RUNNING: resume
    note right of DRAINING
        fetch disabled; waits for all valid
        bits, memory request, M unit
        and fetch_busy to clear
    end note
    note right of HALTED
        pipeline_stall = 1
        GPR write enabled
        resume loads debug_resume_pc_i
    end note
```

On resume the fetch PC is loaded with `debug_resume_pc_i` and the fetch register
is invalidated. Because the pipeline drains before halting, every instruction
is executed exactly once across halt/resume (see `core_debug_tb`).

## 5. Instruction set

| Family | Operations | Notes |
|---|---|---|
| Integer ALU | ADD, SUB, SLL, SLT, SLTU, XOR, SRL, SRA, OR, AND and immediate forms | SRL/SRA select on `invert`; shift amount is `operand_b[4:0]` |
| Loads / stores | LB, LH, LW, LBU, LHU, SB, SH, SW | Little-endian lanes; no misalignment handling |
| Branches | BEQ, BNE, BLT, BGE, BLTU, BGEU | Resolved in execute |
| Jumps | JAL, JALR | Link `pc + 4`; JALR clears target bit 0 |
| Upper immediate | LUI, AUIPC | |
| M extension | MUL, MULH, MULHSU, MULHU, DIV, DIVU, REM, REMU | See Section 7 |
| System | ECALL, EBREAK, MRET, SRET, CSRRW/S/C and immediate forms | See Section 8 |
| FENCE | Decoded (opcode `0001111`), executes as a no-op | No memory-ordering interface; no FENCE.I |

Decoder rules: reserved shift-immediate and OP `funct7` encodings and unknown
opcodes set `illegal_inst`. That flag is **not yet routed to a trap**: an illegal
instruction executes as a no-op.

### 5.1 Fields and immediates

| Format | Construction | Used by |
|---|---|---|
| I | sign-extend `[31:20]` | OP-IMM, loads, JALR |
| S | sign-extend `{[31:25],[11:7]}` | Stores |
| B | sign-extend `{[31],[7],[30:25],[11:8],0}` | Branches |
| U | `{[31:12],12'b0}` | LUI, AUIPC |
| J | sign-extend `{[31],[19:12],[20],[30:21],0}` | JAL |
| CSR immediate | zero-extend `[19:15]` | CSRRWI/SI/CI |

Fields: `opcode [6:0]`, `rd [11:7]`, `funct3 [14:12]`, `rs1 [19:15]`, `rs2 [24:20]`,
`funct7 [31:25]`. Source-register addresses used for hazard checks are zeroed
when the instruction does not read that source, so unused encoding bits never
cause spurious stalls or forwards.

### 5.2 ALU

The ALU is combinational: 32-bit add/subtract, shifts, signed/unsigned compare,
XOR/OR/AND. ADDI with a negative immediate is an addition; only register SUB
(and SRAI/SRA for shifts) sets `invert`. The branch comparison is separate from
the selected result.

## 6. Loads, stores and registers

Loads select the byte with `addr[1:0]` and the halfword with `addr[1]`; LB/LH
sign-extend and LBU/LHU zero-extend. Stores shift data onto the lanes enabled by
`data_mem_wstrb_o`. The register file has two combinational read ports and one
clocked write port; reset clears it. The debug port reads and writes through a
third path while halted.

## 7. Multiply and divide

`mul_div_unit` registers its operands and returns the result one stall cycle
later: the pipeline is frozen for that cycle and the result replaces the ALU
output in R2. Operands come from the forwarded register values, and the result
is forwarded like any other ALU result. MULH/MULHSU/MULHU use explicit
sign-extension of 64-bit products. Division by zero returns all ones (quotient)
and the dividend (remainder). Signed overflow (`INT_MIN / -1`) returns
`INT_MIN` for DIV and `0` for REM. These cases are covered by `rv32um` and
`muldiv_forward.S`.

## 8. CSRs and traps

The CSR unit starts in machine privilege and holds machine CSRs (`mstatus`,
`misa`, `mie`, `mtvec`, `mscratch`, `mepc`, `mcause`, `mtval`, `mip`, `mcycle`,
`minstret`, `mhartid`) and supervisor CSRs (`sstatus`, `sie`, `stvec`,
`sscratch`, `sepc`, `scause`, `stval`, `sip`, `satp`).

- CSR write data is the forwarded `rs1` value, or the zero-extended 5-bit
  immediate for the immediate forms. A CSR instruction returns the old CSR value
  to `rd`.
- `misa` reads `0x40001100` (RV32, I and M). It is currently writable by
  CSRRW, which a compliant WARL implementation would not allow.
- `mcycle` increments every cycle; `minstret` is **not** incremented.
- ECALL and EBREAK raise an exception: `mepc` is the address of the instruction,
  `mcause` is 11 (ECALL, always reported as from machine mode) or 3, `mtval` is 0,
  `mstatus.MPIE` takes `MIE` and `MIE` clears. The instruction after them is
  squashed and fetch continues at the trap vector. MRET restores `MIE` from `MPIE`
  and continues at `mepc`; SRET produces a return control but there is no supervisor
  execution.
- **Interrupts.** A pending (`mip`), enabled (`mie`) machine interrupt is taken when
  `mstatus.MIE` is set. The core takes it on the instruction in R1 when that
  instruction is valid, the pipeline is not frozen and no older branch is
  redirecting. That instruction is squashed with no side effect (no register,
  memory, CSR or multiply effect), `mepc` holds its address, and it runs exactly
  once after `mret`. Handler entry sets `mcause[31]`, with code 11 (external),
  3 (software) or 7 (timer); several pending interrupts are taken in that order
  of priority (external, software, timer). The latency is a few cycles when the
  pipeline is running.
- `mtvec[1:0]` selects the mode: 0 direct (all traps to the base), 1 vectored
  (interrupts to base + 4 * cause, exceptions to the base). Traps are always
  taken in machine mode; delegation is not implemented.
- A handler must acknowledge the interrupt source and let that take effect before
  `mret`, for example by reading a register of the source after clearing it; a
  level that is still high is taken again.
- `mip` is read-only and mirrors the three request inputs.

CSRRS/CSRRC are implemented only for `mstatus`, `mie`, `sstatus` and `sie`; the
other CSRs accept CSRRW/CSRRWI.

## 9. Module map

| Module | Responsibility |
|---|---|
| `core` | Integrates the stages; combines `pipeline_stall` and `load_use_stall`; selects the R3 forwarding value |
| `core_pkg` | Types (`core_ctrl_t`, `operands_t`, `alu_result_t`, `branch_ctrl_t`), opcodes, CSR addresses, causes |
| `core_fetch` | PC, instruction/PC/valid register, redirect priority |
| `core_decoder_rv32m` | Decode, operand selection, illegal flags, R1 with bubble/flush, regfile instance |
| `core_regfile` | 32 x 32 registers, two read ports, one write port, debug port |
| `core_execution` | R2 register, ALU and M unit, CSR access, trap controls, redirect |
| `alu` | Arithmetic/logic, branch condition, jump link and target |
| `mul_div_unit` | M operations |
| `core_mem` | Data request, lane formatting, R3 register |
| `core_writeback` | R4 register and result select |
| `forwarding_unit` | R2/R3/R4 operand and store-data forwarding |
| `hazard_detection_unit` | `pipeline_stall` and `load_use_stall` |
| `core_debug_control` | Halt/resume FSM |
| `csr_unit` | CSR state, privilege, trap vector |

Source files for the removed legacy blocks (`rvc_decoder`, `BranchPredictionUnit`,
`pipelinemanager`, `core_decoder_legacy`, `core_if`, `alu_pkg`) no longer exist;
the core has no compressed or predicted-branch path.

## 10. Known limits

- No RV32C, Zifencei, A, F/D or S-mode execution.
- `illegal_inst` is decoded but not delivered as an exception.
- No instruction/data access faults and no misaligned access support; accesses
  must be naturally aligned.
- Interrupts are machine-mode only, with no delegation and no per-hart contexts;
  `minstret` is not counted; `misa` is writable.
- CSR read-modify-write is partial (Section 8).
- ECALL, EBREAK, MRET, `mepc`/`mcause`/`mscratch`/`mie`/`mstatus` and the three
  machine interrupts are exercised by `trap_irq.S` (bare core) and by the SoC
  interrupt firmware test. Vectored `mtvec`, `mtval`, SRET and the supervisor CSRs
  are not tested.
- Taking an interrupt while the pipeline is stalled is deliberately deferred. A
  mutation that removes the stall guard, and one that lets ECALL act while stalled,
  are behaviorally equivalent in the current design and no test distinguishes them.
- The core does not provide bus protection, caches or translation.

## 11. Integration checklist

1. Drive `clk_i`; hold `arst_ni` low long enough to reset all state.
2. Provide an instruction source that returns a 32-bit word for each granted
   request with `inst_valid_i`.
3. Provide a data source that returns the aligned read word **in the cycle of
   `data_mem_grnt_i`** and honors `data_mem_wstrb_o`.
4. Tie unused debug inputs low; drive `debug_fetch_busy_i` with the instruction-side
   outstanding-transaction flag when debug halt is used.
5. Drive `irq_external_i`, `irq_timer_i` and `irq_software_i` from level sources, or
   tie them low.
6. Compile with `hw/core/core.f`, which lists the sources in dependency order.

## 12. Related documents and RTL

- [`verify_spec.md`](verify_spec.md) - verification plan, results and compliance evidence
- [`../README.md`](../README.md) - integration guide
- [`../verify/compliance/README.md`](../verify/compliance/README.md) - ISA compliance flow
- RTL in [`../rtl/`](../rtl): [`core.sv`](../rtl/core.sv), [`core_fetch.sv`](../rtl/core_fetch.sv),
  [`core_decoder_rv32m.sv`](../rtl/core_decoder_rv32m.sv), [`core_execution.sv`](../rtl/core_execution.sv),
  [`alu.sv`](../rtl/alu.sv), [`mul_div_unit.sv`](../rtl/mul_div_unit.sv),
  [`core_mem.sv`](../rtl/core_mem.sv), [`forwarding_unit.sv`](../rtl/forwarding_unit.sv),
  [`hazard_detection_unit.sv`](../rtl/hazard_detection_unit.sv), [`csr_unit.sv`](../rtl/csr_unit.sv)
