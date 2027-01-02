#!/usr/bin/env python3
"""Tests for the register tools. The RTL tests run when Verilator is on PATH."""

from __future__ import annotations

import copy
import json
import shutil
import subprocess
import sys
import tempfile
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path

TOOL_DIR = Path(__file__).resolve().parent
REPO = TOOL_DIR.parents[1]
sys.path.insert(0, str(TOOL_DIR))

import gen_regs  # noqa: E402
import inspect_regs  # noqa: E402
import merge_soc_map  # noqa: E402
from regspec import RegSpecError, load, parse, read_json  # noqa: E402

TLUL = REPO / "hw/interconnects/tilelink/rtl"
SPECS = sorted(REPO.glob("hw/**/data/*_regs.json"))
BASE = {
    "peripheral": "p",
    "registers": [{"name": "A", "offset": "0x0", "access": "RW"}],
}


def errors_for(**register) -> str:
    data = copy.deepcopy(BASE)
    data["registers"].append({"name": "B", "offset": "0x4", "access": "RW", **register})
    try:
        parse(data)
    except RegSpecError as error:
        return str(error)
    return ""


class ValidationTest(unittest.TestCase):
    def test_repository_specs_are_valid(self):
        self.assertGreaterEqual(len(SPECS), 8)
        for path in SPECS:
            with self.subTest(path.name):
                load(path)

    def test_rejects_bad_specs(self):
        field = {"name": "F", "bits": "3:0", "access": "RW"}
        cases = {
            "not one of": {"access": "RC"},
            "unknown property 'acess'": {"acess": "RW"},
            "does not match": {"offset": "4h"},
            "not 4-byte aligned": {"offset": "0x6"},
            "already used by A": {"offset": "0x0"},
            "duplicate register name": {"name": "a"},
            "msb:lsb": {"fields": [{**field, "bits": "0:3"}]},
            "overlap another field": {"fields": [field, {**field, "name": "G", "bits": "3"}]},
            "does not fit": {"fields": [{**field, "reset": "0x10"}]},
            "disagrees with the register reset": {"reset": "0x1", "fields": [{**field, "reset": "2"}]},
            "outside every field": {"reset": "0x100", "fields": [field]},
            "not allowed in a RO register": {"access": "RO", "fields": [field]},
            "needs at least one W1C field": {"access": "W1C", "fields": [{**field, "access": "RO"}]},
            "only meaningful with count": {"stride": 8},
        }
        for message, register in cases.items():
            with self.subTest(message):
                self.assertIn(message, errors_for(**register))

    def test_rejects_generated_name_collisions(self):
        message = errors_for(name="A_DATA", fields=[{"name": "QE", "bits": "0", "access": "RW"}])
        self.assertIn("collides", message)

    def test_interleaved_arrays_are_allowed(self):
        self.assertEqual(errors_for(offset="0x100", count=4, stride=8), "")

    def test_invalid_spec_writes_nothing(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            spec = root / "bad_regs.json"
            spec.write_text('{"peripheral": "bad", "registers": [{"name": "A", "offset": "1", "access": "RW"}]}')
            status = gen_regs.main(
                [str(spec), "--rtl-dir", str(root / "rtl"), "--doc-dir", str(root / "doc"), "--sw-dir", str(root / "sw")]
            )
            self.assertEqual(status, 1)
            self.assertEqual([p.name for p in root.iterdir()], ["bad_regs.json"])

    def test_duplicate_json_key_is_rejected(self):
        with tempfile.TemporaryDirectory() as directory:
            spec = Path(directory) / "dup.json"
            spec.write_text('{"peripheral": "a", "peripheral": "b"}')
            with self.assertRaisesRegex(RegSpecError, "duplicate JSON key"):
                read_json(spec)


class EmitTest(unittest.TestCase):
    def test_outputs_for_repository_specs(self):
        for path in SPECS:
            with self.subTest(path.name):
                spec = load(path)
                xml = ET.fromstring(gen_regs.emit_ipxact(spec))
                self.assertTrue(list(xml.iter(f"{{{gen_regs.IPXACT_NS}}}register")))
                self.assertIn("Register", gen_regs.emit_markdown(spec))
                self.assertIn("_OFFSET", gen_regs.emit_c_header(spec))

    def test_ipxact_describes_write_one_semantics(self):
        xml = gen_regs.emit_ipxact(load(TOOL_DIR / "sem_regs.json"))
        self.assertIn("oneToClear", xml)
        self.assertIn("oneToSet", xml)


class InspectTest(unittest.TestCase):
    def test_search_keeps_matching_fields_only(self):
        spec = load(REPO / "hw/system/data/syscon_regs.json")
        registers = inspect_regs.select(spec, None, "PERIPHERAL_CLOCK")
        names = {reg.name: [f.name for f in reg.fields] for reg in registers}
        self.assertEqual(names["CLOCK_CTRL"], ["PERIPHERAL_CLOCK_ENABLE"])
        self.assertNotIn("SOC_ID", names)

    def test_base_gives_absolute_addresses(self):
        spec = load(REPO / "hw/system/data/syscon_regs.json")
        registers = inspect_regs.select(spec, "trace_pc", None)
        table = inspect_regs.render_table(spec, registers, 0xF0000000)
        self.assertIn("0xF0000510 + n*0x10", table)
        document = json.loads(inspect_regs.render_json(spec, registers, 0xF0000000))
        self.assertEqual(document["registers"][0]["address"], "0xF0000510")


class MergeTest(unittest.TestCase):
    def test_merged_map(self):
        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            self.assertEqual(merge_soc_map.main(["--out-dir", str(out), "--ipxact"]), 0)
            document = json.loads((out / "soc_map.json").read_text())
            regions = {region["name"]: region for region in document["regions"]}
            self.assertEqual(regions["itcm"]["kind"], "core_local")
            trace = next(r for r in regions["syscon"]["registers"] if r["name"] == "TRACE_PC")
            self.assertEqual(trace["address"], "0xF0000510")
            header = (out / "soc_map.h").read_text()
            self.assertIn("#define AURIGA_MAP_SYSCON_TRACE_PC_ADDR(n) (0xF0000510u + (n) * 0x10u)", header)
            blocks = ET.parse(out / "soc_map_ipxact.xml").getroot().iter(f"{{{gen_regs.IPXACT_NS}}}addressBlock")
            self.assertEqual(len(list(blocks)), len(regions))
            if shutil.which("gcc"):
                (out / "t.c").write_text('#include "soc_map.h"\nunsigned x = AURIGA_MAP_SYSCON_TRACE_PC_ADDR(1);\n')
                subprocess.run(["gcc", "-Wall", "-Werror", "-c", "t.c", "-o", "t.o"], cwd=out, check=True)


@unittest.skipUnless(shutil.which("verilator"), "verilator is not installed")
class RtlTest(unittest.TestCase):
    def generate(self, spec_path: Path, out: Path) -> list[str]:
        spec = load(spec_path)
        pkg = out / f"{spec.name}_reg_pkg.sv"
        block = out / f"{spec.name}_reg_tlul.sv"
        pkg.write_text(gen_regs.emit_sv_pkg(spec))
        block.write_text(gen_regs.emit_sv_tlul(spec))
        return [str(TLUL / "tlul_pkg.sv"), str(TLUL / "tlul_reg_adapter.sv"), str(pkg), str(block)]

    def run_tool(self, command: list[str], cwd: Path) -> str:
        result = subprocess.run(command, cwd=cwd, capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        return result.stdout

    def test_repository_blocks_lint_clean(self):
        for path in SPECS:
            with self.subTest(path.name), tempfile.TemporaryDirectory() as directory:
                out = Path(directory)
                sources = self.generate(path, out)
                name = load(path).name
                self.run_tool(
                    ["verilator", "--lint-only", "-Wall", "--top-module", f"{name}_reg_tlul", *sources], out
                )

    def test_access_semantics(self):
        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            sources = self.generate(TOOL_DIR / "sem_regs.json", out)
            self.run_tool(
                ["verilator", "--binary", "--timing", "-Wno-fatal", "--Mdir", "obj",
                 "--top-module", "tb_reggen_sem", *sources, str(TOOL_DIR / "tb_reggen_sem.sv")],
                out,
            )
            self.assertIn("REGGEN_SEM_PASSED", self.run_tool([str(out / "obj/Vtb_reggen_sem")], out))


if __name__ == "__main__":
    unittest.main()
