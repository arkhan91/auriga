# Auriga Core Instruction Set Reference

Instruction set of the Auriga core as implemented by `hw/core/rtl`: RV32I, the M
extension, Zicsr, the machine-mode system instructions, and the Xauriga custom
instructions. Architecture, interfaces and timing context are in
[`riscv_spec.md`](riscv_spec.md); CSR definitions are in
[`csr_reference.md`](csr_reference.md).

## 1. Summary

| Group | Instructions | Status |
|---|---|---|
| RV32I base | LUI, AUIPC, JAL, JALR, BEQ, BNE, BLT, BGE, BLTU, BGEU, LB, LH, LW, LBU, LHU, SB, SH, SW, ADDI, SLTI, SLTIU, XORI, ORI, ANDI, SLLI, SRLI, SRAI, ADD, SUB, SLL, SLT, SLTU, XOR, SRL, SRA, OR, AND | Implemented, passes riscv-tests `rv32ui` |
| M | MUL, MULH, MULHSU, MULHU, DIV, DIVU, REM, REMU | Implemented when `M_EXT_EN = 1`, passes `rv32um` |
| Zicsr | CSRRW, CSRRS, CSRRC, CSRRWI, CSRRSI, CSRRCI | Implemented, machine-mode CSR set |
| System | ECALL, EBREAK, MRET, WFI | Implemented; WFI executes as a no-op |
| MISC-MEM | FENCE, FENCE.I | Decoded, execute as no-ops |
| Xauriga | AUR.ABS, AUR.MIN, AUR.MAX, AUR.MINU, AUR.MAXU, AUR.CLZ, AUR.CNT, AUR.REV8 | Implemented when `XAURIGA_EN = 1` |
| Not implemented | C (compressed), A, F, D, B, Zifencei semantics, S/U modes, SRET | Reserved encodings trap as illegal instructions |

`misa` reads `0x40801100` with both options on (MXL = 1, I, M, X). The core has
`XLEN = 32`, 32 integer registers, a fixed 32-bit instruction length (`IALIGN = 32`)
and little-endian memory access.

Every encoding not listed here is an illegal instruction: it raises an exception
with `mcause = 2` and `mtval` = the instruction word (see Section 8).

## 2. Instruction formats

All instructions are 32 bits wide with bits `[1:0] = 11`. Register fields are
`rd = [11:7]`, `rs1 = [19:15]`, `rs2 = [24:20]`.

| Format | [31:25] | [24:20] | [19:15] | [14:12] | [11:7] | [6:0] |
|---|---|---|---|---|---|---|
| R | funct7 | rs2 | rs1 | funct3 | rd | opcode |
| I | imm[11:5] | imm[4:0] | rs1 | funct3 | rd | opcode |
| S | imm[11:5] | rs2 | rs1 | funct3 | imm[4:0] | opcode |
| B | imm[12], imm[10:5] | rs2 | rs1 | funct3 | imm[4:1], imm[11] | opcode |
| U | imm[31:12] (bits [31:12]) ||||| opcode, rd in [11:7] |
| J | imm[20], imm[10:1], imm[11], imm[19:12] (bits [31:12]) ||||| opcode, rd in [11:7] |

The same information as immediate construction, as implemented by
`decode_immediate` in [`core_decoder_rv32m.sv`](../rtl/core_decoder_rv32m.sv):

| Format | Immediate | Used by |
|---|---|---|
| I | `signext(inst[31:20])` | OP-IMM, loads, JALR |
| S | `signext({inst[31:25], inst[11:7]})` | stores |
| B | `signext({inst[31], inst[7], inst[30:25], inst[11:8], 1'b0})` | branches |
| U | `{inst[31:12], 12'b0}` | LUI, AUIPC |
| J | `signext({inst[31], inst[19:12], inst[20], inst[30:21], 1'b0})` | JAL |
| CSR | `zeroext(inst[19:15])` | CSRRWI, CSRRSI, CSRRCI |

## 3. Timing conventions

The pipeline is described in [`riscv_spec.md`](riscv_spec.md) Section 2. The
numbers in this document are for a memory that answers in the request cycle
(`inst_grnt_i` and `data_mem_grnt_i` high with data valid); every wait state adds
cycles as stated in Section 9.

