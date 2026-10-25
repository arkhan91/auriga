#!/usr/bin/env python3
"""Generate TileLink SoC fabric RTL and optional C register definitions from JSON."""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path
from typing import Any


IDENTIFIER = re.compile(r"^[A-Za-z_][A-Za-z0-9_$]*$")
MAX_ADDRESS = 1 << 32
MAX_PORTS = 16


class ConfigurationError(ValueError):
    """Raised when a TileLink fabric configuration is invalid."""


def _identifier(value: Any, description: str) -> str:
    if not isinstance(value, str) or not IDENTIFIER.fullmatch(value):
        raise ConfigurationError(f"{description} must be a SystemVerilog identifier")
    return value


def _address(value: Any, description: str) -> int:
    if isinstance(value, bool) or not isinstance(value, (int, str)):
        raise ConfigurationError(f"{description} must be a 32-bit address or size")
    try:
        if isinstance(value, str):
            value = value.strip()
            result = int(value, 16) if value.lower().startswith("0x") else int(value, 10)
        else:
            result = value
    except (TypeError, ValueError):
        raise ConfigurationError(f"{description} must be a 32-bit address or size") from None
    if result < 0 or result >= MAX_ADDRESS:
        raise ConfigurationError(f"{description} must be between 0 and 0xffffffff")
    return result


def load_configuration(path: Path) -> dict[str, Any]:
    try:
        config = json.loads(path.read_text(encoding="utf-8"))
    except OSError as error:
        raise ConfigurationError(f"cannot read configuration {path}: {error}") from error
    except json.JSONDecodeError as error:
        raise ConfigurationError(
            f"invalid JSON in {path}:{error.lineno}:{error.colno}: {error.msg}"
        ) from error
    validate_configuration(config)
    return config


