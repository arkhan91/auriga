#!/usr/bin/env python3
"""Turn Verilator coverage data into an HTML report with a test ranking.

    coverage_html.py --out results/coverage_html results/*.coverage.dat

Merges the data files with verilator_coverage, writes index.html (per-file line
and branch/toggle coverage, plus the tests ranked by what each one adds) and one
annotated page per source file. Needs no lcov/genhtml.
"""

from __future__ import annotations

import argparse
import fnmatch
import html
import os
import re
import subprocess
import sys
import tempfile
from dataclasses import dataclass, field
from pathlib import Path

RANK_ROW = re.compile(r'^\s*(\d+),\s*(\d+),\s*(\d+),\s*"(.*)"\s*$')
DATA_FILE = re.compile(rb"^C '\x01f\x02([^\x01]*)")

STYLE = """<style>
body{font-family:sans-serif;margin:1.5em}table{border-collapse:collapse}
td,th{border:1px solid #ccc;padding:2px 8px;text-align:right}td.name,th.name{text-align:left}
pre{margin:0}.src td{border:0;border-bottom:1px solid #eee;font-family:monospace;vertical-align:top}
.hit{background:#dfd}.miss{background:#fdd}.partial{background:#ffd}
.low{background:#fdd}.mid{background:#ffd}.high{background:#dfd}
</style>"""


@dataclass
class SourceCoverage:
    path: str
    lines: dict[int, int] = field(default_factory=dict)
    points: dict[int, list[tuple[str, int]]] = field(default_factory=dict)

    def totals(self) -> tuple[int, int, int, int]:
        """(lines hit, lines, branch/toggle points hit, points)."""
        points = [count for entries in self.points.values() for _, count in entries]
        return (
            sum(1 for count in self.lines.values() if count),
            len(self.lines),
            sum(1 for count in points if count),
            len(points),
        )


def parse_info(text: str) -> list[SourceCoverage]:
    """Read the lcov tracefile written by `verilator_coverage --write-info`."""
    files: dict[str, SourceCoverage] = {}
    current: SourceCoverage | None = None
    for line in text.splitlines():
        key, _, value = line.partition(":")
        if key == "SF":
            current = files.setdefault(value, SourceCoverage(value))
        elif key == "DA" and current:
            number, count = value.split(",")[:2]
            current.lines[int(number)] = int(count)
        elif key == "BRDA" and current:
            number, _, rest = value.split(",", 2)
            name, count = rest.rsplit(",", 1)
            current.points.setdefault(int(number), []).append((name, 0 if count == "-" else int(count)))
    return sorted(files.values(), key=lambda source: source.path)


def parse_rank(text: str) -> list[tuple[int, int, int, str]]:
    """(rank, rank points, points covered, file); rank 0 means the test adds nothing."""
    rows = []
    for line in text.splitlines():
        match = RANK_ROW.match(line)
        if match:
            covered, rank, rank_points, name = match.groups()
            rows.append((int(rank), int(rank_points), int(covered), name))
    return sorted(rows, key=lambda row: (row[0] == 0, row[0], row[3]))


def _percent(hit: int, total: int) -> str:
    if not total:
        return '<td>-</td>'
    value = 100.0 * hit / total
    level = "high" if value >= 90 else "mid" if value >= 60 else "low"
    return f'<td class="{level}">{value:.1f}% ({hit}/{total})</td>'


def _page(title: str, body: list[str]) -> str:
    return "\n".join(
        ["<!DOCTYPE html>", '<meta charset="utf-8">', f"<title>{html.escape(title)}</title>", STYLE,
         f"<h1>{html.escape(title)}</h1>", *body, ""]
    )


def source_page(source: SourceCoverage) -> str:
    path = Path(source.path)
    if path.is_file():
        text = path.read_text(encoding="utf-8", errors="replace").splitlines()
    else:
        text = []
    rows = ['<p><a href="index.html">summary</a></p>', '<table class="src">']
    last = max([len(text), *source.lines, *source.points])
    for number in range(1, last + 1):
        code = text[number - 1] if number <= len(text) else ""
        points = source.points.get(number, [])
        count = source.lines.get(number)
        missed = [name for name, hits in points if not hits]
        state = ""
        if count == 0 or (points and len(missed) == len(points)):
            state = "miss"
        elif missed:
            state = "partial"
        elif count or points:
            state = "hit"
        note = ""
        if missed:
            note = f'<br><small>not hit: {html.escape(", ".join(missed))}</small>'
        shown = "" if count is None else str(count)
        rows.append(
            f'<tr class="{state}"><td id="L{number}">{number}</td><td>{shown}</td>'
            f'<td class="name"><pre>{html.escape(code)}</pre>{note}</td></tr>'
        )
    rows.append("</table>")
    return _page(source.path, rows)


