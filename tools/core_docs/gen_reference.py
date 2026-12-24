#!/usr/bin/env python3
"""Generate the instruction and CSR boxes of the core reference documents.

The reference pages ``hw/core/doc/isa_reference.md`` and ``csr_reference.md`` keep their prose by
hand and take the per-instruction and per-register boxes from the tables in this
file, between the markers::

    <!-- BEGIN GENERATED: name -->
    <!-- END GENERATED: name -->

Usage::

    python3 tools/core_docs/gen_reference.py          # rewrite the generated blocks
    python3 tools/core_docs/gen_reference.py --check  # fail if a page is out of date
    python3 tools/core_docs/gen_reference.py --verify # also assemble every example with
                                                    # riscv64-unknown-elf-gcc and compare
                                                    # the encoding with the box

``--verify`` checks that every fixed field shown in an instruction box (opcode,
funct3, funct7, ...) matches what the GNU assembler produces for the example.
"""

import argparse
import re
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
DOCS = REPO / "hw" / "core" / "doc"

# ---------------------------------------------------------------------------
# Instruction formats: (bit range, field name) from bit 31 down to bit 0
# ---------------------------------------------------------------------------
FORMATS = {
    "R": [("31:25", "funct7"), ("24:20", "rs2"), ("19:15", "rs1"), ("14:12", "funct3"),
          ("11:7", "rd"), ("6:0", "opcode")],
    "I": [("31:20", "imm[11:0]"), ("19:15", "rs1"), ("14:12", "funct3"), ("11:7", "rd"),
          ("6:0", "opcode")],
    "ISH": [("31:25", "funct7"), ("24:20", "shamt"), ("19:15", "rs1"), ("14:12", "funct3"),
            ("11:7", "rd"), ("6:0", "opcode")],
    "S": [("31:25", "imm[11:5]"), ("24:20", "rs2"), ("19:15", "rs1"), ("14:12", "funct3"),
          ("11:7", "imm[4:0]"), ("6:0", "opcode")],
    "B": [("31", "imm[12]"), ("30:25", "imm[10:5]"), ("24:20", "rs2"), ("19:15", "rs1"),
          ("14:12", "funct3"), ("11:8", "imm[4:1]"), ("7", "imm[11]"), ("6:0", "opcode")],
    "U": [("31:12", "imm[31:12]"), ("11:7", "rd"), ("6:0", "opcode")],
    "J": [("31", "imm[20]"), ("30:21", "imm[10:1]"), ("20", "imm[11]"), ("19:12", "imm[19:12]"),
          ("11:7", "rd"), ("6:0", "opcode")],
    "CSR": [("31:20", "csr"), ("19:15", "rs1"), ("14:12", "funct3"), ("11:7", "rd"),
            ("6:0", "opcode")],
    "CSRI": [("31:20", "csr"), ("19:15", "uimm"), ("14:12", "funct3"), ("11:7", "rd"),
             ("6:0", "opcode")],
    "SYS": [("31:20", "funct12"), ("19:15", "rs1"), ("14:12", "funct3"), ("11:7", "rd"),
            ("6:0", "opcode")],
    "FENCE": [("31:28", "fm"), ("27:24", "pred"), ("23:20", "succ"), ("19:15", "rs1"),
              ("14:12", "funct3"), ("11:7", "rd"), ("6:0", "opcode")],
}

FORMAT_NAMES = {
    "R": "R-type", "I": "I-type", "ISH": "I-type (shift)", "S": "S-type", "B": "B-type",
    "U": "U-type", "J": "J-type", "CSR": "I-type (CSR)", "CSRI": "I-type (CSR immediate)",
    "SYS": "I-type (system)", "FENCE": "I-type (fence)",
}


def ins(mn, syntax, fmt, fixed, cycles, use, op, notes="", example=None, ext="RV32I"):
    return dict(mn=mn, syntax=syntax, fmt=fmt, fixed=fixed, cycles=cycles, use=use, op=op,
                notes=notes, example=example or syntax, ext=ext)


OP = "0110011"
OPI = "0010011"
LOAD = "0000011"
STORE = "0100011"
BR = "1100011"
SYS = "1110011"
Z5 = "00000"

GROUPS = []   # (title, intro, [instructions])

GROUPS.append(("Upper immediates and jumps",
 "Constants, position-independent addressing and unconditional control transfer. A "
 "jump redirects fetch from the memory-stage register, so the three instructions "
 "fetched behind it are squashed and a jump costs four cycles. With branch prediction "
 "(`BTB_ENTRIES` > 0) a correctly predicted jump costs one cycle. Jump targets must be "
 "four-byte aligned; a misaligned target is not detected.",
 [
 ins("LUI", "lui rd, imm", "U", {"opcode": "0110111"}, "1",
     "Load a 20-bit constant into the upper bits of `rd` and clear the low 12 bits. With "
     "`ADDI` it builds any 32-bit constant (`li`).",
     "x[rd] = imm << 12", "Result is forwarded to the next instruction.", "lui x1, 0x12345"),
 ins("AUIPC", "auipc rd, imm", "U", {"opcode": "0010111"}, "1",
     "Add a 20-bit upper immediate to the address of this instruction. With `ADDI` or "
     "`JALR` it gives position-independent addressing (`la`, `call`).",
     "x[rd] = pc + (imm << 12)", "`pc` is the address of the AUIPC itself.", "auipc x1, 0x1"),
 ins("JAL", "jal rd, offset", "J", {"opcode": "1101111"}, "4",
     "Jump to `pc + offset` (range +/-1 MiB) and save the return address. `rd = x1` is a "
     "call, `rd = x0` a plain jump (`j`).",
     "x[rd] = pc + 4; pc = pc + sext(offset)",
     "Link value is written even if the jump is held by a stall. 1 cycle when predicted.", "jal x1, .+8"),
 ins("JALR", "jalr rd, offset(rs1)", "I", {"funct3": "000", "opcode": "1100111"}, "4",
     "Indirect jump or call through a register; `jalr x0, 0(x1)` is `ret`.",
     "t = (x[rs1] + sext(imm)) & ~1; x[rd] = pc + 4; pc = t",
     "Bit 0 of the target is cleared. funct3 other than `000` is illegal. 1 cycle when the "
     "target is predicted.", "jalr x1, 4(x2)"),
 ]))