def validate_configuration(config: Any) -> None:
    if not isinstance(config, dict):
        raise ConfigurationError("configuration root must be a JSON object")
    if config.get("schema_version") != 1:
        raise ConfigurationError("schema_version must be 1")

    soc = config.get("soc")
    if not isinstance(soc, dict):
        raise ConfigurationError("soc must be a JSON object")
    _identifier(soc.get("name"), "soc.name")
    if not isinstance(soc.get("description", ""), str):
        raise ConfigurationError("soc.description must be a string")
    clock = soc.get("clock")
    if not isinstance(clock, dict) or clock.get("port") != "clk_i":
        raise ConfigurationError('soc.clock.port must be "clk_i"')
    frequency_hz = clock.get("frequency_hz")
    if isinstance(frequency_hz, bool) or not isinstance(frequency_hz, int) or frequency_hz <= 0:
        raise ConfigurationError("soc.clock.frequency_hz must be a positive integer")
    reset = soc.get("reset")
    if (
        not isinstance(reset, dict)
        or reset.get("port") != "arst_ni"
        or reset.get("polarity") != "active_low"
        or reset.get("asynchronous") is not True
    ):
        raise ConfigurationError(
            'soc.reset must describe asynchronous active-low "arst_ni"'
        )

    bus = config.get("bus")
    if not isinstance(bus, dict):
        raise ConfigurationError("bus must be a JSON object")
    if bus.get("protocol") != "TileLink-UL":
        raise ConfigurationError('bus.protocol must be "TileLink-UL"')
    if bus.get("data_width") != 32 or bus.get("source_width") != 4:
        raise ConfigurationError("the current fabric requires data_width=32 and source_width=4")

    for key in ("masters", "slaves"):
        ports = config.get(key)
        if not isinstance(ports, list) or not 1 <= len(ports) <= MAX_PORTS:
            raise ConfigurationError(f"{key} must contain between 1 and {MAX_PORTS} entries")
        names: set[str] = set()
        for index, port in enumerate(ports):
            prefix = f"{key}[{index}]"
            if not isinstance(port, dict):
                raise ConfigurationError(f"{prefix} must be a JSON object")
            name = _identifier(port.get("name"), f"{prefix}.name")
            if name in names:
                raise ConfigurationError(f"{key} contains duplicate name {name!r}")
            names.add(name)
            _identifier(port.get("module"), f"{prefix}.module")
            _identifier(port.get("instance"), f"{prefix}.instance")
            tilelink = port.get("tilelink")
            if not isinstance(tilelink, dict):
                raise ConfigurationError(f"{prefix}.tilelink must be a JSON object")
            _identifier(tilelink.get("request_port"), f"{prefix}.tilelink.request_port")
            _identifier(tilelink.get("response_port"), f"{prefix}.tilelink.response_port")
            if not isinstance(port.get("role", port.get("description", "")), str):
                raise ConfigurationError(f"{prefix}.role/description must be a string")
            parameters = port.get("parameters", {})
            if not isinstance(parameters, dict):
                raise ConfigurationError(f"{prefix}.parameters must be a JSON object")
            if not all(isinstance(name, str) for name in parameters):
                raise ConfigurationError(f"{prefix}.parameters keys must be strings")

    regions: list[tuple[int, int, str]] = []
    for index, slave in enumerate(config["slaves"]):
        prefix = f"slaves[{index}]"
        base = _address(slave.get("base"), f"{prefix}.base")
        size = _address(slave.get("size"), f"{prefix}.size")
        if size < 4 or size & (size - 1):
            raise ConfigurationError(f"{prefix}.size must be a power of two of at least 4 bytes")
        if base % size:
            raise ConfigurationError(f"{prefix}.base must be aligned to its size")
        end = base + size
        if end > MAX_ADDRESS:
            raise ConfigurationError(f"{prefix} address range extends beyond 0xffffffff")
        for other_base, other_end, other_name in regions:
            if base < other_end and other_base < end:
                raise ConfigurationError(
                    f"slave {slave['name']!r} overlaps address range for {other_name!r}"
                )
        regions.append((base, end, slave["name"]))

        registers = slave.get("registers", [])
        if not isinstance(registers, list):
            raise ConfigurationError(f"{prefix}.registers must be an array")
        register_names: set[str] = set()
        register_offsets: set[int] = set()
        for register_index, register in enumerate(registers):
            register_prefix = f"{prefix}.registers[{register_index}]"
            if not isinstance(register, dict):
                raise ConfigurationError(f"{register_prefix} must be a JSON object")
            register_name = _identifier(register.get("name"), f"{register_prefix}.name")
            offset = _address(register.get("offset"), f"{register_prefix}.offset")
            if offset % 4:
                raise ConfigurationError(f"{register_prefix}.offset must be 4-byte aligned")
            if offset + 4 > size:
                raise ConfigurationError(f"{register_prefix}.offset is outside its slave range")
            if register_name in register_names or offset in register_offsets:
                raise ConfigurationError(f"{prefix}.registers contains a duplicate name or offset")
            register_names.add(register_name)
            register_offsets.add(offset)
            if not isinstance(register.get("access"), str) or not register["access"]:
                raise ConfigurationError(f"{register_prefix}.access must be a non-empty string")


def _hex(value: int) -> str:
    return f"32'h{value:08X}"


def render_fabric(config: dict[str, Any]) -> str:
    validate_configuration(config)
    name = config["soc"]["name"] + "_tlul_fabric"
    masters = config["masters"]
    slaves = config["slaves"]
    ports = [
        "    input logic clk_i",
        "    input logic arst_ni",
    ]
    for master in masters:
        ports.extend(
            (
                f"    input  tlul_pkg::tl_h2d_t master_{master['name']}_tl_i",
                f"    output tlul_pkg::tl_d2h_t master_{master['name']}_tl_o",
            )
        )
    for slave in slaves:
        ports.extend(
            (
                f"    output tlul_pkg::tl_h2d_t device_{slave['name']}_tl_o",
                f"    input  tlul_pkg::tl_d2h_t device_{slave['name']}_tl_i",
            )
        )
    ports_text = ",\n".join(ports)

    assignments = []
    for index, master in enumerate(masters):
        assignments.extend(
            (
                f"        host_i[{index}] = master_{master['name']}_tl_i;",
                f"        master_{master['name']}_tl_o = host_o[{index}];",
            )
        )
    for index, slave in enumerate(slaves):
        base = _address(slave["base"], f"slaves[{index}].base")
        size = _address(slave["size"], f"slaves[{index}].size")
        mask = MAX_ADDRESS - size
        assignments.extend(
            (
                f"        slave_base[{index}] = {_hex(base)};",
                f"        slave_mask[{index}] = {_hex(mask)};",
                f"        device_{slave['name']}_tl_o = device_o[{index}];",
                f"        device_i[{index}] = device_{slave['name']}_tl_i;",
            )
        )

    return f"""// Generated by generate_tilelink_soc.py. Do not edit this file.
// Source configuration: {config['soc']['name']}
module {name} (
{ports_text}
);
    localparam int unsigned NUM_MASTERS = {len(masters)};
    localparam int unsigned NUM_SLAVES = {len(slaves)};

    tlul_pkg::tl_h2d_t host_i [NUM_MASTERS];
    tlul_pkg::tl_d2h_t host_o [NUM_MASTERS];
    tlul_pkg::tl_h2d_t device_o [NUM_SLAVES];
    tlul_pkg::tl_d2h_t device_i [NUM_SLAVES];
    logic [31:0] slave_base [NUM_SLAVES];
    logic [31:0] slave_mask [NUM_SLAVES];

    always_comb begin
{chr(10).join(assignments)}
    end

    tlul_interconnect #(
        .NUM_MASTERS(NUM_MASTERS),
        .NUM_SLAVES(NUM_SLAVES)
    ) u_tlul_interconnect (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .slave_base_i(slave_base),
        .slave_mask_i(slave_mask),
        .host_i(host_i),
        .host_o(host_o),
        .device_o(device_o),
        .device_i(device_i)
    );
endmodule : {name}
"""


