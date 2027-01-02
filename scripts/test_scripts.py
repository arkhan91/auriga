#!/usr/bin/env python3
"""Tests for the SoC check, performance, firmware, coverage and test-runner scripts."""

from __future__ import annotations

import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

SCRIPTS = Path(__file__).resolve().parent
sys.path.insert(0, str(SCRIPTS))

import check_bus_matrix  # noqa: E402
import coverage_html  # noqa: E402
import dump_disasm_stats  # noqa: E402
import parse_perf  # noqa: E402


class BusMatrixTest(unittest.TestCase):
    def test_repository_soc_passes(self):
        _, _, results = check_bus_matrix.static_checks(check_bus_matrix.DEFAULT_SOC)
        self.assertEqual([error for _, errors in results for error in errors], [])

    def test_rtl_mismatches_are_reported(self):
        config, _, _ = check_bus_matrix.static_checks(check_bus_matrix.DEFAULT_SOC)
        soc_top = check_bus_matrix.SOC_TOP.read_text(encoding="utf-8").replace("[SPI_INDEX]", "[0]")
        tlul_soc = check_bus_matrix.TLUL_SOC.read_text(encoding="utf-8").replace("32'hF000_1000", "32'hF000_3000")
        config["masters"].reverse()
        errors = "\n".join(check_bus_matrix.check_rtl(config, soc_top, tlul_soc))
        for message in ("host 0 must be", "IRQ_CTRL_BASE_ADDR", "does not wire device spi"):
            self.assertIn(message, errors)


class PerfTest(unittest.TestCase):
    LOG = "BENCH_PASS cycles=100 instret=50 value=abcd1234\n"

    def test_regression_and_checksum_change_are_flagged(self):
        baseline = parse_perf.parse_log(self.LOG, "k")
        current = parse_perf.parse_log(self.LOG.replace("100", "110").replace("abcd", "0000"), "k")
        status = {row[1]: row[5] for row in parse_perf.compare(baseline, current, 2.0)}
        self.assertEqual(status, {"cycles": "REGRESSION", "cpi": "REGRESSION", "instret": "ok", "checksum": "FAIL"})

    def test_reads_benchmark_table_and_board_results(self):
        table = "| qsort | 15672  | 12790   | 1.23 | fa2650a6 | pass |\nfib  -  -  -  -  FAIL (checksum mismatch)\n"
        found = parse_perf.parse_log(table, "log")
        self.assertEqual(found["qsort"]["cycles"], 15672)
        self.assertIn("failed", found["fib"])
        board = parse_perf.parse_log("@result mcycle_delta 30\nhpm_load_use 4\n", "board")
        self.assertEqual(board["board"], {"cycles": 30, "hpm_load_use": 4})


class DisasmStatsTest(unittest.TestCase):
    SECTIONS = """
  0 .text         00000010  00000000  00000000  00001000  2**2
                  CONTENTS, ALLOC, LOAD, READONLY, CODE
  1 .data         00000008  00001000  00000010  00002000  2**2
                  CONTENTS, ALLOC, LOAD, DATA
  2 .bss          00000020  00001008  00000018  00002008  2**2
                  ALLOC
  3 .comment      00000011  00000000  00000000  00002008  2**0
                  CONTENTS, READONLY
"""

    def test_sizes_headroom_stack_and_mix(self):
        report = dump_disasm_stats.analyse(
            dump_disasm_stats.parse_sections(self.SECTIONS),
            dump_disasm_stats.parse_symbols("00002000 A _stack_top\n00000000 00000010 T main\n"),
            "   0:\tc.lw\ta0,0(a1)\n   4:\tmul\ta0,a0,a1\n   8:\tbne\ta0,a1,0\n",
            [("rom", 0, 0x100), ("ram", 0x1000, 0x1000)],
            3,
        )
        self.assertEqual(report["sizes"], {"text": 16, "rodata": 0, "data": 8, "bss": 32})
        # The .data load image occupies ROM as well.
        self.assertEqual([m["used"] for m in report["memories"]], [24, 40])
        self.assertEqual(report["stack"]["headroom"], 0x1000 - 40)
        self.assertEqual((report["instruction_mix"]["load"], report["instruction_mix"]["mul"]), (1, 1))
        self.assertEqual(report["instruction_mix"]["branch"], 1)


class CoverageHtmlTest(unittest.TestCase):
    def test_info_rank_and_filtering(self):
        files = coverage_html.parse_info("SF:a.sv\nDA:1,3\nDA:2,0\nBRDA:1,0,x:0->1,0\nBRDA:1,0,x:1->0,2\n")
        self.assertEqual(files[0].totals(), (1, 2, 1, 2))
        self.assertIn("not hit: x:0-&gt;1", coverage_html.source_page(files[0]))
        rank = coverage_html.parse_rank('  20,  0,  0,  "a.dat"\n  21,  1,  21,  "b.dat"\n')
        self.assertEqual([row[3] for row in rank], ["b.dat", "a.dat"])
        with tempfile.TemporaryDirectory() as directory:
            data = Path(directory) / "in.dat"
            data.write_bytes(b"# head\nC '\x01f\x02/uvm/src/a.svh\x01l\x021' 1\nC '\x01f\x02../rtl/b.sv\x01l\x021' 1\n")
            out = Path(directory) / "out.dat"
            coverage_html.filter_data(data, ["/uvm/src/*"], out)
            self.assertEqual(out.read_bytes().count(b"C '"), 1)
            self.assertIn(b"b.sv", out.read_bytes())


@unittest.skipIf(sys.platform == "win32" or not shutil.which("bash"), "needs bash")
class RunTestScriptTest(unittest.TestCase):
    def run_with(self, output: str, *options: str) -> int:
        with tempfile.TemporaryDirectory() as directory:
            simulator = Path(directory) / "sim.sh"
            simulator.write_text(f"#!/bin/sh\necho '{output}'\n")
            simulator.chmod(0o755)
            return subprocess.run(
                ["bash", str(SCRIPTS / "run_test.sh"), *options, "t", str(simulator)],
                cwd=directory, capture_output=True,
            ).returncode

    def test_uvm_errors_and_missing_pass_marker_fail(self):
        self.assertEqual(self.run_with("UVM_ERROR :    0"), 0)
        self.assertNotEqual(self.run_with("UVM_ERROR :    2"), 0)
        self.assertNotEqual(self.run_with("UVM_FATAL :    1"), 0)
        self.assertNotEqual(self.run_with("UVM_ERROR :    0", "--pass-marker", "OK"), 0)
        self.assertEqual(self.run_with("OK: t", "--pass-marker", "OK"), 0)


if __name__ == "__main__":
    unittest.main()
