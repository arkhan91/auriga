import io
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

from vcd_translate import disassemble, filter_stream, list_vcd_signals, select_signal, vcd_changes, VcdSignal


class DisassembleTests(unittest.TestCase):
    def test_base_m_and_pseudo_instructions(self):
        self.assertEqual(disassemble(0x00000013), "nop")
        self.assertEqual(disassemble(0xFFC10113), "addi sp, sp, -4")
        self.assertEqual(disassemble(0x40B506B3), "sub a3, a0, a1")
        self.assertEqual(disassemble(0x02A087B3), "mul a5, ra, a0")
        self.assertEqual(disassemble(0x00008067), "ret")

    def test_memory_branch_system_and_csr(self):
        self.assertEqual(disassemble(0x00A62023), "sw a0, 0(a2)")
        self.assertEqual(disassemble(0xFE711CE3), "bne sp, t2, -8")
        self.assertEqual(disassemble(0x30051073), "csrrw zero, mstatus, a0")
        self.assertEqual(disassemble(0x30200073), "mret")
        self.assertEqual(disassemble(0x0010108F), "fence.i")
        self.assertEqual(disassemble(0x0010008F), "fence")

    def test_xauriga_and_unknown(self):
        self.assertEqual(disassemble(0x0005060B), "aur.abs a2, a0")
        self.assertEqual(disassemble(0x0005660B), "aur.cnt a2, a0")
        self.assertEqual(disassemble(0x00B5760B), "illegal 0x00b5760b")
        self.assertEqual(disassemble(0x00000000), "illegal 0x00000000")

    def test_generic_filter_modes(self):
        self.assertEqual(list(filter_stream(io.StringIO("ff\n0\n"), "signed", False)),
                         ["-1", "0"])
        self.assertEqual(list(filter_stream(io.StringIO("32\n"), "hex", False)),
                         ["0x32"])
        self.assertEqual(list(filter_stream(io.StringIO("09800793\nxxxxxxxx\n"), "instruction", False)),
                         ["addi a5, zero, 152", "X"])
        self.assertEqual(list(filter_stream(io.StringIO("0000000b\n"), "unsigned", False)),
                         ["11"])
        self.assertEqual(list(filter_stream(io.StringIO("abc?\n"), "hex", False)),
                         ["invalid: abc?"])

    def test_filter_process_returns_one_line_per_input(self):
        result = subprocess.run(
            [sys.executable, str(Path(__file__).with_name("vcd_translate.py"))],
            input="09800793\n04800713\nxxxxxxxx\n",
            text=True, capture_output=True, check=True,
        )
        self.assertEqual(result.stdout.splitlines(),
                         ["addi a5, zero, 152", "addi a4, zero, 72", "X"])


class VcdTests(unittest.TestCase):
    VCD = """$timescale 1ps $end
$scope module TOP $end
$scope module core $end
$var wire 32 ! instruction [31:0] $end
$var wire 32 # pc [31:0] $end
$upscope $end
$upscope $end
$enddefinitions $end
#0
b00000000000000000000000000010011 !
b00000000000000000000000000001000 #
#5
b11111111111100000000000100010011 !
"""

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.path = Path(self.temp.name) / "trace.vcd"
        self.path.write_text(self.VCD, encoding="utf-8")

    def tearDown(self):
        self.temp.cleanup()

    def test_reads_named_signal_changes(self):
        changes = list(vcd_changes(self.path, "TOP.core.instruction"))
        self.assertEqual([(change.timestamp, change.value) for change in changes],
                         [(0, 0x00000013), (5, 0xFFF00113)])

    def test_lists_hierarchical_signals(self):
        output = io.StringIO()
        from contextlib import redirect_stdout
        with redirect_stdout(output):
            list_vcd_signals(self.path)
        self.assertEqual(output.getvalue().splitlines(),
                         ["TOP.core.instruction", "TOP.core.pc"])

    def test_ambiguous_suffix_is_reported(self):
        signals = [VcdSignal("TOP.a.instruction", "!", 32),
                   VcdSignal("TOP.b.instruction", "!", 32)]
        with self.assertRaisesRegex(ValueError, "ambiguous"):
            select_signal(signals, "instruction")
        self.assertEqual(select_signal(signals, "TOP.a.instruction"), signals[0])

    def test_unknown_vcd_value(self):
        with self.path.open("a", encoding="utf-8") as stream:
            stream.write("#10\nbx !\n")
        self.assertIsNone(list(vcd_changes(self.path, "instruction"))[-1].value)


if __name__ == "__main__":
    unittest.main()
