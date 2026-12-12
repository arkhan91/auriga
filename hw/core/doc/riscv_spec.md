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
| Branches | No prediction; a taken branch or jump costs three bubbles |
| Multiply/divide | Single-cycle unit: two cycles per instruction (one frozen cycle). Serial unit (medium profile): 34 cycles (33 frozen) |
| Traps | ECALL, EBREAK, illegal instruction, illegal CSR access, machine external/timer/software interrupts, vectored `mtvec`. Without Zicsr (smallest profile) an exception halts the core at the faulting PC instead |
| Performance monitors | `mcycle`, `minstret` and up to 29 programmable 64-bit event counters |
| Debug | Halt, resume at a given PC, GPR read/write while halted |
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
    CSR -. "trap vector / mepc" .-> F
    FWD{{"forwarding_unit"}} -. operands .-> X
    HZ{{"hazard_detection_unit"}} -. "stall / load_use_stall" .-> F
    DBG["core_debug_control"] -. "halt, fetch enable" .-> F
    TR["core_trace"] -. "trace_o" .-> OUT[(trace port)]
    IRQ[("irq_external_i<br/>irq_timer_i<br/>irq_software_i")] --> CSR
```

## 2. Architecture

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
| WB (`t+4`) | R3 | Selects load data or ALU result; result into R4 |
| RF (`t+5`) | R4 | The register file is written at the end of the cycle |

A register-file write therefore completes at the end of cycle `t+5`. The instruction
decoded in the same cycle sees the value through a bypass in the decoder, and the
forwarding unit covers the instructions behind it.

![Load followed by its consumer: one bubble](figures/pipeline_load_use.svg)

*Source: [`wavedrom/pipeline_load_use.json`](wavedrom/pipeline_load_use.json).*

### 2.2 Fetch stage

Module [`core_fetch`](../rtl/core_fetch.sv). It owns the program counter `pc_q`
(reset to `BOOT_ADDR`) and the fetch register.

* `inst_req_o` is high while the debug controller allows fetching; `inst_addr_o` is
  `pc_q`.
* The fetch register takes a new instruction, and `pc_q` advances by 4, only when
  the pipeline is not stalled, `inst_grnt_i` and `inst_valid_i` are both high, and
  fetching is enabled (or a fetch is outstanding while draining for debug). In every
  other cycle the register is **invalidated**, so an instruction is never decoded
  twice.
* Redirects take priority over sequential fetch, in this order: debug resume,
  trap/MRET (`exception_i`, target from `csr_unit`), taken branch (`branch_i`,
  target from the ALU). A redirect loads `pc_q` and invalidates the fetch register.
* There is no prefetch queue or branch predictor: one fetch is outstanding at a
  time and the sequential path is always taken.

### 2.3 Decode stage

Module [`core_decoder_rv32m`](../rtl/core_decoder_rv32m.sv) with
[`core_regfile`](../rtl/core_regfile.sv).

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

### 2.4 Register file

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
(`branch_redirect`) is derived from R2 in the following cycle, loads the target into
`pc_q`, and squashes the fetch register and R1. A taken branch therefore costs three
bubbles:

![Taken branch](figures/pipeline_branch.svg)

*Source: [`wavedrom/pipeline_branch.json`](wavedrom/pipeline_branch.json).*

**CSR access.** CSR instructions issue `csr_en`, address, write flag and operand to
the CSR unit in the EX cycle; the old value returns in the same cycle and goes into
R2 as the instruction's result. See `csr_reference.md`.

**Multiply and divide** ([`mul_div_unit`](../rtl/mul_div_unit.sv), built when
`M_LEVEL >= 1`). Two implementations, selected by `MULDIV_STYLE`:

* **Single-cycle** (`1`, performance and full profiles): the operands are registered;
  one cycle later the combinational datapath result replaces the execute result in R2
  while the whole pipeline is frozen (`mul_busy`). Two cycles per instruction.
* **Serial** (`0`, medium profile): a shift-add multiplier and a restoring divider take
  32 iterations; the pipeline is frozen for 33 cycles, 34 cycles per instruction.

Both have no data-dependent latency and no use penalty. MULH/MULHSU/MULHU use explicit
sign/zero extension of the 64-bit product; division by zero and `INT_MIN / -1` follow the
architecture. `hw/core/tb/mul_div_tb.sv` compares both against an RV32M model.

![Multiply](figures/pipeline_muldiv.svg)

*Source: [`wavedrom/pipeline_muldiv.json`](wavedrom/pipeline_muldiv.json).*

**Trap detection.** Execute also decides whether the instruction in R1 raises a trap
(ECALL, EBREAK, illegal instruction, illegal CSR access), is `MRET`, or retires
(Section 7).

### 2.6 Memory stage and load/store unit

Module [`core_mem`](../rtl/core_mem.sv). The request for the instruction in R2 is
generated **combinationally** from R2 in the MEM cycle; there is no request register.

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

### 2.7 Writeback stage

Module [`core_writeback`](../rtl/core_writeback.sv): selects load data
(`mem_sel`) or the ALU/CSR/multiply result, registers it into R4 together with the
control record and `rd`. The register file is written from R4 in the next cycle. The
R4 value is forwarded to the instruction in R1 and bypassed in decode.

### 2.8 Hazards, forwarding and stalls

| Control | Source | Effect |
|---|---|---|
| `pipeline_stall` | `mul_busy` OR `memory_stall` OR `debug_halted` | Freezes every pipeline register and blocks the register-file write |
| `load_use_stall` | The instruction in the fetch register reads the `rd` of a load in R1 | Holds the fetch register and PC and inserts a bubble into R1; R1..R4 keep moving so the load can complete |
| `branch_redirect` | Taken branch or jump in R2 | Loads the target into the PC; clears the fetch register and R1 |
| `trap_redirect` | Exception, interrupt or `MRET` raised by the instruction in R1 | Loads `mtvec` or `mepc` into the PC; clears the fetch register and R1 |

The [`forwarding_unit`](../rtl/forwarding_unit.sv) replaces the operands of the
instruction in R1, preferring the youngest producer:

| Producer | Forwarded value | Notes |
|---|---|---|
| R2 | ALU, link, CSR or multiply result | A load in R2 never forwards: its data is not ready |
| R3 | Load data (for loads) or ALU result | |
| R4 | Final write-back value | |

Store data is forwarded the same way. A load whose consumer is two or more
instructions behind needs no stall. Loads into `x0` never cause a stall.
A wrong-path instruction in R1 during a redirect has no side effect: CSR, trap,
multiply and memory actions are all qualified by the absence of a flush.

### 2.9 Execution-time summary

Instruction latencies are in [`isa_reference.md`](isa_reference.md) Section 9. In
short: one instruction per cycle; load-use +1; taken branch/jump +3; multiply/divide
+1; data wait states stall the whole pipeline; trap or interrupt entry and `MRET`
cost two bubbles.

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
`MULDIV_STYLE`, `XAURIGA_EN`, `HPM_COUNTERS`, `REGFILE_RESET` (integers where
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
| Debug | `debug_halt_req_i`, `debug_resume_i`, `debug_gpr_we_i`, `debug_fetch_busy_i` = 0 |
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
| Debug | `debug_halt_req_i`, `debug_resume_i`, `debug_resume_pc_i[31:0]`, `debug_fetch_busy_i` | In | See Section 8.1 |
| | `debug_halted_o`, `debug_pc_o[31:0]` | Out | Halted indication; next fetch PC |
| | `debug_gpr_we_i`, `debug_gpr_addr_i[4:0]`, `debug_gpr_wdata_i[31:0]`, `debug_gpr_rdata_o[31:0]` | In/Out | Register access while halted |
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
   not be consumed.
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

## 5. Memory accesses

The memory model is a flat 32-bit byte-addressed space, little-endian, accessed
through the two ports. The core has no MMU, PMP, cache or write buffer; the optional
data cache in the SoC sits behind the data port.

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
```

