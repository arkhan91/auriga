import copy
import json
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

TOOL_DIR = Path(__file__).resolve().parent
REPO = TOOL_DIR.parents[1]
sys.path.insert(0, str(TOOL_DIR))

from generate_tilelink_soc import (  # noqa: E402
    ConfigurationError,
    load_configuration,
    render_driver_header,
    render_fabric,
    render_markdown,
    render_package,
    validate_configuration,
)

EXAMPLE = REPO / "hw" / "interconnects" / "tilelink" / "examples" / "auriga_custom_soc.json"
AURIGA = REPO / "hw" / "auriga" / "data" / "auriga_soc.json"
GENERATOR = TOOL_DIR / "generate_tilelink_soc.py"


class TileLinkSoCGeneratorTests(unittest.TestCase):
    def setUp(self):
        self.config = load_configuration(EXAMPLE)

    def test_example_renders_named_master_and_device_ports(self):
        rtl = render_fabric(self.config)
        self.assertIn("module auriga_custom_tlul_fabric", rtl)
        self.assertIn("master_cpu_instruction_tl_i", rtl)
        self.assertIn("master_dma_tl_o", rtl)
        self.assertIn("device_boot_rom_tl_o", rtl)
        self.assertIn("device_timer_tl_i", rtl)
        self.assertIn("device_dma_regs_tl_o", rtl)
        self.assertIn("slave_base[2] = 32'h40000000;", rtl)
        self.assertIn("slave_mask[3] = 32'hFFFFF000;", rtl)

    def test_example_renders_driver_base_addresses_and_registers(self):
        header = render_driver_header(self.config)
        self.assertIn("#define AURIGA_CUSTOM_GPIO_BASE_ADDR UINT32_C(0x40000000)", header)
        self.assertIn("#define AURIGA_CUSTOM_TIMER_COMPARE_OFFSET UINT32_C(0x00000004)", header)
        self.assertIn(
            "#define AURIGA_CUSTOM_DMA_REGS_STATUS_ADDR "
            "(AURIGA_CUSTOM_DMA_REGS_BASE_ADDR + AURIGA_CUSTOM_DMA_REGS_STATUS_OFFSET)",
            header,
        )

    def test_driver_header_rejects_macro_name_collisions(self):
        self.config["slaves"][1]["name"] = "GPIO"
        with self.assertRaisesRegex(ConfigurationError, "macro collision"):
            render_driver_header(self.config)

    def test_rejects_overlapping_device_windows(self):
        self.config["slaves"][1]["base"] = "0x00000000"
        with self.assertRaisesRegex(ConfigurationError, "overlaps"):
            validate_configuration(self.config)

    def test_rejects_duplicate_master_names(self):
        self.config["masters"][1]["name"] = self.config["masters"][0]["name"]
        with self.assertRaisesRegex(ConfigurationError, "duplicate name"):
            validate_configuration(self.config)

    def test_rejects_invalid_endpoint_tilelink_port(self):
        self.config["masters"][0]["tilelink"]["request_port"] = "not-a-port"
        with self.assertRaisesRegex(ConfigurationError, "tilelink.request_port"):
            validate_configuration(self.config)

    def test_rejects_register_outside_slave_window(self):
        self.config["slaves"][2]["registers"][0]["offset"] = "0x1000"
        with self.assertRaisesRegex(ConfigurationError, "outside its slave range"):
            validate_configuration(self.config)

    def test_rejects_unaligned_or_non_power_of_two_range(self):
        self.config["slaves"][0]["size"] = "0x1800"
        with self.assertRaisesRegex(ConfigurationError, "power of two"):
            validate_configuration(self.config)

    def test_rejects_unsupported_reset_contract(self):
        self.config["soc"]["reset"]["polarity"] = "active_high"
        with self.assertRaisesRegex(ConfigurationError, "asynchronous active-low"):
            validate_configuration(self.config)

    def test_json_configuration_is_portable_standard_json(self):
        parsed = json.loads(EXAMPLE.read_text(encoding="utf-8"))
        self.assertEqual(parsed["schema_version"], 1)

    def test_accepts_decimal_address_strings(self):
        self.config["slaves"][0]["base"] = "0"
        self.config["slaves"][0]["size"] = "65536"
        validate_configuration(self.config)

    def test_schema_1_rejects_schema_2_features(self):
        self.config["irqs"] = [{"name": "uart", "id": 1}]
        with self.assertRaisesRegex(ConfigurationError, "requires schema_version 2"):
            validate_configuration(self.config)
        del self.config["irqs"]
        self.config["slaves"][0]["internal"] = True
        with self.assertRaisesRegex(ConfigurationError, "requires schema_version 2"):
            validate_configuration(self.config)


