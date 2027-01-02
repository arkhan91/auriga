#!/usr/bin/env python3
"""Track benchmark and HPM counter results and flag regressions.

Reads simulator, benchmark and board logs:

  * the table printed by sw/benchmarks/run_benchmarks.py (plain or --markdown)
  * `BENCH_PASS cycles=.. instret=.. value=..` (emulator +bench)
  * `CoreMark/MHz (simulation, ..): X` (sw/benchmarks/coremark.sh)
  * `Total cycles:` / `Instructions retired:` (hw/core/tb/core_perf_tb.sv)
  * `@result <name> <value>` rows (FPGA board programs), `mcycle_delta` and
    `minstret_delta` become cycles and instret
  * `hpm_<event> <value>`, event names as EV_* in core_pkg.sv (hpm_load_use, ...)

Name a run with NAME=path; otherwise the file name is used. `-` reads stdin.

    run_benchmarks.py ... | parse_perf.py qsuite=- --save-baseline perf.json
    parse_perf.py build/*.log --baseline perf.json --history perf.jsonl

Exit status: 1 on a regression, a changed checksum or a failed benchmark;
2 if no result was found.
"""

from __future__ import annotations

import argparse
import datetime
import json
import re
import subprocess
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]

BENCH_PASS = re.compile(r"BENCH_PASS cycles=(\d+) instret=(\d+) value=([0-9a-fA-F]+)")
TABLE_ROW = re.compile(
    r"^\|?\s*(?P<name>[\w.+-]+)[\s|]+(?P<cycles>\d+|-)[\s|]+(?P<instret>\d+|-)[\s|]+(?P<cpi>[\d.]+|-)"
    r"[\s|]+(?P<value>[0-9a-fA-F]+|-)[\s|]+(?P<status>pass|FAIL[^|]*|no result[^|]*?)\s*\|?\s*$"
)
COREMARK = re.compile(r"CoreMark/MHz \(simulation, \d+ iteration\(s\), \d+ cycles\): ([\d.]+)")
TESTBENCH = {"cycles": re.compile(r"Total cycles:\s*(\d+)"), "instret": re.compile(r"Instructions retired:\s*(\d+)")}
RESULT = re.compile(r"^\s*@result\s+(\w+)\s+(-?\d+)\s*$")
COUNTER = re.compile(r"^\s*(hpm_\w+|mcycle_delta|minstret_delta)\s*[:=]?\s+(\d+)\s*$")
ALIASES = {"mcycle_delta": "cycles", "minstret_delta": "instret"}

# +1: larger is worse. -1: smaller is worse. Anything else is reported, not judged.
DIRECTION = {
    "cycles": 1,
    "cpi": 1,
    "coremark_per_mhz": -1,
    **{f"hpm_{event}": 1 for event in (
        "load_use", "dmem_wait", "muldiv_wait", "ifetch_wait", "mispredict", "exception")},
}


def parse_log(text: str, default_name: str) -> dict[str, dict]:
    """Benchmarks found in one log, as {name: {metric: value}}."""
    found: dict[str, dict] = {}
    single: dict = {}
    passes = 0
    for line in text.splitlines():
        row = TABLE_ROW.match(line)
        if row:
            entry = found.setdefault(row["name"], {})
            for key in ("cycles", "instret"):
                if row[key] != "-":
                    entry[key] = int(row[key])
            if row["value"] != "-":
                entry["checksum"] = row["value"].lower()
            if row["status"].strip() != "pass":
                entry["failed"] = row["status"].strip()
            continue
        match = BENCH_PASS.search(line)
        if match:
            passes += 1
            target = single if passes == 1 else found.setdefault(f"{default_name}#{passes}", {})
            target.update(cycles=int(match[1]), instret=int(match[2]), checksum=match[3].lower())
            continue
        if "BENCH_FAIL" in line or "did not validate" in line:
            single["failed"] = line.strip()
        match = COREMARK.search(line)
        if match:
            single["coremark_per_mhz"] = float(match[1])
        for key, pattern in TESTBENCH.items():
            match = pattern.search(line)
            if match:
                single[key] = int(match[1])
        match = RESULT.match(line) or COUNTER.match(line)
        if match:
            single[ALIASES.get(match[1], match[1])] = int(match[2])
    if single:
        found[default_name] = {**found.get(default_name, {}), **single}
    for entry in found.values():
        if entry.get("cycles") and entry.get("instret"):
            entry["cpi"] = round(entry["cycles"] / entry["instret"], 4)
    return found