* **Halt.** `debug_halt_req_i` moves the core to DRAINING: fetch stops
  (`inst_req_o` low) and instructions already in the pipeline complete. When every
  stage, the data port, the multiplier and any outstanding fetch
  (`debug_fetch_busy_i`) are empty the core enters HALTED and `debug_halted_o`
  rises. While halted the pipeline is frozen.
* **Registers.** While halted, `debug_gpr_addr_i` reads a register combinationally
  on `debug_gpr_rdata_o`; `debug_gpr_we_i` writes `debug_gpr_wdata_i` (writes to `x0`
  are ignored, writes while not halted are ignored).
* **Resume.** `debug_resume_i` while halted loads the PC with `debug_resume_pc_i`,
  invalidates the fetch register and returns to RUNNING. Drop the halt request with
  the resume.
* Because the pipeline drains before halting, every instruction is executed exactly
  once across halt/resume. `debug_pc_o` shows the next fetch address.
* `mcycle` keeps counting while halted; `minstret` does not change.

![Halt and resume](figures/debug_halt_resume.svg)

*Source: [`wavedrom/debug_halt_resume.json`](wavedrom/debug_halt_resume.json).*

The debug module reads `dpc` and `dcsr` itself; the core has no debug-mode CSRs,
no single-step, no EBREAK-to-debug and no program buffer.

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