branch_notes = ("Correctly predicted: 1 cycle. Otherwise 4 cycles. Without a predictor "
                "(`BTB_ENTRIES` = 0): taken 4 cycles, not taken 1 cycle.")
GROUPS.append(("Conditional branches",
 "Compare two registers in the execute stage and branch by a signed offset "
 "(range +/-4 KiB). All have the B-type format and opcode `1100011`. funct3 `010` and "
 "`011` are reserved and trap as illegal instructions.",
 [
 ins("BEQ", "beq rs1, rs2, offset", "B", {"funct3": "000", "opcode": BR}, "4 / 1",
     "Branch if the two registers are equal.", "if (x[rs1] == x[rs2]) pc += sext(offset)",
     branch_notes, "beq x1, x2, .+8"),
 ins("BNE", "bne rs1, rs2, offset", "B", {"funct3": "001", "opcode": BR}, "4 / 1",
     "Branch if the two registers differ (loop back-edges).",
     "if (x[rs1] != x[rs2]) pc += sext(offset)", branch_notes, "bne x1, x2, .+8"),
 ins("BLT", "blt rs1, rs2, offset", "B", {"funct3": "100", "opcode": BR}, "4 / 1",
     "Branch if `rs1` is less than `rs2`, signed.",
     "if (x[rs1] <s x[rs2]) pc += sext(offset)", branch_notes, "blt x1, x2, .+8"),
 ins("BGE", "bge rs1, rs2, offset", "B", {"funct3": "101", "opcode": BR}, "4 / 1",
     "Branch if `rs1` is greater than or equal to `rs2`, signed.",
     "if (x[rs1] >=s x[rs2]) pc += sext(offset)", branch_notes, "bge x1, x2, .+8"),
 ins("BLTU", "bltu rs1, rs2, offset", "B", {"funct3": "110", "opcode": BR}, "4 / 1",
     "Branch if `rs1` is less than `rs2`, unsigned (bounds checks).",
     "if (x[rs1] <u x[rs2]) pc += sext(offset)", branch_notes, "bltu x1, x2, .+8"),
 ins("BGEU", "bgeu rs1, rs2, offset", "B", {"funct3": "111", "opcode": BR}, "4 / 1",
     "Branch if `rs1` is greater than or equal to `rs2`, unsigned.",
     "if (x[rs1] >=u x[rs2]) pc += sext(offset)", branch_notes, "bgeu x1, x2, .+8"),
 ]))

ld_notes = ("1 cycle plus bus wait states. The next instruction waits one extra cycle if it "
            "reads `rd`. A load into `x0` never stalls. Misaligned addresses are not detected.")
st_notes = "Wait states stall the whole pipeline. Misaligned addresses are not detected."
GROUPS.append(("Loads and stores",
 "Little-endian accesses to `x[rs1] + sext(imm)`. Loads are I-type with opcode "
 "`0000011`, stores S-type with opcode `0100011`. The core requests the whole aligned "
 "word on the bus and selects the bytes itself; see the specification for the lane "
 "mapping. funct3 `011`, `110`, `111` (loads) and above `010` (stores) are reserved.",
 [
 ins("LB", "lb rd, offset(rs1)", "I", {"funct3": "000", "opcode": LOAD}, "1 + w",
     "Load a byte and sign-extend it.", "x[rd] = sext(mem8[x[rs1] + sext(imm)])",
     ld_notes, "lb x1, 0(x2)"),
 ins("LH", "lh rd, offset(rs1)", "I", {"funct3": "001", "opcode": LOAD}, "1 + w",
     "Load a halfword and sign-extend it.", "x[rd] = sext(mem16[x[rs1] + sext(imm)])",
     ld_notes, "lh x1, 0(x2)"),
 ins("LW", "lw rd, offset(rs1)", "I", {"funct3": "010", "opcode": LOAD}, "1 + w",
     "Load a 32-bit word.", "x[rd] = mem32[x[rs1] + sext(imm)]", ld_notes, "lw x1, 0(x2)"),
 ins("LBU", "lbu rd, offset(rs1)", "I", {"funct3": "100", "opcode": LOAD}, "1 + w",
     "Load a byte and zero-extend it.", "x[rd] = zext(mem8[x[rs1] + sext(imm)])",
     ld_notes, "lbu x1, 0(x2)"),
 ins("LHU", "lhu rd, offset(rs1)", "I", {"funct3": "101", "opcode": LOAD}, "1 + w",
     "Load a halfword and zero-extend it.", "x[rd] = zext(mem16[x[rs1] + sext(imm)])",
     ld_notes, "lhu x1, 0(x2)"),
 ins("SB", "sb rs2, offset(rs1)", "S", {"funct3": "000", "opcode": STORE}, "1 + w",
     "Store the low byte of `rs2`.", "mem8[x[rs1] + sext(imm)] = x[rs2][7:0]",
     st_notes, "sb x1, 0(x2)"),
 ins("SH", "sh rs2, offset(rs1)", "S", {"funct3": "001", "opcode": STORE}, "1 + w",
     "Store the low halfword of `rs2`.", "mem16[x[rs1] + sext(imm)] = x[rs2][15:0]",
     st_notes, "sh x1, 0(x2)"),
 ins("SW", "sw rs2, offset(rs1)", "S", {"funct3": "010", "opcode": STORE}, "1 + w",
     "Store the 32-bit register `rs2`.", "mem32[x[rs1] + sext(imm)] = x[rs2]",
     st_notes, "sw x1, 0(x2)"),
 ]))