* **Cycles** is the distance, in clock cycles, between the execute slot of this
  instruction and the execute slot of the next independent instruction that is
  fetched in sequence. A value of 1 means the pipeline is not interrupted.
* **Use penalty** is the number of bubbles inserted when the very next
  instruction reads the result.

These values are checked cycle-exactly by the directed test
[`timing.S`](../verify/compliance/isa/directed/timing.S), which reads `mcycle`
around each sequence.

## 4. RV32I

### 4.1 Upper immediates and jumps

| Instruction | Format | Encoding (opcode / funct3) | Operation | Cycles | Use penalty |
|---|---|---|---|---|---|
| `LUI rd, imm` | U | `0110111` | `rd = imm << 12` | 1 | 0 |
| `AUIPC rd, imm` | U | `0010111` | `rd = pc + (imm << 12)` | 1 | 0 |
| `JAL rd, offset` | J | `1101111` | `rd = pc + 4; pc = pc + offset` | 4 | 0 |
| `JALR rd, offset(rs1)` | I | `1100111` / `000` | `rd = pc + 4; pc = (rs1 + offset) & ~1` | 4 | 0 |

A jump redirects the fetch address from the memory-stage register, so the three
instructions fetched behind it are squashed (Section 4.4 of the specification).
The link value is written even when a jump is held by a stall. Jump targets that
are not four-byte aligned are not detected (there is no instruction-address-misaligned
exception).

### 4.2 Conditional branches

All are B-format, opcode `1100011`. The condition is evaluated in execute from
the forwarded `rs1` and `rs2`.

| Instruction | funct3 | Condition | Cycles taken / not taken |
|---|---|---|---|
| `BEQ rs1, rs2, offset` | `000` | `rs1 == rs2` | 4 / 1 |
| `BNE rs1, rs2, offset` | `001` | `rs1 != rs2` | 4 / 1 |
| `BLT rs1, rs2, offset` | `100` | `rs1 < rs2` signed | 4 / 1 |
| `BGE rs1, rs2, offset` | `101` | `rs1 >= rs2` signed | 4 / 1 |
| `BLTU rs1, rs2, offset` | `110` | `rs1 < rs2` unsigned | 4 / 1 |
| `BGEU rs1, rs2, offset` | `111` | `rs1 >= rs2` unsigned | 4 / 1 |

funct3 `010` and `011` are reserved (illegal instruction). There is no branch
predictor: fetch is sequential and a taken branch costs three bubbles.

### 4.3 Loads and stores

I-format loads use opcode `0000011`; S-format stores use `0100011`. The effective
address is `rs1 + signext(imm)`. Data is little-endian. See Section 5 of the
specification for the lane mapping.

| Instruction | funct3 | Operation | Cycles | Use penalty |
|---|---|---|---|---|
| `LB rd, offset(rs1)` | `000` | `rd = signext(mem8[addr])` | 1 | 1 |
| `LH rd, offset(rs1)` | `001` | `rd = signext(mem16[addr])` | 1 | 1 |
| `LW rd, offset(rs1)` | `010` | `rd = mem32[addr]` | 1 | 1 |
| `LBU rd, offset(rs1)` | `100` | `rd = zeroext(mem8[addr])` | 1 | 1 |
| `LHU rd, offset(rs1)` | `101` | `rd = zeroext(mem16[addr])` | 1 | 1 |
| `SB rs2, offset(rs1)` | `000` | `mem8[addr] = rs2[7:0]` | 1 | n/a |
| `SH rs2, offset(rs1)` | `001` | `mem16[addr] = rs2[15:0]` | 1 | n/a |
| `SW rs2, offset(rs1)` | `010` | `mem32[addr] = rs2` | 1 | n/a |

* Loads with funct3 `011`, `110`, `111` and stores with funct3 above `010` are
  reserved (illegal instruction); they never reach the bus.
* A load into `x0` never causes a use penalty.
* The consumer of a load is also a consumer when it only uses the value as store
  data (`lw x5, 0(x1)` then `sw x5, 8(x1)` waits one cycle).
* Add `w` cycles for an access that the bus holds for `w` wait states.
* Misaligned addresses are not detected: a halfword access ignores address bit 0
  and a word access ignores address bits `[1:0]` on the lane selection; software must
  align data (no `ma_data` support).

### 4.4 Integer register-immediate and register-register

OP-IMM is opcode `0010011`, OP is `0110011`. Each takes one cycle and its result
is forwarded without penalty.

