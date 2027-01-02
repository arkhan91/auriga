#!/usr/bin/env python3
"""Tests for the SoC top generator and the linker generator."""

from __future__ import annotations

import copy
import json
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

TOOL_DIR = Path(__file__).resolve().parent
REPO = TOOL_DIR.parents[1]
sys.path.insert(0, str(TOOL_DIR))
sys.path.insert(0, str(TOOL_DIR.parent / "swgen"))

import gen_linker  # noqa: E402
import gen_soc_top  # noqa: E402
import generate_tilelink_soc as socgen  # noqa: E402

CONFIG = json.loads((REPO / gen_soc_top.SOC_JSON).read_text(encoding="utf-8"))
I2C = {
    "name": "i2c", "module": "i2c_tlul", "instance": "u_i2c",
    "tilelink": {"request_port": "host_i", "response_port": "device_o"},
    "base": "0x40005000", "size": "0x1000", "generate": True, "irqs": {"IRQ": "i2c"},
}
SOC_TOP = (REPO / gen_soc_top.SOC_TOP).read_text(encoding="utf-8")


def plan_for(config: dict, extra_sources: tuple[str, ...] = ()) -> gen_soc_top.Plan:
    config = copy.deepcopy(config)
    for slave in config["slaves"]:
        slave.pop("register_map", None)
    socgen.number_slave_irqs(config)
    socgen.validate_configuration(config)
    sources = gen_soc_top.expand(REPO / gen_soc_top.FILELIST)
    return gen_soc_top.build_plan(config, sources + [REPO / s for s in extra_sources], SOC_TOP)


class SocTopTest(unittest.TestCase):
    def test_committed_files_are_current(self):
        outputs, _ = gen_soc_top.generate(REPO)
        self.assertEqual(gen_soc_top.stale(outputs), [])

    def test_one_entry_adds_a_peripheral(self):
        config = copy.deepcopy(CONFIG)
        config["slaves"].append(I2C)
        plan = plan_for(config, ("hw/peripherals/i2c/rtl/i2c_tlul.sv",))
        regions = gen_soc_top.render_regions(plan)
        text = "\n".join(line for lines in regions.values() for line in lines)
        self.assertIn("localparam int unsigned DOM_I2C    = 6;", text)
        self.assertIn("irq_source[IRQ_I2C - 1] = i2c_irq_o;", text)
        self.assertIn("irq_source[IRQ_UART_TX - 1] = uart_tx_irq_o;", text)
        self.assertIn(".i2c_scl_oe(i2c_scl_oe)", text)
        self.assertIn("i2c_tlul u_i2c (", gen_soc_top.render_subsystem(plan))
        numbers = {irq["name"]: irq.get("id") for irq in socgen.load_configuration(REPO / gen_soc_top.SOC_JSON)["irqs"]}
        self.assertEqual(numbers["external3"], 8)

    def test_new_interrupts_take_the_next_number(self):
        config = copy.deepcopy(CONFIG)
        config["slaves"].append(I2C)
        socgen.number_slave_irqs(config)
        self.assertEqual({"name": "i2c", "id": 9, "description": "Interrupt of i2c"}, config["irqs"][-1])

    def test_bad_descriptions_are_rejected(self):
        cases = {
            "no such port": {"pins": {"nope": "x_o"}},
            "not in hw/auriga/auriga_sim.f": {"module": "missing_module"},
            "not wired": {"generate": False},
            "more than one device drives": {"pins": {"gpio_out": "uart_tx_o"}},
            "one-bit output": {"irqs": {"gpio_out": "gpio_bus"}},
        }
        for message, change in cases.items():
            with self.subTest(message):
                config = copy.deepcopy(CONFIG)
                gpio = next(s for s in config["slaves"] if s["name"] == "gpio")
                gpio.update(change)
                if message == "not wired":
                    gpio["name"] = "unwired"
                    gpio.pop("pins")
                with self.assertRaisesRegex(gen_soc_top.GenerationError, message):
                    plan_for(config)


class LinkerTest(unittest.TestCase):
    def layout(self, profile="sim", environment=None, **command_line):
        settings = gen_linker.resolve(profile, command_line, {}, environment or {})
        config = socgen.load_configuration(gen_linker.SOC_JSON)
        return gen_linker.build_layout(config, settings, profile, 512, 256)

    def test_profiles_and_overrides(self):
        self.assertEqual(self.layout().boot, 0)
        fpga = self.layout("fpga", {"AURIGA_RAM_WORDS": "512"}, dtcm_words="256")
        self.assertEqual((fpga.boot, fpga.ram.size, fpga.dtcm.size), (0x1000, 2048, 1024))
        self.assertIn("RAM  (rwx) : ORIGIN = 0x00001000, LENGTH = 2048", gen_linker.render_ram_ld(fpga))

    def test_impossible_memories_are_rejected(self):
        for message, change in (
            ("does not fit", {"ram_words": "4096"}),
            ("power of two", {"itcm_words": "1000"}),
            ("boot address", {"boot_addr": "0x2000"}),
        ):
            with self.subTest(message), self.assertRaisesRegex(gen_linker.LayoutError, message):
                self.layout(**change)

    @unittest.skipUnless(shutil.which("riscv64-unknown-elf-gcc"), "no RISC-V toolchain")
    def test_stack_overflow_fails_the_link(self):
        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            (out / "big.c").write_text("char big[3600]; int main(void) { return big[0]; }\n")
            for name, text in gen_linker.render(self.layout()).items():
                (out / name).write_text(text)
            result = subprocess.run(
                ["riscv64-unknown-elf-gcc", "-march=rv32i", "-mabi=ilp32", "-O2", "-nostdlib", "-T", "ram.ld",
                 "crt0.S", "big.c", "-o", "big.elf"],
                cwd=out, capture_output=True, text=True,
            )
            self.assertNotEqual(result.returncode, 0)
            self.assertIn("left for the stack", result.stderr)


if __name__ == "__main__":
    unittest.main()