class AurigaSocMapTests(unittest.TestCase):
    def setUp(self):
        self.config = load_configuration(AURIGA)

    def test_register_maps_are_pulled_in_from_their_sources(self):
        slaves = {slave["name"]: slave for slave in self.config["slaves"]}
        self.assertEqual(
            {r["name"] for r in slaves["syscon"]["registers"]} >= {"STATUS", "SOC_ID", "SCRATCH1"},
            True,
        )
        self.assertIn("PRIORITY", {r["name"] for r in slaves["irq_ctrl"]["registers"]})
        self.assertIn("ALT_FUNC", {r["name"] for r in slaves["gpio"]["registers"]})
        self.assertIn("REMAINING", {r["name"] for r in slaves["dma_ctrl"]["registers"]})

    def test_package_has_indices_windows_and_interrupts(self):
        package = render_package(self.config)
        self.assertIn("package auriga_soc_map_pkg;", package)
        self.assertIn("localparam logic [31:0] SOC_VERSION = 32'h00010000;", package)
        self.assertIn("localparam int unsigned NUM_DEVICES = 8;", package)
        self.assertIn("localparam int unsigned NUM_IRQ_SOURCES = 8;", package)
        self.assertIn("localparam int unsigned BOOT_ROM_INDEX = 0;", package)
        self.assertIn("localparam int unsigned DMA_CTRL_INDEX = 7;", package)
        self.assertIn("localparam logic [31:0] UART_BASE = 32'h40002000;", package)
        self.assertIn("localparam logic [31:0] SYSCON_BASE = 32'hF0000000;", package)
        self.assertIn("localparam int unsigned IRQ_DMA = 4;", package)
        self.assertNotIn("IRQ_TIMER", package, "the timer is a direct route, not a numbered source")

    def test_internal_devices_are_not_external_indices(self):
        package = render_package(self.config)
        self.assertNotIn("SYSCON_INDEX", package)
        self.assertNotIn("IRQ_CTRL_INDEX", package)

    def test_header_has_registers_and_interrupt_numbers(self):
        header = render_driver_header(self.config)
        self.assertIn("#define AURIGA_SYSCON_BASE_ADDR UINT32_C(0xF0000000)", header)
        self.assertIn("#define AURIGA_SYSCON_SCRATCH0_OFFSET UINT32_C(0x00000020)", header)
        self.assertIn("#define AURIGA_IRQ_CTRL_PRIORITY_COUNT UINT32_C(31)", header)
        self.assertIn("#define AURIGA_IRQ_CTRL_PRIORITY_STRIDE UINT32_C(0x00000004)", header)
        self.assertIn("#define AURIGA_IRQ_UART_RX UINT32_C(2)", header)
        self.assertIn("#define AURIGA_NUM_IRQ_SOURCES UINT32_C(8)", header)

    def test_markdown_lists_every_device_and_interrupt(self):
        document = render_markdown(self.config)
        for slave in self.config["slaves"]:
            self.assertIn(f"`{slave['name']}`", document)
        self.assertIn("direct: `machine_timer`", document)

    def test_outputs_are_deterministic(self):
        self.assertEqual(render_package(self.config), render_package(load_configuration(AURIGA)))

    def test_rejects_duplicate_or_gapped_interrupt_ids(self):
        broken = copy.deepcopy(self.config)
        broken["irqs"][1]["id"] = 1
        with self.assertRaisesRegex(ConfigurationError, "duplicate id"):
            validate_configuration(broken)
        broken = copy.deepcopy(self.config)
        broken["irqs"][7]["id"] = 12
        with self.assertRaisesRegex(ConfigurationError, "consecutive"):
            validate_configuration(broken)

    def test_rejects_interrupt_with_both_id_and_route(self):
        broken = copy.deepcopy(self.config)
        broken["irqs"][0]["route"] = "machine_timer"
        with self.assertRaisesRegex(ConfigurationError, "exactly one"):
            validate_configuration(broken)

    def test_rejects_interrupt_id_out_of_range(self):
        broken = copy.deepcopy(self.config)
        broken["irqs"][0]["id"] = 32
        with self.assertRaisesRegex(ConfigurationError, "between 1 and 31"):
            validate_configuration(broken)

    def test_rejects_overlap_between_internal_and_external_windows(self):
        broken = copy.deepcopy(self.config)
        broken["slaves"][0]["base"] = "0x40000000"
        with self.assertRaisesRegex(ConfigurationError, "overlaps"):
            validate_configuration(broken)

    def test_rejects_bad_version(self):
        broken = copy.deepcopy(self.config)
        broken["soc"]["version"] = "1.0"
        with self.assertRaisesRegex(ConfigurationError, "soc.version"):
            validate_configuration(broken)

    def test_core_local_memories_are_in_package_header_and_document(self):
        self.assertIn("localparam logic [31:0] ITCM_BASE = 32'h10000000;", render_package(self.config))
        self.assertIn("localparam logic [31:0] DTCM_MASK = 32'hFFFF0000;", render_package(self.config))
        header = render_driver_header(self.config)
        self.assertIn("#define AURIGA_ITCM_BASE_ADDR UINT32_C(0x10000000)", header)
        self.assertIn("#define AURIGA_DTCM_SIZE UINT32_C(0x00010000)", header)
        document = render_markdown(self.config)
        self.assertIn("## Core-local memories", document)
        self.assertIn("| `itcm` | `0x10000000` |", document)
        # They are not on the fabric: no device index, and the device count is unchanged
        self.assertNotIn("ITCM_INDEX", render_package(self.config))
        self.assertIn("NUM_DEVICES = 8;", render_package(self.config))

    def test_rejects_core_local_memory_overlapping_a_device(self):
        broken = copy.deepcopy(self.config)
        broken["core_local_memories"][0]["base"] = "0x40000000"
        with self.assertRaisesRegex(ConfigurationError, "overlaps"):
            validate_configuration(broken)

    def test_rejects_overlapping_core_local_memories(self):
        broken = copy.deepcopy(self.config)
        broken["core_local_memories"][1]["base"] = broken["core_local_memories"][0]["base"]
        with self.assertRaisesRegex(ConfigurationError, "overlaps"):
            validate_configuration(broken)

    def test_rejects_unaligned_core_local_memory(self):
        broken = copy.deepcopy(self.config)
        broken["core_local_memories"][0]["base"] = "0x10001000"
        with self.assertRaisesRegex(ConfigurationError, "aligned"):
            validate_configuration(broken)

    def test_rejects_core_local_memory_named_like_a_device(self):
        broken = copy.deepcopy(self.config)
        broken["core_local_memories"][0]["name"] = "gpio"
        with self.assertRaisesRegex(ConfigurationError, "already used"):
            validate_configuration(broken)

    def test_missing_register_map_is_reported(self):
        with tempfile.TemporaryDirectory() as directory:
            broken = copy.deepcopy(json.loads(AURIGA.read_text(encoding="utf-8")))
            broken["slaves"][0]["register_map"] = "nope.json"
            path = Path(directory) / "soc.json"
            path.write_text(json.dumps(broken), encoding="utf-8")
            with self.assertRaisesRegex(ConfigurationError, "cannot read"):
                load_configuration(path)