| Instruction | Format | funct7 / imm[11:5] | funct3 | Operation |
|---|---|---|---|---|
| `ADDI rd, rs1, imm` | I | - | `000` | `rd = rs1 + imm` |
| `SLTI rd, rs1, imm` | I | - | `010` | `rd = (rs1 <s imm) ? 1 : 0` |
| `SLTIU rd, rs1, imm` | I | - | `011` | `rd = (rs1 <u imm) ? 1 : 0` |
| `XORI rd, rs1, imm` | I | - | `100` | `rd = rs1 ^ imm` |
| `ORI rd, rs1, imm` | I | - | `110` | `rd = rs1 \| imm` |
| `ANDI rd, rs1, imm` | I | - | `111` | `rd = rs1 & imm` |
| `SLLI rd, rs1, shamt` | I | `0000000` | `001` | `rd = rs1 << shamt[4:0]` |
| `SRLI rd, rs1, shamt` | I | `0000000` | `101` | `rd = rs1 >>u shamt[4:0]` |
| `SRAI rd, rs1, shamt` | I | `0100000` | `101` | `rd = rs1 >>s shamt[4:0]` |
| `ADD rd, rs1, rs2` | R | `0000000` | `000` | `rd = rs1 + rs2` |
| `SUB rd, rs1, rs2` | R | `0100000` | `000` | `rd = rs1 - rs2` |
| `SLL rd, rs1, rs2` | R | `0000000` | `001` | `rd = rs1 << rs2[4:0]` |
| `SLT rd, rs1, rs2` | R | `0000000` | `010` | `rd = (rs1 <s rs2) ? 1 : 0` |
| `SLTU rd, rs1, rs2` | R | `0000000` | `011` | `rd = (rs1 <u rs2) ? 1 : 0` |
| `XOR rd, rs1, rs2` | R | `0000000` | `100` | `rd = rs1 ^ rs2` |
| `SRL rd, rs1, rs2` | R | `0000000` | `101` | `rd = rs1 >>u rs2[4:0]` |
| `SRA rd, rs1, rs2` | R | `0100000` | `101` | `rd = rs1 >>s rs2[4:0]` |
| `OR rd, rs1, rs2` | R | `0000000` | `110` | `rd = rs1 \| rs2` |
| `AND rd, rs1, rs2` | R | `0000000` | `111` | `rd = rs1 & rs2` |

Reserved: shift-immediate encodings with any other upper bits than shown, and
OP encodings with funct7 other than `0000000`, `0100000` (only for ADD/SUB and
SRL/SRA) or, when M is enabled, `0000001`.

## 5. M extension

Opcode `0110011`, funct7 `0000001`. With `M_EXT_EN = 0` these encodings are
illegal instructions and the multiplier/divider is not built.

| Instruction | funct3 | Operation | Cycles | Use penalty |
|---|---|---|---|---|
| `MUL rd, rs1, rs2` | `000` | `rd = (rs1 * rs2)[31:0]` | 2 | 0 |
| `MULH rd, rs1, rs2` | `001` | `rd = (rs1 *s rs2)[63:32]` | 2 | 0 |
| `MULHSU rd, rs1, rs2` | `010` | `rd = (rs1 signed * rs2 unsigned)[63:32]` | 2 | 0 |
| `MULHU rd, rs1, rs2` | `011` | `rd = (rs1 *u rs2)[63:32]` | 2 | 0 |
| `DIV rd, rs1, rs2` | `100` | `rd = rs1 /s rs2` | 2 | 0 |
| `DIVU rd, rs1, rs2` | `101` | `rd = rs1 /u rs2` | 2 | 0 |
| `REM rd, rs1, rs2` | `110` | `rd = rs1 %s rs2` | 2 | 0 |
| `REMU rd, rs1, rs2` | `111` | `rd = rs1 %u rs2` | 2 | 0 |

Every M instruction freezes the pipeline for one cycle (`mul_busy`), after which
the result replaces the execute result and is forwarded normally. Division by zero
returns all ones (quotient) and the dividend (remainder); `INT_MIN / -1` returns
`INT_MIN` (quotient) and 0 (remainder). The operation is a single combinational
datapath, so the two-cycle latency does not grow with operand values.

## 6. Zicsr and system instructions

