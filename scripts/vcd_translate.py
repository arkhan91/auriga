#!/usr/bin/env python3
"""Translate Auriga VCD values or arbitrary GTKWave filter input.

With no ``--vcd`` argument the script is a GTKWave translate-process filter:
GTKWave writes one vector value per line and this process writes its decoded
representation.  ``--vcd`` mode reads a named signal directly from a VCD file.
"""

from __future__ import annotations

import argparse
import re
import sys
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable, Iterator, TextIO


REGISTER_NAMES = (
    "zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2",
    "s0", "s1", "a0", "a1", "a2", "a3", "a4", "a5",
    "a6", "a7", "s2", "s3", "s4", "s5", "s6", "s7",
    "s8", "s9", "s10", "s11", "t3", "t4", "t5", "t6",
)

CSR_NAMES = {
    0x300: "mstatus",
    0x301: "misa",
    0x304: "mie",
    0x305: "mtvec",
    0x320: "mcountinhibit",
    0x340: "mscratch",
    0x341: "mepc",
    0x342: "mcause",
    0x343: "mtval",
    0x344: "mip",
    0xB00: "mcycle",
    0xB02: "minstret",
    0xB80: "mcycleh",
    0xB82: "minstreth",
    0xC00: "cycle",
    0xC02: "instret",
    0xC80: "cycleh",
    0xC82: "instreth",
    0xF11: "mvendorid",
    0xF12: "marchid",
    0xF13: "mimpid",
    0xF14: "mhartid",
    0xF15: "mconfigptr",
}

MODES = ("instruction", "hex", "unsigned", "signed", "ascii", "register")


@dataclass(frozen=True)
class VcdSignal:
    reference: str
    identifier: str
    width: int


@dataclass(frozen=True)
class VcdChange:
    timestamp: int
    value: int | None
    raw: str


def sign_extend(value: int, bits: int) -> int:
    """Interpret the low ``bits`` of value as a two's-complement integer."""
    sign = 1 << (bits - 1)
    value &= (1 << bits) - 1
    return value - (1 << bits) if value & sign else value


def reg(number: int, numeric: bool = False) -> str:
    return f"x{number}" if numeric else REGISTER_NAMES[number]


def csr(number: int) -> str:
    return CSR_NAMES.get(number, f"0x{number:03x}")


def parse_value(text: str, base: int = 16) -> tuple[int | None, int]:
    """Parse a GTKWave hexadecimal value or a VCD binary vector."""
    value = text.strip()
    if base == 16:
        value = re.sub(r"^(?:0x|\$)", "", value, flags=re.IGNORECASE)
        pattern, width = r"[0-9a-fxz]+", len(value) * 4
    elif base == 2:
        value = value.removeprefix("b").removeprefix("B")
        pattern, width = r"[01xz]+", len(value)
    else:
        raise ValueError(f"unsupported base {base}")
    if not re.fullmatch(pattern, value, flags=re.IGNORECASE):
        raise ValueError(f"unsupported vector value {text!r}")
    if "x" in value.lower() or "z" in value.lower():
        return None, width
    return int(value, base), width


