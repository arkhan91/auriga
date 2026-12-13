#!/usr/bin/env python3
"""Expand a Verilator-style filelist into an ordered list of source files.

A filelist is a text file with one path per line. `#` starts a comment, blank
lines are ignored, and `-F <file>` includes another filelist. Paths are relative
to the file that names them, which is how Verilator's `-F` treats them, so the
same lists drive simulation here and the FPGA and ASIC flows of an implementation
repository that checks this one out.

    filelist.py hw/auriga/auriga_sim.f
    filelist.py ../asic/auriga_asic.f --relative-to ../asic

A file listed twice is an error: tools disagree about duplicate modules, so the
lists keep every file once.
"""

from __future__ import annotations

import argparse
import os
import sys
from pathlib import Path


class FilelistError(ValueError):
    """Raised for a missing file, an include loop or a duplicated source."""


def _read(path: Path, seen_lists: tuple[Path, ...]) -> list[Path]:
    path = path.resolve()
    if path in seen_lists:
        raise FilelistError(f"filelist include loop at {path}")
    try:
        text = path.read_text(encoding="utf-8")
    except OSError as error:
        raise FilelistError(f"cannot read filelist {path}: {error}") from error

    files: list[Path] = []
    for number, raw in enumerate(text.splitlines(), 1):
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        if line.startswith("-F"):
            target = line[2:].strip()
            if not target:
                raise FilelistError(f"{path}:{number}: -F needs a file")
            files.extend(_read(path.parent / target, seen_lists + (path,)))
        elif line.startswith("-"):
            raise FilelistError(f"{path}:{number}: unsupported option {line.split()[0]!r}")
        else:
            files.append((path.parent / line).resolve())
    return files


def expand(path: Path) -> list[Path]:
    """Return the sources named by `path`, in order, each existing exactly once."""
    files = _read(Path(path), ())
    seen: set[Path] = set()
    for source in files:
        if source in seen:
            raise FilelistError(f"{source} is listed more than once")
        seen.add(source)
        if not source.is_file():
            raise FilelistError(f"missing source file {source}")
    return files


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("filelist", type=Path)
    parser.add_argument("--relative-to", type=Path, help="print paths relative to this directory")
    args = parser.parse_args(argv)
    try:
        files = expand(args.filelist)
    except FilelistError as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    for source in files:
        if args.relative_to:
            print(Path(os.path.relpath(source, args.relative_to.resolve())).as_posix())
        else:
            print(source.as_posix())
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