SYSTEM opcode `1110011`. CSR instructions read the CSR in execute and write it at
the end of the same cycle; the old value goes to `rd`. They take one cycle and are
forwarded without penalty. See [`csr_reference.md`](csr_reference.md) for the
registers.

| Instruction | Format | funct3 | Operation |
|---|---|---|---|
| `CSRRW rd, csr, rs1` | I | `001` | `rd = csr; csr = rs1` |
| `CSRRS rd, csr, rs1` | I | `010` | `rd = csr; csr = csr \| rs1` |
| `CSRRC rd, csr, rs1` | I | `011` | `rd = csr; csr = csr & ~rs1` |
| `CSRRWI rd, csr, uimm` | I | `101` | `rd = csr; csr = uimm` |
| `CSRRSI rd, csr, uimm` | I | `110` | `rd = csr; csr = csr \| uimm` |
| `CSRRCI rd, csr, uimm` | I | `111` | `rd = csr; csr = csr & ~uimm` |

* The CSR address is `inst[31:20]`; `uimm` is `inst[19:15]`.
* CSRRS/CSRRC/CSRRSI/CSRRCI with `rs1 = x0` (or `uimm = 0`) do not write the CSR, so
  they are legal on read-only CSRs.
* An access to an unimplemented CSR, or a write to a read-only CSR, is an
  illegal-instruction exception; the instruction does not write `rd`.
* The written value is masked by the register's WARL rules.

| Instruction | Encoding | Operation | Cycles |
|---|---|---|---|
| `ECALL` | `0x00000073` | Exception, `mcause = 11` | trap |
| `EBREAK` | `0x00100073` | Exception, `mcause = 3` | trap |
| `MRET` | `0x30200073` | `pc = mepc; MIE = MPIE; MPIE = 1` | 3 |
| `WFI` | `0x10500073` | No operation (there is no sleep state) | 1 |

ECALL, EBREAK, MRET and WFI require `rd = rs1 = 0`; other bits make them illegal.
`SRET` (`0x10200073`) is illegal: the core has no supervisor mode.

## 7. MISC-MEM

Opcode `0001111`. Both execute as a one-cycle no-op.

| Instruction | funct3 | Notes |
|---|---|---|
| `FENCE pred, succ` | `000` | Memory accesses are already performed in program order by a single outstanding request; no reordering exists |
| `FENCE.I` | `001` | There is no instruction cache. Instructions already fetched are not discarded, so a store followed within the next four instructions by execution of the modified code is not guaranteed to be seen; this behavior is not verified (the riscv-tests `fence_i` test is excluded) |

funct3 above `001` is reserved (illegal instruction).

## 8. Xauriga custom instructions

Xauriga is an Auriga-specific extension in the custom-0 opcode space. It is
enabled by `XAURIGA_EN` (default 1), advertised by `misa` bit 23 (`X`), and every
operation takes one cycle through the base ALU datapath with forwarding to the next
instruction. With `XAURIGA_EN = 0` all custom-0 encodings are illegal instructions.

Encoding: R-type, opcode `0001011` (`0x0B`), `funct7 = 0000000`.

| 31:25 | 24:20 | 19:15 | 14:12 | 11:7 | 6:0 |
|---|---|---|---|---|---|
| `0000000` | rs2 | rs1 | funct3 | rd | `0001011` |

| Instruction | funct3 | rs2 field | Operation |
|---|---|---|---|
| `AUR.ABS rd, rs1` | `000` | must be 0 | `rd = (rs1 < 0) ? -rs1 : rs1` (`0x80000000` stays `0x80000000`) |
| `AUR.MIN rd, rs1, rs2` | `001` | rs2 | `rd = min(rs1, rs2)` signed |
| `AUR.MAX rd, rs1, rs2` | `010` | rs2 | `rd = max(rs1, rs2)` signed |
| `AUR.MINU rd, rs1, rs2` | `011` | rs2 | `rd = min(rs1, rs2)` unsigned |
| `AUR.MAXU rd, rs1, rs2` | `100` | rs2 | `rd = max(rs1, rs2)` unsigned |
| `AUR.CLZ rd, rs1` | `101` | must be 0 | `rd =` number of leading zero bits of `rs1` (32 for 0) |
| `AUR.CNT rd, rs1` | `110` | must be 0 | `rd =` number of set bits of `rs1` |
| `AUR.REV8 rd, rs1` | `111` | must be 0 | `rd = {rs1[7:0], rs1[15:8], rs1[23:16], rs1[31:24]}` |

