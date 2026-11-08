#!/usr/bin/env python3
"""Run Verible lint on the RTL declared for the Auriga SoC implementation."""

import argparse
import json
import shutil
import subprocess
import sys
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
CONFIG_PATH = ROOT / "implementation" / "asic" / "config.json"


def load_rtl_sources() -> list[Path]:
    try:
        config = json.loads(CONFIG_PATH.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as error:
        raise ValueError(f"cannot read {CONFIG_PATH}: {error}") from error

    entries = config.get("VERILOG_FILES")
    if not isinstance(entries, list) or not entries:
        raise ValueError("VERILOG_FILES must be a non-empty list")

    sources = []
    for entry in entries:
        if not isinstance(entry, str) or not entry.startswith("dir::"):
            raise ValueError(f"unsupported RTL source entry: {entry!r}")
        source = (CONFIG_PATH.parent / entry.removeprefix("dir::")).resolve()
        if not source.is_file():
            raise ValueError(f"RTL source does not exist: {source}")
        sources.append(source)
    return sources


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--verible", default="verible-verilog-lint")
    parser.add_argument(
        "--check",
        action="store_true",
        help="validate and count configured RTL sources without running Verible",
    )
    args = parser.parse_args()

    try:
        sources = load_rtl_sources()
    except ValueError as error:
        print(f"ERROR: {error}", file=sys.stderr)
        return 2

    if args.check:
        print(f"RTL source list OK: {len(sources)} files from {CONFIG_PATH}")
        return 0

    executable = shutil.which(args.verible)
    if executable is None:
        print(
            f"ERROR: cannot find Verible executable {args.verible!r}; "
            "install Verible or pass VERIBLE=/path/to/verible-verilog-lint",
            file=sys.stderr,
        )
        return 2

    print(f"Running Verible on {len(sources)} RTL files")
    try:
        result = subprocess.run(
            [executable, "--lint_fatal", "--parse_fatal", *map(str, sources)],
            cwd=ROOT,
            check=False,
        )
    except OSError as error:
        print(f"ERROR: failed to start Verible: {error}", file=sys.stderr)
        return 2
    return result.returncode


if __name__ == "__main__":
    raise SystemExit(main())
