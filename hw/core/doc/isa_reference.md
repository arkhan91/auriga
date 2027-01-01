# Auriga Core Instruction Set Reference

Every instruction of the Auriga core as implemented by [`hw/core/rtl`](../rtl): RV32I,
the M extension, Zicsr, the machine-mode system instructions, and the Xauriga custom
instructions. Each instruction has a box with its bit fields, assembler syntax,
operation, use and latency. Architecture, interfaces and timing context are in
[`riscv_spec.md`](riscv_spec.md); CSR definitions are in
[`csr_reference.md`](csr_reference.md).

The instruction semantics follow the RISC-V Unprivileged and Privileged
specifications ([references](riscv_spec.md#14-references)); this page documents what the
Auriga implementation does, including its latencies, its reserved-encoding behavior and
the non-standard Xauriga extension.

## 1. Summary

| Group | Instructions | Status |
|---|---|---|
| RV32I base | LUI, AUIPC, JAL, JALR, BEQ, BNE, BLT, BGE, BLTU, BGEU, LB, LH, LW, LBU, LHU, SB, SH, SW, ADDI, SLTI, SLTIU, XORI, ORI, ANDI, SLLI, SRLI, SRAI, ADD, SUB, SLL, SLT, SLTU, XOR, SRL, SRA, OR, AND | Implemented in every profile, passes riscv-tests `rv32ui`. With `RV32E_EN` only `x0`..`x15` exist (RV32E) |
| M | MUL, MULH, MULHSU, MULHU, DIV, DIVU, REM, REMU | `M_LEVEL = 2` (medium, performance, full profiles): all eight, passes `rv32um`. `M_LEVEL = 1` (Zmmul): the four multiplies only. `M_LEVEL = 0`: none |
| Zicsr | CSRRW, CSRRS, CSRRC, CSRRWI, CSRRSI, CSRRCI | Implemented when `ZICSR_EN` is set (every profile except smallest), machine-mode CSR set |
| System | ECALL, EBREAK, MRET, WFI | ECALL and EBREAK exist in every profile; MRET and WFI need Zicsr. WFI sleeps until an enabled interrupt is pending. Without Zicsr ECALL and EBREAK stop the core (see [`configuration.md`](configuration.md#4-exceptions-without-zicsr)) |
| MISC-MEM | FENCE, FENCE.I | FENCE always, as a no-op; FENCE.I is decoded (as a no-op) only when Zicsr is present |
| Xauriga | AUR.ABS, AUR.MIN, AUR.MAX, AUR.MINU, AUR.MAXU, AUR.CLZ, AUR.CNT, AUR.REV8 | Implemented when `XAURIGA_EN = 1` |
| Not implemented | C (compressed), A, F, D, B, Zifencei semantics, S/U modes, SRET | Reserved encodings trap as illegal instructions |

Which of these exist depends on the core profile and knobs; see
[`configuration.md`](configuration.md). `misa` reads `0x40801100` with the performance or
full profile (MXL = 1, I, M, X). The core has `XLEN = 32`, 32 integer registers (16 with
RV32E; `x0` is hard-wired to zero), a fixed 32-bit instruction length (`IALIGN = 32`) and
little-endian memory access.

Every encoding not listed here is an illegal instruction: it raises an exception
with `mcause = 2` and `mtval` = the instruction word (Section 7).

## 2. Instruction formats

All instructions are 32 bits wide with bits `[1:0] = 11`. The register fields are in
the same place in every format: `rd = [11:7]`, `rs1 = [19:15]`, `rs2 = [24:20]`,
`funct3 = [14:12]`, `opcode = [6:0]`. Immediates are always sign-extended from bit 31.

**R-type** register-register operations

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| *funct7* | *rs2* | *rs1* | *funct3* | *rd* | *opcode* |

**I-type** register-immediate, loads, JALR, CSR and system instructions

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *imm[11:0]* | *rs1* | *funct3* | *rd* | *opcode* |

**S-type** stores

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| *imm[11:5]* | *rs2* | *rs1* | *funct3* | *imm[4:0]* | *opcode* |

**B-type** conditional branches

| 31 | 30:25 | 24:20 | 19:15 | 14:12 | 11:8 | 7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| *imm[12]* | *imm[10:5]* | *rs2* | *rs1* | *funct3* | *imm[4:1]* | *imm[11]* | *opcode* |

**U-type** upper immediates

| 31:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|
| *imm[31:12]* | *rd* | *opcode* |

**J-type** JAL

| 31 | 30:21 | 20 | 19:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| *imm[20]* | *imm[10:1]* | *imm[11]* | *imm[19:12]* | *rd* | *opcode* |

Immediate construction, as implemented by `decode_immediate` in
[`core_decoder_rv32m.sv`](../rtl/core_decoder_rv32m.sv):

| Format | Immediate | Used by |
|---|---|---|
| I | `signext(inst[31:20])` | OP-IMM, loads, JALR |
| S | `signext({inst[31:25], inst[11:7]})` | stores |
| B | `signext({inst[31], inst[7], inst[30:25], inst[11:8], 1'b0})` | branches |
| U | `{inst[31:12], 12'b0}` | LUI, AUIPC |
| J | `signext({inst[31], inst[19:12], inst[20], inst[30:21], 1'b0})` | JAL |
| CSR | `zeroext(inst[19:15])` | CSRRWI, CSRRSI, CSRRCI |

In an instruction box, a value in backticks (for example `0110011`) is a fixed field
that the decoder checks; an italic name is an operand.

## 3. Opcode map

| `inst[6:2]` | `opcode` | Name | Instructions |
|---|---|---|---|
| `00000` | `0000011` | LOAD | LB, LH, LW, LBU, LHU |
| `00011` | `0001111` | MISC-MEM | FENCE, FENCE.I |
| `00100` | `0010011` | OP-IMM | ADDI, SLTI, SLTIU, XORI, ORI, ANDI, SLLI, SRLI, SRAI |
| `00101` | `0010111` | AUIPC | AUIPC |
| `01000` | `0100011` | STORE | SB, SH, SW |
| `01100` | `0110011` | OP | ADD, SUB, SLL, SLT, SLTU, XOR, SRL, SRA, OR, AND, M extension |
| `01101` | `0110111` | LUI | LUI |
| `11000` | `1100011` | BRANCH | BEQ, BNE, BLT, BGE, BLTU, BGEU |
| `11001` | `1100111` | JALR | JALR |
| `11011` | `1101111` | JAL | JAL |
| `11100` | `1110011` | SYSTEM | ECALL, EBREAK, MRET, WFI, CSRRW, CSRRS, CSRRC, CSRRWI, CSRRSI, CSRRCI |
| `00010` | `0001011` | custom-0 | Xauriga (AUR.*) |

Other custom opcodes (`0101011`, `1011011`, `1111011`) and the floating-point, atomic
and compressed spaces are illegal.

## 4. Timing conventions

The pipeline is described in [`riscv_spec.md`](riscv_spec.md) Section 2. The numbers in
this document are for a memory that answers in the request cycle (`inst_grnt_i` and
`data_mem_grnt_i` high with data valid); every wait state adds cycles as stated in
Section 6.

* **Cycles** is the distance, in clock cycles, between the execute slot of this
  instruction and the execute slot of the next independent instruction fetched in
  sequence. `1` means the pipeline is not interrupted. `w` is the number of bus wait
  cycles. For branches the two values are taken / not taken.
* Results are forwarded; a **use penalty** exists only for loads (one bubble when the
  next instruction reads the loaded register).

These values are checked cycle-exactly by the directed test
[`timing.S`](../verify/compliance/isa/directed/timing.S), which reads `mcycle` around
each sequence.

## 5. Instruction reference

<!-- BEGIN GENERATED: instructions -->
| Instruction | Format | Extension | Cycles | Summary |
|---|---|---|---|---|
| [LUI](#lui) | U-type | RV32I | 1 | Load a 20-bit constant into the upper bits of `rd` and clear the low 12 bits |
| [AUIPC](#auipc) | U-type | RV32I | 1 | Add a 20-bit upper immediate to the address of this instruction |
| [JAL](#jal) | J-type | RV32I | 4 | Jump to `pc + offset` (range +/-1 MiB) and save the return address |
| [JALR](#jalr) | I-type | RV32I | 4 | Indirect jump or call through a register; `jalr x0, 0(x1)` is `ret` |
| [BEQ](#beq) | B-type | RV32I | 4 / 1 | Branch if the two registers are equal |
| [BNE](#bne) | B-type | RV32I | 4 / 1 | Branch if the two registers differ (loop back-edges) |
| [BLT](#blt) | B-type | RV32I | 4 / 1 | Branch if `rs1` is less than `rs2`, signed |
| [BGE](#bge) | B-type | RV32I | 4 / 1 | Branch if `rs1` is greater than or equal to `rs2`, signed |
| [BLTU](#bltu) | B-type | RV32I | 4 / 1 | Branch if `rs1` is less than `rs2`, unsigned (bounds checks) |
| [BGEU](#bgeu) | B-type | RV32I | 4 / 1 | Branch if `rs1` is greater than or equal to `rs2`, unsigned |
| [LB](#lb) | I-type | RV32I | 1 + w | Load a byte and sign-extend it |
| [LH](#lh) | I-type | RV32I | 1 + w | Load a halfword and sign-extend it |
| [LW](#lw) | I-type | RV32I | 1 + w | Load a 32-bit word |
| [LBU](#lbu) | I-type | RV32I | 1 + w | Load a byte and zero-extend it |
| [LHU](#lhu) | I-type | RV32I | 1 + w | Load a halfword and zero-extend it |
| [SB](#sb) | S-type | RV32I | 1 + w | Store the low byte of `rs2` |
| [SH](#sh) | S-type | RV32I | 1 + w | Store the low halfword of `rs2` |
| [SW](#sw) | S-type | RV32I | 1 + w | Store the 32-bit register `rs2` |
| [ADDI](#addi) | I-type | RV32I | 1 | Add a constant |
| [SLTI](#slti) | I-type | RV32I | 1 | Set `rd` to 1 if `rs1` is less than the immediate, signed |
| [SLTIU](#sltiu) | I-type | RV32I | 1 | Set `rd` to 1 if `rs1` is less than the sign-extended immediate, unsigned |
| [XORI](#xori) | I-type | RV32I | 1 | Bitwise XOR with a constant |
| [ORI](#ori) | I-type | RV32I | 1 | Bitwise OR with a constant (set bits) |
| [ANDI](#andi) | I-type | RV32I | 1 | Bitwise AND with a constant (mask bits) |
| [SLLI](#slli) | I-type (shift) | RV32I | 1 | Shift left by a constant (multiply by a power of two) |
| [SRLI](#srli) | I-type (shift) | RV32I | 1 | Logical shift right by a constant (zero fill) |
| [SRAI](#srai) | I-type (shift) | RV32I | 1 | Arithmetic shift right by a constant (sign fill) |
| [ADD](#add) | R-type | RV32I | 1 | Add two registers |
| [SUB](#sub) | R-type | RV32I | 1 | Subtract `rs2` from `rs1` |
| [SLL](#sll) | R-type | RV32I | 1 | Shift left by the low 5 bits of `rs2` |
| [SLT](#slt) | R-type | RV32I | 1 | Set `rd` to 1 if `rs1` is less than `rs2`, signed |
| [SLTU](#sltu) | R-type | RV32I | 1 | Set `rd` to 1 if `rs1` is less than `rs2`, unsigned |
| [XOR](#xor) | R-type | RV32I | 1 | Bitwise exclusive OR |
| [SRL](#srl) | R-type | RV32I | 1 | Logical shift right by the low 5 bits of `rs2` |
| [SRA](#sra) | R-type | RV32I | 1 | Arithmetic shift right by the low 5 bits of `rs2` |
| [OR](#or) | R-type | RV32I | 1 | Bitwise OR |
| [AND](#and) | R-type | RV32I | 1 | Bitwise AND |
| [MUL](#mul) | R-type | M | 2 | Low 32 bits of the product |
| [MULH](#mulh) | R-type | M | 2 | High 32 bits of the signed x signed product |
| [MULHSU](#mulhsu) | R-type | M | 2 | High 32 bits of the signed x unsigned product |
| [MULHU](#mulhu) | R-type | M | 2 | High 32 bits of the unsigned x unsigned product |
| [DIV](#div) | R-type | M | 2 | Signed division, rounded toward zero |
| [DIVU](#divu) | R-type | M | 2 | Unsigned division |
| [REM](#rem) | R-type | M | 2 | Signed remainder (sign of the dividend) |
| [REMU](#remu) | R-type | M | 2 | Unsigned remainder |
| [CSRRW](#csrrw) | I-type (CSR) | Zicsr | 1 | Swap: write `rs1` to the CSR and return the old value |
| [CSRRS](#csrrs) | I-type (CSR) | Zicsr | 1 | Set the bits given by `rs1` |
| [CSRRC](#csrrc) | I-type (CSR) | Zicsr | 1 | Clear the bits given by `rs1` |
| [CSRRWI](#csrrwi) | I-type (CSR immediate) | Zicsr | 1 | Write a 5-bit constant |
| [CSRRSI](#csrrsi) | I-type (CSR immediate) | Zicsr | 1 | Set bits with a 5-bit constant (`csrsi mstatus, 8` enables interrupts) |
| [CSRRCI](#csrrci) | I-type (CSR immediate) | Zicsr | 1 | Clear bits with a 5-bit constant (`csrci mstatus, 8` disables interrupts) |
| [ECALL](#ecall) | I-type (system) | RV32I | trap | Request a service from the machine-mode handler (environment call) |
| [EBREAK](#ebreak) | I-type (system) | RV32I | trap | Breakpoint trap for software debuggers |
| [MRET](#mret) | I-type (system) | Privileged | 3 | Return from a machine-mode trap or interrupt handler |
| [WFI](#wfi) | I-type (system) | Privileged | 1 | Hint that the hart may wait for an interrupt |
| [FENCE](#fence) | I-type (fence) | RV32I | 1 | Order memory and I/O accesses |
| [FENCE.I](#fencei) | I-type | Zifencei | 1 | Synchronize the instruction stream with prior stores (Zifencei) |
| [AUR.ABS](#aurabs) | R-type | Xauriga | 1 | Absolute value of a signed integer |
| [AUR.MIN](#aurmin) | R-type | Xauriga | 1 | Signed minimum (clamping) |
| [AUR.MAX](#aurmax) | R-type | Xauriga | 1 | Signed maximum |
| [AUR.MINU](#aurminu) | R-type | Xauriga | 1 | Unsigned minimum |
| [AUR.MAXU](#aurmaxu) | R-type | Xauriga | 1 | Unsigned maximum |
| [AUR.CLZ](#aurclz) | R-type | Xauriga | 1 | Count leading zero bits (normalization, log2) |
| [AUR.CNT](#aurcnt) | R-type | Xauriga | 1 | Population count: number of set bits (parity, bitmap occupancy) |
| [AUR.REV8](#aurrev8) | R-type | Xauriga | 1 | Reverse the byte order (big/little-endian conversion) |

### 5.1 Upper immediates and jumps

Constants, position-independent addressing and unconditional control transfer. A jump redirects fetch from the memory-stage register, so the three instructions fetched behind it are squashed and a jump costs four cycles. With branch prediction (`BTB_ENTRIES` > 0) a correctly predicted jump costs one cycle. Jump targets must be four-byte aligned; a misaligned target is not detected.

#### LUI

`lui rd, imm` &nbsp;|&nbsp; U-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|
| *imm[31:12]* | *rd* | `0110111` |

| | |
|---|---|
| **Use** | Load a 20-bit constant into the upper bits of `rd` and clear the low 12 bits. With `ADDI` it builds any 32-bit constant (`li`). |
| **Operation** | `x[rd] = imm << 12` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction. |

#### AUIPC

`auipc rd, imm` &nbsp;|&nbsp; U-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|
| *imm[31:12]* | *rd* | `0010111` |

| | |
|---|---|
| **Use** | Add a 20-bit upper immediate to the address of this instruction. With `ADDI` or `JALR` it gives position-independent addressing (`la`, `call`). |
| **Operation** | `x[rd] = pc + (imm << 12)` |
| **Cycles** | 1 |
| **Notes** | `pc` is the address of the AUIPC itself. |

#### JAL

`jal rd, offset` &nbsp;|&nbsp; J-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 4 cycles

| 31 | 30:21 | 20 | 19:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| *imm[20]* | *imm[10:1]* | *imm[11]* | *imm[19:12]* | *rd* | `1101111` |

| | |
|---|---|
| **Use** | Jump to `pc + offset` (range +/-1 MiB) and save the return address. `rd = x1` is a call, `rd = x0` a plain jump (`j`). |
| **Operation** | `x[rd] = pc + 4; pc = pc + sext(offset)` |
| **Cycles** | 4 |
| **Notes** | Link value is written even if the jump is held by a stall. 1 cycle when predicted. |

#### JALR

`jalr rd, offset(rs1)` &nbsp;|&nbsp; I-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 4 cycles

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *imm[11:0]* | *rs1* | `000` | *rd* | `1100111` |

| | |
|---|---|
| **Use** | Indirect jump or call through a register; `jalr x0, 0(x1)` is `ret`. |
| **Operation** | `t = (x[rs1] + sext(imm)) & ~1; x[rd] = pc + 4; pc = t` |
| **Cycles** | 4 |
| **Notes** | Bit 0 of the target is cleared. funct3 other than `000` is illegal. 1 cycle when the target is predicted. |

### 5.2 Conditional branches

Compare two registers in the execute stage and branch by a signed offset (range +/-4 KiB). All have the B-type format and opcode `1100011`. funct3 `010` and `011` are reserved and trap as illegal instructions.

#### BEQ

`beq rs1, rs2, offset` &nbsp;|&nbsp; B-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 4 / 1 cycles

| 31 | 30:25 | 24:20 | 19:15 | 14:12 | 11:8 | 7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| *imm[12]* | *imm[10:5]* | *rs2* | *rs1* | `000` | *imm[4:1]* | *imm[11]* | `1100011` |

| | |
|---|---|
| **Use** | Branch if the two registers are equal. |
| **Operation** | `if (x[rs1] == x[rs2]) pc += sext(offset)` |
| **Cycles** | 4 / 1 |
| **Notes** | Correctly predicted: 1 cycle. Otherwise 4 cycles. Without a predictor (`BTB_ENTRIES` = 0): taken 4 cycles, not taken 1 cycle. |

#### BNE

`bne rs1, rs2, offset` &nbsp;|&nbsp; B-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 4 / 1 cycles

| 31 | 30:25 | 24:20 | 19:15 | 14:12 | 11:8 | 7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| *imm[12]* | *imm[10:5]* | *rs2* | *rs1* | `001` | *imm[4:1]* | *imm[11]* | `1100011` |

| | |
|---|---|
| **Use** | Branch if the two registers differ (loop back-edges). |
| **Operation** | `if (x[rs1] != x[rs2]) pc += sext(offset)` |
| **Cycles** | 4 / 1 |
| **Notes** | Correctly predicted: 1 cycle. Otherwise 4 cycles. Without a predictor (`BTB_ENTRIES` = 0): taken 4 cycles, not taken 1 cycle. |

#### BLT

`blt rs1, rs2, offset` &nbsp;|&nbsp; B-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 4 / 1 cycles

| 31 | 30:25 | 24:20 | 19:15 | 14:12 | 11:8 | 7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| *imm[12]* | *imm[10:5]* | *rs2* | *rs1* | `100` | *imm[4:1]* | *imm[11]* | `1100011` |

| | |
|---|---|
| **Use** | Branch if `rs1` is less than `rs2`, signed. |
| **Operation** | `if (x[rs1] <s x[rs2]) pc += sext(offset)` |
| **Cycles** | 4 / 1 |
| **Notes** | Correctly predicted: 1 cycle. Otherwise 4 cycles. Without a predictor (`BTB_ENTRIES` = 0): taken 4 cycles, not taken 1 cycle. |

#### BGE

`bge rs1, rs2, offset` &nbsp;|&nbsp; B-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 4 / 1 cycles

| 31 | 30:25 | 24:20 | 19:15 | 14:12 | 11:8 | 7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| *imm[12]* | *imm[10:5]* | *rs2* | *rs1* | `101` | *imm[4:1]* | *imm[11]* | `1100011` |

| | |
|---|---|
| **Use** | Branch if `rs1` is greater than or equal to `rs2`, signed. |
| **Operation** | `if (x[rs1] >=s x[rs2]) pc += sext(offset)` |
| **Cycles** | 4 / 1 |
| **Notes** | Correctly predicted: 1 cycle. Otherwise 4 cycles. Without a predictor (`BTB_ENTRIES` = 0): taken 4 cycles, not taken 1 cycle. |

#### BLTU

`bltu rs1, rs2, offset` &nbsp;|&nbsp; B-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 4 / 1 cycles

| 31 | 30:25 | 24:20 | 19:15 | 14:12 | 11:8 | 7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| *imm[12]* | *imm[10:5]* | *rs2* | *rs1* | `110` | *imm[4:1]* | *imm[11]* | `1100011` |

| | |
|---|---|
| **Use** | Branch if `rs1` is less than `rs2`, unsigned (bounds checks). |
| **Operation** | `if (x[rs1] <u x[rs2]) pc += sext(offset)` |
| **Cycles** | 4 / 1 |
| **Notes** | Correctly predicted: 1 cycle. Otherwise 4 cycles. Without a predictor (`BTB_ENTRIES` = 0): taken 4 cycles, not taken 1 cycle. |

#### BGEU

`bgeu rs1, rs2, offset` &nbsp;|&nbsp; B-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 4 / 1 cycles

| 31 | 30:25 | 24:20 | 19:15 | 14:12 | 11:8 | 7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| *imm[12]* | *imm[10:5]* | *rs2* | *rs1* | `111` | *imm[4:1]* | *imm[11]* | `1100011` |

| | |
|---|---|
| **Use** | Branch if `rs1` is greater than or equal to `rs2`, unsigned. |
| **Operation** | `if (x[rs1] >=u x[rs2]) pc += sext(offset)` |
| **Cycles** | 4 / 1 |
| **Notes** | Correctly predicted: 1 cycle. Otherwise 4 cycles. Without a predictor (`BTB_ENTRIES` = 0): taken 4 cycles, not taken 1 cycle. |

### 5.3 Loads and stores

Little-endian accesses to `x[rs1] + sext(imm)`. Loads are I-type with opcode `0000011`, stores S-type with opcode `0100011`. The core requests the whole aligned word on the bus and selects the bytes itself; see the specification for the lane mapping. funct3 `011`, `110`, `111` (loads) and above `010` (stores) are reserved.

#### LB

`lb rd, offset(rs1)` &nbsp;|&nbsp; I-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 + w cycles

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *imm[11:0]* | *rs1* | `000` | *rd* | `0000011` |

| | |
|---|---|
| **Use** | Load a byte and sign-extend it. |
| **Operation** | `x[rd] = sext(mem8[x[rs1] + sext(imm)])` |
| **Cycles** | 1 + w |
| **Notes** | 1 cycle plus bus wait states. The next instruction waits one extra cycle if it reads `rd`. A load into `x0` never stalls. Misaligned addresses are not detected. |

#### LH

`lh rd, offset(rs1)` &nbsp;|&nbsp; I-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 + w cycles

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *imm[11:0]* | *rs1* | `001` | *rd* | `0000011` |

| | |
|---|---|
| **Use** | Load a halfword and sign-extend it. |
| **Operation** | `x[rd] = sext(mem16[x[rs1] + sext(imm)])` |
| **Cycles** | 1 + w |
| **Notes** | 1 cycle plus bus wait states. The next instruction waits one extra cycle if it reads `rd`. A load into `x0` never stalls. Misaligned addresses are not detected. |

#### LW

`lw rd, offset(rs1)` &nbsp;|&nbsp; I-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 + w cycles

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *imm[11:0]* | *rs1* | `010` | *rd* | `0000011` |

| | |
|---|---|
| **Use** | Load a 32-bit word. |
| **Operation** | `x[rd] = mem32[x[rs1] + sext(imm)]` |
| **Cycles** | 1 + w |
| **Notes** | 1 cycle plus bus wait states. The next instruction waits one extra cycle if it reads `rd`. A load into `x0` never stalls. Misaligned addresses are not detected. |

#### LBU

`lbu rd, offset(rs1)` &nbsp;|&nbsp; I-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 + w cycles

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *imm[11:0]* | *rs1* | `100` | *rd* | `0000011` |

| | |
|---|---|
| **Use** | Load a byte and zero-extend it. |
| **Operation** | `x[rd] = zext(mem8[x[rs1] + sext(imm)])` |
| **Cycles** | 1 + w |
| **Notes** | 1 cycle plus bus wait states. The next instruction waits one extra cycle if it reads `rd`. A load into `x0` never stalls. Misaligned addresses are not detected. |

#### LHU

`lhu rd, offset(rs1)` &nbsp;|&nbsp; I-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 + w cycles

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *imm[11:0]* | *rs1* | `101` | *rd* | `0000011` |

| | |
|---|---|
| **Use** | Load a halfword and zero-extend it. |
| **Operation** | `x[rd] = zext(mem16[x[rs1] + sext(imm)])` |
| **Cycles** | 1 + w |
| **Notes** | 1 cycle plus bus wait states. The next instruction waits one extra cycle if it reads `rd`. A load into `x0` never stalls. Misaligned addresses are not detected. |

#### SB

`sb rs2, offset(rs1)` &nbsp;|&nbsp; S-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 + w cycles

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| *imm[11:5]* | *rs2* | *rs1* | `000` | *imm[4:0]* | `0100011` |

| | |
|---|---|
| **Use** | Store the low byte of `rs2`. |
| **Operation** | `mem8[x[rs1] + sext(imm)] = x[rs2][7:0]` |
| **Cycles** | 1 + w |
| **Notes** | Wait states stall the whole pipeline. Misaligned addresses are not detected. |

#### SH

`sh rs2, offset(rs1)` &nbsp;|&nbsp; S-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 + w cycles

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| *imm[11:5]* | *rs2* | *rs1* | `001` | *imm[4:0]* | `0100011` |

| | |
|---|---|
| **Use** | Store the low halfword of `rs2`. |
| **Operation** | `mem16[x[rs1] + sext(imm)] = x[rs2][15:0]` |
| **Cycles** | 1 + w |
| **Notes** | Wait states stall the whole pipeline. Misaligned addresses are not detected. |

#### SW

`sw rs2, offset(rs1)` &nbsp;|&nbsp; S-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 + w cycles

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| *imm[11:5]* | *rs2* | *rs1* | `010` | *imm[4:0]* | `0100011` |

| | |
|---|---|
| **Use** | Store the 32-bit register `rs2`. |
| **Operation** | `mem32[x[rs1] + sext(imm)] = x[rs2]` |
| **Cycles** | 1 + w |
| **Notes** | Wait states stall the whole pipeline. Misaligned addresses are not detected. |

### 5.4 Integer register-immediate

Operate on `rs1` and a sign-extended 12-bit immediate. Opcode `0010011`. Shift amounts are 5 bits; shift encodings with other upper bits set are reserved.

#### ADDI

`addi rd, rs1, imm` &nbsp;|&nbsp; I-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *imm[11:0]* | *rs1* | `000` | *rd* | `0010011` |

| | |
|---|---|
| **Use** | Add a constant. `addi rd, rs1, 0` is `mv`, `addi x0, x0, 0` is `nop`, and with `LUI` it builds constants (`li`). |
| **Operation** | `x[rd] = x[rs1] + sext(imm)` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### SLTI

`slti rd, rs1, imm` &nbsp;|&nbsp; I-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *imm[11:0]* | *rs1* | `010` | *rd* | `0010011` |

| | |
|---|---|
| **Use** | Set `rd` to 1 if `rs1` is less than the immediate, signed. |
| **Operation** | `x[rd] = (x[rs1] <s sext(imm)) ? 1 : 0` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### SLTIU

`sltiu rd, rs1, imm` &nbsp;|&nbsp; I-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *imm[11:0]* | *rs1* | `011` | *rd* | `0010011` |

| | |
|---|---|
| **Use** | Set `rd` to 1 if `rs1` is less than the sign-extended immediate, unsigned. `sltiu rd, rs1, 1` is `seqz`. |
| **Operation** | `x[rd] = (x[rs1] <u sext(imm)) ? 1 : 0` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### XORI

`xori rd, rs1, imm` &nbsp;|&nbsp; I-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *imm[11:0]* | *rs1* | `100` | *rd* | `0010011` |

| | |
|---|---|
| **Use** | Bitwise XOR with a constant. `xori rd, rs1, -1` is `not`. |
| **Operation** | `x[rd] = x[rs1] ^ sext(imm)` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### ORI

`ori rd, rs1, imm` &nbsp;|&nbsp; I-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *imm[11:0]* | *rs1* | `110` | *rd* | `0010011` |

| | |
|---|---|
| **Use** | Bitwise OR with a constant (set bits). |
| **Operation** | `x[rd] = x[rs1] \| sext(imm)` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### ANDI

`andi rd, rs1, imm` &nbsp;|&nbsp; I-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *imm[11:0]* | *rs1* | `111` | *rd* | `0010011` |

| | |
|---|---|
| **Use** | Bitwise AND with a constant (mask bits). |
| **Operation** | `x[rd] = x[rs1] & sext(imm)` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### SLLI

`slli rd, rs1, shamt` &nbsp;|&nbsp; I-type (shift) &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *shamt* | *rs1* | `001` | *rd* | `0010011` |

| | |
|---|---|
| **Use** | Shift left by a constant (multiply by a power of two). |
| **Operation** | `x[rd] = x[rs1] << shamt` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### SRLI

`srli rd, rs1, shamt` &nbsp;|&nbsp; I-type (shift) &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *shamt* | *rs1* | `101` | *rd* | `0010011` |

| | |
|---|---|
| **Use** | Logical shift right by a constant (zero fill). |
| **Operation** | `x[rd] = x[rs1] >>u shamt` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### SRAI

`srai rd, rs1, shamt` &nbsp;|&nbsp; I-type (shift) &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0100000` | *shamt* | *rs1* | `101` | *rd* | `0010011` |

| | |
|---|---|
| **Use** | Arithmetic shift right by a constant (sign fill). |
| **Operation** | `x[rd] = x[rs1] >>s shamt` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

### 5.5 Integer register-register

Operate on `rs1` and `rs2`. Opcode `0110011`. funct7 values other than `0000000`, `0100000` (SUB, SRA only) and `0000001` (M extension) are reserved.

#### ADD

`add rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *rs2* | *rs1* | `000` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Add two registers. |
| **Operation** | `x[rd] = x[rs1] + x[rs2]` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### SUB

`sub rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0100000` | *rs2* | *rs1* | `000` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Subtract `rs2` from `rs1`. `sub rd, x0, rs2` is `neg`. |
| **Operation** | `x[rd] = x[rs1] - x[rs2]` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### SLL

`sll rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *rs2* | *rs1* | `001` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Shift left by the low 5 bits of `rs2`. |
| **Operation** | `x[rd] = x[rs1] << x[rs2][4:0]` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### SLT

`slt rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *rs2* | *rs1* | `010` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Set `rd` to 1 if `rs1` is less than `rs2`, signed. |
| **Operation** | `x[rd] = (x[rs1] <s x[rs2]) ? 1 : 0` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### SLTU

`sltu rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *rs2* | *rs1* | `011` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Set `rd` to 1 if `rs1` is less than `rs2`, unsigned. `sltu rd, x0, rs2` is `snez`. |
| **Operation** | `x[rd] = (x[rs1] <u x[rs2]) ? 1 : 0` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### XOR

`xor rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *rs2* | *rs1* | `100` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Bitwise exclusive OR. |
| **Operation** | `x[rd] = x[rs1] ^ x[rs2]` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### SRL

`srl rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *rs2* | *rs1* | `101` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Logical shift right by the low 5 bits of `rs2`. |
| **Operation** | `x[rd] = x[rs1] >>u x[rs2][4:0]` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### SRA

`sra rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0100000` | *rs2* | *rs1* | `101` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Arithmetic shift right by the low 5 bits of `rs2`. |
| **Operation** | `x[rd] = x[rs1] >>s x[rs2][4:0]` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### OR

`or rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *rs2* | *rs1* | `110` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Bitwise OR. |
| **Operation** | `x[rd] = x[rs1] \| x[rs2]` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

#### AND

`and rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *rs2* | *rs1* | `111` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Bitwise AND. |
| **Operation** | `x[rd] = x[rs1] & x[rs2]` |
| **Cycles** | 1 |
| **Notes** | Result is forwarded to the next instruction without penalty. |

### 5.6 M extension: multiply and divide

R-type, opcode `0110011`, funct7 `0000001`. Built when `M_LEVEL` >= 1 (0 none, 1 Zmmul: multiplies only, 2 full M). Every instruction freezes the pipeline: for 1 cycle with the single-cycle unit, 33 cycles with the serial unit; with `MULDIV_STYLE = 2`, 2 cycles for a multiply and 33 for a divide.

#### MUL

`mul rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; M &nbsp;|&nbsp; 2 cycles

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000001` | *rs2* | *rs1* | `000` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Low 32 bits of the product. |
| **Operation** | `x[rd] = (x[rs1] * x[rs2])[31:0]` |
| **Cycles** | 2 |
| **Notes** | 2 cycles with the single-cycle unit (one frozen cycle) and 34 cycles with the serial unit (33 frozen cycles, `MULDIV_STYLE = 0`). With `MULDIV_STYLE = 2` a multiply takes 3 cycles (DSP blocks) and a divide 34. The latency does not depend on the data, and the result is forwarded without penalty. MUL, MULH, MULHSU and MULHU need `M_LEVEL` >= 1 (Zmmul); DIV, DIVU, REM and REMU need `M_LEVEL = 2`; otherwise the encoding is an illegal instruction. |

#### MULH

`mulh rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; M &nbsp;|&nbsp; 2 cycles

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000001` | *rs2* | *rs1* | `001` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | High 32 bits of the signed x signed product. |
| **Operation** | `x[rd] = (x[rs1] *s x[rs2])[63:32]` |
| **Cycles** | 2 |
| **Notes** | 2 cycles with the single-cycle unit (one frozen cycle) and 34 cycles with the serial unit (33 frozen cycles, `MULDIV_STYLE = 0`). With `MULDIV_STYLE = 2` a multiply takes 3 cycles (DSP blocks) and a divide 34. The latency does not depend on the data, and the result is forwarded without penalty. MUL, MULH, MULHSU and MULHU need `M_LEVEL` >= 1 (Zmmul); DIV, DIVU, REM and REMU need `M_LEVEL = 2`; otherwise the encoding is an illegal instruction. |

#### MULHSU

`mulhsu rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; M &nbsp;|&nbsp; 2 cycles

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000001` | *rs2* | *rs1* | `010` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | High 32 bits of the signed x unsigned product. |
| **Operation** | `x[rd] = (x[rs1] *su x[rs2])[63:32]` |
| **Cycles** | 2 |
| **Notes** | 2 cycles with the single-cycle unit (one frozen cycle) and 34 cycles with the serial unit (33 frozen cycles, `MULDIV_STYLE = 0`). With `MULDIV_STYLE = 2` a multiply takes 3 cycles (DSP blocks) and a divide 34. The latency does not depend on the data, and the result is forwarded without penalty. MUL, MULH, MULHSU and MULHU need `M_LEVEL` >= 1 (Zmmul); DIV, DIVU, REM and REMU need `M_LEVEL = 2`; otherwise the encoding is an illegal instruction. |

#### MULHU

`mulhu rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; M &nbsp;|&nbsp; 2 cycles

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000001` | *rs2* | *rs1* | `011` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | High 32 bits of the unsigned x unsigned product. |
| **Operation** | `x[rd] = (x[rs1] *u x[rs2])[63:32]` |
| **Cycles** | 2 |
| **Notes** | 2 cycles with the single-cycle unit (one frozen cycle) and 34 cycles with the serial unit (33 frozen cycles, `MULDIV_STYLE = 0`). With `MULDIV_STYLE = 2` a multiply takes 3 cycles (DSP blocks) and a divide 34. The latency does not depend on the data, and the result is forwarded without penalty. MUL, MULH, MULHSU and MULHU need `M_LEVEL` >= 1 (Zmmul); DIV, DIVU, REM and REMU need `M_LEVEL = 2`; otherwise the encoding is an illegal instruction. |

#### DIV

`div rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; M &nbsp;|&nbsp; 2 cycles

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000001` | *rs2* | *rs1* | `100` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Signed division, rounded toward zero. |
| **Operation** | `x[rd] = x[rs1] /s x[rs2]` |
| **Cycles** | 2 |
| **Notes** | 2 cycles with the single-cycle unit (one frozen cycle) and 34 cycles with the serial unit (33 frozen cycles, `MULDIV_STYLE = 0`). With `MULDIV_STYLE = 2` a multiply takes 3 cycles (DSP blocks) and a divide 34. The latency does not depend on the data, and the result is forwarded without penalty. MUL, MULH, MULHSU and MULHU need `M_LEVEL` >= 1 (Zmmul); DIV, DIVU, REM and REMU need `M_LEVEL = 2`; otherwise the encoding is an illegal instruction. Division by zero gives -1; `INT_MIN / -1` gives `INT_MIN`. |

#### DIVU

`divu rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; M &nbsp;|&nbsp; 2 cycles

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000001` | *rs2* | *rs1* | `101` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Unsigned division. |
| **Operation** | `x[rd] = x[rs1] /u x[rs2]` |
| **Cycles** | 2 |
| **Notes** | 2 cycles with the single-cycle unit (one frozen cycle) and 34 cycles with the serial unit (33 frozen cycles, `MULDIV_STYLE = 0`). With `MULDIV_STYLE = 2` a multiply takes 3 cycles (DSP blocks) and a divide 34. The latency does not depend on the data, and the result is forwarded without penalty. MUL, MULH, MULHSU and MULHU need `M_LEVEL` >= 1 (Zmmul); DIV, DIVU, REM and REMU need `M_LEVEL = 2`; otherwise the encoding is an illegal instruction. Division by zero gives all ones. |

#### REM

`rem rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; M &nbsp;|&nbsp; 2 cycles

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000001` | *rs2* | *rs1* | `110` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Signed remainder (sign of the dividend). |
| **Operation** | `x[rd] = x[rs1] %s x[rs2]` |
| **Cycles** | 2 |
| **Notes** | 2 cycles with the single-cycle unit (one frozen cycle) and 34 cycles with the serial unit (33 frozen cycles, `MULDIV_STYLE = 0`). With `MULDIV_STYLE = 2` a multiply takes 3 cycles (DSP blocks) and a divide 34. The latency does not depend on the data, and the result is forwarded without penalty. MUL, MULH, MULHSU and MULHU need `M_LEVEL` >= 1 (Zmmul); DIV, DIVU, REM and REMU need `M_LEVEL = 2`; otherwise the encoding is an illegal instruction. Remainder by zero gives `rs1`; `INT_MIN % -1` gives 0. |

#### REMU

`remu rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; M &nbsp;|&nbsp; 2 cycles

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000001` | *rs2* | *rs1* | `111` | *rd* | `0110011` |

| | |
|---|---|
| **Use** | Unsigned remainder. |
| **Operation** | `x[rd] = x[rs1] %u x[rs2]` |
| **Cycles** | 2 |
| **Notes** | 2 cycles with the single-cycle unit (one frozen cycle) and 34 cycles with the serial unit (33 frozen cycles, `MULDIV_STYLE = 0`). With `MULDIV_STYLE = 2` a multiply takes 3 cycles (DSP blocks) and a divide 34. The latency does not depend on the data, and the result is forwarded without penalty. MUL, MULH, MULHSU and MULHU need `M_LEVEL` >= 1 (Zmmul); DIV, DIVU, REM and REMU need `M_LEVEL = 2`; otherwise the encoding is an illegal instruction. Remainder by zero gives `rs1`. |

### 5.7 Zicsr: CSR access

Atomic read-modify-write of one CSR. Opcode `1110011`; the CSR address is `inst[31:20]`. The register forms take the operand from `rs1`, the immediate forms from the 5-bit `uimm` in the `rs1` position. The old CSR value always goes to `rd`. `CSRRS`, `CSRRC`, `CSRRSI` and `CSRRCI` do not write when `rs1` / `uimm` is 0, so they can read read-only CSRs. See `csr_reference.md`.

#### CSRRW

`csrrw rd, csr, rs1` &nbsp;|&nbsp; I-type (CSR) &nbsp;|&nbsp; Zicsr &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *csr* | *rs1* | `001` | *rd* | `1110011` |

| | |
|---|---|
| **Use** | Swap: write `rs1` to the CSR and return the old value. `csrw csr, rs1` is `csrrw x0, csr, rs1`. |
| **Operation** | `t = CSR[csr]; CSR[csr] = x[rs1]; x[rd] = t` |
| **Cycles** | 1 |
| **Notes** | 1 cycle, result forwarded. The CSR is read in the execute cycle and written at its end. Unknown CSR or a write to a read-only CSR: illegal-instruction exception, `rd` unchanged. |

#### CSRRS

`csrrs rd, csr, rs1` &nbsp;|&nbsp; I-type (CSR) &nbsp;|&nbsp; Zicsr &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *csr* | *rs1* | `010` | *rd* | `1110011` |

| | |
|---|---|
| **Use** | Set the bits given by `rs1`. `csrr rd, csr` is `csrrs rd, csr, x0` (read only). |
| **Operation** | `t = CSR[csr]; CSR[csr] = t \| x[rs1]; x[rd] = t` |
| **Cycles** | 1 |
| **Notes** | 1 cycle, result forwarded. The CSR is read in the execute cycle and written at its end. Unknown CSR or a write to a read-only CSR: illegal-instruction exception, `rd` unchanged. |

#### CSRRC

`csrrc rd, csr, rs1` &nbsp;|&nbsp; I-type (CSR) &nbsp;|&nbsp; Zicsr &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *csr* | *rs1* | `011` | *rd* | `1110011` |

| | |
|---|---|
| **Use** | Clear the bits given by `rs1`. |
| **Operation** | `t = CSR[csr]; CSR[csr] = t & ~x[rs1]; x[rd] = t` |
| **Cycles** | 1 |
| **Notes** | 1 cycle, result forwarded. The CSR is read in the execute cycle and written at its end. Unknown CSR or a write to a read-only CSR: illegal-instruction exception, `rd` unchanged. |

#### CSRRWI

`csrrwi rd, csr, uimm` &nbsp;|&nbsp; I-type (CSR immediate) &nbsp;|&nbsp; Zicsr &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *csr* | *uimm* | `101` | *rd* | `1110011` |

| | |
|---|---|
| **Use** | Write a 5-bit constant. `csrwi csr, uimm` is `csrrwi x0, csr, uimm`. |
| **Operation** | `t = CSR[csr]; CSR[csr] = zext(uimm); x[rd] = t` |
| **Cycles** | 1 |
| **Notes** | 1 cycle, result forwarded. The CSR is read in the execute cycle and written at its end. Unknown CSR or a write to a read-only CSR: illegal-instruction exception, `rd` unchanged. |

#### CSRRSI

`csrrsi rd, csr, uimm` &nbsp;|&nbsp; I-type (CSR immediate) &nbsp;|&nbsp; Zicsr &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *csr* | *uimm* | `110` | *rd* | `1110011` |

| | |
|---|---|
| **Use** | Set bits with a 5-bit constant (`csrsi mstatus, 8` enables interrupts). |
| **Operation** | `t = CSR[csr]; CSR[csr] = t \| zext(uimm); x[rd] = t` |
| **Cycles** | 1 |
| **Notes** | 1 cycle, result forwarded. The CSR is read in the execute cycle and written at its end. Unknown CSR or a write to a read-only CSR: illegal-instruction exception, `rd` unchanged. |

#### CSRRCI

`csrrci rd, csr, uimm` &nbsp;|&nbsp; I-type (CSR immediate) &nbsp;|&nbsp; Zicsr &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| *csr* | *uimm* | `111` | *rd* | `1110011` |

| | |
|---|---|
| **Use** | Clear bits with a 5-bit constant (`csrci mstatus, 8` disables interrupts). |
| **Operation** | `t = CSR[csr]; CSR[csr] = t & ~zext(uimm); x[rd] = t` |
| **Cycles** | 1 |
| **Notes** | 1 cycle, result forwarded. The CSR is read in the execute cycle and written at its end. Unknown CSR or a write to a read-only CSR: illegal-instruction exception, `rd` unchanged. |

### 5.8 System and fence

Environment calls, trap return, wait-for-interrupt and the fence instructions. ECALL, EBREAK, MRET and WFI require `rs1 = rd = 0`; any other bit pattern is an illegal instruction. `SRET` (`0x10200073`) is illegal: the core has no supervisor mode.

#### ECALL

`ecall` &nbsp;|&nbsp; I-type (system) &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; trap cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| `000000000000` | `00000` | `000` | `00000` | `1110011` |

| | |
|---|---|
| **Use** | Request a service from the machine-mode handler (environment call). |
| **Operation** | `trap: mcause = 11; mepc = pc; mtval = 0` |
| **Cycles** | trap |
| **Notes** | Does not retire. The handler normally adds 4 to `mepc`. Entry: the first handler instruction executes 3 cycles after the ECALL. |

#### EBREAK

`ebreak` &nbsp;|&nbsp; I-type (system) &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; trap cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| `000000000001` | `00000` | `000` | `00000` | `1110011` |

| | |
|---|---|
| **Use** | Breakpoint trap for software debuggers. |
| **Operation** | `trap: mcause = 3; mepc = pc; mtval = 0` |
| **Cycles** | trap |
| **Notes** | Does not retire. There is no EBREAK-to-debug mode: it always traps. |

#### MRET

`mret` &nbsp;|&nbsp; I-type (system) &nbsp;|&nbsp; Privileged &nbsp;|&nbsp; 3 cycles

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| `001100000010` | `00000` | `000` | `00000` | `1110011` |

| | |
|---|---|
| **Use** | Return from a machine-mode trap or interrupt handler. |
| **Operation** | `pc = mepc; MIE = MPIE; MPIE = 1` |
| **Cycles** | 3 |
| **Notes** | The instruction at `mepc` executes 3 cycles after the MRET. `mepc` bits [1:0] are 0. |

#### WFI

`wfi` &nbsp;|&nbsp; I-type (system) &nbsp;|&nbsp; Privileged &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| `000100000101` | `00000` | `000` | `00000` | `1110011` |

| | |
|---|---|
| **Use** | Wait for an interrupt. |
| **Operation** | sleep until `(mip & mie) != 0` or a debug halt request; `pc += 4` |
| **Cycles** | 1 plus the time asleep |
| **Notes** | Wakes whatever the value of `mstatus.MIE`; with it set, the interrupt is then taken with `mepc` pointing after the WFI. With `mie = 0` (or without interrupt support) nothing could wake the hart, so WFI is a no-op. Software must still poll its condition in a loop. |

#### FENCE

`fence pred, succ` &nbsp;|&nbsp; I-type (fence) &nbsp;|&nbsp; RV32I &nbsp;|&nbsp; 1 cycle

| 31:28 | 27:24 | 23:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000` | *pred* | *succ* | `00000` | `000` | `00000` | `0001111` |

| | |
|---|---|
| **Use** | Order memory and I/O accesses. `pred` and `succ` select I, O, R, W classes. |
| **Operation** | `no operation` |
| **Cycles** | 1 |
| **Notes** | There is one outstanding access and accesses are performed in program order, so there is nothing to order. |

#### FENCE.I

`fence.i` &nbsp;|&nbsp; I-type &nbsp;|&nbsp; Zifencei &nbsp;|&nbsp; 1 cycle

| 31:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|
| `000000000000` | `00000` | `001` | `00000` | `0001111` |

| | |
|---|---|
| **Use** | Synchronize the instruction stream with prior stores (Zifencei). |
| **Operation** | `no operation` |
| **Cycles** | 1 |
| **Notes** | There is no instruction cache and instructions already fetched are not discarded; keep modified code at least four instructions after the store. Not verified. |

### 5.9 Xauriga: custom-0 instructions

Auriga-specific single-cycle operations in the custom-0 opcode space (`0001011`, `0x0B`), R-type with `funct7 = 0000000`. Advertised by `misa` bit 23 (`X`). They are not part of any ratified extension and must not be assumed by portable software. The GNU assembler has no mnemonics for them; use `.insn r 0x0b, funct3, 0, rd, rs1, rs2`.

#### AUR.ABS

`aur.abs rd, rs1` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; Xauriga &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | `00000` | *rs1* | `000` | *rd* | `0001011` |

| | |
|---|---|
| **Use** | Absolute value of a signed integer. |
| **Operation** | `x[rd] = (x[rs1] <s 0) ? -x[rs1] : x[rs1]` |
| **Cycles** | 1 |
| **Notes** | 1 cycle through the ALU, result forwarded. Enabled by `XAURIGA_EN`; otherwise an illegal instruction. `funct7` must be 0. `rs2` must be 0. `0x80000000` stays `0x80000000`. |

#### AUR.MIN

`aur.min rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; Xauriga &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *rs2* | *rs1* | `001` | *rd* | `0001011` |

| | |
|---|---|
| **Use** | Signed minimum (clamping). |
| **Operation** | `x[rd] = min_s(x[rs1], x[rs2])` |
| **Cycles** | 1 |
| **Notes** | 1 cycle through the ALU, result forwarded. Enabled by `XAURIGA_EN`; otherwise an illegal instruction. `funct7` must be 0. |

#### AUR.MAX

`aur.max rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; Xauriga &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *rs2* | *rs1* | `010` | *rd* | `0001011` |

| | |
|---|---|
| **Use** | Signed maximum. |
| **Operation** | `x[rd] = max_s(x[rs1], x[rs2])` |
| **Cycles** | 1 |
| **Notes** | 1 cycle through the ALU, result forwarded. Enabled by `XAURIGA_EN`; otherwise an illegal instruction. `funct7` must be 0. |

#### AUR.MINU

`aur.minu rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; Xauriga &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *rs2* | *rs1* | `011` | *rd* | `0001011` |

| | |
|---|---|
| **Use** | Unsigned minimum. |
| **Operation** | `x[rd] = min_u(x[rs1], x[rs2])` |
| **Cycles** | 1 |
| **Notes** | 1 cycle through the ALU, result forwarded. Enabled by `XAURIGA_EN`; otherwise an illegal instruction. `funct7` must be 0. |

#### AUR.MAXU

`aur.maxu rd, rs1, rs2` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; Xauriga &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | *rs2* | *rs1* | `100` | *rd* | `0001011` |

| | |
|---|---|
| **Use** | Unsigned maximum. |
| **Operation** | `x[rd] = max_u(x[rs1], x[rs2])` |
| **Cycles** | 1 |
| **Notes** | 1 cycle through the ALU, result forwarded. Enabled by `XAURIGA_EN`; otherwise an illegal instruction. `funct7` must be 0. |

#### AUR.CLZ

`aur.clz rd, rs1` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; Xauriga &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | `00000` | *rs1* | `101` | *rd* | `0001011` |

| | |
|---|---|
| **Use** | Count leading zero bits (normalization, log2). |
| **Operation** | `x[rd] = number of leading zeros of x[rs1]  (32 if zero)` |
| **Cycles** | 1 |
| **Notes** | 1 cycle through the ALU, result forwarded. Enabled by `XAURIGA_EN`; otherwise an illegal instruction. `funct7` must be 0. `rs2` must be 0. |

#### AUR.CNT

`aur.cnt rd, rs1` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; Xauriga &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | `00000` | *rs1* | `110` | *rd* | `0001011` |

| | |
|---|---|
| **Use** | Population count: number of set bits (parity, bitmap occupancy). |
| **Operation** | `x[rd] = number of ones in x[rs1]` |
| **Cycles** | 1 |
| **Notes** | 1 cycle through the ALU, result forwarded. Enabled by `XAURIGA_EN`; otherwise an illegal instruction. `funct7` must be 0. `rs2` must be 0. |

#### AUR.REV8

`aur.rev8 rd, rs1` &nbsp;|&nbsp; R-type &nbsp;|&nbsp; Xauriga &nbsp;|&nbsp; 1 cycle

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|:-:|:-:|:-:|:-:|:-:|:-:|
| `0000000` | `00000` | *rs1* | `111` | *rd* | `0001011` |

| | |
|---|---|
| **Use** | Reverse the byte order (big/little-endian conversion). |
| **Operation** | `x[rd] = {x[rs1][7:0], x[rs1][15:8], x[rs1][23:16], x[rs1][31:24]}` |
| **Cycles** | 1 |
| **Notes** | 1 cycle through the ALU, result forwarded. Enabled by `XAURIGA_EN`; otherwise an illegal instruction. `funct7` must be 0. `rs2` must be 0. |
<!-- END GENERATED: instructions -->

## 6. Latency summary

| Instruction class | Cycles | Notes |
|---|---|---|
| Integer ALU, LUI, AUIPC, Xauriga, CSR, FENCE, WFI | 1 | forwarded to the next instruction |
| Load | 1 + `w` | next instruction waits one extra cycle if it reads the result |
| Store | 1 + `w` | |
| Branch, not taken | 1 | |
| Branch taken, JAL, JALR | 4 | three squashed instructions |
| MUL, MULH, MULHSU, MULHU, DIV, DIVU, REM, REMU | 2 (single-cycle unit) or 34 (serial unit, medium profile) | one or 33 frozen cycles; no use penalty |
| MRET | 3 | the next instruction executes two bubbles later |
| ECALL, EBREAK, illegal instruction | trap | first handler instruction executes three cycles after the trapping instruction's execute slot; the trapping instruction does not retire |
| Interrupt entry | trap | same three-cycle distance from the preempted instruction |

`w` is the number of cycles the data bus holds the request before granting it. A data
wait freezes the whole pipeline. An instruction-side wait of `v` cycles delays the
following instruction by `v` cycles because only one fetch is outstanding.

**Worked examples** (zero wait states, from `timing.S`):

| Sequence | Cycles |
|---|---|
| `add; add (dependent); add (dependent); add (dependent)` | 4 |
| `lw x10; add x12, x10, x8` | 3 |
| `lw x10; add; add x13, x10, x8` | 3 |
| `bne` taken; `add`; `add` skipped; target `add` | 5 |
| `mul; add (dependent)` | 3 |
| `li x10, 4; loop: addi x10, x10, -1; bnez x10, loop` | 18 |

## 7. Illegal encodings, collected

The decoder flags these as illegal; the execute stage turns the flag into an exception
(`mcause = 2`, `mtval` = the instruction word) unless the instruction is on a squashed
path. The instruction has no effect: it does not write `rd`, memory or a CSR.

| Class | Illegal when |
|---|---|
| Opcode | not one of the opcodes in Section 3, or bits `[1:0] != 11` (compressed encodings), or custom-0 with `XAURIGA_EN = 0` |
| OP / OP-IMM | reserved funct7 combinations, shift-immediate with non-zero upper bits, multiplies with `M_LEVEL = 0`, divides and remainders with `M_LEVEL < 2` |
| Registers | RV32E (`RV32E_EN`): any source or destination register `x16`..`x31` |
| LOAD | funct3 `011`, `110`, `111` |
| STORE | funct3 above `010` |
| BRANCH | funct3 `010`, `011` |
| JALR | funct3 not `000` |
| SYSTEM | funct3 `100`; funct3 `000` other than ECALL, EBREAK, MRET, WFI (or with `rd`/`rs1` set); without Zicsr: every CSR instruction, MRET and WFI |
| CSR | unknown address, write to a read-only CSR |
| MISC-MEM | funct3 above `001`; without Zicsr also FENCE.I (funct3 `001`) |
| Xauriga | `funct7 != 0`; unary operation with `rs2 != 0` |

The directed test [`illegal_inst.S`](../verify/compliance/isa/directed/illegal_inst.S)
executes at least one instruction of each class and checks `mcause`, `mepc`, `mtval`,
that the destination register and memory are untouched, and that look-alike legal
encodings (WFI, FENCE, FENCE.I, read-only CSR reads) do not trap.

## 8. Adding a custom instruction

The remaining custom opcodes (`custom-1` `0101011`, `custom-2` `1011011`, `custom-3`
`1111011`) are reserved for extensions; today they are illegal. A new single-cycle
operation in custom-0 is added by extending `xaur_op_t` in
[`core_pkg.sv`](../rtl/core_pkg.sv), the result multiplexer in [`alu.sv`](../rtl/alu.sv)
and the legality check in the decoder, then a directed test (see
[`xauriga.S`](../verify/compliance/isa/directed/xauriga.S)) and an entry in
[`gen_reference.py`](../../../tools/core_docs/gen_reference.py), which generates the boxes in Section 5.

## 9. Maintaining this page

The boxes in Section 5 are generated from the instruction table in
[`gen_reference.py`](../../../tools/core_docs/gen_reference.py):

```sh
python3 tools/core_docs/gen_reference.py          # rewrite the generated blocks
python3 tools/core_docs/gen_reference.py --check  # fail if a page is out of date
python3 tools/core_docs/gen_reference.py --verify # assemble every example and compare
                                                # the fixed fields with the box
```

`--verify` needs `riscv64-unknown-elf-gcc`; it checks the opcode, funct3, funct7 and
other fixed fields of all instructions against the GNU assembler.