alu = "Result is forwarded to the next instruction without penalty."
GROUPS.append(("Integer register-immediate",
 "Operate on `rs1` and a sign-extended 12-bit immediate. Opcode `0010011`. Shift "
 "amounts are 5 bits; shift encodings with other upper bits set are reserved.",
 [
 ins("ADDI", "addi rd, rs1, imm", "I", {"funct3": "000", "opcode": OPI}, "1",
     "Add a constant. `addi rd, rs1, 0` is `mv`, `addi x0, x0, 0` is `nop`, and with "
     "`LUI` it builds constants (`li`).", "x[rd] = x[rs1] + sext(imm)", alu, "addi x1, x2, 5"),
 ins("SLTI", "slti rd, rs1, imm", "I", {"funct3": "010", "opcode": OPI}, "1",
     "Set `rd` to 1 if `rs1` is less than the immediate, signed.",
     "x[rd] = (x[rs1] <s sext(imm)) ? 1 : 0", alu, "slti x1, x2, 5"),
 ins("SLTIU", "sltiu rd, rs1, imm", "I", {"funct3": "011", "opcode": OPI}, "1",
     "Set `rd` to 1 if `rs1` is less than the sign-extended immediate, unsigned. "
     "`sltiu rd, rs1, 1` is `seqz`.", "x[rd] = (x[rs1] <u sext(imm)) ? 1 : 0", alu,
     "sltiu x1, x2, 1"),
 ins("XORI", "xori rd, rs1, imm", "I", {"funct3": "100", "opcode": OPI}, "1",
     "Bitwise XOR with a constant. `xori rd, rs1, -1` is `not`.",
     "x[rd] = x[rs1] ^ sext(imm)", alu, "xori x1, x2, 5"),
 ins("ORI", "ori rd, rs1, imm", "I", {"funct3": "110", "opcode": OPI}, "1",
     "Bitwise OR with a constant (set bits).", "x[rd] = x[rs1] | sext(imm)", alu,
     "ori x1, x2, 5"),
 ins("ANDI", "andi rd, rs1, imm", "I", {"funct3": "111", "opcode": OPI}, "1",
     "Bitwise AND with a constant (mask bits).", "x[rd] = x[rs1] & sext(imm)", alu,
     "andi x1, x2, 5"),
 ins("SLLI", "slli rd, rs1, shamt", "ISH", {"funct7": "0000000", "funct3": "001",
     "opcode": OPI}, "1", "Shift left by a constant (multiply by a power of two).",
     "x[rd] = x[rs1] << shamt", alu, "slli x1, x2, 5"),
 ins("SRLI", "srli rd, rs1, shamt", "ISH", {"funct7": "0000000", "funct3": "101",
     "opcode": OPI}, "1", "Logical shift right by a constant (zero fill).",
     "x[rd] = x[rs1] >>u shamt", alu, "srli x1, x2, 5"),
 ins("SRAI", "srai rd, rs1, shamt", "ISH", {"funct7": "0100000", "funct3": "101",
     "opcode": OPI}, "1", "Arithmetic shift right by a constant (sign fill).",
     "x[rd] = x[rs1] >>s shamt", alu, "srai x1, x2, 5"),
 ]))

GROUPS.append(("Integer register-register",
 "Operate on `rs1` and `rs2`. Opcode `0110011`. funct7 values other than "
 "`0000000`, `0100000` (SUB, SRA only) and `0000001` (M extension) are reserved.",
 [
 ins("ADD", "add rd, rs1, rs2", "R", {"funct7": "0000000", "funct3": "000", "opcode": OP}, "1",
     "Add two registers.", "x[rd] = x[rs1] + x[rs2]", alu, "add x1, x2, x3"),
 ins("SUB", "sub rd, rs1, rs2", "R", {"funct7": "0100000", "funct3": "000", "opcode": OP}, "1",
     "Subtract `rs2` from `rs1`. `sub rd, x0, rs2` is `neg`.", "x[rd] = x[rs1] - x[rs2]",
     alu, "sub x1, x2, x3"),
 ins("SLL", "sll rd, rs1, rs2", "R", {"funct7": "0000000", "funct3": "001", "opcode": OP}, "1",
     "Shift left by the low 5 bits of `rs2`.", "x[rd] = x[rs1] << x[rs2][4:0]", alu,
     "sll x1, x2, x3"),
 ins("SLT", "slt rd, rs1, rs2", "R", {"funct7": "0000000", "funct3": "010", "opcode": OP}, "1",
     "Set `rd` to 1 if `rs1` is less than `rs2`, signed.",
     "x[rd] = (x[rs1] <s x[rs2]) ? 1 : 0", alu, "slt x1, x2, x3"),
 ins("SLTU", "sltu rd, rs1, rs2", "R", {"funct7": "0000000", "funct3": "011", "opcode": OP}, "1",
     "Set `rd` to 1 if `rs1` is less than `rs2`, unsigned. `sltu rd, x0, rs2` is `snez`.",
     "x[rd] = (x[rs1] <u x[rs2]) ? 1 : 0", alu, "sltu x1, x2, x3"),
 ins("XOR", "xor rd, rs1, rs2", "R", {"funct7": "0000000", "funct3": "100", "opcode": OP}, "1",
     "Bitwise exclusive OR.", "x[rd] = x[rs1] ^ x[rs2]", alu, "xor x1, x2, x3"),
 ins("SRL", "srl rd, rs1, rs2", "R", {"funct7": "0000000", "funct3": "101", "opcode": OP}, "1",
     "Logical shift right by the low 5 bits of `rs2`.", "x[rd] = x[rs1] >>u x[rs2][4:0]",
     alu, "srl x1, x2, x3"),
 ins("SRA", "sra rd, rs1, rs2", "R", {"funct7": "0100000", "funct3": "101", "opcode": OP}, "1",
     "Arithmetic shift right by the low 5 bits of `rs2`.", "x[rd] = x[rs1] >>s x[rs2][4:0]",
     alu, "sra x1, x2, x3"),
 ins("OR", "or rd, rs1, rs2", "R", {"funct7": "0000000", "funct3": "110", "opcode": OP}, "1",
     "Bitwise OR.", "x[rd] = x[rs1] | x[rs2]", alu, "or x1, x2, x3"),
 ins("AND", "and rd, rs1, rs2", "R", {"funct7": "0000000", "funct3": "111", "opcode": OP}, "1",
     "Bitwise AND.", "x[rd] = x[rs1] & x[rs2]", alu, "and x1, x2, x3"),
 ]))

mnote = ("2 cycles with the single-cycle unit (one frozen cycle) and 34 cycles with the serial unit "
         "(33 frozen cycles, `MULDIV_STYLE = 0`). With `MULDIV_STYLE = 2` a multiply takes 3 cycles "
         "(DSP blocks) and a divide 34. The latency does not depend on the data, and the result "
         "is forwarded without penalty. MUL, MULH, MULHSU and MULHU need `M_LEVEL` >= 1 (Zmmul); "
         "DIV, DIVU, REM and REMU need `M_LEVEL = 2`; otherwise the encoding is an illegal instruction.")
