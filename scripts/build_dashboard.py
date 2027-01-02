#!/usr/bin/env python3
"""One release report: what passed, what failed, what is missing, and the verdict.

    build_dashboard.py --run                 run scripts/release_suite.json, then report
    build_dashboard.py --run --only system   rerun some steps, report all
    build_dashboard.py                       report from the recorded results

Each step's exit status and log are recorded in build/release/ with the exact
source state (commit plus uncommitted changes). Results from another state are
STALE. The report (release_report.md and .html) adds UVM coverage, benchmark
results against a baseline and firmware size and stack headroom.

Verdict: BLOCKED if a step failed or performance regressed; INCOMPLETE if a step
was not run, was skipped or is stale, or the tree has uncommitted changes;
otherwise READY. Exit status is 0 only for READY.
"""

from __future__ import annotations

import argparse
import datetime
import hashlib
import html
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO / "scripts"))

import coverage_html  # noqa: E402
import dump_disasm_stats  # noqa: E402
import parse_perf  # noqa: E402

SUITE = REPO / "scripts/release_suite.json"
BASELINE = REPO / "scripts/perf_baseline.json"
UVM_HOMES = (".local/share/uvm-core", "/usr/local/share/uvm", "/usr/share/uvm", "/opt/uvm")
# Result lines of the test benches and of scripts/run_test.sh
PASS_LINE = re.compile(r"^(?:PASS\b.*|.*\b[A-Z0-9_]+_PASS(?:ED)?\b.*)$")


def git(*arguments: str) -> str:
    result = subprocess.run(["git", "-C", str(REPO), *arguments], capture_output=True, text=True, errors="replace")
    return result.stdout if result.returncode == 0 else ""


def source_state() -> dict:
    """Commit and a fingerprint of everything that differs from it."""
    status = git("status", "--porcelain", "--untracked-files=all", "--", ".", ":!build")
    digest = hashlib.sha256((git("diff", "HEAD") + status).encode())
    for line in status.splitlines():
        path = REPO / line[3:]
        if line.startswith("??") and path.is_file():
            digest.update(path.read_bytes())
    commit = git("rev-parse", "--short=12", "HEAD").strip() or "unknown"
    return {"commit": commit, "dirty": bool(status.strip()), "id": f"{commit}:{digest.hexdigest()[:16]}"}


def missing(need: str) -> bool:
    if need == "UVM_HOME":
        candidates = [os.environ.get("UVM_HOME", "")] + [
            str(Path.home() / p) if not p.startswith("/") else p for p in UVM_HOMES
        ]
        return not any(c and (Path(c) / "src/uvm_pkg.sv").is_file() for c in candidates)
    return shutil.which(need) is None


def run_step(step: dict, out: Path, state: dict, timeout: int) -> dict:
    record = {"name": step["name"], "state": state["id"], "seconds": 0.0, "log": f"logs/{step['name']}.log"}
    lacking = [need for need in step.get("needs", []) if missing(need)]
    if lacking:
        return {**record, "status": "SKIPPED", "detail": f"missing {', '.join(lacking)}", "log": ""}
    command = [sys.executable if word == "python3" else word for word in step["command"]]
    start = time.monotonic()
    log = out / record["log"]
    log.parent.mkdir(parents=True, exist_ok=True)
    with log.open("w", encoding="utf-8", errors="replace") as handle:
        try:
            code = subprocess.run(command, cwd=REPO, stdout=handle, stderr=subprocess.STDOUT, timeout=timeout).returncode
            detail = "" if code == 0 else f"exit status {code}"
        except subprocess.TimeoutExpired:
            code, detail = 1, f"timed out after {timeout} s"
        except OSError as error:
            code, detail = 1, str(error)
    passes = sum(1 for line in log.read_text(encoding="utf-8", errors="replace").splitlines() if PASS_LINE.match(line))
    if code == 0 and passes:
        detail = f"{passes} pass line(s)"
    record.update(status="PASS" if code == 0 else "FAIL", detail=detail, seconds=round(time.monotonic() - start, 1))
    return record


def coverage_rows(steps: list[dict], records: dict) -> list[tuple[str, str, str]]:
    rows = []
    for step in steps:
        path = REPO / step.get("coverage", "")
        if "coverage" not in step or records.get(step["name"], {}).get("status") != "PASS" or not path.is_file():
            continue
        files = coverage_html.parse_info(path.read_text(encoding="utf-8", errors="replace"))
        totals = [sum(values) for values in zip(*(f.totals() for f in files))] or [0, 0, 0, 0]
        percent = [f"{100.0 * hit / total:.1f}%" if total else "-" for hit, total in (totals[:2], totals[2:])]
        rows.append((step["name"], *percent))
    return rows