class GeneratedFilesAreFreshTests(unittest.TestCase):
    """The committed generated files must match what the generator produces."""

    def run_generator(self, *args):
        return subprocess.run(
            [sys.executable, str(GENERATOR), str(AURIGA), *args],
            capture_output=True,
            text=True,
        )

    def test_committed_outputs_are_current(self):
        result = self.run_generator(
            "--package", str(REPO / "hw/auriga/rtl/auriga_soc_map_pkg.sv"),
            "--driver-header", str(REPO / "sw/include/auriga_soc_regs.h"),
            "--doc", str(REPO / "hw/auriga/doc/address_map.md"),
            "--check",
        )
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_check_detects_a_stale_file(self):
        with tempfile.TemporaryDirectory() as directory:
            package = Path(directory) / "pkg.sv"
            self.assertEqual(self.run_generator("--package", str(package)).returncode, 0)
            self.assertEqual(self.run_generator("--package", str(package), "--check").returncode, 0)
            package.write_text(package.read_text(encoding="utf-8") + "// edited\n", encoding="utf-8")
            result = self.run_generator("--package", str(package), "--check")
            self.assertEqual(result.returncode, 1)
            self.assertIn("out of date", result.stderr)

    def test_check_detects_a_missing_file(self):
        with tempfile.TemporaryDirectory() as directory:
            result = self.run_generator("--package", str(Path(directory) / "missing.sv"), "--check")
            self.assertEqual(result.returncode, 1)