GROUPS.append(("M extension: multiply and divide",
 "R-type, opcode `0110011`, funct7 `0000001`. Built when `M_LEVEL` >= 1 (0 none, 1 Zmmul: "
 "multiplies only, 2 full M). Every instruction freezes the pipeline: for 1 cycle with the "
 "single-cycle unit, 33 cycles with the serial unit; with `MULDIV_STYLE = 2`, 2 cycles for a "
 "multiply and 33 for a divide.",
 [
 ins("MUL", "mul rd, rs1, rs2", "R", {"funct7": "0000001", "funct3": "000", "opcode": OP}, "2",
     "Low 32 bits of the product.", "x[rd] = (x[rs1] * x[rs2])[31:0]", mnote,
     "mul x1, x2, x3", "M"),
 ins("MULH", "mulh rd, rs1, rs2", "R", {"funct7": "0000001", "funct3": "001", "opcode": OP}, "2",
     "High 32 bits of the signed x signed product.", "x[rd] = (x[rs1] *s x[rs2])[63:32]",
     mnote, "mulh x1, x2, x3", "M"),
 ins("MULHSU", "mulhsu rd, rs1, rs2", "R", {"funct7": "0000001", "funct3": "010",
     "opcode": OP}, "2", "High 32 bits of the signed x unsigned product.",
     "x[rd] = (x[rs1] *su x[rs2])[63:32]", mnote, "mulhsu x1, x2, x3", "M"),
 ins("MULHU", "mulhu rd, rs1, rs2", "R", {"funct7": "0000001", "funct3": "011",
     "opcode": OP}, "2", "High 32 bits of the unsigned x unsigned product.",
     "x[rd] = (x[rs1] *u x[rs2])[63:32]", mnote, "mulhu x1, x2, x3", "M"),
 ins("DIV", "div rd, rs1, rs2", "R", {"funct7": "0000001", "funct3": "100", "opcode": OP}, "2",
     "Signed division, rounded toward zero.", "x[rd] = x[rs1] /s x[rs2]",
     mnote + " Division by zero gives -1; `INT_MIN / -1` gives `INT_MIN`.", "div x1, x2, x3", "M"),
 ins("DIVU", "divu rd, rs1, rs2", "R", {"funct7": "0000001", "funct3": "101", "opcode": OP}, "2",
     "Unsigned division.", "x[rd] = x[rs1] /u x[rs2]",
     mnote + " Division by zero gives all ones.", "divu x1, x2, x3", "M"),
 ins("REM", "rem rd, rs1, rs2", "R", {"funct7": "0000001", "funct3": "110", "opcode": OP}, "2",
     "Signed remainder (sign of the dividend).", "x[rd] = x[rs1] %s x[rs2]",
     mnote + " Remainder by zero gives `rs1`; `INT_MIN % -1` gives 0.", "rem x1, x2, x3", "M"),
 ins("REMU", "remu rd, rs1, rs2", "R", {"funct7": "0000001", "funct3": "111", "opcode": OP}, "2",
     "Unsigned remainder.", "x[rd] = x[rs1] %u x[rs2]",
     mnote + " Remainder by zero gives `rs1`.", "remu x1, x2, x3", "M"),
 ]))

cnote = ("1 cycle, result forwarded. The CSR is read in the execute cycle and written at its end. "
         "Unknown CSR or a write to a read-only CSR: illegal-instruction exception, `rd` unchanged.")
GROUPS.append(("Zicsr: CSR access",
 "Atomic read-modify-write of one CSR. Opcode `1110011`; the CSR address is "
 "`inst[31:20]`. The register forms take the operand from `rs1`, the immediate forms "
 "from the 5-bit `uimm` in the `rs1` position. The old CSR value always goes to `rd`. "
 "`CSRRS`, `CSRRC`, `CSRRSI` and `CSRRCI` do not write when `rs1` / `uimm` is 0, so they "
 "can read read-only CSRs. See `csr_reference.md`.",
 [
 ins("CSRRW", "csrrw rd, csr, rs1", "CSR", {"funct3": "001", "opcode": SYS}, "1",
     "Swap: write `rs1` to the CSR and return the old value. `csrw csr, rs1` is `csrrw x0, "
     "csr, rs1`.", "t = CSR[csr]; CSR[csr] = x[rs1]; x[rd] = t", cnote,
     "csrrw x1, mscratch, x2", "Zicsr"),
 ins("CSRRS", "csrrs rd, csr, rs1", "CSR", {"funct3": "010", "opcode": SYS}, "1",
     "Set the bits given by `rs1`. `csrr rd, csr` is `csrrs rd, csr, x0` (read only).",
     "t = CSR[csr]; CSR[csr] = t | x[rs1]; x[rd] = t", cnote,
     "csrrs x1, mscratch, x2", "Zicsr"),
 ins("CSRRC", "csrrc rd, csr, rs1", "CSR", {"funct3": "011", "opcode": SYS}, "1",
     "Clear the bits given by `rs1`.", "t = CSR[csr]; CSR[csr] = t & ~x[rs1]; x[rd] = t",
     cnote, "csrrc x1, mscratch, x2", "Zicsr"),
 ins("CSRRWI", "csrrwi rd, csr, uimm", "CSRI", {"funct3": "101", "opcode": SYS}, "1",
     "Write a 5-bit constant. `csrwi csr, uimm` is `csrrwi x0, csr, uimm`.",
     "t = CSR[csr]; CSR[csr] = zext(uimm); x[rd] = t", cnote,
     "csrrwi x1, mscratch, 5", "Zicsr"),
 ins("CSRRSI", "csrrsi rd, csr, uimm", "CSRI", {"funct3": "110", "opcode": SYS}, "1",
     "Set bits with a 5-bit constant (`csrsi mstatus, 8` enables interrupts).",
     "t = CSR[csr]; CSR[csr] = t | zext(uimm); x[rd] = t", cnote,
     "csrrsi x1, mscratch, 5", "Zicsr"),
 ins("CSRRCI", "csrrci rd, csr, uimm", "CSRI", {"funct3": "111", "opcode": SYS}, "1",
     "Clear bits with a 5-bit constant (`csrci mstatus, 8` disables interrupts).",
     "t = CSR[csr]; CSR[csr] = t & ~zext(uimm); x[rd] = t", cnote,
     "csrrci x1, mscratch, 5", "Zicsr"),
 ]))