def compare(baseline: dict, current: dict, threshold: float) -> list[tuple[str, str, object, object, str, str]]:
    """Rows of (benchmark, metric, baseline, current, delta, status)."""
    rows = []
    for name, metrics in current.items():
        old = baseline.get(name, {})
        if "failed" in metrics:
            rows.append((name, "status", "", metrics["failed"], "", "FAIL"))
        for metric, value in metrics.items():
            if metric == "failed":
                continue
            before = old.get(metric)
            delta, status = "", "new" if before is None else "ok"
            if before is not None and metric == "checksum":
                status = "ok" if before == value else "FAIL"
            elif before is not None:
                change = 100.0 * (value - before) / abs(before) if before else (0.0 if value == before else 100.0)
                delta = f"{change:+.2f}%"
                direction = DIRECTION.get(metric, 0)
                if direction * change > threshold:
                    status = "REGRESSION"
                elif direction * change < -threshold:
                    status = "improved"
                elif not direction and value != before:
                    status = "changed"
            rows.append((name, metric, "" if before is None else before, value, delta, status))
    for name in baseline:
        if name not in current:
            rows.append((name, "-", "", "", "", "not run"))
    return rows


def format_table(rows: list[tuple], markdown: bool = False) -> str:
    header = ("benchmark", "metric", "baseline", "current", "delta", "status")
    cells = [tuple(str(value) for value in row) for row in (header, *rows)]
    widths = [max(len(row[i]) for row in cells) for i in range(len(header))]
    if markdown:
        lines = ["| " + " | ".join(c.ljust(w) for c, w in zip(row, widths)) + " |" for row in cells]
        lines.insert(1, "|" + "|".join("-" * (w + 2) for w in widths) + "|")
    else:
        lines = ["  ".join(c.ljust(w) for c, w in zip(row, widths)).rstrip() for row in cells]
    return "\n".join(lines)


def git_commit() -> str:
    try:
        result = subprocess.run(
            ["git", "-C", str(REPO), "describe", "--always", "--dirty"], capture_output=True, text=True
        )
    except OSError:
        return ""
    return result.stdout.strip() if result.returncode == 0 else ""


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("logs", nargs="+", metavar="[NAME=]LOG")
    parser.add_argument("--baseline", type=Path, help="compare with this JSON file")
    parser.add_argument("--save-baseline", type=Path, help="write the parsed results as a new baseline")
    parser.add_argument("--history", type=Path, help="append this run to a JSON-lines file")
    parser.add_argument("--label", default="", help="note stored with the baseline and history entry")
    parser.add_argument("--threshold", type=float, default=2.0, help="allowed change in percent (default 2)")
    parser.add_argument("--markdown", type=Path, help="also write the table to this Markdown file")
    args = parser.parse_args(argv)

    current: dict[str, dict] = {}
    for item in args.logs:
        name, separator, path = item.partition("=")
        if not separator:
            name, path = "", item
        try:
            text = sys.stdin.read() if path == "-" else Path(path).read_text(encoding="utf-8", errors="replace")
        except OSError as error:
            print(f"error: {error}", file=sys.stderr)
            return 2
        default = name or ("stdin" if path == "-" else Path(path).stem)
        parsed = parse_log(text, default)
        if not parsed:
            print(f"warning: no benchmark result in {path}", file=sys.stderr)
        for bench, metrics in parsed.items():
            if bench in current:
                print(f"error: two results named {bench!r}; rename with NAME=LOG", file=sys.stderr)
                return 2
            current[bench] = metrics
    if not current:
        print("error: no benchmark result found", file=sys.stderr)
        return 2

    baseline = {}
    if args.baseline:
        try:
            baseline = json.loads(args.baseline.read_text(encoding="utf-8"))["benchmarks"]
        except (OSError, ValueError, KeyError) as error:
            print(f"error: cannot read baseline {args.baseline}: {error}", file=sys.stderr)
            return 2

    rows = compare(baseline, current, args.threshold)
    print(format_table(rows))
    regressions = sum(1 for row in rows if row[5] in ("REGRESSION", "FAIL"))
    if args.baseline:
        print(f"\n{regressions} regression(s) beyond {args.threshold:g}% against {args.baseline}")

    record = {
        "timestamp": datetime.datetime.now(datetime.timezone.utc).isoformat(timespec="seconds"),
        "commit": git_commit(),
        "label": args.label,
        "benchmarks": current,
    }
    if args.markdown:
        args.markdown.write_text(
            f"# Performance, {record['commit']} {record['timestamp']}\n\n{format_table(rows, True)}\n",
            encoding="utf-8",
        )
    if args.history:
        with args.history.open("a", encoding="utf-8") as history:
            history.write(json.dumps(record) + "\n")
    if args.save_baseline:
        if any("failed" in metrics for metrics in current.values()):
            print("error: not saving a baseline with failed benchmarks", file=sys.stderr)
            return 1
        args.save_baseline.write_text(json.dumps(record, indent=2) + "\n", encoding="utf-8")
    return int(regressions > 0)


if __name__ == "__main__":
    raise SystemExit(main())
