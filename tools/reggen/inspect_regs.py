#!/usr/bin/env python3
"""Print register maps and field descriptions from *_regs.json files.

    inspect_regs.py hw/peripherals/uart/data/uart_regs.json
    inspect_regs.py hw/system/data/syscon_regs.json --search reset --base 0xF0000000
    inspect_regs.py hw/dma/data/dma_regs.json --format md
"""

from __future__ import annotations

import argparse
import json
import sys
from dataclasses import replace
from pathlib import Path

from gen_regs import address_text, markdown_registers
from regspec import Peripheral, Register, RegSpecError, load


def matches(text: str, *candidates: str) -> bool:
    return any(text in candidate.lower() for candidate in candidates)


def select(spec: Peripheral, reg_name: str | None, search: str | None) -> tuple[Register, ...]:
    """Registers to show. A search hit on a field keeps only the matching fields."""
    selected = []
    for reg in spec.registers:
        if reg_name and reg.name.lower() != reg_name.lower():
            continue
        if search:
            needle = search.lower()
            if not matches(needle, reg.name, reg.description):
                fields = tuple(f for f in reg.fields if matches(needle, f.name, f.description))
                if not fields:
                    continue
                reg = replace(reg, fields=fields)
        selected.append(reg)
    return tuple(selected)


def render_table(spec: Peripheral, registers: tuple[Register, ...], base: int | None) -> str:
    rows = [("ADDRESS" if base is not None else "OFFSET", "NAME", "ACCESS", "RESET", "DESCRIPTION")]
    for reg in registers:
        name = f"{reg.name}[{reg.count}]" if reg.count > 1 else reg.name
        digits = 8 if base is not None else 3
        rows.append((address_text(reg, base or 0, digits), name, reg.access, f"0x{reg.reset:08X}", reg.description))
        for f in sorted(reg.fields, key=lambda field: field.lsb):
            rows.append((f"  [{f.bits}]", f"  .{f.name}", f.access, f"{f.reset:#x}", f.description))
    widths = [max(len(row[column]) for row in rows) for column in range(4)]
    lines = [f"Peripheral: {spec.name} - {spec.description}"]
    for row in rows:
        lines.append("  ".join(cell.ljust(width) for cell, width in zip(row, widths)) + "  " + row[4])
    return "\n".join(line.rstrip() for line in lines)


def render_markdown(spec: Peripheral, registers: tuple[Register, ...], base: int | None) -> str:
    title = f"# {spec.name} Registers"
    if base is not None:
        title += f" (base `0x{base:08X}`)"
    return "\n".join([title, "", *markdown_registers(registers, base)])


def render_json(spec: Peripheral, registers: tuple[Register, ...], base: int | None) -> str:
    result = []
    for reg in registers:
        entry = {
            "name": reg.name,
            "offset": f"0x{reg.offset:03X}",
            "access": reg.access,
            "reset": f"0x{reg.reset:08X}",
            "description": reg.description,
        }
        if base is not None:
            entry["address"] = f"0x{base + reg.offset:08X}"
        if reg.count > 1:
            entry["count"] = reg.count
            entry["stride"] = reg.stride
        entry["fields"] = [
            {"name": f.name, "bits": f.bits, "access": f.access, "reset": f"{f.reset:#x}", "description": f.description}
            for f in reg.fields
        ]
        result.append(entry)
    document = {"peripheral": spec.name, "description": spec.description, "registers": result}
    if base is not None:
        document["base"] = f"0x{base:08X}"
    return json.dumps(document, indent=2)


RENDERERS = {"table": render_table, "md": render_markdown, "json": render_json}


def address(text: str) -> int:
    value = int(text, 0)
    if not 0 <= value <= 0xFFFF_FFFF:
        raise ValueError(text)
    return value


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("regs_json", type=Path)
    parser.add_argument("--reg", help="show one register (case-insensitive)")
    parser.add_argument("--search", help="show registers and fields whose name or description contains TEXT")
    parser.add_argument("--format", choices=sorted(RENDERERS), default="table")
    parser.add_argument("--base", type=address, metavar="0x...", help="peripheral base; show absolute addresses")
    args = parser.parse_args(argv)

    try:
        spec = load(args.regs_json)
    except RegSpecError as error:
        print(error, file=sys.stderr)
        return 1
    if args.base is not None and args.base + spec.registers[-1].offsets[-1] > 0xFFFF_FFFF:
        parser.error("--base puts registers beyond the 32-bit address space")
    registers = select(spec, args.reg, args.search)
    if not registers:
        print("no matching register", file=sys.stderr)
        return 1
    # Descriptions may contain characters a legacy console code page cannot print.
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(errors="replace")
    print(RENDERERS[args.format](spec, registers, args.base))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