sysf = {"funct3": "000", "rs1": Z5, "rd": Z5, "opcode": SYS}
GROUPS.append(("System and fence",
 "Environment calls, trap return, wait-for-interrupt and the fence instructions. "
 "ECALL, EBREAK, MRET and WFI require `rs1 = rd = 0`; any other bit pattern is an "
 "illegal instruction. `SRET` (`0x10200073`) is illegal: the core has no supervisor mode.",
 [
 ins("ECALL", "ecall", "SYS", dict(sysf, funct12="000000000000"), "trap",
     "Request a service from the machine-mode handler (environment call).",
     "trap: mcause = 11; mepc = pc; mtval = 0",
     "Does not retire. The handler normally adds 4 to `mepc`. Entry: the first handler "
     "instruction executes 3 cycles after the ECALL.", "ecall", "RV32I"),
 ins("EBREAK", "ebreak", "SYS", dict(sysf, funct12="000000000001"), "trap",
     "Breakpoint trap for software debuggers.",
     "trap: mcause = 3; mepc = pc; mtval = 0",
     "Does not retire. There is no EBREAK-to-debug mode: it always traps.", "ebreak", "RV32I"),
 ins("MRET", "mret", "SYS", dict(sysf, funct12="001100000010"), "3",
     "Return from a machine-mode trap or interrupt handler.",
     "pc = mepc; MIE = MPIE; MPIE = 1",
     "The instruction at `mepc` executes 3 cycles after the MRET. `mepc` bits [1:0] are 0.",
     "mret", "Privileged"),
 ins("WFI", "wfi", "SYS", dict(sysf, funct12="000100000101"), "1",
     "Hint that the hart may wait for an interrupt.", "no operation",
     "There is no sleep state: WFI executes as a no-op, so a wait loop must poll.",
     "wfi", "Privileged"),
 ins("FENCE", "fence pred, succ", "FENCE", {"fm": "0000", "rs1": Z5, "funct3": "000",
     "rd": Z5, "opcode": "0001111"}, "1",
     "Order memory and I/O accesses. `pred` and `succ` select I, O, R, W classes.",
     "no operation",
     "There is one outstanding access and accesses are performed in program order, so "
     "there is nothing to order.", "fence", "RV32I"),
 ins("FENCE.I", "fence.i", "I", {"imm[11:0]": "000000000000", "rs1": Z5, "funct3": "001",
     "rd": Z5, "opcode": "0001111"}, "1",
     "Synchronize the instruction stream with prior stores (Zifencei).",
     "no operation",
     "There is no instruction cache and instructions already fetched are not discarded; "
     "keep modified code at least four instructions after the store. Not verified.",
     ".word 0x0000100f", "Zifencei"),
 ]))

xnote = ("1 cycle through the ALU, result forwarded. Enabled by `XAURIGA_EN`; otherwise "
         "an illegal instruction. `funct7` must be 0.")
xf = {"funct7": "0000000", "opcode": "0001011"}
GROUPS.append(("Xauriga: custom-0 instructions",
 "Auriga-specific single-cycle operations in the custom-0 opcode space (`0001011`, "
 "`0x0B`), R-type with `funct7 = 0000000`. Advertised by `misa` bit 23 (`X`). They are "
 "not part of any ratified extension and must not be assumed by portable software. The "
 "GNU assembler has no mnemonics for them; use `.insn r 0x0b, funct3, 0, rd, rs1, rs2`.",
 [
 ins("AUR.ABS", "aur.abs rd, rs1", "R", dict(xf, rs2=Z5, funct3="000"), "1",
     "Absolute value of a signed integer.",
     "x[rd] = (x[rs1] <s 0) ? -x[rs1] : x[rs1]",
     xnote + " `rs2` must be 0. `0x80000000` stays `0x80000000`.",
     ".insn r 0x0b, 0, 0, x1, x2, x0", "Xauriga"),
 ins("AUR.MIN", "aur.min rd, rs1, rs2", "R", dict(xf, funct3="001"), "1",
     "Signed minimum (clamping).", "x[rd] = min_s(x[rs1], x[rs2])", xnote,
     ".insn r 0x0b, 1, 0, x1, x2, x3", "Xauriga"),
 ins("AUR.MAX", "aur.max rd, rs1, rs2", "R", dict(xf, funct3="010"), "1",
     "Signed maximum.", "x[rd] = max_s(x[rs1], x[rs2])", xnote,
     ".insn r 0x0b, 2, 0, x1, x2, x3", "Xauriga"),
 ins("AUR.MINU", "aur.minu rd, rs1, rs2", "R", dict(xf, funct3="011"), "1",
     "Unsigned minimum.", "x[rd] = min_u(x[rs1], x[rs2])", xnote,
     ".insn r 0x0b, 3, 0, x1, x2, x3", "Xauriga"),
 ins("AUR.MAXU", "aur.maxu rd, rs1, rs2", "R", dict(xf, funct3="100"), "1",
     "Unsigned maximum.", "x[rd] = max_u(x[rs1], x[rs2])", xnote,
     ".insn r 0x0b, 4, 0, x1, x2, x3", "Xauriga"),
 ins("AUR.CLZ", "aur.clz rd, rs1", "R", dict(xf, rs2=Z5, funct3="101"), "1",
     "Count leading zero bits (normalization, log2).",
     "x[rd] = number of leading zeros of x[rs1]  (32 if zero)",
     xnote + " `rs2` must be 0.", ".insn r 0x0b, 5, 0, x1, x2, x0", "Xauriga"),
 ins("AUR.CNT", "aur.cnt rd, rs1", "R", dict(xf, rs2=Z5, funct3="110"), "1",
     "Population count: number of set bits (parity, bitmap occupancy).",
     "x[rd] = number of ones in x[rs1]", xnote + " `rs2` must be 0.",
     ".insn r 0x0b, 6, 0, x1, x2, x0", "Xauriga"),
 ins("AUR.REV8", "aur.rev8 rd, rs1", "R", dict(xf, rs2=Z5, funct3="111"), "1",
     "Reverse the byte order (big/little-endian conversion).",
     "x[rd] = {x[rs1][7:0], x[rs1][15:8], x[rs1][23:16], x[rs1][31:24]}",
     xnote + " `rs2` must be 0.", ".insn r 0x0b, 7, 0, x1, x2, x0", "Xauriga"),
 ]))


