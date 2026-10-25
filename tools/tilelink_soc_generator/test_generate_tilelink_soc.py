import json
import sys
import unittest
from pathlib import Path

TOOL_DIR = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOL_DIR))

from generate_tilelink_soc import (  # noqa: E402
    ConfigurationError,
    load_configuration,
    render_fabric,
    render_driver_header,
    validate_configuration,
)

EXAMPLE = (
    TOOL_DIR.parents[2]
    / "hw"
    / "interconnects"
    / "tilelink"
    / "examples"
    / "auriga_custom_soc.json"
)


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


if __name__ == "__main__":
    unittest.main()
