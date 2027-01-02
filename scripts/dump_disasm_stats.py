#!/usr/bin/env python3
"""Size and instruction-mix report for compiled firmware ELF files.

For each ELF: .text/.rodata/.data/.bss sizes, how full each memory is, the stack
room below `_stack_top`, the largest functions and a static instruction mix
(counts in the binary, not executed counts).

    dump_disasm_stats.py sw/simple/core_smoke.elf sw/simple/soc_tcm.elf
    dump_disasm_stats.py build/32k/qsort.elf --region imem:0:0x8000 --region dmem:0x8000:0x8000

Memories come from hw/auriga/data/auriga_soc.json unless --region is given.
Needs the RISC-V binutils (objdump, nm); set --cross or CROSS_COMPILE.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
DEFAULT_SOC = REPO / "hw/auriga/data/auriga_soc.json"
MEMORY_MODULES = {"tlul_rom", "tlul_ram", "tlul_tcm", "auriga_core_tcm"}

CATEGORIES = {
    "alu": "add addi sub and andi or ori xor xori sll slli srl srli sra srai slt slti sltu sltiu lui auipc",
    "load": "lb lh lw lbu lhu",
    "store": "sb sh sw",
    "branch": "beq bne blt bge bltu bgeu",
    "jump": "jal jalr",
    "mul": "mul mulh mulhsu mulhu",
    "div": "div divu rem remu",
    "system": "csrrw csrrs csrrc csrrwi csrrsi csrrci ecall ebreak mret wfi fence fence.i",
}
CATEGORY_OF = {mnemonic: name for name, words in CATEGORIES.items() for mnemonic in words.split()}

SECTION = re.compile(
    r"^\s*\d+\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+[0-9a-f]+\s+\S+\s*\n\s+(.+)$", re.M
)
INSTRUCTION = re.compile(r"^\s*[0-9a-f]+:\s+(\S+)")


@dataclass(frozen=True)
class Section:
    name: str
    size: int
    vma: int
    lma: int
    flags: frozenset[str]

    @property
    def kind(self) -> str | None:
        """text, rodata, data, bss, or None for sections that use no memory."""
        if "ALLOC" not in self.flags:
            return None
        if "CODE" in self.flags:
            return "text"
        if "LOAD" not in self.flags:
            return "bss"
        return "rodata" if "READONLY" in self.flags else "data"


def parse_sections(text: str) -> list[Section]:
    """Read `objdump -h`."""
    return [
        Section(name, int(size, 16), int(vma, 16), int(lma, 16), frozenset(f.strip() for f in flags.split(",")))
        for name, size, vma, lma, flags in SECTION.findall(text)
    ]


def parse_symbols(text: str) -> dict[str, tuple[int, int, str]]:
    """Read `nm -S`: {name: (address, size, type)}."""
    symbols = {}
    for line in text.splitlines():
        parts = line.split()
        if len(parts) == 4:
            symbols[parts[3]] = (int(parts[0], 16), int(parts[1], 16), parts[2])
        elif len(parts) == 3:
            symbols[parts[2]] = (int(parts[0], 16), 0, parts[1])
    return symbols


def instruction_mix(disassembly: str) -> dict[str, int]:
    mix = {name: 0 for name in (*CATEGORIES, "other")}
    for line in disassembly.splitlines():
        match = INSTRUCTION.match(line)
        if match:
            mnemonic = match[1]
            mnemonic = mnemonic[2:] if mnemonic.startswith("c.") else mnemonic
            mix[CATEGORY_OF.get(mnemonic, "other")] += 1
    return mix


def soc_regions(path: Path) -> list[tuple[str, int, int]]:
    config = json.loads(path.read_text(encoding="utf-8"))
    memories = [s for s in config["slaves"] if s.get("module") in MEMORY_MODULES]
    memories += config.get("core_local_memories", [])
    return sorted(
        ((m["name"], int(str(m["base"]), 0), int(str(m["size"]), 0)) for m in memories), key=lambda r: r[1]
    )


def region_argument(text: str) -> tuple[str, int, int]:
    name, base, size = text.split(":")
    return name, int(base, 0), int(size, 0)


def analyse(
    sections: list[Section], symbols: dict, disassembly: str, regions: list[tuple[str, int, int]], top: int
) -> dict:
    allocated = [s for s in sections if s.kind and s.size]
    sizes = {kind: sum(s.size for s in allocated if s.kind == kind) for kind in ("text", "rodata", "data", "bss")}

    # Bytes each memory holds: run addresses, plus load images kept elsewhere.
    ranges = [(s.vma, s.vma + s.size) for s in allocated]
    ranges += [(s.lma, s.lma + s.size) for s in allocated if s.kind != "bss" and s.lma != s.vma]
    memories = []
    for name, base, size in regions:
        inside = [(max(lo, base), min(hi, base + size)) for lo, hi in ranges if lo < base + size and hi > base]
        if inside:
            used, end = 0, base
            for lo, hi in sorted(inside):
                used += max(0, hi - max(lo, end))
                end = max(end, hi)
            memories.append(
                {"region": name, "size": size, "used": used, "free": base + size - end,
                 "percent": round(100.0 * used / size, 1)}
            )
    outside = sorted(
        {s.name for s in allocated if not any(b <= s.vma and s.vma + s.size <= b + z for _, b, z in regions)}
    )

    stack = None
    if "_stack_top" in symbols:
        stack_top = symbols["_stack_top"][0]
        region = next((r for r in regions if r[1] < stack_top <= r[1] + r[2]), None)
        low = region[1] if region else 0
        static_end = max((s.vma + s.size for s in allocated if low <= s.vma < stack_top), default=low)
        stack = {
            "top": f"0x{stack_top:08X}",
            "region": region[0] if region else None,
            "headroom": stack_top - static_end,
        }

    functions = sorted(
        ((size, name) for name, (_, size, kind) in symbols.items() if kind.lower() == "t" and size),
        reverse=True,
    )[:top]
    return {
        "sizes": sizes,
        "memories": memories,
        "outside_regions": outside,
        "stack": stack,
        "largest_functions": [{"name": name, "bytes": size} for size, name in functions],
        "instruction_mix": instruction_mix(disassembly),
    }


def render_text(name: str, report: dict) -> str:
    sizes = report["sizes"]
    out = [name, "  sections: " + "  ".join(f"{kind} {sizes[kind]}" for kind in sizes) + " bytes"]
    for m in report["memories"]:
        out.append(
            f"  {m['region']:<10} {m['used']:>7} of {m['size']:>7} bytes used ({m['percent']:5.1f}%), "
            f"{m['free']} free above the image"
        )
    if report["outside_regions"]:
        out.append(f"  outside every memory region: {', '.join(report['outside_regions'])}")
    stack = report["stack"]
    if stack:
        warning = "  WARNING: static data reaches the stack" if stack["headroom"] <= 0 else ""
        out.append(
            f"  stack: top {stack['top']} in {stack['region'] or 'no region'}, {stack['headroom']} bytes headroom{warning}"
        )
    if report["largest_functions"]:
        out.append("  largest: " + ", ".join(f"{f['name']} {f['bytes']}" for f in report["largest_functions"]))
    mix = report["instruction_mix"]
    total = sum(mix.values())
    out.append(f"  instructions: {total} (static)")
    for category, count in mix.items():
        if count:
            share = 100.0 * count / total
            out.append(f"    {category:<7} {count:>6}  {share:5.1f}%  {'#' * round(share / 2)}")
    return "\n".join(out)


def render_markdown(reports: dict[str, dict]) -> str:
    kinds = ("text", "rodata", "data", "bss")
    categories = (*CATEGORIES, "other")
    out = [
        "| ELF | " + " | ".join(kinds) + " | stack headroom |",
        "| :--- " + "| ---: " * (len(kinds) + 1) + "|",
    ]
    for name, report in reports.items():
        stack = report["stack"]
        out.append(
            f"| `{name}` | " + " | ".join(str(report["sizes"][k]) for k in kinds)
            + f" | {stack['headroom'] if stack else '-'} |"
        )
    out += ["", "| ELF | " + " | ".join(categories) + " |", "| :--- " + "| ---: " * len(categories) + "|"]
    for name, report in reports.items():
        out.append(f"| `{name}` | " + " | ".join(str(report["instruction_mix"][c]) for c in categories) + " |")
    return "\n".join(out)


def run(command: list[str]) -> str:
    result = subprocess.run(command, capture_output=True, text=True)
    if result.returncode:
        raise RuntimeError(f"{' '.join(command)}: {result.stderr.strip()}")
    return result.stdout


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("elf", type=Path, nargs="+")
    parser.add_argument("--cross", default=os.environ.get("CROSS_COMPILE", "riscv64-unknown-elf-"))
    parser.add_argument("--soc", type=Path, default=DEFAULT_SOC, help="SoC JSON that names the memories")
    parser.add_argument("--region", type=region_argument, action="append", metavar="NAME:BASE:SIZE",
                        help="memory region (repeatable); replaces the SoC memories")
    parser.add_argument("--top", type=int, default=5, help="largest functions to list (default 5)")
    parser.add_argument("--format", choices=("table", "md", "json"), default="table")
    args = parser.parse_args(argv)

    objdump, nm = f"{args.cross}objdump", f"{args.cross}nm"
    if not shutil.which(objdump):
        print(f"error: {objdump} not found (set --cross or CROSS_COMPILE)", file=sys.stderr)
        return 2
    try:
        regions = args.region or soc_regions(args.soc)
        reports = {}
        for elf in args.elf:
            sections = parse_sections(run([objdump, "-h", str(elf)]))
            symbols = parse_symbols(run([nm, "-S", str(elf)]))
            disassembly = run([objdump, "-d", "-M", "no-aliases", "--no-show-raw-insn", str(elf)])
            reports[elf.as_posix()] = analyse(sections, symbols, disassembly, regions, args.top)
    except (OSError, ValueError, RuntimeError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1

    if args.format == "json":
        print(json.dumps(reports, indent=2))
    elif args.format == "md":
        print(render_markdown(reports))
    else:
        print("\n\n".join(render_text(name, report) for name, report in reports.items()))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
