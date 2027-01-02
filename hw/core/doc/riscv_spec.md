# Auriga RISC-V Core Specification

Specification of the Auriga core as implemented by [`hw/core/rtl`](../rtl). It
describes what the RTL does; verification evidence is summarized in Section 12 and
detailed in [`verify_spec.md`](verify_spec.md). The normative RISC-V specifications it
builds on are listed in [Section 14](#14-references). Companion documents:

| Document | Content |
|---|---|
| [`configuration.md`](configuration.md) | The five profiles (smallest, small, medium, performance, full), every configuration knob, RV32E, the halt behavior without Zicsr and the verification matrix |
| [`isa_reference.md`](isa_reference.md) | Every instruction, its format, encoding and latency; the Xauriga custom instructions |
| [`csr_reference.md`](csr_reference.md) | Every CSR with fields and reset values; hardware performance monitors |
| [`verify_spec.md`](verify_spec.md) | Verification plan, test inventory, commands and results |

## 1. Overview and status

The core is a single-hart, in-order, five-stage processor that is configured at
elaboration from a base RV32I/RV32E core with machine-mode
traps and interrupts, a halt/resume debug interface, hardware performance
monitors, an optional retirement trace port and a small custom instruction
extension (Xauriga). It has separate instruction and data request/grant ports and
contains no memory or cache.

| Property | Implementation |
|---|---|
| ISA | Configurable: RV32I or RV32E, optional Zicsr, Zicntr, M or Zmmul, Xauriga (`misa = 0x40801100` with the performance and full profiles). No C, A, F, D, S or U. See [`configuration.md`](configuration.md) |
| Privilege | Machine mode only |
| Pipeline | Five stages: fetch, decode, execute, memory, writeback; one instruction per cycle when not stalled |
| Hazards | Full forwarding from three producers; one bubble for a load followed by its consumer |
| Branches | Optional dynamic prediction (`BTB_ENTRIES`): a correctly predicted branch or jump costs no bubble, a wrong or missing prediction three |
| Multiply/divide | Single-cycle unit: two cycles per instruction (one frozen cycle). Serial unit (medium profile): 34 cycles (33 frozen) |
| Traps | ECALL, EBREAK, illegal instruction, illegal CSR access, machine external/timer/software interrupts, vectored `mtvec`. Without Zicsr (smallest profile) an exception halts the core at the faulting PC instead |
| Performance monitors | `mcycle`, `minstret` and up to 29 programmable 64-bit event counters |
| Debug | Halt, resume at a given PC, single-step, EBREAK-to-debug, GPR and CSR read/write while halted |
| Trace | Optional retirement trace port (`TRACE_EN`) with a simulation printer |
| Configuration | Profile (smallest, small, medium, performance, full) and knobs: RV32E, Zicsr, Zicntr, interrupts, M level, multiply/divide style, Xauriga, counters, register reset, trap address, boot address, hart id, trace |
| Reset | Asynchronous active-low `arst_ni`; fetch starts at `BOOT_ADDR` (default `0x00000000`) |

**Conformance claim.** The core passes the pinned riscv-tests `rv32ui` and `rv32um`
suites (excluding `fence_i` and `ma_data`) and the Auriga directed tests in the
bare-core testbench with randomized memory wait states and, except for the
testbench-specific ones, through the TileLink bridge in `auriga_tlul_soc`. It is
**not** certified RISC-V compliant: misaligned-access and access-fault exceptions,
instruction-address-misaligned exceptions, Zifencei semantics, the C extension,
supervisor and user modes, PMP and the debug-mode CSRs are not implemented
(Section 13).

### 1.1 Block diagram

The pipeline as it is implemented: the five stages, the fetch register and the
pipeline registers `R1` to `R4`, the forwarding, hazard, CSR, debug and trace
blocks, and the redirect, forwarding and write-back paths. Each block carries the
RTL module and signal names from [`hw/core/rtl`](../rtl); a stage works on the
register in front of it (Section 2.1).

![Auriga core pipeline](figures/core_pipeline.svg)

| File | Use |
|---|---|
| [`core_pipeline.svg`](figures/core_pipeline.svg) | Vector figure shown above |
| [`core_pipeline.png`](figures/core_pipeline.png) | Raster copy (2x) for slides and documents |
| [`core_pipeline.drawio`](figures/core_pipeline.drawio) | Editable source for [diagrams.net](https://app.diagrams.net) or the draw.io desktop app (arrows are free-standing lines: move them with their boxes) |

How the figure maps to the RTL: IF is `core_fetch` (`pc_q`, the fetch register)
with `core_branch_predictor`;
ID is `core_decoder_rv32m` with `core_regfile` (output register R1); EX is
`core_execution` with `alu`, `mul_div_unit`, `forwarding_unit` and the CSR
interface of `csr_unit` (R2); MEM is `core_mem` (R3); WB is `core_writeback`
(R4) and the register-file write. `hazard_detection_unit`, `core_debug_control`
and `core_trace` are the blocks below the pipeline; the red, green and blue paths
are `branch_redirect` / `trap_target`, the three forwarding sources and
`wb_result` in `core.sv`, and the purple path trains the predictor
(`branch_resolve`).

The same structure as a Mermaid graph (renders on GitHub):

```mermaid
flowchart LR
    IMEM[(Instruction<br/>port)] --> F["Fetch<br/>core_fetch"]
    F --> D["Decode<br/>core_decoder_rv32m<br/>core_regfile"]
    D -- R1 --> X["Execute<br/>core_execution<br/>alu, mul_div_unit"]
    X -- R2 --> M["Memory<br/>core_mem"]
    M -- R3 --> W["Writeback<br/>core_writeback"]
    W -- R4 --> RF[("core_regfile<br/>x0..x31")]
    RF --> D
    M <--> DMEM[(Data<br/>port)]
    X <--> CSR["csr_unit<br/>traps, counters"]
    X -. "branch_redirect" .-> F
    BP["core_branch_predictor<br/>BTB, 2-bit counters"] -. "prediction" .-> F
    X -. "branch outcome" .-> BP
    CSR -. "trap vector / mepc" .-> F
    FWD{{"forwarding_unit"}} -. operands .-> X
    HZ{{"hazard_detection_unit"}} -. "stall / load_use_stall" .-> F
    DBG["core_debug_control"] -. "halt, fetch enable" .-> F
    TR["core_trace"] -. "trace_o" .-> OUT[(trace port)]
    IRQ[("irq_external_i<br/>irq_timer_i<br/>irq_software_i")] --> CSR
```

## 2. Architecture

This chapter walks through the core from the top down: how the stages and
registers fit together (2.0), how an instruction moves through them (2.1), one
subsection per stage with its internal structure (2.2 to 2.7), the interlocks that
keep the stages consistent (2.8, 2.10, 2.11), the debug halt controller (2.12),
and worked cycle-by-cycle examples (2.13). All figures are drawn from the RTL in
[`hw/core/rtl`](../rtl); the signal names are the ones used there.

### 2.0 Overview and module map

**Datapath.** Every arrow that crosses a register boundary is a pipeline register
(`R1` to `R4`, plus the fetch register). Dotted arrows are control or feedback.

```mermaid
flowchart LR
    PC["pc_q<br/>(core_fetch)"] -- "inst_addr_o" --> IPORT[("Instruction<br/>port")]
    IPORT -- "inst_data_i<br/>grnt and valid" --> FR["Fetch register<br/>instruction, pc, valid,<br/>prediction"]
    BP["Branch predictor<br/>BTB, 2-bit counters"] -- "predicted target" --> PC
    PC -- "lookup" --> BP
    R2 -. "branch outcome" .-> BP
    FR --> DEC["Decode<br/>fields, immediate,<br/>control record,<br/>operand select"]
    RF[("Register file<br/>x0..x31<br/>2 read, 1 write")] -- "rs1, rs2" --> DEC
    DEC --> R1["R1<br/>operands, core_ctrl_t,<br/>pc, instruction"]
    R1 --> FWD{{"Forwarding<br/>unit"}}
    FWD -- "op_a, op_b,<br/>store_data" --> EX["Execute<br/>ALU, branch compare,<br/>mul/div, CSR, trap detect"]
    EX --> R2["R2<br/>alu_out, branch target<br/>and taken, store data,<br/>core_ctrl_t"]
    R2 --> MEM["Memory<br/>request, lane steering,<br/>load align"]
    MEM <--> DPORT[("Data<br/>port")]
    MEM --> R3["R3<br/>alu result, load data,<br/>core_ctrl_t"]
    R3 --> WB["Writeback<br/>(core_writeback)"]
    WB --> R4["R4<br/>alu result, load data,<br/>core_ctrl_t"]
    R4 -- "mem_sel mux<br/>wb_result" --> RF
    R4 -. "bypass at decode" .-> DEC
    R2 -. "forward" .-> FWD
    R3 -. "forward" .-> FWD
    R4 -. "forward" .-> FWD
    R2 -. "branch_redirect" .-> PC
    EX -. "csr_en, csr_op, csr_addr, csr_wdata" .-> CSR["csr_unit<br/>mstatus, mepc, mcause,<br/>counters, interrupts"]
    CSR -. "csr_rdata, csr_illegal" .-> EX
    CSR -. "trap_vector, mepc,<br/>irq_pending" .-> PC
```

**Module map.** [`core`](../rtl/core.sv) is a structural top: it owns the
cross-stage control signals and instantiates one module per row.

| Module | File | Owns | Pipeline register it holds |
|---|---|---|---|
| `core_fetch` | [`core_fetch.sv`](../rtl/core_fetch.sv) | Program counter, instruction-port request | `pc_q`, fetch register (`instruction_q`, `instruction_pc_q`, `instruction_valid_q`, `prediction_q`) |
| `core_branch_predictor` | [`core_branch_predictor.sv`](../rtl/core_branch_predictor.sv) | Branch target buffer and counters (built with `BTB_ENTRIES` > 0) | predictor table |
| `core_decoder_rv32m` | [`core_decoder_rv32m.sv`](../rtl/core_decoder_rv32m.sv) | Field extraction, immediates, control record, operand select, hazard source addresses; instantiates `core_regfile` | R1 (`operands_o`, `core_ctrl_o`, `program_cnt_o`, `instruction_o`) |
| `core_regfile` | [`core_regfile.sv`](../rtl/core_regfile.sv) | 32 (RV32E: 16) architectural registers | - |
| `forwarding_unit` | [`forwarding_unit.sv`](../rtl/forwarding_unit.sv) | Operand replacement from R2, R3, R4 | none (combinational) |
| `hazard_detection_unit` | [`hazard_detection_unit.sv`](../rtl/hazard_detection_unit.sv) | `pipeline_stall`, `load_use_stall` | none (combinational) |
| `core_execution` | [`core_execution.sv`](../rtl/core_execution.sv) | ALU result, branch resolution, CSR issue, trap detection; instantiates `alu` and `mul_div_unit` | R2 (`alu_result_o`, `core_ctrl_o`, `store_data_o`) |
| `core_mem` | [`core_mem.sv`](../rtl/core_mem.sv) | Data-port request, byte-lane steering, load extraction | R3 (`alu_result_o`, `mem_rdata_o`, `core_ctrl_o`) |
| `core_writeback` | [`core_writeback.sv`](../rtl/core_writeback.sv) | Result select (`mem_sel`) for the register file | R4 (`alu_result_q`, `mem_read_data_q`, `core_ctrl_q`) |
| `csr_unit` | [`csr_unit.sv`](../rtl/csr_unit.sv) | CSRs, trap entry/return, interrupt pending logic, counters (built with `ZICSR_EN`) | CSR state |
| `core_debug_control` | [`core_debug_control.sv`](../rtl/core_debug_control.sv) | Halt/resume state machine | `debug_state_q` |
| `core_trace` | [`core_trace.sv`](../rtl/core_trace.sv) | Retirement record | trace register (`TRACE_EN`) |

**What travels with an instruction.** The decoder builds one control record,
`core_ctrl_t` ([`core_pkg.sv`](../rtl/core_pkg.sv)), and every stage forwards it
unchanged to the next register, so each stage only looks at the fields it needs.
The data travels beside it.

| Item | Fields | Written by | Used by |
|---|---|---|---|
| `core_ctrl_t.addr` | `rs1_addr`, `rs2_addr`, `rd_addr` (source addresses zeroed when the instruction does not read them) | decode | forwarding unit, hazard unit |
| `alu_ctrl` | `alu_op`, `alu_sel`, `invert` (SUB/SRA), `xaur` | decode | ALU |
| `branch_ctrl` | `branch_op`, `branch_sel`, `jump`, `jalr` | decode | ALU, redirect logic |
| `mem_ctrl` | `mem_op`, `mem_sel`, `load_sel`, `store_sel` | decode | memory stage, hazard unit, forwarding unit, writeback select |
| `csr_ctrl`, `sys_op` | CSR operation, address, write flag; `SYS_ECALL`, `SYS_EBREAK`, `SYS_MRET`, `SYS_WFI` (FENCE decodes to no-operation) | decode | execute |
| `mul_ctrl` | `mul_op`, `mul_en` | decode | execute |
| `operand_ctrl` | `op_mux_sel_0/1` (register, immediate, PC or zero), `rd_addr` | decode | decode, forwarding unit |
| `reg_write_en`, `illegal_inst`, `valid` | write enable, reserved encoding, slot holds a real instruction | decode | all stages; `valid` empty slots are bubbles |
| `operands_t` | `op_a`, `op_b`, `store_data`, `sign_extended` (the immediate) | decode, then the forwarding unit | execute |
| `alu_result_t` | `alu_out`, `adder`, `compare`, `zero`, `branch_taken`, `branch_target` | execute | memory (address), redirect logic |

A **bubble** is an all-zero control record: `valid = 0` and `reg_write_en = 0`, so it
changes no state in any stage. Bubbles are how every stall and flush in this core is
expressed.

### 2.1 Pipeline registers and timing

`R1` to `R4` name the registers at the outputs of decode, execute, memory and
writeback. The fetch register holds the instruction word. Logic acts on the
contents of the register in front of it.

| Slot (cycle) | Instruction is in | Logic that works on it |
|---|---|---|
| IF (`t`) | `pc_q` | Puts the address on `inst_addr_o`; the instruction is captured at the end of the cycle |
| ID (`t+1`) | fetch register | Decodes, reads `rs1`/`rs2`, builds the immediate, selects operands; result into R1 |
| EX (`t+2`) | R1 | ALU, branch compare, CSR access, trap detection, multiply start; result into R2 |
| MEM (`t+3`) | R2 | Presents the data request; load data is captured into R3 |
| WB (`t+4`) | R3 | Registers the ALU result and the load data into R4; the select (`mem_sel`) is applied at the output of R4 |
| RF (`t+5`) | R4 | The register file is written at the end of the cycle |

A register-file write therefore completes at the end of cycle `t+5`. The instruction
decoded in the same cycle sees the value through a bypass in the decoder, and the
forwarding unit covers the instructions behind it.

The journey of one instruction, with the register that holds it after each stage:

```mermaid
flowchart LR
    IF["IF  (t)<br/>pc_q on inst_addr_o"] -->|"fetch register"| ID["ID  (t+1)<br/>decode, register read"]
    ID -->|"R1"| EX["EX  (t+2)<br/>ALU, branch, CSR,<br/>trap, mul/div start"]
    EX -->|"R2"| MEM["MEM (t+3)<br/>data request"]
    MEM -->|"R3"| WB["WB  (t+4)<br/>select result"]
    WB -->|"R4"| RF["RF  (t+5)<br/>register file write"]
```

Because a stage works on the register in front of it, five instructions are in
flight at once and each register is owned by exactly one module (Section 2.0).
In the steady state, with no stall, the occupancy is:

| Cycle | IF (`pc_q`) | Fetch register (ID) | R1 (EX) | R2 (MEM) | R3 (WB) | R4 (RF) |
|---|---|---|---|---|---|---|
| `t` | I0 | - | - | - | - | - |
| `t+1` | I1 | I0 | - | - | - | - |
| `t+2` | I2 | I1 | I0 | - | - | - |
| `t+3` | I3 | I2 | I1 | I0 | - | - |
| `t+4` | I4 | I3 | I2 | I1 | I0 | - |
| `t+5` | I5 | I4 | I3 | I2 | I1 | I0 |

`I0` is written to the register file at the end of cycle `t+5`.

![Load followed by its consumer: one bubble](figures/pipeline_load_use.svg)

*Source: [`wavedrom/pipeline_load_use.json`](wavedrom/pipeline_load_use.json).*

### 2.2 Fetch stage

Module [`core_fetch`](../rtl/core_fetch.sv). It owns the program counter `pc_q`
(reset to `BOOT_ADDR`) and the fetch register.

```mermaid
flowchart TB
    START(["each clock edge"]) --> RST{"arst_ni low?"}
    RST -- yes --> R0["pc_q = BOOT_ADDR<br/>fetch register invalid"]
    RST -- no --> DR{"debug_resume_i?"}
    DR -- yes --> D1["pc_q = debug_resume_pc_i<br/>fetch register invalid"]
    DR -- no --> EXC{"exception_i?<br/>trap, interrupt or MRET"}
    EXC -- yes --> E1["pc_q = pc_next_i<br/>fetch register invalid"]
    EXC -- no --> BR{"branch_i?<br/>fetch redirect from R2"}
    BR -- yes --> B1["pc_q = branch_pc_i<br/>fetch register invalid"]
    BR -- no --> ST{"stall_i?<br/>pipeline_stall or load_use_stall"}
    ST -- yes --> HOLD["hold pc_q and fetch register"]
    ST -- no --> GR{"inst_grnt_i and inst_valid_i<br/>and fetch enabled or pending?"}
    GR -- yes --> TAKE["instruction_q = inst_data_i<br/>instruction_pc_q = pc_q<br/>valid = 1<br/>pc_q = predicted target, else pc_q + 4"]
    GR -- no --> BUB["fetch register invalid<br/>(bubble), pc_q unchanged"]
```

* `inst_req_o` is high while the debug controller allows fetching; `inst_addr_o` is
  `pc_q`.
* The fetch register takes a new instruction, and `pc_q` advances (by 4, or to the
  predicted target), only when
  the pipeline is not stalled, `inst_grnt_i` and `inst_valid_i` are both high, and
  fetching is enabled (or a fetch is outstanding while draining for debug). In every
  other cycle the register is **invalidated**, so an instruction is never decoded
  twice.
* Redirects take priority over sequential fetch, in this order: debug resume,
  trap/MRET (`exception_i`, target from `csr_unit`), branch redirect (`branch_i`,
  target from execute). A redirect loads `pc_q` and invalidates the fetch register.
  The module also has a `flush_i` input that only invalidates; in `core` it is wired
  to the same signal as `branch_i`, so the branch case above covers it.
* The three redirect inputs are checked before `stall_i`, so a redirect that is
  already asserted is not delayed by a stall. Trap, interrupt and `MRET` are only
  raised when the pipeline is not stalled; the redirects that can be asserted while
  it is frozen are the debug resume (issued while halted) and a branch redirect that
  waits in R2, which loads the same target again and is harmless.
* There is no prefetch queue: one fetch is outstanding at a time. Which address
  follows is decided by the branch predictor below, or is always `pc_q + 4` without
  one.
* The fetch register keeps the program counter of the instruction it holds
  (`instruction_pc_q`), which differs from `pc_q` (the address of the next
  fetch). Decode uses `instruction_pc_q` for `AUIPC`, JAL and branches.

| Signal | Source | Meaning |
|---|---|---|
| `fetch_enable_i` | `core_debug_control` (running and no exception hold) | Allows `inst_req_o` |
| `fetch_pending_i` | `debug_fetch_busy_i` | A fetch accepted by the bus but not yet returned while draining for debug |
| `stall_i` | `pipeline_stall` or `load_use_stall` | Holds `pc_q` and the fetch register |
| `exception_i`, `pc_next_i` | `trap_redirect`, `trap_target` | Trap, interrupt, `MRET` |
| `branch_i`, `branch_pc_i` | `branch_redirect`, `redirect_pc` | Fetch was on the wrong path |
| `prediction_i`, `prediction_o` | `core_branch_predictor`; to decode | Prediction for the address being fetched; the one kept with the fetched instruction |
| `debug_resume_i`, `debug_resume_pc_i` | `core_debug_control`, debug port | Resume at a given PC |

#### Branch prediction

With `BTB_ENTRIES` > 0, [`core_branch_predictor`](../rtl/core_branch_predictor.sv)
is a direct-mapped branch target buffer, indexed by `pc[log2(N)+1:2]` and tagged with
the remaining upper bits. Each entry holds a target and a 2-bit saturating counter.

* **Lookup** (combinational, on `pc_q`): a tag hit with the counter in a "taken" state
  predicts the stored target, so fetch continues there in the next cycle. A jump to
  itself (`j .`) is the exception: it is never predicted (Section 4.2, rule 1).
* **Update** (once, when the instruction leaves execute): a taken branch or jump writes
  its entry; a new conditional branch starts weakly taken, a jump strongly taken. A
  not-taken branch decrements an existing entry and never allocates one.
* **Check** (execute): the prediction travels with the instruction. If the predicted
  next address differs from the real one (wrong direction, wrong target, or a taken
  prediction for an instruction that is not a branch), `branch_redirect` squashes the
  three younger instructions and loads the right address. The table therefore affects
  only timing, never results, and needs no flush when code changes.

There is no return-address stack: a return is predicted to go where it went last time.

### 2.3 Decode stage

Module [`core_decoder_rv32m`](../rtl/core_decoder_rv32m.sv) with
[`core_regfile`](../rtl/core_regfile.sv).

```mermaid
flowchart LR
    FR["Fetch register<br/>instruction, pc"] --> FLD["Field extraction<br/>opcode, funct3, funct7,<br/>rs1, rs2, rd"]
    FLD --> IMM["Immediate generation<br/>I, S, B, U, J, CSR zimm"]
    FLD --> CTL["Control decode<br/>core_ctrl_t<br/>illegal_inst, valid"]
    FLD -- "rs1, rs2" --> RF[("core_regfile<br/>2 read ports")]
    RF --> BYP["Bypass from R4<br/>when rd == rs and write enabled"]
    R4["R4<br/>rd, wb_result"] --> BYP
    CTL --> OPS["Operand select<br/>A: register, pc, zero<br/>B: register, immediate"]
    IMM --> OPS
    BYP --> OPS
    OPS --> R1["R1<br/>op_a, op_b, store_data,<br/>sign_extended, core_ctrl_t,<br/>pc, instruction"]
    CTL --> R1
    FLD -. "rs1, rs2 if used" .-> HZ["to hazard_detection_unit<br/>(rs1_hazard_addr, rs2_hazard_addr)"]
    HOLD{{"flush_i, stall_i, bubble_i"}} -. "clear or hold" .-> R1
```

* Extracts opcode and funct fields, builds the immediate for the format, and fills
  the `core_ctrl_t` control record: ALU operation, memory control, branch control,
  CSR control, multiply control, system operation, write enable, `illegal_inst` and
  `valid`.
* Selects the two ALU operands (register, immediate, `pc` or zero). Operands for
  `AUIPC`, `LUI`, JAL and CSR immediates are chosen here.
* Reads `rs1`/`rs2` from the register file (combinational read) and bypasses the
  value being written back by R4 in the same cycle.
* Zeroes the source-register addresses used for hazard detection when the
  instruction does not read that source, so immediate bits are never mistaken for
  register dependences.
* Flags every reserved or unsupported encoding in `illegal_inst` (Section 7.2 and
  `isa_reference.md` Section 10). Which optional instructions decode depends on
  the configuration (`M_LEVEL`, `XAURIGA_EN`, `RV32E_EN`, `ZICSR_EN`): reserved encodings and
  instructions of an extension that is not built are illegal.
* A bubble (`bubble_i`, load-use) or a flush (`flush_i`) clears R1; a global stall
  holds it. The decoder also carries the instruction word (`instruction_o`) next to
  R1 for `mtval` and the trace.

Operand selection per instruction class (`op_mux_sel_0` is operand A,
`op_mux_sel_1` operand B):

| Class | Operand A | Operand B | Execute uses |
|---|---|---|---|
| `OP` (register-register), M, Xauriga | `rs1` | `rs2` | ALU or `mul_div_unit` |
| `OP-IMM` | `rs1` | immediate (I) | ALU |
| `LOAD`, `JALR` | `rs1` | immediate (I) | adder: address or jump target |
| `STORE` | `rs1` | immediate (S) | adder: address; `rs2` travels as `store_data` |
| `BRANCH` | `rs1` | `rs2` | comparator; target = `pc` + immediate (B) from `sign_extended` |
| `LUI` | immediate (U) | zero | ALU adds: result = immediate |
| `AUIPC` | `pc` of the instruction | immediate (U) | ALU adds |
| `JAL` | zero | zero | link address `pc + 4` as result; target `pc` + J immediate from `sign_extended` |
| `FENCE`, `FENCE.I` | - | - | nothing (no-operation) |
| `WFI` | - | - | sleep until `(mip & mie) != 0` or a debug halt request; no-operation if `mie = 0` |
| CSR register forms | `rs1` | - | `csr_wdata_o` |
| CSR immediate forms | zero-extended 5-bit literal (`imm_full`) | - | `csr_wdata_o` |

The multiply and divide operations always take `rs1` and `rs2`. The decoder keeps
`store_data` as the unmodified `rs2` value for every instruction, which the
forwarding unit also replaces when `rs2` has a younger producer.

### 2.4 Register file

The register file is read combinationally in the decode cycle and written at the
end of the cycle in which the instruction is in R4:

```mermaid
flowchart LR
    A1["rs1_addr"] --> RF[("32 x 32 bit<br/>x0 = 0")]
    A2["rs2_addr"] --> RF
    RF --> D1["rsrc0_data_o -> rs1"]
    RF --> D2["rsrc1_data_o -> rs2"]
    R4["R4: rd_addr, wb_result,<br/>reg_write_en"] -- "write at clock edge<br/>unless pipeline_stall" --> RF
    DBG["debug port<br/>(only while halted)"] -- "priority write" --> RF
    R4 -. "same-cycle bypass<br/>in the decoder" .-> D1
    R4 -. "same-cycle bypass" .-> D2
```

A read in the same cycle as the write returns the **old** value from the array;
the decoder compensates with its bypass (`rs*_data_fwd`), which replaces the read
value by the R4 value when `rd == rs`, `rd != x0` and the R4 control record has
`reg_write_en`.

[`core_regfile`](../rtl/core_regfile.sv): 32 registers of 32 bits.

| Property | Behavior |
|---|---|
| Read ports | Two, combinational; `x0` reads 0 |
| Write port | One, clocked; write from R4 when `reg_write_en`, `rd != 0` and the pipeline is not stalled |
| Debug port | One combinational read (`debug_gpr_rdata_o`) and one write (`debug_gpr_we_i`) that takes priority; accepted only while the core is halted |
| `x0` | Hard-wired zero; writes are discarded and never forwarded |
| Reset | All registers are cleared by `arst_ni` (costs area; software must not rely on it for security) |

### 2.5 Execute stage and ALU

Module [`core_execution`](../rtl/core_execution.sv) with [`alu`](../rtl/alu.sv),
[`mul_div_unit`](../rtl/mul_div_unit.sv) and the interface to
[`csr_unit`](../rtl/csr_unit.sv).

```mermaid
flowchart LR
    R1["R1<br/>core_ctrl_t, pc, instruction"] --> ISS{"issue?<br/>valid, not flushed,<br/>not preempted by irq"}
    FWD["forwarding_unit<br/>op_a, op_b, store_data"] --> ALU
    FWD --> MD
    FWD --> CSRW["csr_wdata_o = op_a"]
    ISS --> ALU["alu<br/>add/sub, logic, shifts,<br/>compare, Xauriga"]
    ISS --> BR["branch compare<br/>BEQ BNE BLT BGE BLTU BGEU"]
    ISS --> MD["mul_div_unit<br/>valid_i if mul_en and not stalled"]
    ISS --> CSRI["CSR interface<br/>csr_en, op, addr, write"]
    ISS --> TRAP["trap detect<br/>illegal, ECALL, EBREAK, MRET"]
    ALU --> RES{{"result select"}}
    BR --> TGT["branch_taken<br/>branch_target"]
    CSRI --> CSRU["csr_unit"] -- "csr_rdata_i" --> RES
    MD -- "mul_result when done" --> RES
    RES -- "alu_out" --> R2["R2<br/>alu_out, branch_taken,<br/>branch_target, store_data,<br/>core_ctrl_t"]
    TGT --> R2
    R1 -- "core_ctrl_t" --> R2
    TRAP -- "exception_o, exc_cause_o,<br/>exc_tval_o, mret_o" --> RED["to core: trap_redirect,<br/>csr_unit, fetch"]
    R2 -- "branch_redirect<br/>(prediction was wrong)" --> RED2["to core: fetch<br/>(next cycle)"]
    R2 -- "resolve_o" --> RED3["core_branch_predictor"]
```

**ALU.** Combinational, 32 bits:

| Operation | Implementation |
|---|---|
| ADD/SUB | One adder with a carry bit; `invert` (instruction bit 30) subtracts. ADDI with a negative immediate is an addition |
| SLL, SRL, SRA | Barrel shifters with `shamt = operand_b[4:0]`; `invert` selects arithmetic right shift |
| SLT, SLTU | Signed and unsigned compare, result 0 or 1 |
| XOR, OR, AND | Bitwise |
| Branch compare | Separate comparator for BEQ/BNE/BLT/BGE/BLTU/BGEU; result is `branch_taken = branch_sel && (jump \|\| condition)` |
| Jump link | `alu_out = pc + 4` for JAL and JALR; the target is `pc + imm` or `(rs1 + imm) & ~1` |
| Xauriga | ABS, MIN, MAX, MINU, MAXU, CLZ, CNT, REV8 selected by `alu_ctrl.xaur` with the same one-cycle latency |

`pc` for link and branch target is the address of the instruction itself, carried
alongside the instruction, not the current fetch address.

**Control transfer.** The ALU result is registered in R2; the redirect
(`branch_redirect`) is derived from R2 in the following cycle, loads the right address
into `pc_q`, and squashes the fetch register and R1. It is raised when fetch did not
continue where the instruction goes: without a predictor, on every taken branch or
jump. A redirect costs three bubbles:

![Mispredicted branch](figures/pipeline_branch.svg)

*Source: [`wavedrom/pipeline_branch.json`](wavedrom/pipeline_branch.json).*

A correct prediction costs nothing: fetch has already moved on to the target.

![Correctly predicted branch](figures/pipeline_branch_predicted.svg)

*Source: [`wavedrom/pipeline_branch_predicted.json`](wavedrom/pipeline_branch_predicted.json).*

**CSR access.** CSR instructions issue `csr_en`, address, write flag and operand to
the CSR unit in the EX cycle; the old value returns in the same cycle and goes into
R2 as the instruction's result. See `csr_reference.md`.

**Multiply and divide** ([`mul_div_unit`](../rtl/mul_div_unit.sv), built when
`M_LEVEL >= 1`). Three implementations, selected by `MULDIV_STYLE`:

* **Single-cycle** (`1`, performance and full profiles): the operands are registered;
  one cycle later the combinational datapath result replaces the execute result in R2
  while the whole pipeline is frozen (`mul_busy`). Two cycles per instruction.
* **Serial** (`0`, medium profile): a shift-add multiplier and a restoring divider take
  32 iterations; the pipeline is frozen for 33 cycles, 34 cycles per instruction.
* **DSP multiply, serial divide** (`2`, for FPGAs; no profile selects it): the multiply
  operands and the product are registered so that synthesis uses DSP blocks (3 cycles
  per instruction); divide and remainder use the serial divider (34 cycles).

All have no data-dependent latency and no use penalty. MULH/MULHSU/MULHU use explicit
sign/zero extension of the 64-bit product; division by zero and `INT_MIN / -1` follow the
architecture. `hw/core/tb/mul_div_tb.sv` compares all three against an RV32M model.

How the unit and the pipeline cooperate (all styles). The instruction enters R2
at the end of its EX cycle, where `valid_i` starts the unit; from the next cycle
`busy_o` freezes every stage through `pipeline_stall`. In the last frozen cycle
`result_valid_o` is high and the result **overwrites `alu_out` of the instruction in
R2** (`core_execution`, in the branch taken while it is stalled); the following
cycle the pipeline moves on with the correct value.

```mermaid
sequenceDiagram
    participant R1 as R1 (EX)
    participant U as mul_div_unit
    participant P as pipeline
    participant R2 as R2
    R1->>U: valid_i, op_a, op_b, mul_op (cycle e)
    R1->>R2: instruction moves to R2 (end of e)
    U-->>P: busy_o = 1 (cycles e+1 ...)
    Note over P: pipeline_stall: R1 to R4 hold
    U-->>R2: result_valid_o = 1 in the last busy cycle, alu_out = result_o
    U-->>P: busy_o = 0
    Note over P: pipeline resumes with the result in R2
```

Single-cycle unit: `busy_o = valid_q`, one frozen cycle. Serial unit
([`mul_div_unit`](../rtl/mul_div_unit.sv), `STYLE = 0`) state machine:

```mermaid
stateDiagram-v2
    [*] --> S_IDLE
    S_IDLE --> S_RUN: valid_i, load operands and signs
    S_RUN --> S_RUN: count below 31, one step
    S_RUN --> S_DONE: count equals 31
    S_DONE --> S_IDLE: result consumed
```

`busy_o` is high in `S_RUN` and `S_DONE` (33 cycles), `result_valid_o` only in
`S_DONE`. Multiply uses the partial product `p_q` (`{high, low}`): each step adds
the multiplicand when `p_q[0]` is set and shifts right. Divide keeps
`{remainder, quotient}` in `p_q`: each step shifts left, subtracts the divisor if
it fits and sets the next quotient bit. Signed operations work on magnitudes and
negate the result (`neg_q` for product/quotient, `rneg_q` for the remainder).
Division by zero returns all ones (remainder: the dividend) in both styles.

![Multiply](figures/pipeline_muldiv.svg)

*Source: [`wavedrom/pipeline_muldiv.json`](wavedrom/pipeline_muldiv.json).*

**Trap detection.** Execute also decides whether the instruction in R1 raises a trap
(ECALL, EBREAK, illegal instruction, illegal CSR access), is `MRET`, or retires
(Section 7).

### 2.6 Memory stage and load/store unit

Module [`core_mem`](../rtl/core_mem.sv). The request for the instruction in R2 is
generated **combinationally** from R2 in the MEM cycle; there is no request register.

```mermaid
flowchart LR
    R2["R2<br/>alu_out = address,<br/>store_data, mem_ctrl"] --> REQ{"valid and mem_sel?"}
    REQ -- yes --> REQO["data_mem_req_o, valid_o = 1<br/>ren = load_sel, wen = store_sel<br/>addr = alu_out"]
    REQ -- no --> IDLE["no request<br/>(address and data buses unused)"]
    R2 --> STORE["Store steering<br/>wstrb = lanes by mem_op<br/>wdata = rs2 shifted to the lane"]
    STORE --> WBUS[("data_mem_wdata_o<br/>data_mem_wstrb_o")]
    DRD[("data_mem_rdata_i<br/>aligned word")] --> LOAD["Load extract<br/>shift by address bits,<br/>sign or zero extend"]
    R2 -- "mem_op, address[1:0]" --> LOAD
    LOAD --> R3["R3: mem_rdata_o"]
    R2 -- "alu_out, core_ctrl_t" --> R3
    GR{{"data_mem_grnt_i"}} --> ST["memory_stall_o =<br/>req and not grnt"]
    REQO --> ST
    ST -. "pipeline_stall" .-> ALLR["freezes R1, R2, R3, R4,<br/>fetch register and PC"]
```

* `data_mem_req_o` and `data_mem_valid_o` are high for loads and stores; `ren`/`wen`
  select the direction; `data_mem_addr_o` is the full effective byte address.
* **Store**: byte lanes and data are positioned in `data_mem_wdata_o` and enabled by
  `data_mem_wstrb_o` (Section 5.1).
* **Load**: the addressed byte or halfword is selected from the aligned bus word
  `data_mem_rdata_i`, sign- or zero-extended, and captured into R3 at the end of the
  cycle in which `data_mem_grnt_i` is high.
* While `data_mem_req_o` is high and `data_mem_grnt_i` is low, `memory_stall` freezes
  the entire pipeline.
* Reserved load/store widths are filtered by the decoder and never reach the bus.
* R3 is loaded whenever the pipeline is not stalled, with the address/ALU result,
  the control record and the extracted load data. A non-memory instruction simply
  passes its ALU result through.

| Cycle in MEM | `req` | `grnt` | `memory_stall` | R3 updated at the end of the cycle |
|---|---|---|---|---|
| Load or store, memory answers at once | 1 | 1 | 0 | Yes: instruction moves on, load data captured |
| Load or store, memory busy | 1 | 0 | 1 | No: everything holds, request unchanged |
| Not a memory instruction | 0 | - | 0 | Yes: ALU result passes through |

### 2.7 Writeback stage

Module [`core_writeback`](../rtl/core_writeback.sv). R4 holds **both** candidates, the
ALU/CSR/multiply result (`alu_result_q`) and the load data (`mem_read_data_q`),
with the control record and `rd`. The result select (`mem_sel`) is a multiplexer
after the register that produces `wb_result_o`; the register file is written from it
in the same cycle, i.e. at the end of the RF slot. The `wb_result_o` value is also
forwarded to the instruction in R1 and bypassed in decode.

```mermaid
flowchart LR
    R3A["R3: alu_result_mem"] --> RQ["R4 registers<br/>alu_result_q<br/>mem_read_data_q<br/>core_ctrl_q"]
    R3B["R3: rd_mem_data<br/>(load data)"] --> RQ
    R3C["R3: core_ctrl_t"] --> RQ
    ST{{"pipeline_stall"}} -. "holds R4" .-> RQ
    RQ --> MUX{"core_ctrl_q.mem_ctrl.mem_sel"}
    MUX -- "1: load" --> WBR["wb_result_o"]
    MUX -- "0: other" --> WBR
    WBR -- "rd_addr, reg_write_en" --> RF[("register file write")]
    WBR -. "forward (R4)" .-> FWD{{"forwarding_unit"}}
    WBR -. "bypass" .-> DEC["decode read"]
```

Two assertions in the module check that `wb_result_o` equals the load data when
`mem_sel` is set and the ALU result otherwise.

### 2.8 Hazards, forwarding and stalls

| Control | Source | Effect |
|---|---|---|
| `pipeline_stall` | `mul_busy` OR `memory_stall` OR `debug_halted` | Freezes every pipeline register and blocks the register-file write |
| `load_use_stall` | The instruction in the fetch register reads the `rd` of a load in R1 | Holds the fetch register and PC and inserts a bubble into R1; R1..R4 keep moving so the load can complete |
| `branch_redirect` | The instruction in R2 goes somewhere else than fetch assumed | Loads the right address into the PC; clears the fetch register and R1 |
| `trap_redirect` | Exception, interrupt or `MRET` raised by the instruction in R1 | Loads `mtvec` or `mepc` into the PC; clears the fetch register and R1 |

The [`forwarding_unit`](../rtl/forwarding_unit.sv) replaces the operands of the
instruction in R1, preferring the youngest producer:

| Producer | Forwarded value | Notes |
|---|---|---|
| R2 | ALU, link, CSR or multiply result | A load in R2 never forwards: its data is not ready |
| R3 | Load data (for loads) or ALU result | |
| R4 | Final write-back value | |

```mermaid
flowchart TB
    R1["R1: rs1_addr, rs2_addr,<br/>op_mux_sel (register operand?)"] --> CMP
    subgraph CMP["forwarding_unit, per operand A and B"]
        direction TB
        C1{"R2 writes rd == rs<br/>and is not a load?"} -- yes --> S1["use R2 result<br/>alu_result_exe.alu_out"]
        C1 -- no --> C2{"R3 writes rd == rs?"}
        C2 -- yes --> S2["use R3 result<br/>load data or ALU result"]
        C2 -- no --> C3{"R4 writes rd == rs?"}
        C3 -- yes --> S3["use R4 result<br/>wb_result"]
        C3 -- no --> S4["keep the value read at decode"]
    end
    S1 --> OUT["operands_o<br/>op_a and op_b replaced only if the operand is a register;<br/>store_data replaced by the rs2 match"]
    S2 --> OUT
    S3 --> OUT
    S4 --> OUT
    OUT --> EX["Execute"]
```

A producer matches when its control record has `reg_write_en`, `rd != x0` and
`rd` equals the source register address recorded in R1. `x0` is never a
producer. Immediate and `pc` operands are not replaced: only an operand whose
select is `REG_OPERAND` is. The rs2 match also replaces `store_data`
(and therefore the multiply/divide operand B).

Store data is forwarded the same way. A load whose consumer is two or more
instructions behind needs no stall. Loads into `x0` never cause a stall.
A wrong-path instruction in R1 during a redirect has no side effect: CSR, trap,
multiply and memory actions are all qualified by the absence of a flush.

The [`hazard_detection_unit`](../rtl/hazard_detection_unit.sv) is a purely
combinational block:

```mermaid
flowchart LR
    MB["mul_div_busy"] --> ORG(("OR"))
    MS["memory_stall"] --> ORG
    DH["debug_halted"] --> ORG
    ORG --> PS["pipeline_stall"]
    LD["load_r1 (R1 is a load)"] --> ANDG(("AND"))
    RD["rd_r1 != x0 and<br/>rd_r1 == rs1_id or rs2_id"] --> ANDG
    ANDG --> LU["load_use_stall"]
    PS -. "freeze everything" .-> ALL["fetch, R1, R2, R3, R4"]
    LU -. "hold front end,<br/>bubble into R1" .-> FE["fetch register, PC, R1"]
```

`rs1_id` and `rs2_id` come from the instruction waiting in the fetch register (the
one being decoded), not from R1; they are zero when the instruction does not read
that source.

### 2.9 Execution-time summary

Instruction latencies are in [`isa_reference.md`](isa_reference.md) Section 9. In
short: one instruction per cycle; load-use +1; mispredicted (or, without a predictor,
taken) branch/jump +3; multiply/divide
+1; data wait states stall the whole pipeline; trap or interrupt entry and `MRET`
cost two bubbles.

### 2.10 Stall, flush and bubble matrix

Every interlock is expressed as "hold a register" or "replace a register by a
bubble". The table lists what each control does to each register (blank means no
effect). The signals are generated in [`core`](../rtl/core.sv) from the units in
Section 2.8 and Section 2.11.

| Control | Fetch register and `pc_q` | R1 (decode) | R2 (execute) | R3 (memory) | R4 (writeback) | Register file write |
|---|---|---|---|---|---|---|
| `pipeline_stall` (`mul_busy`, `memory_stall`, `debug_halted`) | hold | hold | hold (a finishing multiply/divide writes its result into it) | hold | hold | blocked |
| `load_use_stall` | hold | bubble inserted | advances | advances | advances | |
| `branch_redirect` (misprediction in R2) | `pc_q` = `redirect_pc`, register cleared | cleared | the instruction that was in R1 is replaced by a bubble | advances | advances | |
| `trap_redirect` (exception, interrupt, `MRET`) | `pc_q` = `trap_target`, register cleared | cleared | a faulting or preempted instruction is replaced by a bubble; ECALL, EBREAK and `MRET` pass through without effect | advances | advances | |
| Debug resume | `pc_q` = `debug_resume_pc_i`, register cleared | | | | | |
| Reset (`arst_ni`) | `pc_q` = `BOOT_ADDR` | cleared | cleared | cleared | cleared | |

Priority inside `core_fetch` is resume, trap/`MRET`, branch, then sequential fetch
(Section 2.2). `core_decoder_rv32m` gives `flush_i` priority over `stall_i` and
`bubble_i`; `core_execution` and the later stages only update when
`pipeline_stall` is low, so a branch that is itself stalled in R2 stays there until
the freeze ends.

### 2.11 Redirect and trap path

Control transfers are resolved in two different places, which is why they cost a
different number of bubbles.

```mermaid
flowchart TB
    subgraph EXS["EX cycle: instruction in R1"]
        I1{"issue?<br/>valid, not flushed,<br/>not preempted"}
        I1 --> TR{"illegal encoding,<br/>illegal CSR access,<br/>ECALL, EBREAK or MRET?"}
        IRQ{"irq_pending and R1 valid<br/>and not pipeline_stall<br/>and not branch_redirect?"} -- yes --> IT["irq_take"]
        TR -- yes --> EXC["exception or mret"]
    end
    IT --> TRD["trap_redirect = exception or irq_take or mret"]
    EXC --> TRD
    TRD --> CSRS["csr_unit: mepc, mcause, mtval,<br/>MPIE and MIE (or MRET restore)"]
    CSRS --> TGT["trap_target = MRET ? mepc : trap_vector<br/>(without Zicsr: halt at the faulting PC)"]
    TGT --> FETCH["core_fetch: pc_q = target<br/>fetch register and R1 cleared"]
    subgraph MEMS["MEM cycle: instruction in R2"]
        B1{"taken or target differs<br/>from the prediction?"} -- yes --> BR["branch_redirect"]
    end
    BR --> BT["redirect_pc = taken ? branch_target : pc + 4<br/>(branch_target = pc + imm, or (rs1 + imm) with bit 0 cleared)"]
    BT --> FETCH
```

* **Branch or jump.** The comparison happens in EX; the result is registered
  in R2 and `branch_redirect` is derived from R2 in the next cycle. If fetch was wrong,
  by then the next three instructions are in IF, the fetch register and R1, and all are
  squashed: three bubbles (Section 2.13). If the prediction was right, nothing happens.
* **Trap, interrupt and `MRET`.** The decision is taken from R1 itself, in the same
  cycle as EX, so only the two younger instructions (IF and the fetch register) are
  squashed: two bubbles. `csr_unit` updates its state at the end of that cycle and
  the target is already available combinationally (`trap_vector` or `mepc`).
* **Exceptions.** The instruction that traps is replaced by a bubble in R2, so it
  never writes a register, memory or CSR and does not retire. An interrupt does the
  same for the instruction it preempts, which re-executes after `MRET` because
  `mepc` holds its address. When an interrupt and the exception of the same
  instruction occur together, the instruction is squashed as preempted
  (`issue` excludes `irq_take`) and `trap_cause` is the interrupt code.
* **Wrong path.** An instruction in R1 during a branch redirect is not issued
  (`issue` includes `!flush_i`), so it cannot trap, write a CSR, start a multiply
  or divide, or retire.
* **Without Zicsr** there is no `mtvec`, no `mepc` and no handler: an exception
  asserts a halt request, `trap_target` is the faulting PC and the core stops in the
  debug halt state with `pc` at the faulting instruction (Section 2.12 and
  [`configuration.md`](configuration.md)).

### 2.12 Debug halt controller

[`core_debug_control`](../rtl/core_debug_control.sv) implements the five-state
halt/resume/step machine of Section 8.1. It connects to the pipeline as follows:

| Signal | To | Effect |
|---|---|---|
| `fetch_enable_o` | `core_fetch` (`inst_req_o`) | High in RUNNING and in STEPPING (until one fetch is accepted) |
| `halted_o` | `hazard_detection_unit` (`debug_halted`), `debug_halted_o` | HALTED freezes the pipeline through `pipeline_stall` |
| `fetch_resume_o` | `core_fetch` | `debug_resume_i` while HALTED: load `debug_resume_pc_i`, invalidate the fetch register |
| `gpr_write_enable_o` | `core_decoder_rv32m` | Debug register writes are accepted only while HALTED |
| `stepping_o` | `core` (`irq_take`) | Interrupts are masked in STEPPING and STEP_DRAIN |
| `fetch_accept_i` | `core_fetch` (`fetch_accept_o`) | The fetched word entered the instruction register: ends STEPPING |

The transition DRAINING to HALTED needs `pipeline_empty`: the fetch register and
the `valid` bits of R1 to R4 are all clear, there is no data request, the
multiply/divide unit is idle and no fetch is outstanding (`debug_fetch_busy_i`).
Dropping the halt request while DRAINING returns directly to RUNNING. The same
mechanism parks the core at a fault when Zicsr is not built, and at an `EBREAK` when
`debug_ebreakm_i` is set (the halt request is `debug_halt_req_i || exception_hold`, and
`exception_to_debug` makes the trap target the faulting PC instead of `mtvec`).

### 2.13 Worked examples

Each table lists the instruction in each slot per cycle (`-` is a bubble). `IF` is
the instruction whose address is on `inst_addr_o`, `ID` the instruction in the
fetch register, `EX` the one in R1, `MEM` in R2, `WB` in R3 and `RF` in R4.

**Forwarding sources.** `add x1,x2,x3` (I1) followed by five instructions that read
`x1` shows every path by which a result reaches a consumer:

| Consumer | When it executes relative to I1 | Where `x1` comes from |
|---|---|---|
| I2 | I1 is in R2 | forwarding unit, R2 `alu_out` |
| I3 | I1 is in R3 | forwarding unit, R3 result |
| I4 | I1 is in R4 | forwarding unit, R4 `wb_result` |
| I5 | I1 is in R4 while I5 is decoded | decoder bypass from R4 |
| I6 | I1 was written at the end of the previous cycle | register file read |

No stall occurs in any case. A load as I1 differs only for I2 (Section 2.8).

**Load followed by its consumer** (`lw x5,0(x1)`, `add x6,x5,x5`, `sub x7,x6,x1`):

| Cycle | IF | ID | EX | MEM | WB | Control |
|---|---|---|---|---|---|---|
| 1 | `lw` | - | - | - | - | |
| 2 | `add` | `lw` | - | - | - | |
| 3 | `sub` | `add` | `lw` | - | - | `load_use_stall = 1`: `add` reads `x5`, the load is in R1 |
| 4 | `sub` | `add` | - | `lw` | - | bubble in R1; fetch register and `pc_q` held for one cycle |
| 5 | next | `sub` | `add` | - | `lw` | `x5` forwarded from R3 (load data) |

**Mispredicted branch** (`beq` taken but not predicted, the same as without a
predictor; three wrong-path instructions `w1` to `w3`, target `T`). A correctly
predicted branch is followed by `T` in IF in cycle 2 and costs nothing:

| Cycle | IF | ID | EX | MEM | WB | RF | Control |
|---|---|---|---|---|---|---|---|
| 1 | `beq` | - | - | - | - | - | |
| 2 | `w1` | `beq` | - | - | - | - | |
| 3 | `w2` | `w1` | `beq` | - | - | - | comparison in the ALU |
| 4 | `w3` | `w2` | `w1` | `beq` | - | - | `branch_redirect = 1`; `w1`, `w2`, `w3` squashed |
| 5 | `T` | - | - | - | `beq` | - | three bubbles in a row |
| 6 | `T+1` | `T` | - | - | - | `beq` | |

**Data wait** (`lw` with two wait cycles; cycles `m` to `m+2`): the load is in R2 and
`data_mem_req_o = 1` for all three cycles, `data_mem_grnt_i` is 0, 0, 1 and
`memory_stall` is 1, 1, 0. Every register holds in the first two cycles; in the third
the load data is captured into R3 and the pipeline advances, so the cost is two cycles.

**Interrupt entry** (instruction `X` in R1 when `irq_take` is raised):

| Cycle | IF | ID | EX | MEM | Control |
|---|---|---|---|---|---|
| 0 | `Z` | `Y` | `X` | | `irq_take = 1`: `mepc` = address of `X`, `pc_q` loaded with the vector |
| 1 | `H` | - | - | - | `X`, `Y` and `Z` squashed; `H` is the first handler instruction |
| 2 | `H+1` | `H` | - | - | |
| 3 | `H+2` | `H+1` | `H` | - | handler instruction in EX, three cycles after `X` was |

After the handler returns with `MRET` (taken the same way), `X` is fetched again from
`mepc`.

## 3. Configuration

The core is configured at elaboration by the parameters of the top module `core`: a
`PROFILE` preset and individual knobs that override it. The profiles, every knob and
its effect, RV32E, and the behavior without Zicsr are specified in
[`configuration.md`](configuration.md); this section only summarizes them.

| Profile | ISA | Exceptions |
|---|---|---|
| `smallest` | RV32I or RV32E, nothing else | Halt at the faulting PC |
| `small` | + Zicsr, machine interrupts, `MRET` | Trap; handler at `mtvec` (reset value `TRAP_ADDR`) |
| `medium` | + Zicntr, M (serial unit), 2 counters | Trap |
| `performance` | + single-cycle M, Xauriga, 8 counters | Trap |
| `full` | + 29 counters | Trap |

Knobs: `RV32E_EN`, `ZICSR_EN`, `ZICNTR_EN`, `IRQ_EN`, `M_LEVEL`,
`MULDIV_STYLE`, `XAURIGA_EN`, `HPM_COUNTERS`, `REGFILE_RESET`, `BTB_ENTRIES` (integers where
`-1` takes the profile value), `TRAP_ADDR`, `BOOT_ADDR`, `HART_ID` and `TRACE_EN`.

Fixed by design (not parameters): `XLEN = 32`, five-stage pipeline, full forwarding,
no prediction, machine mode only, 32-bit instruction fetch (no compressed instructions).

The SoC sets the options in
[`auriga_core_complex`](../../system/rtl/auriga_core_complex.sv) through the
`CORE_*` parameters (default profile `performance`); the trace port is left
unconnected there.

Unused features are tied off at the core boundary:

| Feature | Tie-off |
|---|---|
| Debug | `debug_halt_req_i`, `debug_resume_i`, `debug_step_i`, `debug_ebreakm_i`, `debug_gpr_we_i`, `debug_csr_req_i`, `debug_csr_we_i`, `debug_fetch_busy_i` = 0 |
| Interrupts | `irq_*_i` = 0 |
| Trace | leave `trace_o` unconnected with `TRACE_EN = 0` |

The ASIC flow has not been re-run for any profile; no area or timing figures are
claimed here.

## 4. Interface and bus protocol

### 4.1 Ports

| Group | Signals | Direction | Meaning |
|---|---|---|---|
| Clock/reset | `clk_i`, `arst_ni` | In | Rising-edge clock; asynchronous active-low reset |
| Instruction port | `inst_req_o`, `inst_addr_o[31:0]` | Out | Request and byte address of the instruction (the PC) |
| | `inst_grnt_i`, `inst_valid_i`, `inst_data_i[31:0]` | In | Request accepted, data qualifier, instruction word |
| Data port | `data_mem_req_o`, `data_mem_valid_o` | Out | A load or store request (the two are always equal) |
| | `data_mem_ren_o`, `data_mem_wen_o` | Out | Direction |
| | `data_mem_addr_o[31:0]` | Out | Effective byte address |
| | `data_mem_wdata_o[31:0]`, `data_mem_wstrb_o[3:0]` | Out | Store data on its lanes; byte enables |
| | `data_mem_grnt_i`, `data_mem_rdata_i[31:0]` | In | Grant; aligned read word valid in the grant cycle |
| Interrupts | `irq_external_i`, `irq_timer_i`, `irq_software_i` | In | Machine interrupt request levels |
| Debug | `debug_halt_req_i`, `debug_resume_i`, `debug_resume_pc_i[31:0]`, `debug_step_i`, `debug_ebreakm_i`, `debug_fetch_busy_i` | In | See Section 8.1 |
| | `debug_halted_o`, `debug_pc_o[31:0]` | Out | Halted indication; next fetch PC |
| | `debug_gpr_we_i`, `debug_gpr_addr_i[4:0]`, `debug_gpr_wdata_i[31:0]`, `debug_gpr_rdata_o[31:0]` | In/Out | Register access while halted |
| | `debug_csr_req_i`, `debug_csr_we_i`, `debug_csr_addr_i[11:0]`, `debug_csr_wdata_i[31:0]`, `debug_csr_rdata_o[31:0]`, `debug_csr_exists_o` | In/Out | CSR access while halted |
| Trace | `trace_o` (`trace_t`) | Out | Retirement trace record (Section 8.2) |

### 4.2 Instruction port protocol

A request/grant protocol with **no separate response channel**: the core asserts
`inst_req_o` with the address; the instruction is valid in the cycle in which
`inst_grnt_i` and `inst_valid_i` are both high. The address and request are held
until that cycle.

![Instruction fetch without wait states](figures/inst_fetch_nowait.svg)

*Source: [`wavedrom/inst_fetch_nowait.json`](wavedrom/inst_fetch_nowait.json).* A
memory that answers in the request cycle delivers one instruction per cycle.

![Instruction fetch with wait states](figures/inst_fetch_wait.svg)

*Source: [`wavedrom/inst_fetch_wait.json`](wavedrom/inst_fetch_wait.json).*

Rules:

1. `inst_addr_o` is stable while `inst_req_o` is high and not yet granted, **except**
   across a redirect (branch, trap, MRET, debug resume), which may change it at any
   time. A responder must therefore tie a grant to the address it accepted (the
   TileLink bridge compares the saved address; the simulation memory in
   `tb_core_isa.sv` does the same). A grant whose address no longer matches must
   not be consumed. The other way round, a responder may keep answering with the
   word it returned while the address is unchanged (the bridge does), so the core
   never accepts two words in a row from one address. That is why a jump to itself
   is never predicted.
2. The core ignores `inst_data_i` unless `inst_grnt_i && inst_valid_i`.
3. There is no error response. The bridge turns a denied TileLink fetch into the
   word `0x00000000`, which the core executes as an illegal instruction
   (`mcause = 2`, `mtval = 0`), and reports it on `instruction_access_error_o`.
4. The instruction address bits `[1:0]` are always 0 unless software jumps to an
   unaligned address, which is not detected.

### 4.3 Data port protocol

The data request is generated in the MEM cycle. The core holds `data_mem_req_o`,
direction, address, `wstrb` and `wdata` until `data_mem_grnt_i` is high; **read data
must be valid in the same cycle as the grant**. A multi-cycle memory keeps grant low
until it has the data.

![Data port without wait states](figures/data_nowait.svg)

*Source: [`wavedrom/data_nowait.json`](wavedrom/data_nowait.json).* Back-to-back
accesses use one cycle each. Cycle 3 shows a byte store to address `0xD5`: the byte
is on lane 1 and only `wstrb[1]` is set. Cycle 4 shows a halfword load from `0xD2`:
the bus returns the whole word and the core extracts bits `[31:16]`.

![Data port with wait states](figures/data_wait.svg)

*Source: [`wavedrom/data_wait.json`](wavedrom/data_wait.json).* While `req` is high
and `grnt` is low, `pipeline_stall` freezes the core; the request is held stable.
The load completes in the cycle in which `grnt` is high.

Rules:

1. `data_mem_req_o == data_mem_valid_o`; `ren` and `wen` are never both set.
2. Address, `wstrb`, `wdata` and direction are stable from the first request cycle
   until the grant. The address, `wstrb` and `wdata` buses carry unrelated values
   when `req` is low and must be ignored.
3. A store is complete when the grant is seen; a responder must not grant before it
   has accepted the data.
4. The grant is level-sensitive and sampled once per request in the cycle in which
   the pipeline is not stalled by something else. Responders that register the
   grant (as the bridge does) must drop it when the request address changes or the
   request ends.
5. There is one outstanding data request; accesses are performed in program order.
6. There is no error input. A bus error cannot be reported to the core; the SoC
   bridge exposes it on `data_access_error_o` and returns the fabric's response data.

### 4.4 TileLink bridge

In the SoC the ports connect to
[`tlul_core_bridge`](../../interconnects/tilelink/rtl/tlul_core_bridge.sv), which
turns each request into one TileLink-UL `Get` (instruction side, source 0; data
loads, source 1) or `PutFullData`/`PutPartialData` (stores, mask = `wstrb`), keeps the
grant low until the response arrives, and returns data in the grant cycle. Details
and the address map are in [`doc/SOC_ARCHITECTURE.md`](../../../doc/SOC_ARCHITECTURE.md).

The ports do not have to go to the bridge. In `auriga_core_complex` an instruction or data
address that falls in the core-local ITCM or DTCM window is answered there instead
([`auriga_core_tcm`](../../memory/tcm/rtl/auriga_core_tcm.sv)), using the same
request/grant protocol: the instruction port gets one word per cycle in straight-line code and
one wait cycle after a jump, a load gets one wait cycle, a store none. The core is unaware of
the difference; see [`hw/memory/doc/README.md`](../../memory/doc/README.md).

## 5. Memory accesses

The memory model is a flat 32-bit byte-addressed space, little-endian, accessed
through the two ports. The core has no MMU, PMP, cache or write buffer; the optional
data cache and the core-local TCMs of the SoC sit behind the ports, in the core complex.

### 5.1 Byte lanes

For a request at byte address `a` (`a[1:0]` = offset):

| Access | `wstrb` | `wdata` lanes | Returned bus word used |
|---|---|---|---|
| `SB` | `0001 << a[1:0]` | `rs2 << (8 * a[1:0])`; the byte is in lane `a[1:0]` | - |
| `SH` | `0011 << {a[1], 0}` | `rs2 << (16 * a[1])`; the halfword is in the enabled lanes | - |
| `SW` | `1111` | `rs2` | - |
| `LB`, `LBU` | `0000` | - | byte `rdata[8*a[1:0] +: 8]` |
| `LH`, `LHU` | `0000` | - | halfword `rdata[16*a[1] +: 16]` |
| `LW` | `0000` | - | `rdata` |

Loads sign-extend (LB, LH) or zero-extend (LBU, LHU). For loads the core requests
the whole word; a responder returns the aligned word containing the address.

| Example instruction | `a` | Request |
|---|---|---|
| `sw x6, 0(x5)` with `x6 = 0x11223344` | `0x...D0` | `wstrb = 1111`, `wdata = 0x11223344` |
| `sb x6, 5(x5)` | `0x...D5` | `wstrb = 0010`, `wdata = 0x22334400` |
| `sh x6, 2(x5)` | `0x...D2` | `wstrb = 1100`, `wdata = 0x33440000` |
| `lh x12, 2(x5)` (word `0x11223344`) | `0x...D2` | `ren`, returned `0x11223344`, result `0x00001122` |

(The first two rows match the waveform above.)

### 5.2 Alignment, faults and ordering

* **Misaligned accesses are not detected.** The unaligned bits are ignored by the lane
  selection as described above; software must align halfword and word accesses.
* **No access faults.** The core has no fault input; unmapped regions behave as the
  SoC fabric defines (denied response, error output).
* **Order.** One access at a time, in program order. `FENCE` is a no-op because
  there is nothing to order; MMIO side effects happen in program order.
* **Self-modifying code.** There is no instruction cache, but instructions already in
  the pipeline are not discarded by `FENCE.I`; keep modified code at least four
  instructions away from the store (not covered by a test).
* **Data hazards on memory.** A load that follows a store to the same address reads
  the stored data, because the store completes in its MEM cycle before the load's
  (`same_address.S`).
* **Atomics.** No A extension; use interrupts disabled around read-modify-write
  sequences or the SoC's peripheral registers.

### 5.3 Load/store timing

| Case | Cycles |
|---|---|
| Load or store, no wait states | 1 |
| Load or store, `w` wait cycles | 1 + `w`; the whole pipeline is frozen |
| Instruction that consumes a load result immediately | +1 (load-use bubble) |
| Instruction fetch wait of `v` cycles | +`v` for the instruction waiting |

## 6. Instruction set and latencies

All instructions, formats, encodings and latencies are in
[`isa_reference.md`](isa_reference.md): RV32I, M, Zicsr, system instructions,
MISC-MEM and the Xauriga custom extension. CSR registers, their fields and the
hardware performance monitors are in [`csr_reference.md`](csr_reference.md).

## 7. Traps and interrupts

All traps are taken in machine mode. There is no delegation.

### 7.1 Trap sources

| Source | Kind | `mcause` | `mtval` | `mepc` |
|---|---|---|---|---|
| ECALL | Exception | 11 | 0 | address of the ECALL |
| EBREAK | Exception | 3 | 0 | address of the EBREAK |
| Illegal instruction | Exception | 2 | instruction word | address of the instruction |
| Illegal CSR access | Exception | 2 | instruction word | address of the instruction |
| Machine software interrupt | Interrupt | `0x80000003` | 0 | address of the preempted instruction |
| Machine timer interrupt | Interrupt | `0x80000007` | 0 | address of the preempted instruction |
| Machine external interrupt | Interrupt | `0x8000000B` | 0 | address of the preempted instruction |

Not raised: instruction-address-misaligned, load/store misaligned, access faults,
page faults.

### 7.2 Exceptions

An instruction in R1 that is ECALL, EBREAK, decoded illegal, or an illegal CSR access
raises its exception in the EX cycle, provided it is on the executed path and the
pipeline is not stalled (a stalled instruction waits). The instruction is squashed:
it never writes a register, memory or CSR and does not increment `minstret`.
ECALL and EBREAK themselves continue down the pipeline without effect. The trap sets `mepc`, `mcause`,
`mtval`, `MPIE = MIE`, `MIE = 0` and redirects fetch to the trap vector; the
instruction fetched behind it is squashed. A wrong-path instruction (behind a
taken branch) never traps.

### 7.3 Interrupts

An interrupt is taken when it is pending in `mip`, enabled in `mie` and
`mstatus.MIE` is set. The core takes it on the instruction in R1 when that
instruction is valid, the pipeline is not frozen and no older branch is
redirecting. That instruction is squashed with no effect, `mepc` is its address and
it runs once after `MRET`. Priority: external, software, timer. `MIE` clears on entry,
so interrupts do not nest unless software sets `MIE` again.

![Interrupt entry](figures/irq_entry.svg)

*Source: [`wavedrom/irq_entry.json`](wavedrom/irq_entry.json).* The request is a
level; the source must keep it asserted until software clears it (for the SoC, via
the interrupt controller or timer register). If the line is still high when `MRET`
re-enables `MIE`, the interrupt is taken again.

### 7.4 Vectoring and return

| `mtvec.MODE` | Interrupt target | Exception target |
|---|---|---|
| 0 direct | `BASE` | `BASE` |
| 1 vectored | `BASE + 4 * code` | `BASE` |

For a vectored table the entries for codes 3, 7 and 11 are at `BASE + 0x0C`,
`BASE + 0x1C` and `BASE + 0x2C`.

`MRET` restores `MIE` from `MPIE`, sets `MPIE`, and redirects fetch to `mepc`. ECALL,
EBREAK and illegal instructions return to the same address unless the handler
advances `mepc`; handlers for ECALL/EBREAK add 4.

### 7.5 Latency

From the cycle in which the trapping or preempted instruction is in EX to the cycle
in which the first handler instruction is in EX: **three cycles** (two bubbles). The
same holds for `MRET` and the instruction at `mepc`. If the pipeline is frozen by a
memory wait or multiply, entry is delayed until it resumes. Interrupt latency from
a request edge to the first handler instruction is therefore the time to reach an
executing instruction plus three cycles.

### 7.6 Minimal handler

```asm
trap_handler:
    csrr  t0, mcause
    bgez  t0, exception          # bit 31 clear: synchronous exception
    # interrupt: acknowledge the source, then
    mret
exception:
    csrr  t1, mepc
    addi  t1, t1, 4              # skip ECALL/EBREAK
    csrw  mepc, t1
    mret
```

A handler that uses registers must save them; the core has no shadow registers.
After acknowledging a source in a peripheral, read a register of that peripheral
before `mret` so the clear has taken effect.

## 8. Debug and trace

### 8.1 Halt/resume interface

The ports `debug_*` are driven by the JTAG debug module
([`hw/debug/jtag`](../../debug/jtag/README.md)), but any controller can use them.

```mermaid
stateDiagram-v2
    [*] --> RUNNING
    RUNNING --> DRAINING: debug_halt_req_i
    DRAINING --> RUNNING: halt request dropped
    DRAINING --> HALTED: pipeline empty
    HALTED --> RUNNING: debug_resume_i
    HALTED --> STEPPING: debug_resume_i with debug_step_i
    STEPPING --> STEP_DRAIN: one fetch accepted
    STEP_DRAIN --> HALTED: pipeline empty
```

* **Halt.** `debug_halt_req_i` moves the core to DRAINING: fetch stops
  (`inst_req_o` low) and instructions already in the pipeline complete. When every
  stage, the data port, the multiplier and any outstanding fetch
  (`debug_fetch_busy_i`) are empty the core enters HALTED and `debug_halted_o`
  rises. While halted the pipeline is frozen.
* **Registers.** While halted, `debug_gpr_addr_i` reads a register combinationally
  on `debug_gpr_rdata_o`; `debug_gpr_we_i` writes `debug_gpr_wdata_i` (writes to `x0`
  are ignored, writes while not halted are ignored).
* **CSRs.** While halted, `debug_csr_req_i` with `debug_csr_addr_i` reads a CSR
  combinationally on `debug_csr_rdata_o`, and `debug_csr_exists_o` says whether the
  configuration has it (always 0 without Zicsr). A one-cycle `debug_csr_req_i` with
  `debug_csr_we_i` writes it with CSRRW semantics; read-only CSRs must be filtered by the
  caller. The pipeline is empty while halted, so no CSR instruction competes, and an access
  to a nonexistent CSR raises no exception.
* **Resume.** `debug_resume_i` while halted loads the PC with `debug_resume_pc_i`,
  invalidates the fetch register and returns to RUNNING. Drop the halt request with
  the resume.
* **Single step.** A resume with `debug_step_i` high enters STEPPING: exactly one
  instruction word is fetched (`core_fetch.fetch_accept_o`), then STEP_DRAIN lets it complete
  and the core halts again. A taken branch, a load or store, or a trap is one step; `debug_pc_o`
  is then the next instruction (the branch or trap target). Machine interrupts are masked while
  the step is in flight (`dcsr.stepie` = 0) and are taken after the next resume.
* **EBREAK to debug.** With `debug_ebreakm_i` high (`dcsr.ebreakm`) an `EBREAK` is not a trap:
  older instructions complete, younger ones are squashed, the CSRs are untouched and the core
  halts with `debug_pc_o` at the `EBREAK`. Without Zicsr the core halts on every synchronous
  exception, as before.
* Because the pipeline drains before halting, every instruction is executed exactly
  once across halt/resume. `debug_pc_o` shows the next fetch address.
* `mcycle` keeps counting while halted; `minstret` does not change.

![Halt and resume](figures/debug_halt_resume.svg)

*Source: [`wavedrom/debug_halt_resume.json`](wavedrom/debug_halt_resume.json).*

The debug module keeps `dpc` and `dcsr` (`step`, `ebreakm`, `cause`) itself; the core has no
debug-mode CSRs, no triggers and no program buffer.

### 8.2 Retirement trace

With `TRACE_EN = 1` the output `trace_o` presents one `trace_t` record per
instruction leaving the pipeline, in program order, exactly once, as the instruction
commits to the register file (the RF slot). No handshake: a record is valid in the
cycles in which `trace_o.valid` is high, at most one per cycle.

| Field | Meaning |
|---|---|
| `valid` | A record is presented this cycle |
| `trap` | The instruction raised an exception (ECALL, EBREAK, illegal) and did not retire |
| `intr` | An interrupt was taken in place of this instruction; it runs again after `MRET`. `pc`/`insn` are the preempted instruction |
| `cause` | Trap or interrupt code (`mcause[4:0]`) when `trap` or `intr` |
| `pc`, `insn` | Address and encoding |
| `rd_addr`, `rd_wdata` | Register written and the value (0 when none or `x0`) |
| `mem_addr`, `mem_rmask`, `mem_wmask`, `mem_rdata`, `mem_wdata` | The load or store as seen on the data port: byte address, read/write lanes, raw bus read word, store data on its lanes |

The unit keeps its own copy of pc, encoding and memory information next to the
pipeline registers; with `TRACE_EN = 0` it costs nothing. The trace pipeline
advances with the core's stall, so records stay aligned with the register-file
writes during stalls.

**Simulation printer.** [`hw/core/tb/core_tracer.sv`](../tb/core_tracer.sv)
disassembles and prints each record:

```systemverilog
core #(.TRACE_EN(1'b1)) dut (/* ports */, .trace_o(trace));
core_tracer u_tracer (.clk_i(clk), .arst_ni(arst_n), .trace_i(trace));
```

Run with `+tracefile=<file>` to write a log, or `+tracestdout` to print it. Sample
output from `illegal_inst.S` (cycle, pc, instruction, disassembly, effects):

```text
14 00000034 (23430313) addi x6, x6, 564  x6 <= 00001234
15 00000038 (001c0c13) addi x24, x24, 1  x24 <= 00000001
16 0000003c (00000000) unknown  TRAP cause=2
17 00000930 (34202ef3) csrrs x29, 0x342, x0  x29 <= 00000002
```

and an interrupt preempting an instruction (cycle 105 to first handler
instruction at 108):

```text
105 00000118 (00150513) addi x10, x10, 1  IRQ preempts, cause=11
108 0000069c (34202ef3) csrrs x29, 0x342, x0  x29 <= 8000000b
```

The testbench `tb_core_isa.sv` checks the trace on every test: each record must
match the instruction in memory at its pc; a straight-line instruction must be
followed by `pc + 4`; register-write and memory masks must match the opcode; a
trapped or preempted instruction must have no effect; a shadow register file rebuilt
from the records must equal the core's register file; and the number of retired
records must agree with `minstret`.

## 9. Booting

### 9.1 Reset

Reset is asynchronous and active low. On reset: the PC is `BOOT_ADDR`, all general
registers and all CSRs are zero (`mstatus` reads `0x1800` because `MPP` is
hard-wired), the pipeline is empty, interrupts are masked (`MIE = 0`) and the
debug controller is RUNNING. The first instruction request appears in the first
cycle after reset is released. Release reset synchronously to `clk_i`.

| State | Value after reset |
|---|---|
| PC | `BOOT_ADDR` (default `0x00000000`) |
| `x0`..`x31` | 0 |
| `mtvec` | 0 (a trap before software sets it jumps to address 0) |
| `mstatus.MIE`, `MPIE` | 0 |
| `mie`, `mepc`, `mcause`, `mtval`, `mscratch` | 0 |
| counters, `mcountinhibit`, `mhpmevent` | 0 (counters running) |
| `misa` | `0x40801100` (defaults) |

### 9.2 What the first instructions must do

Nothing is initialized by hardware beyond reset values, so startup code must:

1. Set the stack pointer (`sp`) and, if used, `gp`.
2. Set `mtvec` to a handler (default 0 would re-enter the boot code).
3. Copy initialized data from its load address to RAM and clear `.bss`.
4. Optionally enable interrupt sources (`mie`, the peripheral and interrupt-controller
   enables), then `mstatus.MIE`.
5. Call `main`.

```asm
    .section .text.startup
    .globl  _start
_start:
    la      sp, _stack_top
    la      t0, trap_entry
    csrw    mtvec, t0               # direct mode

    la      t0, _data_lma           # copy .data from the load address
    la      t1, _sdata
    la      t2, _edata
1:  bgeu    t1, t2, 2f
    lw      t3, 0(t0)
    sw      t3, 0(t1)
    addi    t0, t0, 4
    addi    t1, t1, 4
    j       1b

2:  la      t1, _sbss               # clear .bss
    la      t2, _ebss
3:  bgeu    t1, t2, 4f
    sw      zero, 0(t1)
    addi    t1, t1, 4
    j       3b

4:  call    main
5:  j       5b

trap_entry:
    j       trap_entry              # replace with a handler
```

This sequence assembles and links with the `ram.ld` that
[`gen_linker.py`](../../../tools/swgen/gen_linker.py) generates
(symbols `_stack_top`, `_data_lma`, `_sdata`, `_edata`, `_sbss`, `_ebss`) using
`riscv64-unknown-elf-gcc -march=rv32im_zicsr -mabi=ilp32 -nostartfiles`.

**Toolchain flags.** `riscv64-unknown-elf-gcc` is the repository's default GNU
cross-tool executable prefix; it does not imply an RV64 firmware target. The
toolchain's `-march` and `-mabi` options select Auriga's RV32 output. Build
firmware with `-march=rv32im_zicsr -mabi=ilp32` (or the matching core profile
from `scripts/core_profiles.py`). Do not enable the C extension: the core does
not decode compressed instructions and executes them as illegal instructions.

### 9.3 Boot in the SoC

* The reset PC is `0x00000000`, the base of the boot ROM
  ([`doc/SOC_ARCHITECTURE.md`](../../../doc/SOC_ARCHITECTURE.md)). The ROM is
  initialized from `BOOT_ROM_INIT_FILE`; simulation testbenches load a firmware
  image with `+firmware=`. RAM follows at `0x00001000` and the bus scratch "TCM" at `0x00002000` (the core-local ITCM and DTCM, when fitted, are at `0x10000000` and `0x10010000`).
* `BOOT_ADDR` lets a different SoC start in another region, for example RAM.
  Linking a program at `BOOT_ADDR` and running it is checked by the `config.S`
  test with `--boot-addr 0x2000`.
* **Debug boot.** The JTAG debug module can halt the core, write registers and resume
  at an address. It has no memory access, so code must already be in a memory the
  core can read.
* After reset the core runs until software enables interrupts; the SoC's interrupt
  controller and system controller are described in the SoC documentation.
* Simulation commands for the SoC firmware tests are in
  [`verify_spec.md`](verify_spec.md) and `hw/system/verilator_tb`.

## 10. Reset, clock and implementation notes

* One clock, `clk_i`; one asynchronous reset, `arst_ni`. No latches or multi-cycle paths
  are required by the protocol. While `sleep_o` is high the integrator may stop `clk_i`;
  `sleep_o` falls combinationally on an enabled interrupt or a debug halt request, and the
  clock must then resume. Integrators that never stop the clock can ignore `sleep_o`.
* The single-cycle multiplier and divider are single combinational operations on
  registered operands. The divider is by far the longest path: about 100 ns in a
  7-series FPGA (336 logic levels), so `MULDIV_STYLE = 1` does not close timing at
  40 MHz there. `MULDIV_STYLE = 2` (DSP multiply, serial divide) or `0` (serial) avoid
  those long paths at the cost of more frozen cycles.
* The register-file read, forwarding mux, ALU and branch compare form the execute
  path; the data request logic is combinational from R2.
* Only `clk_i`/`arst_ni` and the ports above cross the module boundary; the
  retirement trace, performance counters and unused debug inputs can be tied off.

## 11. Parameter and feature matrix

| Feature | Option | Off effect | Tested |
|---|---|---|---|
| Profile | `PROFILE` | see [`configuration.md`](configuration.md) | every profile, RV32I and RV32E (`make -C hw/core/verify profiles`) |
| RV32E | `RV32E_EN` | `x16`..`x31` do not exist | all profiles; `rv32e_zicsr.S`, `halt_rv32e_*.S` |
| Zicsr | `ZICSR_EN` | no CSRs, `MRET`, `WFI`, `FENCE.I`; exceptions halt the core | smallest profile, `halt_*.S` |
| Zicntr | `ZICNTR_EN` | `mcycle`, `minstret` illegal | `config.S` |
| Interrupts | `IRQ_EN` | `mie`/`mip` read zero | `config.S`, `trap_irq.S` |
| M extension | `M_LEVEL` | 0: M encodings illegal; 1: Zmmul, divides illegal | `config.S`, `zmmul.S`, `rv32um` |
| Multiply/divide unit | `MULDIV_STYLE` | serial (0) or DSP + serial (2) unit instead of single-cycle | medium profile, `mul_div_tb.sv`, `make -C hw/core/verify profiles` |
| Xauriga | `XAURIGA_EN` | custom-0 encodings illegal | `config.S`, `xauriga.S` |
| Counters | `HPM_COUNTERS` | CSRs `mhpmcounterN`/`mhpmeventN` illegal beyond N | `config.S` with 0, 1, 2, 8, 29; `hpm.S` with 4 or more |
| Register reset | `REGFILE_RESET` | registers unknown after reset | smallest, small, medium profiles |
| Branch predictor | `BTB_ENTRIES` | every taken branch or jump costs three bubbles | `branch_pred.S`, `timing.S`, `hpm.S`; `make -C hw/core/verify profiles` with 0, 2, 16, 64 entries |
| Trap address | `TRAP_ADDR` | `mtvec` resets to 0 | `trap_addr.S` with `0x100` |
| Boot address | `BOOT_ADDR` | - | rv32ui subset and `config.S` linked at `0x2000` |
| Hart id | `HART_ID` | - | `config.S` with 3, 5 |
| Trace | `TRACE_EN` | `trace_o = 0` | checked on every ISA test (trace enabled in the testbench) |

## 12. Verification summary

Details, commands and results are in [`verify_spec.md`](verify_spec.md).

| Check | Result |
|---|---|
| riscv-tests `rv32ui`/`rv32um` and Auriga directed tests on each profile with RV32I and RV32E, three wait-state settings | all pass; counts in [`configuration.md`](configuration.md#8-verification) |
| Same tests through the TileLink bridge in `auriga_tlul_soc` (testbench-specific tests excluded), all five profiles | all pass |
| Serial and single-cycle multiply/divide units against an RV32M model | 13152 operations, all pass |
| UVM directed suite | 6/6, 0 UVM errors |
| Mutation checks on the new trap, CSR, counter, Xauriga, trace and option logic | 52 mutants, all killed (one initially survived and led to extra test cases) |

Wavedrom figures in this document are drawn from simulation behavior of the
`tb_core_isa.sv` bus model; the timing and counter numbers are checked by tests,
not read from the diagrams.

## 13. Known limitations

* No misaligned-access, instruction-address-misaligned, access-fault or page-fault
  exceptions; no bus error input.
* No C, A, F, D, B extensions; no Zifencei semantics. The configurable core has no
  compressed-instruction option.
* `mcycle` and the performance counters do not advance while the clock of a core asleep in
  `WFI` is stopped.
* Without Zicsr (smallest profile) an exception halts the core; recovery needs the
  debug interface. The halt contract is verified on the bare core, not at SoC level.
* No supervisor or user mode, no PMP, no delegation, no `mstatush`, no `time` or user
  `hpmcounter` aliases.
* No debug-mode CSRs, triggers (hardware breakpoints) or program buffer in the core.
* Vectored `mtvec` and `mtval` for interrupts are covered only by the CSR-level tests,
  not by a dedicated interrupt test.
* No instruction prefetch and no return-address stack; a mispredicted branch costs
  three bubbles.
* The single-cycle multiplier and divider are a timing risk at high frequency.
* No area, timing or power results are claimed; the physical flow was not re-run with
  these changes.

## 14. References

The Auriga core implements subsets of the ratified RISC-V specifications. These are
the normative sources for the behavior this document only summarizes; the library index
is the [RISC-V Ratified Specifications Library](https://docs.riscv.org/reference/home/).

| Specification | Link | Relevant to |
|---|---|---|
| RISC-V Unprivileged ISA (RV32I base, M extension, Zicsr, Zifencei, instruction formats, `FENCE`) | [docs.riscv.org/reference/isa/unpriv](https://docs.riscv.org/reference/isa/unpriv/unpriv-index.html) | [`isa_reference.md`](isa_reference.md), Sections 2 and 5 |
| RISC-V Privileged ISA (machine-level CSRs, traps, interrupts, `mtvec` modes, `MRET`, counters, `mcountinhibit`, hardware performance monitors) | [docs.riscv.org/reference/isa/priv](https://docs.riscv.org/reference/isa/priv/priv-index.html) | [`csr_reference.md`](csr_reference.md), Section 7 |
| RISC-V Debug Specification (halt/resume, abstract register access, `dcsr`, `dpc`) | [docs.riscv.org/reference/debug](https://docs.riscv.org/reference/debug/index.html) | Section 8.1 and [`hw/debug/jtag`](../../debug/jtag/README.md) |
| Platform-Level Interrupt Controller | [docs.riscv.org/reference/plic](https://docs.riscv.org/reference/plic/index.html) | the SoC interrupt controller that drives `irq_external_i` |
| Efficient Trace for RISC-V (E-Trace) | [docs.riscv.org/reference/e-trace](https://docs.riscv.org/reference/e-trace/index.html) | background for the retirement trace in Section 8.2 (the Auriga trace record is not an E-Trace encoding) |

Where Auriga deviates from or restricts these specifications it is stated in the
section concerned and collected in Section 13: no misaligned-access or access-fault
exceptions, no C extension, machine mode only, `misa` and several CSRs are read-only
or WARL, and the Xauriga extension and the performance-event
numbering are Auriga-specific.
