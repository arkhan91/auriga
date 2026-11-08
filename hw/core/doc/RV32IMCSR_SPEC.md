# Auriga RISC-V Core Specification

## 1. Purpose and status

This document specifies the behavior and integration interface of the Auriga
processor as currently implemented by `hw/core/rtl/core.sv` and its instantiated
modules. It is an implementation specification, not a claim of compliance with
the RISC-V unprivileged or privileged architecture specifications.

The core is an in-progress 32-bit, five-stage design. Instruction decode,
module presence, or CSR naming alone do not establish that a feature is
integrated or standards-compliant. The focused core testbenches provide limited
functional evidence; see
[Verification](#11-verification-and-known-limitations).

## 2. Architectural summary

| Property | Current implementation |
|---|---|
| Integer width | 32 bits (XLEN = 32) |
| General-purpose registers | 32 x 32-bit; x0 reads as zero and is not writable |
| Pipeline | Fetch, Decode, Execute, Memory, Writeback |
| Reset | Asynchronous active-low `arst_ni`; fetch PC resets to `0x00000000` |
| Instruction/data memory | Separate external interfaces; no cache or memory is instantiated |
| Branch policy | Sequential fetch until a conditional branch is taken; taken branches redirect and flush younger work |
| Debug | Drain-and-halt/resume controls and halted-state GPR access |
| Privilege and CSR | CSR/trap logic is instantiated; scope and integration limitations are described below |

The implementation has a 32-bit fetch interface and advances the sequential PC
by four. Although a separate RVC decompressor exists in the source tree, it is
not instantiated by `core`; compressed instruction execution is therefore not
part of the integrated core specification.

### 2.1 Architectural state

The integer architectural state is the 32-entry register file `x0`-`x31`.
Register reads are combinational. Writes are clocked, writes to `x0` are
suppressed, and reads of `x0` return zero. The fetch unit owns the current PC.
There is no integrated floating-point, vector, or atomic execution unit.
Machine cycle and instruction-retired CSR state is present, but
`minstret` is not currently incremented.

The package defines `XLEN = 32`, `NUM_REGS = 32`, and five-bit register
indices. These constants describe the fixed datapath; they are not
configuration parameters on the top-level module.

## 3. Top-level interface

The top-level module is `core` in `hw/core/rtl/core.sv`. Its optional parameter
`DEBUG_REGFILE` is currently declared but not propagated to the instantiated
register file; see [Configuration and parameters](#92-configuration-and-parameters).

### Clock, reset, and debug

| Signal | Direction | Meaning |
|---|---|---|
| `clk_i` | Input | Rising-edge clock |
| `arst_ni` | Input | Asynchronous active-low reset |
| `debug_halt_req_i` | Input | Request pipeline drain followed by halt |
| `debug_resume_i` | Input | Resume a halted core |
| `debug_resume_pc_i[31:0]` | Input | PC loaded when resuming from halt |
| `debug_fetch_busy_i` | Input | Indicates outstanding instruction fetch activity; halt waits for it to clear |
| `debug_halted_o` | Output | High when the core has completed draining and is halted |
| `debug_pc_o[31:0]` | Output | Current fetch PC |
| `debug_gpr_we_i` | Input | Write selected GPR while halted |
| `debug_gpr_addr_i[4:0]` | Input | Debug GPR address |
| `debug_gpr_wdata_i[31:0]` | Input | Debug GPR write data |
| `debug_gpr_rdata_o[31:0]` | Output | Asynchronous debug GPR read data |

Debug GPR writes are accepted only while halted, and x0 remains zero. For
integrations without debug, tie request, resume, GPR-write, and
`debug_fetch_busy_i` inputs low; the debug read outputs may be left unused.

### Instruction memory

| Signal | Direction | Meaning |
|---|---|---|
| `inst_req_o` | Output | Fetch request; asserted while fetch is enabled |
| `inst_grnt_i` | Input | Request acceptance/grant |
| `inst_addr_o[31:0]` | Output | Byte address of the requested instruction |
| `inst_data_i[31:0]` | Input | 32-bit instruction returned by the external memory |
| `inst_valid_i` | Input | Qualifies returned instruction data |

The fetch unit captures an instruction and its PC, and advances the PC by four,
when the core is not stalled, the request is granted, and valid instruction
data is supplied. The interface has no separate error response. Integrators
must provide the instruction corresponding to the requested address and
coordinate grant/valid according to their memory system's latency.

### Data memory

| Signal | Direction | Meaning |
|---|---|---|
| `data_mem_req_o` | Output | Load/store request |
| `data_mem_grnt_i` | Input | Request acceptance/grant |
| `data_mem_addr_o[31:0]` | Output | Effective byte address |
| `data_mem_rdata_i[31:0]` | Input | Read data for the addressed aligned word |
| `data_mem_wdata_o[31:0]` | Output | Store data positioned on byte lanes |
| `data_mem_wstrb_o[3:0]` | Output | One write enable per byte lane |
| `data_mem_valid_o` | Output | Data request valid; asserted with a valid memory operation |
| `data_mem_ren_o` | Output | Read operation indicator |
| `data_mem_wen_o` | Output | Write operation indicator |

The core holds the pipeline when a data request is asserted and grant is low.
Read data is supplied as the aligned 32-bit word containing the requested byte
or halfword; the core selects the addressed portion using the low address bits.
Stores use little-endian byte lanes: SB asserts one strobe, SH asserts two
adjacent strobes, and SW asserts all four. `data_mem_wdata_o` is shifted to
match the selected lanes.

The request/control outputs are combinational from the current Execute-stage
memory instruction. `data_mem_req_o` and `data_mem_valid_o` are asserted for a
valid load or store. There is no separate read-response handshake: the
Memory-stage data register captures the value presented on
`data_mem_rdata_i` as the pipeline advances. An integration must therefore
return the requested aligned word in time for that capture and hold the
pipeline through request backpressure. Multi-cycle response protocols need an
adapter that provides this behavior.

The interface does not include a response-valid or fault input. Address
misalignment and access/page faults are not reported through this interface.
The core does not instantiate the memory system or define its capacity,
protection, or latency.

## 4. Pipeline and control behavior

The nominal data path is:

```text
instruction port -> fetch register -> decode/control -> operand register
                 -> execute/control register -> memory/control register
                 -> writeback/control register -> GPR write port
```

These are five functional stages; the pipeline does not guarantee one
instruction per cycle under every interface condition.

### 4.1 Stage responsibilities

| Stage | Module(s) | Main behavior |
|---|---|---|
| Fetch | `core_fetch` | Presents the fetch PC, accepts a granted valid 32-bit instruction, captures its PC, and advances the PC by four. Reset sets the PC to zero. Debug resume, exception redirect, and branch redirect take precedence over normal fetch. |
| Decode | `core_decoder_rv32m`, `core_regfile` | Extracts fields and immediates, selects operands, generates `core_ctrl_t`, and accesses GPR state. Registered control and instruction-PC state feed Execute. |
| Execute | `core_execution`, `alu`, `mul_div_unit` | Computes ALU results and conditional branch outcome, starts M operations, performs CSR accesses, and emits system trap/return controls. |
| Memory | `core_mem` | Generates data-memory signals, formats store lanes, selects and extends load data, and registers the control/result/data passed to Writeback. |
| Writeback | `core_writeback` | Registers incoming ALU/load values and control, selects memory data for loads or ALU data otherwise, and supplies the GPR write data. |

### 4.2 Pipeline control and dependencies

The top-level combines hazard and memory backpressure into a common stall:

```text
stall = hazard_stall OR (data_mem_req_o AND NOT data_mem_grnt_i)
        OR debug_halted
```

The `hazard_detection_unit` asserts a stall when either Decode source register
matches a nonzero destination of a load in Execute or Memory, or while the
multiply/divide unit is busy. It is not a general scoreboard. The forwarding
unit compares Decode source indices against Execute, Memory, and Writeback
destinations, prioritizing Execute, then Memory, then Writeback. Operand muxes
apply forwarded values only when the instruction selected a register operand.
Store data has a separate forwarding selection.

When a conditional branch resolves taken in Execute, `branch_redirect` flushes
the fetch and Decode/Execute state and loads the computed target. A not-taken
branch continues at the already-advanced sequential PC. There is no integrated
dynamic predictor or fetch queue.

### 4.3 Debug halt and resume

The debug controller has three states:

1. `DEBUG_RUNNING`: fetch is enabled. A halt request enters draining.
2. `DEBUG_DRAINING`: fetch is disabled while valid pipeline work drains. The
   controller waits for valid-stage state, memory work, multiply/divide busy,
   and `debug_fetch_busy_i` to clear. Dropping the halt request cancels drain.
3. `DEBUG_HALTED`: pipeline advancement remains stalled until resume.

Resume from halted state loads `debug_resume_pc_i` into the fetch PC and clears
the fetch instruction-valid state. A debug GPR write is accepted only in the
halted state.

## 5. Instruction decode scope

The active decoder is `core_decoder_rv32m`. It recognizes these instruction
families:

| Family | Decoded operations |
|---|---|
| Integer register/immediate ALU | ADD/SUB, shifts, signed/unsigned less-than, XOR, OR, AND and immediate forms |
| Loads | LB, LH, LW, LBU, LHU |
| Stores | SB, SH, SW |
| Conditional branches | BEQ, BNE, BLT, BGE, BLTU, BGEU |
| Upper immediate | LUI, AUIPC |
| Jumps | JAL and JALR opcode decode |
| M extension | MUL, MULH, MULHSU, MULHU, DIV, DIVU, REM, REMU |
| System/CSR | ECALL, EBREAK, MRET, SRET and CSR register/immediate opcode forms |
| Fence | FENCE opcode decode |

This table describes decoder coverage, not a guarantee of correct architectural
behavior for each instruction. In particular:

- The fetch path always advances sequentially by four and does not instantiate
  the available compressed-instruction decompressor. RV32C is not integrated.
- Top-level branch redirection is driven by the conditional branch control
  path. JAL/JALR decode is present, but complete jump behavior is not established
  by the current core-level verification.
- FENCE is decoded, but the core has no memory-ordering interface or cache
  control implementation.
- The decoder marks unsupported opcode/system encodings as illegal, but the
  current execute/trap path does not route that decoder flag into an illegal
  instruction exception.
- Decode support and the implemented M unit should not be taken as evidence of
  complete RV32I/RV32M conformance; edge-case behavior requires dedicated tests.

### 5.1 Instruction fields and immediate generation

The decoder reads `opcode` from instruction bits `[6:0]`, `rd` from `[11:7]`,
`funct3` from `[14:12]`, `rs1` from `[19:15]`, `rs2` from `[24:20]`, and
`funct7` from `[31:25]`. Its immediate function assembles these formats:

| Format | Decoder construction | Used by |
|---|---|---|
| I | Sign-extend `[31:20]` | OP-IMM, loads, JALR |
| S | Sign-extend `{[31:25], [11:7]}` | Stores |
| B | Sign-extend `{[31], [7], [30:25], [11:8], 0}` | Conditional branches |
| U | `{[31:12], 12'b0}` | LUI, AUIPC |
| J | Sign-extend `{[31], [19:12], [20], [30:21], 0}` | JAL decode |

The decoder dispatches principally by opcode. Do not assume that all reserved
`funct3`/`funct7` combinations are rejected: detailed encoding validation is
not complete. Immediate extraction for a recognized opcode also does not imply
that the corresponding control-flow operation is fully implemented.

### 5.2 Operation selection

The decoder and downstream units use `funct3` as follows for the main
instruction groups:

| Instruction group | `funct3` values and operation |
|---|---|
| Loads | `000` LB, `001` LH, `010` LW, `100` LBU, `101` LHU |
| Stores | `000` SB, `001` SH, `010` SW |
| Conditional branches | `000` BEQ, `001` BNE, `100` BLT, `101` BGE, `110` BLTU, `111` BGEU |
| Integer ALU | `000` ADD/SUB or ADDI, `001` SLL/SLLI, `010` SLT/SLTI, `011` SLTU/SLTIU, `100` XOR/XORI, `101` SRL/SRA or immediate form, `110` OR/ORI, `111` AND/ANDI |
| M extension | With `funct7 = 0000001`, `funct3` selects MUL, MULH, MULHSU, MULHU, DIV, DIVU, REM, or REMU in encoding order |

This table documents the control encoding used in RTL. Validation of the
remaining encoding fields is incomplete, so it is not a statement that all
listed encodings have passed architectural tests.

### 5.3 ALU behavior

The ALU is combinational. It implements 32-bit addition/subtraction, logical
left shift, logical or arithmetic right shift, signed and unsigned
less-than, and bitwise XOR/OR/AND. Shift amounts use the low five bits of
operand B. Subtraction and arithmetic-right-shift behavior are selected using
the `invert` control. Branch comparisons are separate from the selected ALU
result. The branch target is computed as the supplied instruction PC plus the
decoded sign-extended immediate.

The ALU file also contains combinational multiply/divide signals, but the
integrated Execute path uses the separate `mul_div_unit` for M operations.

## 6. Loads, stores, and register state

Effective addresses are byte addresses. The load unit selects bytes using
`addr[1:0]` and halfwords using `addr[1]`; LB/LH sign-extend and LBU/LHU
zero-extend to 32 bits. LW consumes the full aligned 32-bit read word. The
implementation does not generate an explicit misalignment trap.

The register file has two asynchronous read ports and one synchronous write
port. Register writes occur on the rising clock edge when enabled, except to
x0. Reset clears the register file.

## 7. Multiply/divide

The execution stage instantiates a registered multiply/divide unit supporting
the eight RV32M operation encodings listed above. The unit presents a busy
indication while its registered operation is pending, and this indication
stalls the pipeline. The unit registers its operands and operation on a clock
edge, computes from those registered values, and asserts `result_valid_o` and
`busy_o` while the registered valid bit is set. This is a fixed registered
operation path, not an iterative divider interface.

MUL returns the low 32 bits; MULH, MULHSU, and MULHU select the high half of
signed-by-signed, signed-by-unsigned, or unsigned-by-unsigned products.
DIV/DIVU and REM/REMU use signed or unsigned SystemVerilog division and
remainder respectively. Division by zero returns all ones for the quotient
and the dividend for the remainder. Corner cases, including signed overflow,
and overall M-extension compliance are not established by the focused core
regression.

## 8. CSR, privilege, and traps

The CSR unit starts in machine privilege after reset and contains machine CSRs
`mstatus`, `misa`, `mie`, `mtvec`, `mscratch`, `mepc`, `mcause`, `mtval`,
`mip`, `mcycle`, `minstret`, `mhartid`, and supervisor CSRs `sstatus`, `sie`,
`stvec`, `sscratch`, `sepc`, `scause`, `stval`, `sip`, and `satp`. The RTL
provides read paths for these registers and write/update paths for a subset;
this is not a statement of privileged-specification compliance. For example,
`mcycle` increments each cycle and `minstret` is not currently incremented.

The execution stage generates traps for ECALL and EBREAK and produces MRET/SRET
return controls. The trap unit updates trap state and supplies a vector based
on the current privilege. ECALL is currently reported with the machine-mode
cause. The top-level ties external, timer, and software interrupt inputs low,
so external interrupts are not available through the `core` interface.

The reset value of `misa` advertises I, M, S, and C, although compressed
instruction execution is not integrated in `core`. Treat this value as the
current RTL constant, not as a reliable runtime feature-discovery contract.
The trap vector output selects `mtvec` in M privilege and `stvec` otherwise;
the core does not implement a complete delegation, interrupt, or vectored-trap
architecture.

CSR instruction encodings are recognized, but the decoder's operand-selection
path does not currently select the CSR source register or immediate into the
Execute operand used as CSR write data. Treat CSR write/modify instruction
behavior as unverified, even for CSR addresses that have a read path. Illegal
instruction classification is also not connected to the Execute trap input.

## 9. RTL module implementation

`core` instantiates the following functional modules. This table describes
their role in the active top-level, not a claim that every standalone module
in the directory is integrated.

| Module | Responsibility and notable implementation details |
|---|---|
| `core` | Integrates stage modules, pipeline control, forwarding, hazards, debug halt, and CSR logic. Combines hazard, data-memory grant backpressure, and halted state into `stall_comb`. |
| `core_pkg` | Defines fixed-width architectural types and shared packed structures (`core_ctrl_t`, `operands_t`, `alu_result_t`), opcode/control enums, CSR addresses, privilege values, and exception causes. |
| `core_fetch` | Holds the fetch PC and one instruction/PC/valid register. Sequential increment is fixed at four; no compressed-instruction alignment or decompression path is connected. |
| `core_decoder_rv32m` | Performs opcode/immediate decode, selects register/immediate/PC operands, manages Decode-stage control state, instantiates the register file, and exposes M-request status outputs that are left unconnected at top level. |
| `core_regfile` | Implements 32 x 32-bit registers with two asynchronous read ports, one synchronous write port, reset-to-zero behavior, and a debug read/write port. `x0` is hardwired to zero by read/write qualification. |
| `core_execution` | Registers execution control/results; integrates ALU and M unit; produces CSR access signals and ECALL/EBREAK/MRET/SRET controls. It does not consume `illegal_inst` as a trap condition. |
| `alu` | Combinational 32-bit add/subtract, shifts, signed/unsigned comparisons, bitwise operations, branch comparisons, and branch-target generation. |
| `mul_div_unit` | Registers operands/opcode and returns a result with a one-cycle valid/busy indication; arithmetic operators implement low/high multiply, divide, and remainder. |
| `core_mem` | Combinational request/byte-lane formatting plus registered control, ALU result, and load-data handoff. No explicit response-valid input exists. |
| `core_writeback` | Registers the memory-stage values/control and selects memory data for loads or ALU data otherwise. |
| `forwarding_unit` | Selects matching nonzero-register results from Execute, Memory, or Writeback, in that priority order. |
| `hazard_detection_unit` | Detects load-use dependencies from Execute/Memory and holds the pipeline while the M unit reports busy. |
| `csr_unit` | Holds machine/supervisor CSR state, privilege state, trap updates, and vector selection. Interrupt pins are tied low by `core`. |

### 9.1 Supporting modules not integrated at top level

These modules are present in the source tree but are not instantiated by the
current `core.sv` path:

| Module/source | Status in this core |
|---|---|
| `rvc_decoder` | Standalone compressed-instruction decompressor; no connection from the current fetch/decode path. |
| `BranchPredictionUnit` | Standalone branch-prediction logic; current fetch uses sequential progression and Execute branch redirect. |
| `pipelinemanager` | Standalone pipeline-management logic; top-level stall/flush wiring is implemented directly in `core`. |
| `core_decoder_legacy` | Legacy decoder; active top-level instantiates `core_decoder_rv32m`. |
| `core_if` | Interface declarations; current `core` ports are scalar signals rather than these interface instances. |

### 9.2 Configuration and parameters

The top-level parameter list currently contains only:

| Parameter | Default | Effect |
|---|---:|---|
| `DEBUG_REGFILE` | `1'b0` | Declared by `core`, but not passed through the active decoder to its `core_regfile` instance. It therefore does not currently enable register-file logging through the top-level parameter. |

Although `core_pkg` declares pipeline and forwarding configuration enums, the
active top-level does not expose a pipeline-depth, XLEN, register-count,
forwarding-policy, or memory-width parameter. The implemented core is fixed
to the 32-bit, five-stage organization described here. Changing package
constants alone is not a supported reconfiguration method.

## 10. Reset, startup, and integration checklist

On assertion of active-low reset, the fetch PC, pipeline control/result
registers, register file, CSR state, and debug controller are reset. Fetch
starts at address zero. The CSR unit starts in machine privilege. Instruction
and data memories are external and are not initialized by the core.

For a basic integration:

1. Drive `clk_i` and assert `arst_ni` low long enough to reset all sequential
   state; deassert it synchronously with respect to the implementation clock
   where the system reset design permits.
2. Provide an instruction memory model or bridge that returns 32-bit aligned
   instruction words and obeys the grant/valid contract.
3. Provide a data memory model or bridge that returns aligned read words in
   time for the memory-stage capture and honors write strobes.
4. Tie unused debug inputs low and connect `debug_fetch_busy_i` to the
   instruction-side outstanding-transaction indicator when debug halt is used.
5. Account for the fact that interrupt request inputs are tied low inside
   `core`; they cannot be enabled through the current public port list.
6. Supply tool-compatible RTL in dependency order, beginning with
   `core_pkg.sv`; the core test commands document a known Verilator source list.

The core does not provide external error responses, bus protection, cache
coherence, translation, or memory initialization. These are responsibilities
of the SoC/interconnect and memory implementation.

## 11. Verification and known limitations

Core-level verification is focused and is not an ISA-compliance suite:

- `hw/core/tb/core_tb.sv` checks selected arithmetic, LUI/AUIPC, byte/word
  memory operations, and taken-branch flushing.
- `hw/core/tb/core_perf_tb.sv` checks a bounded arithmetic, multiply, and
  memory workload and reports workload-specific cycle/IPC/CPI metrics.
- `hw/core/tb/rv32imc_tb.sv` is present in the tree, but its existence alone
  does not establish that the integrated core passes an RV32IMC compliance
  suite.

To run focused core tests, use the commands in
[`hw/core/README.md`](../README.md#running-testbenches) from the repository
root. Testbench workloads and reported metrics are not general performance
guarantees.

The following are outside the verified contract: complete ISA or privileged
architecture compliance, integrated compressed instructions, complete
JAL/JALR behavior, interrupt delivery, instruction/data fault reporting,
alignment exception handling, and general performance guarantees.

## 12. Related RTL and documentation

The RTL paths below are relative to `hw/core/`:

- [`core.sv`](../rtl/core.sv) - top-level integration and public interface
- [`core_pkg.sv`](../rtl/core_pkg.sv) - architectural widths, instruction/control types
- [`core_fetch.sv`](../rtl/core_fetch.sv) - fetch PC, request, and redirect handling
- [`core_decoder_rv32m.sv`](../rtl/core_decoder_rv32m.sv) - active instruction decoder
- [`core_execution.sv`](../rtl/core_execution.sv), [`alu.sv`](../rtl/alu.sv), [`mul_div_unit.sv`](../rtl/mul_div_unit.sv) - execution
- [`core_mem.sv`](../rtl/core_mem.sv) - data-memory request and transfer formatting
- [`core_writeback.sv`](../rtl/core_writeback.sv), [`core_regfile.sv`](../rtl/core_regfile.sv) - writeback and GPRs
- [`csr_unit.sv`](../rtl/csr_unit.sv) - CSR and trap state
- [`forwarding_unit.sv`](../rtl/forwarding_unit.sv), [`hazard_detection_unit.sv`](../rtl/hazard_detection_unit.sv) - dependency handling
- [`README.md`](../README.md) - core overview and focused Verilator test commands

Project-wide architecture and setup guides remain in the repository's top-level
`doc/` folder. Update this specification when the RTL contract or verification
evidence changes.