A non-zero `funct7`, or a non-zero `rs2` field on a unary operation, is an illegal
instruction. These operations exist so that firmware has a cheap absolute value,
clamp, bit count and endian swap; they are not part of any ratified extension and
must not be assumed by portable software.

**Using them.** The GNU assembler has no mnemonics for them; use `.insn`:

```asm
    .macro aur_cnt rd, rs1
    .insn r 0x0b, 6, 0, \rd, \rs1, x0       # opcode, funct3, funct7, rd, rs1, rs2
    .endm

    aur_cnt a0, a1                          # a0 = popcount(a1)
```

The test [`xauriga.S`](../verify/compliance/isa/directed/xauriga.S) defines the same
macros for all eight operations and checks operand corner cases, forwarding,
load-use behavior, `x0` operands and the reserved encodings.

**Adding another custom instruction.** Reserve the remaining custom opcodes
(`custom-1` `0101011`, `custom-2` `1011011`, `custom-3` `1111011`) for the
extension; today they are illegal. A new single-cycle operation is added by
extending `xaur_op_t` in [`core_pkg.sv`](../rtl/core_pkg.sv), the result mux in
[`alu.sv`](../rtl/alu.sv) and the legality check in the decoder, then a directed test
and this table.

## 9. Latency summary

| Instruction class | Cycles | Notes |
|---|---|---|
| Integer ALU, LUI, AUIPC, Xauriga, CSR, FENCE, WFI | 1 | forwarded to the next instruction |
| Load | 1 + `w` | next instruction waits one extra cycle if it reads the result |
| Store | 1 + `w` | |
| Branch, not taken | 1 | |
| Branch taken, JAL, JALR | 4 | three squashed instructions |
| MUL, MULH, MULHSU, MULHU, DIV, DIVU, REM, REMU | 2 | one frozen cycle; no use penalty |
| MRET | 3 | the next instruction executes two bubbles later |
| ECALL, EBREAK, illegal instruction | trap | first handler instruction executes three cycles after the trapping instruction's execute slot; the trapping instruction does not retire |
| Interrupt entry | trap | same three-cycle distance from the preempted instruction |

`w` is the number of cycles the data bus holds the request before granting it. A
data wait freezes the whole pipeline. An instruction-side wait of `v` cycles delays
the following instruction by `v` cycles because only one fetch is outstanding.

**Worked examples** (zero wait states, from `timing.S`):

| Sequence | Cycles |
|---|---|
| `add; add (dependent); add (dependent); add (dependent)` | 4 |
| `lw x10; add x12, x10, x8` | 3 |
| `lw x10; add; add x13, x10, x8` | 3 |
| `bne` taken; `add`; `add` skipped; target `add` | 5 |
| `mul; add (dependent)` | 3 |
| `li x10, 4; loop: addi x10, x10, -1; bnez x10, loop` | 18 |

## 10. Illegal encodings, collected

The decoder flags these as illegal; the execute stage turns the flag into an
exception unless the instruction is on a squashed path.

| Class | Illegal when |
|---|---|
| Opcode | not one of the opcodes above, or bits `[1:0] != 11` (compressed encodings), or custom-0 with `XAURIGA_EN = 0` |
| OP / OP-IMM | reserved funct7 combinations, shift-immediate with non-zero upper bits, M encodings with `M_EXT_EN = 0` |
| LOAD | funct3 `011`, `110`, `111` |
| STORE | funct3 above `010` |
| BRANCH | funct3 `010`, `011` |
| JALR | funct3 not `000` |
| SYSTEM | funct3 `100`; funct3 `000` other than ECALL, EBREAK, MRET, WFI (or with `rd`/`rs1` set) |
| CSR | unknown address, write to a read-only CSR |
| MISC-MEM | funct3 above `001` |
| Xauriga | `funct7 != 0`; unary operation with `rs2 != 0` |

The directed test [`illegal_inst.S`](../verify/compliance/isa/directed/illegal_inst.S)
executes at least one instruction of each class and checks `mcause`, `mepc`,
`mtval`, that the destination register and memory are untouched, and that
look-alike legal encodings (WFI, FENCE, FENCE.I, read-only CSR reads) do not trap.