class RegisterMapMatchesRtlTests(unittest.TestCase):
    """Register offsets live in JSON (for software) and in RTL; keep them equal."""

    LOCALPARAM = re.compile(r"localparam\s+logic\s*\[\d+:0\]\s+OFF_(\w+)\s*=\s*\d+'h([0-9A-Fa-f_]+)\s*;")

    def check(self, rtl, registers_json, extra_rtl=()):
        rtl_offsets = {}
        for path in (rtl, *extra_rtl):
            rtl_offsets.update(
                {
                    name: int(value.replace("_", ""), 16)
                    for name, value in self.LOCALPARAM.findall((REPO / path).read_text(encoding="utf-8"))
                }
            )
        registers = json.loads((REPO / registers_json).read_text(encoding="utf-8"))["registers"]
        # A register array (count > 1) is described by its first register; the RTL names the
        # block base, and only those names that the RTL declares are compared.
        json_scalars = {r["name"]: int(r["offset"], 16) for r in registers if r.get("count", 1) == 1}
        json_arrays = {r["name"]: int(r["offset"], 16) for r in registers if r.get("count", 1) > 1}
        self.assertTrue(rtl_offsets, f"no OFF_ localparams found in {rtl}")
        rtl_scalars = {n: o for n, o in rtl_offsets.items() if n not in json_arrays}
        rtl_arrays = {n: o for n, o in rtl_offsets.items() if n in json_arrays}
        self.assertEqual(rtl_scalars, json_scalars, f"{rtl} and {registers_json} disagree")
        for name, offset in rtl_arrays.items():
            self.assertEqual(offset, json_arrays[name], f"{name} in {rtl} and {registers_json} disagree")

    def test_syscon(self):
        # The debug registers of the system controller window live in the debug monitor.
        self.check(
            "hw/system/rtl/auriga_syscon.sv",
            "hw/system/data/syscon_regs.json",
            extra_rtl=("hw/system/rtl/auriga_debug_monitor.sv",),
        )

    def test_irq_ctrl(self):
        self.check("hw/system/rtl/auriga_irq_ctrl.sv", "hw/system/data/irq_ctrl_regs.json")

    def test_dma(self):
        self.check("hw/dma/rtl/tlul_dma.sv", "hw/dma/data/dma_regs.json")


if __name__ == "__main__":
    unittest.main()