# ---------------------------------------------------------------------------
# Rendering of instruction boxes
# ---------------------------------------------------------------------------
def slug(text):
    return re.sub(r"[^a-z0-9 _-]", "", text.lower()).replace(" ", "-")


def cell(name, fixed):
    if name in fixed:
        return "`%s`" % fixed[name]
    return "*%s*" % name


def bits_of(rng):
    hi, _, lo = rng.partition(":")
    return int(hi), int(lo or hi)


def mask_match(fmt, fixed):
    mask = match = 0
    for rng, name in FORMATS[fmt]:
        if name in fixed:
            hi, lo = bits_of(rng)
            width = hi - lo + 1
            assert len(fixed[name]) == width, (name, fixed[name], rng)
            mask |= ((1 << width) - 1) << lo
            match |= int(fixed[name], 2) << lo
    return mask, match


def render_box(i):
    fmt = FORMATS[i["fmt"]]
    lines = ["#### %s" % i["mn"], "",
             "`%s` &nbsp;|&nbsp; %s &nbsp;|&nbsp; %s &nbsp;|&nbsp; %s cycle%s" % (
                 i["syntax"], FORMAT_NAMES[i["fmt"]], i["ext"], i["cycles"],
                 "" if i["cycles"] in ("1", "trap") else "s"), ""]
    lines.append("| " + " | ".join(r for r, _ in fmt) + " |")
    lines.append("|" + "|".join(":-:" for _ in fmt) + "|")
    lines.append("| " + " | ".join(cell(n, i["fixed"]) for _, n in fmt) + " |")
    lines += ["", "| | |", "|---|---|",
              "| **Use** | %s |" % i["use"],
              "| **Operation** | `%s` |" % i["op"].replace("|", "\\|"),
              "| **Cycles** | %s |" % i["cycles"]]
    if i["notes"]:
        lines.append("| **Notes** | %s |" % i["notes"].replace("|", "\\|"))
    lines.append("")
    return lines


def render_instructions():
    out = []
    out += ["| Instruction | Format | Extension | Cycles | Summary |", "|---|---|---|---|---|"]
    for _, _, items in GROUPS:
        for i in items:
            out.append("| [%s](#%s) | %s | %s | %s | %s |" % (
                i["mn"], slug(i["mn"]), FORMAT_NAMES[i["fmt"]], i["ext"], i["cycles"],
                i["use"].split(". ")[0].rstrip(".").replace("|", "\\|")))
    out.append("")
    for n, (title, intro, items) in enumerate(GROUPS, 1):
        out += ["### 5.%d %s" % (n, title), "", intro, ""]
        for i in items:
            out += render_box(i)
    return "\n".join(out)


# ---------------------------------------------------------------------------
# CSR definitions: (hi, lo, name, access, reset, description)
# ---------------------------------------------------------------------------
CSRS = []


def csr(name, addr, title, access, reset, fields, use, code=None, note=None, hdr=None):
    CSRS.append(dict(name=name, addr=addr, title=title, access=access, reset=reset,
                     fields=fields, use=use, code=code, note=note, hdr=hdr))


csr("mstatus", "0x300", "Machine status", "RW (WARL)", "`0x00001800`", [
    (12, 11, "MPP", "RO", "11", "Previous privilege level. Always machine mode, so it reads `11`."),
    (7, 7, "MPIE", "RW", "0", "Interrupt enable before the last trap. Trap entry sets `MPIE = MIE`; `MRET` sets `MIE = MPIE` and `MPIE = 1`."),
    (3, 3, "MIE", "RW", "0", "Global machine interrupt enable. Cleared by every trap; exceptions are taken whatever its value."),
 ], "Enable or disable interrupts globally. All other bits read 0 and ignore writes, so writing all ones reads back `0x00001888`.",
 "csrsi mstatus, 8        # enable machine interrupts (MIE = 1)\ncsrci mstatus, 8        # disable them")

csr("misa", "0x301", "ISA and extensions", "RO (writes ignored)", "`0x40801100` (performance and full profiles)", [
    (31, 30, "MXL", "RO", "01", "Machine XLEN: 1 = 32 bits."),
    (23, 23, "X", "RO", "`XAURIGA_EN`", "Non-standard extensions present (Xauriga)."),
    (12, 12, "M", "RO", "`M_LEVEL == 2`", "Integer multiply/divide. Set only for the full M; Zmmul (`M_LEVEL = 1`) is not advertised."),
    (8, 8, "I", "RO", "`!RV32E_EN`", "RV32I base ISA."),
    (4, 4, "E", "RO", "`RV32E_EN`", "RV32E base ISA (16 registers); `I` is then 0."),
 ], "Discover the implemented ISA. The set is fixed at elaboration by the core profile and knobs; writes are ignored (legal WARL). No `A`, `C`, `F`, `D`, `S` or `U`. The CSRs exist only when `ZICSR_EN` is set (all profiles except smallest).",
 "csrr  t0, misa\nsrli  t0, t0, 12\nandi  t0, t0, 1        # t0 = M extension present")

csr("mie", "0x304", "Machine interrupt enable", "RW (WARL)", "`0x00000000`", [
    (11, 11, "MEIE", "RW", "0", "Machine external interrupt enable (`irq_external_i`)."),
    (7, 7, "MTIE", "RW", "0", "Machine timer interrupt enable (`irq_timer_i`)."),
    (3, 3, "MSIE", "RW", "0", "Machine software interrupt enable (`irq_software_i`)."),
 ], "Select which interrupt sources may interrupt the core; a source is taken when its bit is set here, it is pending in `mip` and `mstatus.MIE = 1`.",
 "li   t0, (1 << 11) | (1 << 7)\ncsrs mie, t0           # enable external and timer interrupts")