def benchmark_results(steps: list[dict], records: dict, out: Path) -> dict:
    current: dict = {}
    for step in steps:
        record = records.get(step["name"], {})
        if step.get("performance") and record.get("log"):
            current.update(parse_perf.parse_log((out / record["log"]).read_text(errors="replace"), step["name"]))
    return current


def performance(current: dict, baseline: Path, threshold: float) -> tuple[list[tuple], int]:
    """(comparison rows, number of regressions and checksum failures)."""
    if not current:
        return [], 0
    old = json.loads(baseline.read_text(encoding="utf-8"))["benchmarks"] if baseline.is_file() else {}
    rows = parse_perf.compare(old, current, threshold)
    return rows, sum(1 for row in rows if row[5] in ("REGRESSION", "FAIL"))


def firmware_rows(steps: list[dict], records: dict, cross: str) -> list[tuple]:
    rows = []
    elves = [e for s in steps if records.get(s["name"], {}).get("status") == "PASS" for e in s.get("firmware", [])]
    if not elves or not shutil.which(f"{cross}objdump"):
        return rows
    regions = dump_disasm_stats.soc_regions(dump_disasm_stats.DEFAULT_SOC)
    for name in elves:
        elf = str(REPO / name)
        report = dump_disasm_stats.analyse(
            dump_disasm_stats.parse_sections(dump_disasm_stats.run([f"{cross}objdump", "-h", elf])),
            dump_disasm_stats.parse_symbols(dump_disasm_stats.run([f"{cross}nm", "-S", elf])),
            "", regions, 0,
        )
        sizes, stack = report["sizes"], report["stack"]
        fullest = max(report["memories"], key=lambda m: m["percent"], default=None)
        rows.append((
            name, sizes["text"] + sizes["rodata"], sizes["data"] + sizes["bss"],
            f"{fullest['region']} {fullest['percent']}%" if fullest else "-",
            stack["headroom"] if stack else "-",
        ))
    return rows


def verdict(steps: list[dict], records: dict, state: dict, regressions: int) -> tuple[str, list[str]]:
    blocking, missing_results = [], []
    for step in steps:
        name = step["name"]
        record = records.get(name)
        if record is None:
            missing_results.append(f"{name}: not run")
        elif record["state"] != state["id"]:
            missing_results.append(f"{name}: result is from another source state")
        elif record["status"] == "FAIL":
            blocking.append(f"{name}: failed ({record['detail']}), see {record['log']}")
        elif record["status"] != "PASS":
            missing_results.append(f"{name}: {record['status'].lower()} ({record['detail']})")
    if regressions:
        blocking.append(f"{regressions} performance regression(s) or checksum failure(s)")
    if state["dirty"]:
        missing_results.append("the working tree has uncommitted changes")
    if blocking:
        return "BLOCKED", blocking + missing_results
    return ("INCOMPLETE", missing_results) if missing_results else ("READY", [])


def build_sections(steps, records, state, coverage, perf, firmware) -> list[tuple[str, tuple, list[tuple]]]:
    results = []
    for step in steps:
        record = records.get(step["name"])
        status = "NOT RUN" if record is None else "STALE" if record["state"] != state["id"] else record["status"]
        results.append((
            step["group"], step["name"], status,
            "" if record is None else f"{record['seconds']:g}", "" if record is None else record["detail"],
        ))
    sections = [("Steps", ("group", "step", "status", "seconds", "detail"), results)]
    if coverage:
        sections.append(("UVM coverage", ("bench", "lines", "branch and toggle"), coverage))
    if perf:
        sections.append(("Performance", ("benchmark", "metric", "baseline", "current", "delta", "status"), perf))
    if firmware:
        header = ("firmware", "code and constants (B)", "data and bss (B)", "fullest memory", "stack headroom (B)")
        sections.append(("Firmware", header, firmware))
    return sections


def render_markdown(title: str, result: str, reasons: list[str], sections) -> str:
    out = [f"# {title}", "", f"**Verdict: {result}**", ""]
    out += [f"- {reason}" for reason in reasons]
    for name, header, rows in sections:
        out += ["", f"## {name}", "", "| " + " | ".join(header) + " |", "|" + " --- |" * len(header)]
        out += ["| " + " | ".join(str(c).replace("|", "\\|") for c in row) + " |" for row in rows]
    return "\n".join(out) + "\n"