def index_page(files: list[SourceCoverage], ranking: list[tuple[int, int, int, str]]) -> str:
    totals = [sum(values) for values in zip(*(source.totals() for source in files))] or [0, 0, 0, 0]
    body = [
        "<h2>Files</h2>",
        "<table>",
        '<tr><th class="name">File</th><th>Lines</th><th>Branch and toggle points</th></tr>',
        f'<tr><th class="name">Total</th>{_percent(*totals[:2])}{_percent(*totals[2:])}</tr>',
    ]
    for index, source in enumerate(files):
        hit, lines, points_hit, points = source.totals()
        body.append(
            f'<tr><td class="name"><a href="file{index}.html">{html.escape(source.path)}</a></td>'
            f"{_percent(hit, lines)}{_percent(points_hit, points)}</tr>"
        )
    body += [
        "</table>",
        "<h2>Test ranking</h2>",
        "<p>Rank 1 covers the most; each next rank adds the most to the ranks above it. "
        "Rank 0 adds no coverage.</p>",
        "<table>",
        '<tr><th>Rank</th><th>New points</th><th>Points covered</th><th class="name">Data file</th></tr>',
    ]
    for rank, new, covered, name in ranking:
        body.append(
            f'<tr><td>{rank}</td><td>{new}</td><td>{covered}</td><td class="name">{html.escape(name)}</td></tr>'
        )
    body.append("</table>")
    return _page("Coverage summary", body)


def is_excluded(source: str, patterns: list[str]) -> bool:
    candidates = (os.path.normpath(source), os.path.abspath(source))
    return any(fnmatch.fnmatch(candidate, os.path.normpath(p)) for p in patterns for candidate in candidates)


def filter_data(data: Path, patterns: list[str], out: Path) -> None:
    """Copy a coverage .dat file without the points of excluded sources."""
    decisions: dict[bytes, bool] = {}
    with data.open("rb") as source, out.open("wb") as target:
        for line in source:
            match = DATA_FILE.search(line)
            if match:
                name = match.group(1)
                if name not in decisions:
                    decisions[name] = is_excluded(name.decode("utf-8", "replace"), patterns)
                if decisions[name]:
                    continue
            target.write(line)


def run(command: list[str]) -> str:
    result = subprocess.run(command, capture_output=True, text=True)
    if result.returncode:
        raise RuntimeError(f"{' '.join(command)} failed:\n{result.stdout}{result.stderr}")
    return result.stdout


def collect(
    tool: str, data: list[Path], patterns: list[str], merged: Path | None, info: Path | None
) -> tuple[list[SourceCoverage], list[tuple[int, int, int, str]]]:
    with tempfile.TemporaryDirectory() as directory:
        scratch = Path(directory)
        names: dict[str, str] = {}
        for index, path in enumerate(data):
            copy = scratch / f"{index}_{path.name}"
            filter_data(path, patterns, copy)
            names[str(copy)] = str(path)
        merged = merged or scratch / "merged.dat"
        info = info or scratch / "coverage.info"
        run([tool, "--write", str(merged), *names])
        run([tool, "--write-info", str(info), str(merged)])
        files = parse_info(info.read_text(encoding="utf-8", errors="replace"))
        ranking = [
            (rank, new, covered, names.get(name, name))
            for rank, new, covered, name in parse_rank(run([tool, "--rank", *names]))
        ]
    return files, ranking


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("data", type=Path, nargs="+", help="Verilator coverage .dat files, one per test")
    parser.add_argument("--out", type=Path, required=True, help="HTML output directory")
    parser.add_argument("--merged", type=Path, help="also keep the merged .dat here")
    parser.add_argument("--info", type=Path, help="also keep the lcov tracefile here")
    parser.add_argument("--exclude", action="append", default=[], help="glob of source paths to leave out")
    parser.add_argument("--verilator-coverage", default="verilator_coverage")
    args = parser.parse_args(argv)

    try:
        files, ranking = collect(args.verilator_coverage, args.data, args.exclude, args.merged, args.info)
    except (OSError, RuntimeError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    if not files:
        print("error: the coverage data names no source files", file=sys.stderr)
        return 1
    args.out.mkdir(parents=True, exist_ok=True)
    for old in args.out.glob("file*.html"):
        old.unlink()
    for index, source in enumerate(files):
        (args.out / f"file{index}.html").write_text(source_page(source), encoding="utf-8")
    (args.out / "index.html").write_text(index_page(files, ranking), encoding="utf-8")

    totals = [sum(values) for values in zip(*(source.totals() for source in files))]
    print(f"lines {totals[0]}/{totals[1]}, branch/toggle points {totals[2]}/{totals[3]} in {len(files)} files")
    print("test ranking (rank 0 adds nothing):")
    for rank, new, covered, name in ranking:
        print(f"  {rank:>3}  +{new:<6} of {covered:<6} {name}")
    print(f"report: {args.out / 'index.html'}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