def _c_identifier(value: str) -> str:
    return re.sub(r"[^A-Za-z0-9]+", "_", value).strip("_").upper()


def render_driver_header(config: dict[str, Any]) -> str:
    validate_configuration(config)
    soc_prefix = _c_identifier(config["soc"]["name"])
    macros: set[str] = set()
    lines = [
        "/* Generated by generate_tilelink_soc.py. Do not edit this file. */",
        f"/* Source configuration: {config['soc']['name']} */",
        "#ifndef " + f"{soc_prefix}_TILELINK_REGS_H",
        "#define " + f"{soc_prefix}_TILELINK_REGS_H",
        "",
        "#include <stdint.h>",
        "",
    ]
    for index, slave in enumerate(config["slaves"]):
        prefix = f"{soc_prefix}_{_c_identifier(slave['name'])}"
        base = _address(slave["base"], f"slaves[{index}].base")
        size = _address(slave["size"], f"slaves[{index}].size")
        definitions = [
            (f"{prefix}_BASE_ADDR", f"UINT32_C(0x{base:08X})"),
            (f"{prefix}_SIZE", f"UINT32_C(0x{size:08X})"),
        ]
        for register_index, register in enumerate(slave.get("registers", [])):
            offset = _address(
                register["offset"], f"slaves[{index}].registers[{register_index}].offset"
            )
            register_prefix = f"{prefix}_{_c_identifier(register['name'])}"
            definitions.extend(
                (
                    (f"{register_prefix}_OFFSET", f"UINT32_C(0x{offset:08X})"),
                    (
                        f"{register_prefix}_ADDR",
                        f"({prefix}_BASE_ADDR + {register_prefix}_OFFSET)",
                    ),
                )
            )
        for macro, value in definitions:
            if macro in macros:
                raise ConfigurationError(
                    f"driver header macro collision for {macro}; rename the device or register"
                )
            macros.add(macro)
            lines.append(f"#define {macro} {value}")
        lines.append("")
    lines.extend((f"#endif /* {soc_prefix}_TILELINK_REGS_H */", ""))
    return "\n".join(lines)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Generate TileLink-UL SoC fabric RTL and optional C register definitions from JSON."
    )
    parser.add_argument("config", type=Path, help="SoC JSON configuration")
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        help="SystemVerilog output path (defaults to <soc-name>_tlul_fabric.sv)",
    )
    parser.add_argument(
        "--driver-header",
        type=Path,
        metavar="PATH",
        help="also generate a C header containing device base addresses and register offsets",
    )
    args = parser.parse_args(argv)
    try:
        config = load_configuration(args.config)
        output = args.output or Path(f"{config['soc']['name']}_tlul_fabric.sv")
        fabric = render_fabric(config)
        driver_header = render_driver_header(config) if args.driver_header else None
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_text(fabric, encoding="utf-8", newline="\n")
        if args.driver_header and driver_header is not None:
            args.driver_header.parent.mkdir(parents=True, exist_ok=True)
            args.driver_header.write_text(driver_header, encoding="utf-8", newline="\n")
    except (ConfigurationError, OSError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 2
    print(f"Generated {output}")
    if args.driver_header:
        print(f"Generated {args.driver_header}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
