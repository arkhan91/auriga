#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
"""Run the Auriga benchmark kernels in the emulator and print a result table.

Usage: run_benchmarks.py --build-dir build/4k [--max-cycles N] [--markdown] kernel...

The emulator (emulator/Vauriga) must have been built with the same MEM_KB as the kernels.
"""

import argparse
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
EMULATOR = HERE.parent.parent / "emulator"
RESULT = re.compile(r"BENCH_PASS cycles=(\d+) instret=(\d+) value=([0-9a-fA-F]+)")


def run_one(mem: Path, max_cycles: int):
    proc = subprocess.run(
        [str(EMULATOR / "Vauriga"), "+bench", "+notrace", f"+mem={mem}", f"+max_cycles={max_cycles}"],
        cwd=EMULATOR, capture_output=True, text=True,
    )
    match = RESULT.search(proc.stdout)
    if match:
        return int(match.group(1)), int(match.group(2)), match.group(3), "pass"
    if "BENCH_FAIL" in proc.stdout + proc.stderr:
        return None, None, "", "FAIL (checksum mismatch)"
    return None, None, "", "no result (timeout or crash)"


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--build-dir", required=True, type=Path)
    parser.add_argument("--max-cycles", type=int, default=2_000_000)
    parser.add_argument("--markdown", action="store_true", help="print a Markdown table")
    parser.add_argument("kernels", nargs="+")
    args = parser.parse_args()

    if not (EMULATOR / "Vauriga").exists():
        print("emulator/Vauriga not found: run 'make -C emulator build' first", file=sys.stderr)
        return 2
    marker = EMULATOR / ".mem_kb"
    want = args.build_dir.name.rstrip("k")
    if marker.exists() and marker.read_text().strip() != want:
        print(f"emulator was built with MEM_KB={marker.read_text().strip()} but the kernels use "
              f"{want}: run 'make -C emulator build MEM_KB={want}'", file=sys.stderr)
        return 2

    rows, failed = [], False
    for name in args.kernels:
        mem = (HERE / args.build_dir / f"{name}.mem").resolve()
        cycles, instret, value, status = run_one(mem, args.max_cycles)
        failed |= status != "pass"
        cpi = f"{cycles / instret:.2f}" if cycles and instret else "-"
        rows.append((name, str(cycles or "-"), str(instret or "-"), cpi, value or "-", status))

    header = ("kernel", "cycles", "instret", "CPI", "checksum", "status")
    widths = [max(len(r[i]) for r in rows + [header]) for i in range(len(header))]
    sep = " | " if args.markdown else "  "
    def fmt(row):
        line = sep.join(cell.ljust(w) for cell, w in zip(row, widths))
        return f"| {line} |" if args.markdown else line
    print(fmt(header))
    print("|" + "|".join("-" * (w + 2) for w in widths) + "|" if args.markdown
          else sep.join("-" * w for w in widths))
    for row in rows:
        print(fmt(row))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