def format_value(value: int | None, width: int, mode: str) -> str:
    if value is None:
        return "X"
    value &= (1 << width) - 1
    digits = max(1, (width + 3) // 4)
    if mode == "hex":
        return f"0x{value:0{digits}x}"
    if mode == "unsigned":
        return str(value)
    if mode == "signed":
        return str(sign_extend(value, width))
    if mode == "ascii":
        data = value.to_bytes((width + 7) // 8, "little")
        return repr("".join(chr(byte) if 32 <= byte < 127 else "." for byte in data))
    if mode == "register":
        return reg(value, numeric=False) if value < 32 else f"x{value}"
    raise ValueError(f"unsupported generic format {mode!r}")


def disassemble(word: int | None, numeric_registers: bool = False) -> str:
    """Disassemble one RV32I/M/Zicsr/Xauriga instruction word."""
    if word is None:
        return "X"
    inst = word & 0xFFFFFFFF
    opcode = inst & 0x7F
    rd_number = (inst >> 7) & 0x1F
    funct3 = (inst >> 12) & 0x7
    rs1_number = (inst >> 15) & 0x1F
    rs2_number = (inst >> 20) & 0x1F
    funct7 = (inst >> 25) & 0x7F
    rd = reg(rd_number, numeric_registers)
    rs1 = reg(rs1_number, numeric_registers)
    rs2 = reg(rs2_number, numeric_registers)
    unknown = f"illegal 0x{inst:08x}"

    if opcode == 0x37:
        return f"lui {rd}, 0x{inst >> 12:05x}"
    if opcode == 0x17:
        return f"auipc {rd}, 0x{inst >> 12:05x}"
    if opcode == 0x6F:
        imm = sign_extend(
            ((inst >> 31) << 20)
            | (((inst >> 12) & 0xFF) << 12)
            | (((inst >> 20) & 1) << 11)
            | (((inst >> 21) & 0x3FF) << 1),
            21,
        )
        if rd_number == 0:
            return f"j {imm}"
        return f"jal {rd}, {imm}"
    if opcode == 0x67:
        if funct3 != 0:
            return unknown
        imm = sign_extend(inst >> 20, 12)
        if rd_number == 0 and rs1_number == 1 and imm == 0:
            return "ret"
        return f"jalr {rd}, {imm}({rs1})"
    if opcode == 0x63:
        names = {0: "beq", 1: "bne", 4: "blt", 5: "bge", 6: "bltu", 7: "bgeu"}
        if funct3 not in names:
            return unknown
        imm = sign_extend(
            ((inst >> 31) << 12)
            | (((inst >> 7) & 1) << 11)
            | (((inst >> 25) & 0x3F) << 5)
            | (((inst >> 8) & 0xF) << 1),
            13,
        )
        return f"{names[funct3]} {rs1}, {rs2}, {imm}"
    if opcode == 0x03:
        names = {0: "lb", 1: "lh", 2: "lw", 4: "lbu", 5: "lhu"}
        if funct3 not in names:
            return unknown
        return f"{names[funct3]} {rd}, {sign_extend(inst >> 20, 12)}({rs1})"
    if opcode == 0x23:
        names = {0: "sb", 1: "sh", 2: "sw"}
        if funct3 not in names:
            return unknown
        imm = sign_extend(((inst >> 25) << 5) | rd_number, 12)
        return f"{names[funct3]} {rs2}, {imm}({rs1})"
    if opcode == 0x13:
        names = {0: "addi", 2: "slti", 3: "sltiu", 4: "xori", 6: "ori", 7: "andi"}
        if funct3 in names:
            if inst == 0x00000013:
                return "nop"
            return f"{names[funct3]} {rd}, {rs1}, {sign_extend(inst >> 20, 12)}"
        shamt = rs2_number
        if funct3 == 1 and funct7 == 0:
            return f"slli {rd}, {rs1}, {shamt}"
        if funct3 == 5 and funct7 in (0, 0x20):
            name = "srli" if funct7 == 0 else "srai"
            return f"{name} {rd}, {rs1}, {shamt}"
        return unknown
    if opcode == 0x33:
        base_names = {
            0: "add", 1: "sll", 2: "slt", 3: "sltu",
            4: "xor", 5: "srl", 6: "or", 7: "and",
        }
        m_names = {
            0: "mul", 1: "mulh", 2: "mulhsu", 3: "mulhu",
            4: "div", 5: "divu", 6: "rem", 7: "remu",
        }
        if funct7 == 1:
            name = m_names[funct3]
        elif funct7 == 0 or (funct7 == 0x20 and funct3 in (0, 5)):
            name = "sub" if funct7 == 0x20 and funct3 == 0 else (
                "sra" if funct7 == 0x20 else base_names[funct3]
            )
        else:
            return unknown
        return f"{name} {rd}, {rs1}, {rs2}"
    if opcode == 0x0F:
        if funct3 == 0:
            return "fence"
        if funct3 == 1:
            return "fence.i"
        return unknown
    if opcode == 0x73:
        system = {
            0x00000073: "ecall",
            0x00100073: "ebreak",
            0x30200073: "mret",
            0x10500073: "wfi",
        }
        if inst in system:
            return system[inst]
        names = {1: "csrrw", 2: "csrrs", 3: "csrrc", 5: "csrrwi", 6: "csrrsi", 7: "csrrci"}
        if funct3 not in names:
            return unknown
        address = inst >> 20
        source = str(rs1_number) if funct3 >= 5 else rs1
        return f"{names[funct3]} {rd}, {csr(address)}, {source}"
    if opcode == 0x0B:
        names = ("aur.abs", "aur.min", "aur.max", "aur.minu",
                 "aur.maxu", "aur.clz", "aur.cnt", "aur.rev8")
        unary = funct3 in (0, 5, 6, 7)
        if funct7 != 0 or (unary and rs2_number != 0):
            return unknown
        operands = f"{rd}, {rs1}" if unary else f"{rd}, {rs1}, {rs2}"
        return f"{names[funct3]} {operands}"
    return unknown


def translate_text(text: str, mode: str, numeric_registers: bool) -> str:
    value, width = parse_value(text)
    if mode == "instruction":
        return disassemble(value, numeric_registers)
    return format_value(value, width, mode)


def filter_stream(stream: TextIO, mode: str, numeric_registers: bool) -> Iterator[str]:
    for line in stream:
        text = line.strip()
        if not text:
            yield ""
            continue
        try:
            yield translate_text(text, mode, numeric_registers)
        except ValueError:
            yield f"invalid: {text}"


def read_vcd_header(stream: TextIO) -> list[VcdSignal]:
    scopes: list[str] = []
    signals: list[VcdSignal] = []
    for line in stream:
        tokens = line.split()
        if not tokens:
            continue
        if tokens[0] == "$scope" and len(tokens) >= 3:
            scopes.append(tokens[2])
        elif tokens[0] == "$upscope":
            if scopes:
                scopes.pop()
        elif tokens[0] == "$var" and len(tokens) >= 5:
            signals.append(VcdSignal(
                reference=".".join([*scopes, tokens[4].split("[", 1)[0]]),
                identifier=tokens[3],
                width=int(tokens[2]),
            ))
        elif tokens[0] == "$enddefinitions":
            return signals
    raise ValueError("VCD header is missing $enddefinitions")


def select_signal(signals: Iterable[VcdSignal], requested: str) -> VcdSignal:
    matches = [signal for signal in signals if signal.reference == requested]
    if not matches:
        matches = [signal for signal in signals if signal.reference.endswith("." + requested)]
    identifiers = {signal.identifier for signal in matches}
    if not identifiers:
        choices = "\n".join(signal.reference for signal in signals)
        raise ValueError(f"signal {requested!r} was not found; available signals:\n{choices}")
    if len({signal.reference for signal in matches}) > 1:
        names = ", ".join(sorted({signal.reference for signal in matches}))
        raise ValueError(f"signal {requested!r} is ambiguous: {names}")
    return next(signal for signal in matches if signal.identifier in identifiers)


def vcd_changes(path: Path, signal_name: str) -> Iterator[VcdChange]:
    with path.open("r", encoding="utf-8", errors="replace") as stream:
        signals = read_vcd_header(stream)
        selected = select_signal(signals, signal_name)
        timestamp = 0
        for line in stream:
            text = line.strip()
            if not text:
                continue
            if text.startswith("#"):
                timestamp = int(text[1:])
                continue
            if text[0] in "bB":
                parts = text.split()
                if len(parts) == 2 and parts[1] == selected.identifier:
                    value, _ = parse_value(parts[0], base=2)
                    yield VcdChange(timestamp, value, parts[0])
            elif text[0] in "01xXzZ" and text[1:] == selected.identifier:
                value = None if text[0].lower() in ("x", "z") else int(text[0])
                yield VcdChange(timestamp, value, text[0])


def list_vcd_signals(path: Path) -> None:
    with path.open("r", encoding="utf-8", errors="replace") as stream:
        signals = read_vcd_header(stream)
    for reference in dict.fromkeys(signal.reference for signal in signals):
        print(reference)


def print_vcd_changes(path: Path, signal: str, mode: str, numeric_registers: bool) -> None:
    with path.open("r", encoding="utf-8", errors="replace") as stream:
        signals = read_vcd_header(stream)
    selected = select_signal(signals, signal)
    width = selected.width
    for change in vcd_changes(path, signal):
        decoded = (
            disassemble(change.value, numeric_registers)
            if mode == "instruction"
            else format_value(change.value, width, mode)
        )
        print(f"{change.timestamp}\t{change.raw[1:] if change.raw[:1] in 'bB' else change.raw}\t{decoded}")


def argument_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        description=__doc__,
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog=(
            "GTKWave examples:\n"
            "  python3 vcd_translate.py --mode instruction\n"
            "  python3 vcd_translate.py --mode signed\n\n"
            "Offline VCD example:\n"
            "  python3 vcd_translate.py --vcd trace.vcd "
            "--signal TOP.auriga_harness.u_core.instruction --mode instruction"
        ),
    )
    parser.add_argument("--mode", choices=MODES, default="instruction",
                        help="translation mode (default: instruction)")
    parser.add_argument("--numeric-registers", action="store_true",
                        help="print x0..x31 instead of RISC-V ABI register names")
    parser.add_argument("--vcd", type=Path, help="read transitions directly from this VCD")
    parser.add_argument("--signal", help="full or suffix-matched VCD signal reference")
    parser.add_argument("--list-signals", action="store_true",
                        help="with --vcd, list its hierarchical signal references")
    return parser


def main(argv: list[str] | None = None) -> int:
    args = argument_parser().parse_args(argv)
    if args.list_signals and args.vcd is None:
        raise SystemExit("--list-signals requires --vcd")
    if args.list_signals:
        list_vcd_signals(args.vcd)
        return 0
    if args.vcd is not None:
        if args.signal is None:
            raise SystemExit("--signal is required with --vcd")
        print_vcd_changes(args.vcd, args.signal, args.mode, args.numeric_registers)
        return 0
    for output in filter_stream(sys.stdin, args.mode, args.numeric_registers):
        print(output, flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
