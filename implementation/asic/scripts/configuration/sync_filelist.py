#!/usr/bin/env python3
"""Keep VERILOG_FILES in config.json equal to the ASIC filelist.

    sync_filelist.py            rewrite the VERILOG_FILES block of config.json
    sync_filelist.py --check    fail if config.json is out of step with the list

LibreLane reads a JSON list, the rest of the project reads filelists; this makes
the filelist the single source of truth.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import sys
from pathlib import Path

ASIC_DIR = Path(__file__).resolve().parents[2]
REPO = ASIC_DIR.parents[1]
sys.path.insert(0, str(REPO / "tools" / "filelist"))

from filelist import FilelistError, expand  # noqa: E402

CONFIG = ASIC_DIR / "config.json"
FILELIST = ASIC_DIR / "auriga_asic.f"
BLOCK = re.compile(r'("VERILOG_FILES"\s*:\s*)\[.*?\]', re.DOTALL)


def expected_entries() -> list[str]:
    return [
        "dir::" + Path(os.path.relpath(path, ASIC_DIR)).as_posix()
        for path in expand(FILELIST)
    ]


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args(argv)
    try:
        expected = expected_entries()
    except FilelistError as error:
        print(f"ERROR: {error}", file=sys.stderr)
        return 1

    text = CONFIG.read_text(encoding="utf-8")
    current = json.loads(text).get("VERILOG_FILES")
    if args.check:
        if current != expected:
            missing = [e for e in expected if e not in (current or [])]
            extra = [e for e in (current or []) if e not in expected]
            print(
                "ERROR: VERILOG_FILES in config.json does not match auriga_asic.f "
                f"(missing {missing}, extra {extra}, or order differs); "
                "run make sync-filelist",
                file=sys.stderr,
            )
            return 1
        return 0

    block = '"VERILOG_FILES": [\n' + ",\n".join(f'    "{entry}"' for entry in expected) + "\n  ]"
    updated = BLOCK.sub(lambda match: block, text, count=1)
    if updated != text:
        CONFIG.write_text(updated, encoding="utf-8", newline="\n")
        print(f"Updated VERILOG_FILES in {CONFIG.name} ({len(expected)} files)")
    else:
        print("VERILOG_FILES already up to date")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