csr("mip", "0x344", "Machine interrupt pending", "RO (writes ignored)", "live inputs", [
    (11, 11, "MEIP", "RO", "input", "External interrupt request (`irq_external_i`)."),
    (7, 7, "MTIP", "RO", "input", "Timer interrupt request (`irq_timer_i`)."),
    (3, 3, "MSIP", "RO", "input", "Software interrupt request (`irq_software_i`)."),
 ], "Observe the interrupt request levels. They mirror the inputs in the same cycle; the core cannot clear them, the source must.",
 "csrr t0, mip           # poll pending interrupts")

csr("mtvec", "0x305", "Trap vector base address", "RW (WARL)", "`0x00000000`", [
    (31, 2, "BASE", "RW", "0", "Word address of the trap handler or vector table."),
    (1, 1, "-", "RO", "0", "Reads 0 (modes 2 and 3 are reserved)."),
    (0, 0, "MODE", "RW", "0", "0 = direct: every trap goes to `BASE`. 1 = vectored: interrupts go to `BASE + 4 * cause`, exceptions to `BASE`."),
 ], "Tell the core where to jump on a trap. A trap taken before software sets it jumps to address 0. With vectored mode, entries for causes 3, 7 and 11 are at `BASE + 0x0C`, `+0x1C` and `+0x2C`.",
 "la   t0, trap_entry\ncsrw mtvec, t0          # direct mode\n# vectored: la t0, vector_table ; ori t0, t0, 1 ; csrw mtvec, t0")

csr("mscratch", "0x340", "Machine scratch", "RW", "`0x00000000`", [
    (31, 0, "mscratch", "RW", "0", "32 read/write bits with no hardware effect."),
 ], "Free storage for the trap handler, typically a pointer to a save area, so that a handler can free one register with `csrrw sp, mscratch, sp`.")

csr("mepc", "0x341", "Machine exception program counter", "RW (WARL)", "`0x00000000`", [
    (31, 2, "mepc", "RW", "0", "Address of the interrupted or faulting instruction (word aligned)."),
    (1, 0, "-", "RO", "0", "Always 0 (`IALIGN = 32`)."),
 ], "Where `MRET` returns. For an interrupt it is the preempted instruction, which has not executed and runs after `MRET`; for ECALL, EBREAK and illegal instructions it is the instruction itself, so a handler that should skip it adds 4.",
 "csrr t1, mepc\naddi t1, t1, 4\ncsrw mepc, t1         # skip the ECALL on return")

csr("mcause", "0x342", "Machine trap cause", "RW", "`0x00000000`", [
    (31, 31, "Interrupt", "RW", "0", "1 if the trap is an interrupt, 0 for an exception."),
    (30, 5, "-", "RW", "0", "Zero when written by hardware."),
    (4, 0, "Code", "RW", "0", "Trap code (below)."),
 ], "Identify the trap source. Codes: interrupt 3 machine software, 7 machine timer, 11 machine external; exception 2 illegal instruction, 3 breakpoint, 11 environment call from M-mode. When several interrupts are pending the priority is external, software, timer.",
 "csrr t0, mcause\nbgez t0, exception     # bit 31 clear: exception")

csr("mtval", "0x343", "Machine trap value", "RW", "`0x00000000`", [
    (31, 0, "mtval", "RW", "0", "Trap-specific information."),
 ], "Illegal instruction (including illegal CSR access): the instruction word. ECALL, EBREAK and interrupts: 0.")

csr("mcycle", "0xB00 / 0xB80", "Cycle counter (low and high halves)", "RW", "`0`", [
    (31, 0, "mcycle[31:0] / mcycle[63:32]", "RW", "0", "`mcycle` (0xB00) holds the low half and `mcycleh` (0xB80) the high half of the 64-bit count."),
 ], "Counts every clock cycle after reset, including stalls, bubbles and debug halt, unless `mcountinhibit.CY` is set. Read-only aliases: `cycle` (`0xC00`) and `cycleh` (`0xC80`).",
 "# 64-bit read without tearing\n1: csrr t1, mcycleh\n   csrr t0, mcycle\n   csrr t2, mcycleh\n   bne  t1, t2, 1b", hdr="mcycle, mcycleh")

csr("minstret", "0xB02 / 0xB82", "Retired-instruction counter (low and high halves)", "RW", "`0`", [
    (31, 0, "minstret[31:0] / minstret[63:32]", "RW", "0", "`minstret` (0xB02) low half, `minstreth` (0xB82) high half."),
 ], "Counts instructions that leave the execute stage without trapping. ECALL, EBREAK, illegal instructions and interrupt-preempted instructions do not count; `MRET` and CSR instructions do. A CSR write to the counter wins over the increment of the same instruction. Read-only aliases: `instret` (`0xC02`) and `instreth` (`0xC82`).",
 "csrr a, minstret\n# ... n instructions ...\ncsrr b, minstret       # b - a = n + 1", hdr="minstret, minstreth")

csr("mhpmcounter3", "0xB03 - 0xB1F / 0xB83 - 0xB9F", "Programmable event counters (low and high halves)", "RW", "`0`", [
    (31, 0, "count[31:0] / count[63:32]", "RW", "0", "`mhpmcounterN` (0xB00 + N) low half and `mhpmcounterNh` (0xB80 + N) high half for N = 3 .. 2 + `HPM_COUNTERS`."),
 ], "Each counter increments in every cycle in which at least one event selected in `mhpmeventN` is active. Counters beyond `HPM_COUNTERS` do not exist: access is an illegal CSR access.",
 None, hdr="mhpmcounter3 ... mhpmcounter31, mhpmcounter3h ... mhpmcounter31h")

csr("mhpmevent3", "0x323 - 0x33F", "Event selectors", "RW (WARL)", "`0x00000000`", [
    (13, 0, "events", "RW", "0", "One bit per event (table in Section 5). Bits above 13 read 0."),
 ], "Select the events counted by `mhpmcounterN`. A selector of 0 holds the counter. Several events selected together count a cycle once.",
 None, hdr="mhpmevent3 ... mhpmevent31")