def render_html(title: str, result: str, reasons: list[str], sections) -> str:
    colors = {"PASS": "#dfd", "ok": "#dfd", "improved": "#dfd", "READY": "#bfb", "FAIL": "#fbb", "BLOCKED": "#fbb",
              "REGRESSION": "#fbb", "STALE": "#ffd", "SKIPPED": "#ffd", "NOT RUN": "#ffd", "INCOMPLETE": "#ffd"}

    def cell(value: object) -> str:
        style = f' style="background:{colors[value]}"' if value in colors else ""
        return f"<td{style}>{html.escape(str(value))}</td>"

    out = [
        "<!DOCTYPE html>", '<meta charset="utf-8">', f"<title>{html.escape(title)}</title>",
        "<style>body{font-family:sans-serif;margin:1.5em}table{border-collapse:collapse}"
        "td,th{border:1px solid #ccc;padding:3px 10px;text-align:left}"
        ".verdict{font-size:1.4em;padding:.4em 1em;display:inline-block}</style>",
        f"<h1>{html.escape(title)}</h1>",
        f'<div class="verdict" style="background:{colors[result]}">{result}</div>',
        "<ul>", *[f"<li>{html.escape(r)}</li>" for r in reasons], "</ul>",
    ]
    for name, header, rows in sections:
        out += [f"<h2>{html.escape(name)}</h2>", "<table>",
                "<tr>" + "".join(f"<th>{html.escape(h)}</th>" for h in header) + "</tr>"]
        out += ["<tr>" + "".join(cell(c) for c in row) + "</tr>" for row in rows]
        out.append("</table>")
    return "\n".join(out) + "\n"


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--run", action="store_true", help="run the suite before reporting")
    parser.add_argument("--only", nargs="+", metavar="STEP", help="with --run: only these steps or groups")
    parser.add_argument("--suite", type=Path, default=SUITE)
    parser.add_argument("--out", type=Path, default=REPO / "build/release")
    parser.add_argument("--baseline", type=Path, default=BASELINE, help="performance baseline JSON")
    parser.add_argument("--save-baseline", action="store_true", help="make these benchmark results the baseline")
    parser.add_argument("--threshold", type=float, default=2.0, help="allowed performance change in percent")
    parser.add_argument("--timeout", type=int, default=3600, help="seconds allowed per step")
    parser.add_argument("--cross", default=os.environ.get("CROSS_COMPILE", "riscv64-unknown-elf-"))
    args = parser.parse_args(argv)

    steps = json.loads(args.suite.read_text(encoding="utf-8"))["steps"]
    args.out.mkdir(parents=True, exist_ok=True)
    record_file = args.out / "results.json"
    records = json.loads(record_file.read_text(encoding="utf-8")) if record_file.is_file() else {}
    if args.run:
        known = {s["name"] for s in steps} | {s["group"] for s in steps}
        unknown = sorted(set(args.only or []) - known)
        if unknown:
            parser.error(f"unknown step or group: {', '.join(unknown)}")
        for step in steps:
            if args.only and not {step["name"], step["group"]} & set(args.only):
                continue
            print(f"{step['name']} ...", end=" ", flush=True)
            # Taken per step: a step may generate files that are not ignored.
            records[step["name"]] = record = run_step(step, args.out, source_state(), args.timeout)
            print(f"{record['status']} {record['seconds']:g}s {record['detail']}", flush=True)
            record_file.write_text(json.dumps(records, indent=2) + "\n", encoding="utf-8")

    perf_results = benchmark_results(steps, records, args.out)
    if args.save_baseline:
        if not perf_results or any("failed" in m for m in perf_results.values()):
            print("error: no passing benchmark results to save as a baseline", file=sys.stderr)
            return 2
        args.baseline.write_text(
            json.dumps({"commit": source_state()["commit"], "benchmarks": perf_results}, indent=2) + "\n",
            encoding="utf-8",
        )
        print(f"baseline written to {args.baseline}")
    state = source_state()
    perf_rows, regressions = performance(perf_results, args.baseline, args.threshold)
    result, reasons = verdict(steps, records, state, regressions)
    sections = build_sections(
        steps, records, state, coverage_rows(steps, records), perf_rows,
        firmware_rows(steps, records, args.cross),
    )
    now = datetime.datetime.now().strftime("%Y-%m-%d %H:%M")
    title = f"Auriga release report: {state['commit']}{' (modified)' if state['dirty'] else ''}, {now}"
    (args.out / "release_report.md").write_text(render_markdown(title, result, reasons, sections), encoding="utf-8")
    (args.out / "release_report.html").write_text(render_html(title, result, reasons, sections), encoding="utf-8")
    print(f"\nVerdict: {result}")
    for reason in reasons:
        print(f"  - {reason}")
    print(f"report: {args.out / 'release_report.html'}")
    return int(result != "READY")


if __name__ == "__main__":
    raise SystemExit(main())
