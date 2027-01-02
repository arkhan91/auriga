import sys
import tempfile
import unittest
from pathlib import Path

TOOL_DIR = Path(__file__).resolve().parent
REPO = TOOL_DIR.parents[1]
sys.path.insert(0, str(TOOL_DIR))
sys.path.insert(0, str(REPO / "scripts"))

import gen_sv_filelist  # noqa: E402
from filelist import FilelistError, expand  # noqa: E402


class FilelistTests(unittest.TestCase):
    def make(self, directory: Path, name: str, text: str) -> Path:
        path = directory / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")
        return path

    def test_nested_lists_resolve_relative_to_their_own_file(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            for name in ("a/x.sv", "a/y.sv", "b/z.sv"):
                self.make(root, name, "")
            self.make(root, "a/a.f", "# comment\nx.sv\n\ny.sv\n")
            top = self.make(root, "b/top.f", "-F ../a/a.f\nz.sv\n")
            self.assertEqual(
                [p.name for p in expand(top)], ["x.sv", "y.sv", "z.sv"]
            )

    def test_duplicates_missing_files_and_loops_are_errors(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.make(root, "x.sv", "")
            with self.assertRaisesRegex(FilelistError, "more than once"):
                expand(self.make(root, "dup.f", "x.sv\nx.sv\n"))
            with self.assertRaisesRegex(FilelistError, "missing source"):
                expand(self.make(root, "missing.f", "nope.sv\n"))
            self.make(root, "loop_a.f", "-F loop_b.f\n")
            self.make(root, "loop_b.f", "-F loop_a.f\n")
            with self.assertRaisesRegex(FilelistError, "loop"):
                expand(root / "loop_a.f")
            with self.assertRaisesRegex(FilelistError, "unsupported option"):
                expand(self.make(root, "opt.f", "+define+X\n-v lib.v\n"))

    def test_repository_filelists_expand_without_duplicates(self):
        for relative in (
            "hw/auriga/auriga_sim.f",
            "hw/system/platform_sim.f",
        ):
            files = expand(REPO / relative)
            self.assertGreater(len(files), 20, relative)
            # packages must come before the modules that import them
            names = [p.name for p in files]
            self.assertLess(names.index("tlul_pkg.sv"), names.index("tlul_interconnect.sv"))
            self.assertLess(names.index("core_pkg.sv"), names.index("core.sv"))

    def test_ram_array_is_the_only_replaceable_design_file(self):
        # An implementation flow lists hw/auriga/auriga.f and its sibling design
        # lists plus its own auriga_ram_array; only the simulation list adds the
        # behavioral one.
        sim = [p.name for p in expand(REPO / "hw/auriga/auriga_sim.f")]
        self.assertEqual(sim.count("auriga_ram_array.sv"), 1)
        design = [p.name for p in expand(REPO / "hw/memory/memory.f")]
        self.assertNotIn("auriga_ram_array.sv", design)
        self.assertEqual(
            [p.name for p in expand(REPO / "hw/memory/memory_sim.f")],
            ["auriga_ram_array.sv"],
        )

    def test_design_filelists_contain_no_technology_files(self):
        for relative in ("hw/auriga/auriga_sim.f", "hw/system/platform_sim.f"):
            for source in expand(REPO / relative):
                text = source.read_text(encoding="utf-8", errors="ignore").lower()
                self.assertNotIn("sky130", text, f"{source} references a technology")
                self.assertNotIn("auriga_use_sky130_io", text, f"{source} references a technology")

    def test_committed_filelists_match_the_manifest(self):
        self.assertEqual(gen_sv_filelist.main(["--check"]), 0)

    def test_generator_rejects_unlisted_rtl_and_detects_stale_lists(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.make(root, "hw/a/rtl/x.sv", "")
            manifest = {"filelists": {"hw/a/a.f": {"comment": ["A"], "entries": ["rtl/x.sv"]}}}
            self.assertEqual(gen_sv_filelist.validate(manifest, root), [])
            self.assertEqual(gen_sv_filelist.stale(manifest, root), ["hw/a/a.f"])
            self.make(root, "hw/a/a.f", gen_sv_filelist.render("hw/a/a.f", manifest["filelists"]["hw/a/a.f"]))
            self.assertEqual(gen_sv_filelist.stale(manifest, root), [])
            self.make(root, "hw/a/rtl/new.sv", "")
            self.assertIn("hw/a/rtl/new.sv is in no filelist", gen_sv_filelist.validate(manifest, root)[0])


if __name__ == "__main__":
    unittest.main()