csr("mcountinhibit", "0x320", "Counter inhibit", "RW (WARL)", "`0x00000000`", [
    (31, 3, "HPM", "RW", "0", "Bit `3 + n` stops `mhpmcounter(3 + n)`; only bits for existing counters are implemented (mask `0x7D` with four counters)."),
    (2, 2, "IR", "RW", "0", "Stops `minstret`."),
    (1, 1, "-", "RO", "0", "Reads 0 (no `time` counter)."),
    (0, 0, "CY", "RW", "0", "Stops `mcycle`."),
 ], "Freeze counters to take an exact measurement or save power in a counter-heavy build. A change takes effect from the cycle after the write.",
 "csrwi mcountinhibit, 1   # stop mcycle\ncsrw   mcountinhibit, x0  # run all counters")

csr("mvendorid", "0xF11", "Vendor id", "RO", "`0`", [(31, 0, "mvendorid", "RO", "0", "Not assigned.")],
    "Identification.")
csr("marchid", "0xF12", "Architecture id", "RO", "`0`", [(31, 0, "marchid", "RO", "0", "Not assigned.")],
    "Identification.")
csr("mimpid", "0xF13", "Implementation id", "RO", "`0x00010000`", [(31, 0, "mimpid", "RO", "`0x00010000`", "Implementation revision 1.0.")],
    "Identification.")
csr("mhartid", "0xF14", "Hart id", "RO", "`HART_ID`", [(31, 0, "mhartid", "RO", "`HART_ID`", "Hart number (parameter; 0 in the SoC).")],
    "Identify the hart in multi-hart code. The core is single-hart.")
csr("mconfigptr", "0xF15", "Configuration pointer", "RO", "`0`", [(31, 0, "mconfigptr", "RO", "0", "No configuration data structure.")],
    "Identification.")


def render_csr_box(c):
    title = c["hdr"] or c["name"]
    out = ["#### %s" % title, "",
           "**%s** &nbsp;|&nbsp; address `%s` &nbsp;|&nbsp; %s &nbsp;|&nbsp; reset %s" % (
               c["title"], c["addr"], c["access"], c["reset"]), ""]
    fields = sorted(c["fields"], key=lambda f: -f[0])
    cols = []
    pos = 31
    for hi, lo, name, *_ in fields:
        if hi < pos:
            cols.append((pos, hi + 1, "0", True))
        cols.append((hi, lo, name, False))
        pos = lo - 1
    if pos >= 0:
        cols.append((pos, 0, "0", True))
    out.append("| " + " | ".join(("%d:%d" % (h, l)) if h != l else str(h) for h, l, _, _ in cols) + " |")
    out.append("|" + "|".join(":-:" for _ in cols) + "|")
    out.append("| " + " | ".join(("0" if res else "**%s**" % n) for _, _, n, res in cols) + " |")
    out += ["", "| Bits | Field | Access | Reset | Description |", "|---|---|---|---|---|"]
    for hi, lo, name, acc, rst, desc in fields:
        out.append("| %s | `%s` | %s | %s | %s |" % (
            ("%d:%d" % (hi, lo)) if hi != lo else str(hi), name, acc, rst, desc))
    out += ["", "**Use.** " + c["use"]]
    if c["code"]:
        out += ["", "```asm", c["code"], "```"]
    out.append("")
    return out


def render_csrs():
    out = []
    for c in CSRS:
        out += render_csr_box(c)
    return "\n".join(out)


BLOCKS = {
    "isa_reference.md": {"instructions": render_instructions},
    "csr_reference.md": {"csr_boxes": render_csrs},
}


def apply(path, name, text):
    begin = "<!-- BEGIN GENERATED: %s -->" % name
    end = "<!-- END GENERATED: %s -->" % name
    old = path.read_text()
    nl = "\r\n" if "\r\n" in old else "\n"
    old = old.replace("\r\n", "\n")
    s, e = old.find(begin), old.find(end)
    if s < 0 or e < 0:
        raise SystemExit("%s: markers for '%s' not found" % (path.name, name))
    new = old[:s + len(begin)] + "\n" + text.rstrip("\n") + "\n" + old[e:]
    return new.replace("\n", nl), old.replace("\n", nl)


def verify_encodings():
    """Assemble every example and compare the fixed fields with the box."""
    items = [i for _, _, g in GROUPS for i in g]
    with tempfile.TemporaryDirectory() as tmp:
        src = Path(tmp) / "t.S"
        src.write_text("\n".join("  " + i["example"] for i in items) + "\n")
        obj = Path(tmp) / "t.o"
        binf = Path(tmp) / "t.bin"
        for cmd in (["riscv64-unknown-elf-gcc", "-march=rv32im_zicsr_zifencei", "-mabi=ilp32",
                     "-c", str(src), "-o", str(obj)],
                    ["riscv64-unknown-elf-objcopy", "-O", "binary", "-j", ".text", str(obj),
                     str(binf)]):
            r = subprocess.run(cmd, capture_output=True, text=True)
            if r.returncode:
                raise SystemExit(r.stderr)
        data = binf.read_bytes()
    if len(data) != 4 * len(items):
        raise SystemExit("an example expanded to several instructions")
    bad = 0
    for n, i in enumerate(items):
        word = int.from_bytes(data[4 * n:4 * n + 4], "little")
        mask, match = mask_match(i["fmt"], i["fixed"])
        if word & mask != match:
            bad += 1
            print("MISMATCH %s: word %08x, box mask %08x match %08x" % (i["mn"], word, mask, match))
    print("verified %d instruction encodings, %d mismatches" % (len(items), bad))
    if bad:
        raise SystemExit(1)


def main():
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--check", action="store_true")
    parser.add_argument("--verify", action="store_true")
    args = parser.parse_args()
    stale = False
    for fname, blocks in BLOCKS.items():
        path = DOCS / fname
        text = path.read_text()
        for name, fn in blocks.items():
            new, old = apply(path, name, fn())
            if new != text:
                stale = True
                if not args.check:
                    path.write_text(new)
                    text = new
                    print("updated", fname, name)
                else:
                    print("out of date:", fname, name)
    if args.check and stale:
        return 1
    if args.verify:
        verify_encodings()
    return 0


if __name__ == "__main__":
    sys.exit(main())