This sequence assembles and links with [`sw/simple/link.ld`](../../../sw/simple/link.ld)
(symbols `_stack_top`, `_data_lma`, `_sdata`, `_edata`, `_sbss`, `_ebss`) using
`riscv64-unknown-elf-gcc -march=rv32im_zicsr -mabi=ilp32 -nostartfiles`.

**Toolchain flags.** Build firmware with `-march=rv32im_zicsr -mabi=ilp32` (add `x`
operations through `.insn`). Do not enable the C extension: the core does not
decode compressed instructions and executes them as illegal instructions.

### 9.3 Boot in the SoC

* The reset PC is `0x00000000`, the base of the boot ROM
  ([`doc/SOC_ARCHITECTURE.md`](../../../doc/SOC_ARCHITECTURE.md)). The ROM is
  initialized from `BOOT_ROM_INIT_FILE`; simulation testbenches load a firmware
  image with `+firmware=`. RAM follows at `0x00001000` and TCM at `0x00002000`.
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

* One clock, `clk_i`; one asynchronous reset, `arst_ni`. No clock gating, no
  latches, no multi-cycle paths are required by the protocol.
* The single-cycle multiplier and divider are single combinational operations on
  registered operands; whether they meet timing at a target frequency depends on
  synthesis and is not claimed here. The serial unit (`MULDIV_STYLE = 0`) avoids those
  long paths at the cost of 33 frozen cycles per instruction.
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
| Multiply/divide unit | `MULDIV_STYLE` | serial unit instead of single-cycle | medium profile, `mul_div_tb.sv` |
| Xauriga | `XAURIGA_EN` | custom-0 encodings illegal | `config.S`, `xauriga.S` |
| Counters | `HPM_COUNTERS` | CSRs `mhpmcounterN`/`mhpmeventN` illegal beyond N | `config.S` with 0, 1, 2, 8, 29; `hpm.S` with 4 or more |
| Register reset | `REGFILE_RESET` | registers unknown after reset | smallest, small, medium profiles |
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
* No C, A, F, D, B extensions; no Zifencei semantics; `WFI` does not sleep. The
  configurable core has no compressed-instruction option.
* Without Zicsr (smallest profile) an exception halts the core; recovery needs the
  debug interface. The halt contract is verified on the bare core, not at SoC level.
* No supervisor or user mode, no PMP, no delegation, no `mstatush`, no `time` or user
  `hpmcounter` aliases.
* No debug-mode CSRs, single-step or triggers in the core; no halt-on-EBREAK.
* Vectored `mtvec` and `mtval` for interrupts are covered only by the CSR-level tests,
  not by a dedicated interrupt test.
* No branch prediction, no instruction prefetch; taken branches cost three bubbles.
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
or WARL, `WFI` does not sleep, and the Xauriga extension and the performance-event
numbering are Auriga-specific.
