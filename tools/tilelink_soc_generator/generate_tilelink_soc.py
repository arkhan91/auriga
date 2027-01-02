#!/usr/bin/env python3
"""Generate SoC infrastructure from one JSON description.

From a single SoC description (hosts, device address windows, register maps and
interrupts) this tool can produce:

  * a TileLink-UL crossbar wrapper with named master/device ports,
  * a SystemVerilog address-map package (device windows and indices, interrupt
    numbers) that RTL imports instead of hard-coding addresses,
  * a C header with device base addresses, register offsets and interrupt numbers\n    (and the windows of core-local memories, which are not on the fabric),
  * a Markdown address-map document.

All outputs are deterministic. `--check` compares them with the files on disk so
a stale generated file is caught in CI instead of shipping.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path
from typing import Any


IDENTIFIER = re.compile(r"^[A-Za-z_][A-Za-z0-9_$]*$")
VERSION = re.compile(r"^(\d{1,3})\.(\d{1,3})\.(\d{1,3})$")
MAX_ADDRESS = 1 << 32
MAX_PORTS = 16
MAX_IRQ_ID = 31
SCHEMA_VERSIONS = (1, 2)
V2_ONLY_SOC_KEYS = ("version",)
V2_ONLY_SLAVE_KEYS = ("internal", "register_map")


class ConfigurationError(ValueError):
    """Raised when a SoC configuration is invalid."""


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


def _read_json(path: Path) -> Any:
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except OSError as error:
        raise ConfigurationError(f"cannot read {path}: {error}") from error
    except json.JSONDecodeError as error:
        raise ConfigurationError(
            f"invalid JSON in {path}:{error.lineno}:{error.colno}: {error.msg}"
        ) from error


def load_configuration(path: Path) -> dict[str, Any]:
    """Read a SoC description, resolve register-map references, and validate it."""
    config = _read_json(path)
    if isinstance(config, dict) and isinstance(config.get("slaves"), list):
        for index, slave in enumerate(config["slaves"]):
            if not isinstance(slave, dict) or "register_map" not in slave:
                continue
            reference = slave["register_map"]
            if not isinstance(reference, str) or not reference:
                raise ConfigurationError(f"slaves[{index}].register_map must be a path")
            register_file = (path.parent / reference).resolve()
            register_map = _read_json(register_file)
            registers = register_map.get("registers") if isinstance(register_map, dict) else None
            if not isinstance(registers, list):
                raise ConfigurationError(f"{register_file} has no 'registers' array")
            slave["registers"] = list(registers) + list(slave.get("registers", []))
    number_slave_irqs(config)
    validate_configuration(config)
    return config


def number_slave_irqs(config: Any) -> None:
    """Give interrupts that a device declares (`"irqs": {port: name}`) a number.

    Names already in the top-level `irqs` list keep their entry; new ones are
    appended with the next free id, so adding a device does not renumber the
    existing interrupts.
    """
    if not isinstance(config, dict) or not isinstance(config.get("slaves"), list):
        return
    declared: dict[str, str] = {}
    for index, slave in enumerate(config["slaves"]):
        if not isinstance(slave, dict) or "irqs" not in slave:
            continue
        ports = slave["irqs"]
        if not isinstance(ports, dict):
            raise ConfigurationError(f"slaves[{index}].irqs must map a module port to an interrupt name")
        for port, name in ports.items():
            _identifier(port, f"slaves[{index}].irqs port")
            _identifier(name, f"slaves[{index}].irqs.{port}")
            if name in declared:
                raise ConfigurationError(
                    f"interrupt {name!r} is driven by both {declared[name]!r} and {slave.get('name')!r}"
                )
            declared[name] = slave.get("name")
    if not declared:
        return
    irqs = config.setdefault("irqs", [])
    if not isinstance(irqs, list) or not all(isinstance(irq, dict) for irq in irqs):
        return  # validate_configuration reports it
    known = {irq.get("name") for irq in irqs}
    highest = max((irq["id"] for irq in irqs if isinstance(irq.get("id"), int)), default=0)
    for name, slave_name in declared.items():
        if name not in known:
            highest += 1
            irqs.append({"name": name, "id": highest, "description": f"Interrupt of {slave_name}"})


def validate_configuration(config: Any) -> None:
    if not isinstance(config, dict):
        raise ConfigurationError("configuration root must be a JSON object")
    schema = config.get("schema_version")
    if schema not in SCHEMA_VERSIONS:
        raise ConfigurationError("schema_version must be 1 or 2")

    soc = config.get("soc")
    if not isinstance(soc, dict):
        raise ConfigurationError("soc must be a JSON object")
    _identifier(soc.get("name"), "soc.name")
    if not isinstance(soc.get("description", ""), str):
        raise ConfigurationError("soc.description must be a string")
    if "version" in soc and not (isinstance(soc["version"], str) and VERSION.fullmatch(soc["version"])):
        raise ConfigurationError('soc.version must look like "1.2.3"')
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

    if schema == 1:
        for key in V2_ONLY_SOC_KEYS:
            if key in soc:
                raise ConfigurationError(f"soc.{key} requires schema_version 2")
        if "irqs" in config:
            raise ConfigurationError("irqs requires schema_version 2")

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
            if key == "slaves":
                if schema == 1:
                    for extra in V2_ONLY_SLAVE_KEYS:
                        if extra in port:
                            raise ConfigurationError(f"{prefix}.{extra} requires schema_version 2")
                if not isinstance(port.get("internal", False), bool):
                    raise ConfigurationError(f"{prefix}.internal must be true or false")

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
        register_ranges: list[tuple[int, int]] = []
        for register_index, register in enumerate(registers):
            register_prefix = f"{prefix}.registers[{register_index}]"
            if not isinstance(register, dict):
                raise ConfigurationError(f"{register_prefix} must be a JSON object")
            register_name = _identifier(register.get("name"), f"{register_prefix}.name")
            offset = _address(register.get("offset"), f"{register_prefix}.offset")
            if offset % 4:
                raise ConfigurationError(f"{register_prefix}.offset must be 4-byte aligned")
            count = register.get("count", 1)
            stride = register.get("stride", 4)
            if (
                isinstance(count, bool) or not isinstance(count, int) or count < 1
                or isinstance(stride, bool) or not isinstance(stride, int)
                or stride < 4 or stride % 4
            ):
                raise ConfigurationError(
                    f"{register_prefix}.count must be >= 1 and stride a multiple of 4"
                )
            last = offset + stride * (count - 1) + 4
            if last > size:
                raise ConfigurationError(f"{register_prefix}.offset is outside its slave range")
            if register_name in register_names:
                raise ConfigurationError(f"{prefix}.registers contains a duplicate name or offset")
            for other_start, other_last in register_ranges:
                if offset < other_last and other_start < last and count == 1:
                    raise ConfigurationError(
                        f"{prefix}.registers contains a duplicate name or offset"
                    )
            register_names.add(register_name)
            register_ranges.append((offset, last))
            if not isinstance(register.get("access"), str) or not register["access"]:
                raise ConfigurationError(f"{register_prefix}.access must be a non-empty string")

    if "core_local_memories" in config:
        if schema == 1:
            raise ConfigurationError("core_local_memories requires schema_version 2")
        local = config["core_local_memories"]
        if not isinstance(local, list):
            raise ConfigurationError("core_local_memories must be an array")
        local_names: set[str] = set()
        for index, memory in enumerate(local):
            prefix = f"core_local_memories[{index}]"
            if not isinstance(memory, dict):
                raise ConfigurationError(f"{prefix} must be a JSON object")
            name = _identifier(memory.get("name"), f"{prefix}.name")
            if name in local_names or name in {slave["name"] for slave in config["slaves"]}:
                raise ConfigurationError(f"{prefix}.name {name!r} is already used by a device")
            local_names.add(name)
            if not isinstance(memory.get("description", ""), str):
                raise ConfigurationError(f"{prefix}.description must be a string")
            base = _address(memory.get("base"), f"{prefix}.base")
            size = _address(memory.get("size"), f"{prefix}.size")
            if size < 8 or size & (size - 1):
                raise ConfigurationError(f"{prefix}.size must be a power of two of at least 8 bytes")
            if base % size:
                raise ConfigurationError(f"{prefix}.base must be aligned to its size")
            if base + size > MAX_ADDRESS:
                raise ConfigurationError(f"{prefix} address range extends beyond 0xffffffff")
            if not isinstance(memory.get("instruction_fetch", False), bool):
                raise ConfigurationError(f"{prefix}.instruction_fetch must be true or false")
            for other_base, other_end, other_name in regions:
                if base < other_end and other_base < base + size:
                    raise ConfigurationError(
                        f"core-local memory {name!r} overlaps address range for {other_name!r}"
                    )
            regions.append((base, base + size, name))

    if "irqs" in config:
        irqs = config["irqs"]
        if not isinstance(irqs, list):
            raise ConfigurationError("irqs must be an array")
        names: set[str] = set()
        ids: set[int] = set()
        for index, irq in enumerate(irqs):
            prefix = f"irqs[{index}]"
            if not isinstance(irq, dict):
                raise ConfigurationError(f"{prefix} must be a JSON object")
            name = _identifier(irq.get("name"), f"{prefix}.name")
            if name in names:
                raise ConfigurationError(f"irqs contains duplicate name {name!r}")
            names.add(name)
            has_id = "id" in irq
            has_route = "route" in irq
            if has_id == has_route:
                raise ConfigurationError(f"{prefix} needs exactly one of 'id' or 'route'")
            if has_id:
                irq_id = irq["id"]
                if isinstance(irq_id, bool) or not isinstance(irq_id, int) or not 1 <= irq_id <= MAX_IRQ_ID:
                    raise ConfigurationError(f"{prefix}.id must be between 1 and {MAX_IRQ_ID}")
                if irq_id in ids:
                    raise ConfigurationError(f"irqs contains duplicate id {irq_id}")
                ids.add(irq_id)
            else:
                _identifier(irq["route"], f"{prefix}.route")
        if ids and ids != set(range(1, len(ids) + 1)):
            raise ConfigurationError("interrupt ids must be consecutive starting at 1")


def _hex(value: int) -> str:
    return f"32'h{value:08X}"


def external_slaves(config: dict[str, Any]) -> list[dict[str, Any]]:
    return [slave for slave in config["slaves"] if not slave.get("internal")]


def internal_slaves(config: dict[str, Any]) -> list[dict[str, Any]]:
    return [slave for slave in config["slaves"] if slave.get("internal")]

def core_local_memories(config: dict[str, Any]) -> list[dict[str, Any]]:
    return list(config.get("core_local_memories", []))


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


def _version_word(config: dict[str, Any]) -> int:
    match = VERSION.fullmatch(config["soc"].get("version", "0.0.0"))
    assert match is not None
    major, minor, patch = (int(part) for part in match.groups())
    if max(major, minor, patch) > 255:
        raise ConfigurationError("soc.version components must be at most 255")
    return (major << 16) | (minor << 8) | patch


def render_package(config: dict[str, Any]) -> str:
    """SystemVerilog package with the address map and interrupt numbers."""
    validate_configuration(config)
    soc = config["soc"]
    package = f"{soc['name']}_soc_map_pkg"
    external = external_slaves(config)
    internal = internal_slaves(config)
    lines = [
        "// Generated by generate_tilelink_soc.py. Do not edit this file.",
        f"// Source configuration: {soc['name']}",
        f"package {package};",
        "",
        f"    localparam logic [31:0] SOC_VERSION = {_hex(_version_word(config))};",
        f"    localparam int unsigned NUM_HOSTS = {len(config['masters'])};",
        f"    localparam int unsigned NUM_INTERNAL_DEVICES = {len(internal)};",
        f"    localparam int unsigned NUM_DEVICES = {len(external)};",
        "",
        "    // Hosts, in fabric order",
    ]
    for index, master in enumerate(config["masters"]):
        lines.append(f"    localparam int unsigned HOST_{_c_identifier(master['name'])} = {index};")

    def window(slave: dict[str, Any]) -> tuple[int, int, int]:
        base = _address(slave["base"], f"{slave['name']}.base")
        size = _address(slave["size"], f"{slave['name']}.size")
        return base, size, MAX_ADDRESS - size

    names: set[str] = set()

    def claim(macro: str) -> str:
        if macro in names:
            raise ConfigurationError(f"package constant collision for {macro}")
        names.add(macro)
        return macro

    lines.extend(("", "    // Internal devices (fabric slots 0..NUM_INTERNAL_DEVICES-1, owned by the platform)"))
    for slave in internal:
        base, size, mask = window(slave)
        prefix = _c_identifier(slave["name"])
        lines.extend(
            (
                f"    localparam logic [31:0] {claim(prefix + '_BASE')} = {_hex(base)};",
                f"    localparam logic [31:0] {claim(prefix + '_SIZE')} = {_hex(size)};",
                f"    localparam logic [31:0] {claim(prefix + '_MASK')} = {_hex(mask)};",
            )
        )

    lines.extend(("", "    // External devices: index into the platform's device arrays"))
    for index, slave in enumerate(external):
        base, size, mask = window(slave)
        prefix = _c_identifier(slave["name"])
        lines.extend(
            (
                f"    localparam int unsigned {claim(prefix + '_INDEX')} = {index};",
                f"    localparam logic [31:0] {claim(prefix + '_BASE')} = {_hex(base)};",
                f"    localparam logic [31:0] {claim(prefix + '_SIZE')} = {_hex(size)};",
                f"    localparam logic [31:0] {claim(prefix + '_MASK')} = {_hex(mask)};",
            )
        )

    local = core_local_memories(config)
    if local:
        lines.extend(("", "    // Core-local memories: inside the core complex, not on the fabric (maximum window)"))
        for memory in local:
            base, size, mask = window(memory)
            prefix = _c_identifier(memory["name"])
            lines.extend(
                (
                    f"    localparam logic [31:0] {claim(prefix + '_BASE')} = {_hex(base)};",
                    f"    localparam logic [31:0] {claim(prefix + '_SIZE')} = {_hex(size)};",
                    f"    localparam logic [31:0] {claim(prefix + '_MASK')} = {_hex(mask)};",
                )
            )

    lines.extend(
        (
            "",
            "    // Window of external device `index`",
            "    function automatic logic [31:0] device_base(input int unsigned index);",
            "        case (index)",
        )
    )
    for index, slave in enumerate(external):
        lines.append(f"            {index}: return {_c_identifier(slave['name'])}_BASE;")
    lines.extend(
        (
            "            default: return 32'h0000_0000;",
            "        endcase",
            "    endfunction",
            "",
            "    function automatic logic [31:0] device_mask(input int unsigned index);",
            "        case (index)",
        )
    )
    for index, slave in enumerate(external):
        lines.append(f"            {index}: return {_c_identifier(slave['name'])}_MASK;")
    lines.extend(("            default: return 32'hFFFF_FFFF;", "        endcase", "    endfunction"))

    irqs = config.get("irqs", [])
    sourced = [irq for irq in irqs if "id" in irq]
    lines.extend(("", "    // Interrupt controller sources (numbered from 1) and direct routes"))
    lines.append(f"    localparam int unsigned NUM_IRQ_SOURCES = {len(sourced)};")
    for irq in irqs:
        macro = "IRQ_" + _c_identifier(irq["name"])
        if "id" in irq:
            lines.append(f"    localparam int unsigned {claim(macro)} = {irq['id']};")
    lines.extend(("", f"endpackage : {package}", ""))
    return "\n".join(lines)


def _register_macros(slave: dict[str, Any], prefix: str, index: int) -> list[tuple[str, str]]:
    definitions: list[tuple[str, str]] = []
    for register_index, register in enumerate(slave.get("registers", [])):
        offset = _address(
            register["offset"], f"slaves[{index}].registers[{register_index}].offset"
        )
        register_prefix = f"{prefix}_{_c_identifier(register['name'])}"
        definitions.append((f"{register_prefix}_OFFSET", f"UINT32_C(0x{offset:08X})"))
        if register.get("count", 1) > 1:
            definitions.append((f"{register_prefix}_COUNT", f"UINT32_C({register['count']})"))
            definitions.append(
                (f"{register_prefix}_STRIDE", f"UINT32_C(0x{register.get('stride', 4):08X})")
            )
        else:
            definitions.append(
                (f"{register_prefix}_ADDR", f"({prefix}_BASE_ADDR + {register_prefix}_OFFSET)")
            )
    return definitions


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

    def emit(definitions: list[tuple[str, str]]) -> None:
        for macro, value in definitions:
            if macro in macros:
                raise ConfigurationError(
                    f"driver header macro collision for {macro}; rename the device or register"
                )
            macros.add(macro)
            lines.append(f"#define {macro} {value}")
        lines.append("")

    for index, slave in enumerate(config["slaves"]):
        prefix = f"{soc_prefix}_{_c_identifier(slave['name'])}"
        base = _address(slave["base"], f"slaves[{index}].base")
        size = _address(slave["size"], f"slaves[{index}].size")
        definitions = [
            (f"{prefix}_BASE_ADDR", f"UINT32_C(0x{base:08X})"),
            (f"{prefix}_SIZE", f"UINT32_C(0x{size:08X})"),
        ]
        definitions.extend(_register_macros(slave, prefix, index))
        emit(definitions)

    for index, memory in enumerate(core_local_memories(config)):
        prefix = f"{soc_prefix}_{_c_identifier(memory['name'])}"
        base = _address(memory["base"], f"core_local_memories[{index}].base")
        size = _address(memory["size"], f"core_local_memories[{index}].size")
        emit(
            [
                (f"{prefix}_BASE_ADDR", f"UINT32_C(0x{base:08X})"),
                (f"{prefix}_SIZE", f"UINT32_C(0x{size:08X})"),
            ]
        )

    irqs = config.get("irqs", [])
    if irqs:
        sourced = [irq for irq in irqs if "id" in irq]
        definitions = [(f"{soc_prefix}_NUM_IRQ_SOURCES", f"UINT32_C({len(sourced)})")]
        for irq in sourced:
            definitions.append(
                (f"{soc_prefix}_IRQ_{_c_identifier(irq['name'])}", f"UINT32_C({irq['id']})")
            )
        emit(definitions)

    lines.extend((f"#endif /* {soc_prefix}_TILELINK_REGS_H */", ""))
    return "\n".join(lines)


def render_markdown(config: dict[str, Any]) -> str:
    """Address-map document for humans."""
    validate_configuration(config)
    soc = config["soc"]
    frequency = soc["clock"]["frequency_hz"]
    lines = [
        "<!-- Generated by generate_tilelink_soc.py. Do not edit this file. -->",
        f"# {soc['name']} address map",
        "",
    ]
    if soc.get("description"):
        lines.extend((soc["description"], ""))
    lines.extend(
        (
            f"Clock `clk_i` {frequency / 1e6:g} MHz, asynchronous active-low reset `arst_ni`, "
            f"{config['bus']['protocol']} with {config['bus']['data_width']}-bit data and "
            f"{config['bus']['source_width']}-bit source. Version {soc.get('version', 'n/a')}.",
            "",
            "## Hosts",
            "",
            "| Fabric index | Host | Module | Role |",
            "| ---: | --- | --- | --- |",
        )
    )
    for index, master in enumerate(config["masters"]):
        lines.append(
            f"| {index} | `{master['name']}` | `{master['module']}` | {master.get('role', '')} |"
        )

    lines.extend(
        (
            "",
            "## Devices",
            "",
            "Internal devices belong to the platform; external devices are wired by the SoC. "
            "Windows are naturally aligned and do not overlap.",
            "",
            "| Fabric slot | Device | Base | Last byte | Size | Decode mask | Module | Kind |",
            "| ---: | --- | --- | --- | --- | --- | --- | --- |",
        )
    )
    ordered = internal_slaves(config) + external_slaves(config)
    for index, slave in enumerate(ordered):
        base = _address(slave["base"], f"{slave['name']}.base")
        size = _address(slave["size"], f"{slave['name']}.size")
        kind = "internal" if slave.get("internal") else "external"
        size_text = f"{size // 1024} KiB" if size >= 1024 else f"{size} B"
        lines.append(
            f"| {index} | `{slave['name']}` | `0x{base:08X}` | `0x{base + size - 1:08X}` | "
            f"{size_text} | `0x{MAX_ADDRESS - size:08X}` | `{slave['module']}` | {kind} |"
        )

    local = core_local_memories(config)
    if local:
        lines.extend(
            (
                "",
                "## Core-local memories",
                "",
                "Tightly coupled memories inside the core complex. They are not on the fabric: "
                "the core reaches them, and so does the JTAG system bus access (DMA does not). "
                "The window is the largest size the address map reserves; the memory fitted "
                "is set by the `CORE_*TCM_WORDS` parameters of `auriga_soc` (0 = not present).",
                "",
                "| Memory | Base | Last byte | Window | Core access | Description |",
                "| --- | --- | --- | --- | --- | --- |",
            )
        )
        for memory in local:
            base = _address(memory["base"], f"{memory['name']}.base")
            size = _address(memory["size"], f"{memory['name']}.size")
            size_text = f"{size // 1024} KiB" if size >= 1024 else f"{size} B"
            access = "instruction fetch, load, store" if memory.get("instruction_fetch") else "load, store"
            lines.append(
                f"| `{memory['name']}` | `0x{base:08X}` | `0x{base + size - 1:08X}` | {size_text} | "
                f"{access} | {memory.get('description', '')} |"
            )

    irqs = config.get("irqs", [])
    if irqs:
        lines.extend(
            (
                "",
                "## Interrupts",
                "",
                "| Source | Name | Description |",
                "| --- | --- | --- |",
            )
        )
        for irq in irqs:
            source = str(irq["id"]) if "id" in irq else f"direct: `{irq['route']}`"
            lines.append(f"| {source} | `{irq['name']}` | {irq.get('description', '')} |")

    for slave in ordered:
        registers = slave.get("registers", [])
        if not registers:
            continue
        lines.extend(
            (
                "",
                f"## `{slave['name']}` registers (base `0x{_address(slave['base'], 'base'):08X}`)",
                "",
                "| Offset | Register | Access | Reset |",
                "| --- | --- | --- | --- |",
            )
        )
        for register in registers:
            offset = _address(register["offset"], f"{slave['name']}.{register['name']}.offset")
            name = register["name"]
            if register.get("count", 1) > 1:
                name += f"[{register['count']}]"
            lines.append(
                f"| `0x{offset:03X}` | `{name}` | {register['access']} | "
                f"{register.get('reset', '')} |"
            )
    lines.append("")
    return "\n".join(lines)


def render_outputs(config: dict[str, Any], args: argparse.Namespace) -> list[tuple[Path, str]]:
    outputs: list[tuple[Path, str]] = []
    wanted_fabric = args.output
    if wanted_fabric is None and not (args.package or args.driver_header or args.doc):
        wanted_fabric = Path(f"{config['soc']['name']}_tlul_fabric.sv")
    if wanted_fabric is not None:
        outputs.append((wanted_fabric, render_fabric(config)))
    if args.package:
        outputs.append((args.package, render_package(config)))
    if args.driver_header:
        outputs.append((args.driver_header, render_driver_header(config)))
    if args.doc:
        outputs.append((args.doc, render_markdown(config)))
    return outputs


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Generate TileLink-UL SoC infrastructure from a JSON description."
    )
    parser.add_argument("config", type=Path, help="SoC JSON configuration")
    parser.add_argument(
        "-o",
        "--output",
        type=Path,
        help="SystemVerilog crossbar wrapper (default <soc>_tlul_fabric.sv when nothing else is requested)",
    )
    parser.add_argument(
        "--package",
        type=Path,
        metavar="PATH",
        help="SystemVerilog package with device windows, indices and interrupt numbers",
    )
    parser.add_argument(
        "--driver-header",
        type=Path,
        metavar="PATH",
        help="C header with device base addresses, register offsets and interrupt numbers",
    )
    parser.add_argument(
        "--doc",
        type=Path,
        metavar="PATH",
        help="Markdown address-map document",
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="do not write; fail if any requested output differs from the file on disk",
    )
    args = parser.parse_args(argv)
    try:
        config = load_configuration(args.config)
        outputs = render_outputs(config, args)
        if args.check:
            stale = []
            for path, content in outputs:
                try:
                    current = path.read_text(encoding="utf-8")
                except OSError:
                    current = None
                if current is None or current.replace("\r\n", "\n") != content:
                    stale.append(path)
            if stale:
                for path in stale:
                    print(f"error: {path} is out of date; regenerate it", file=sys.stderr)
                return 1
            print("Generated files are up to date")
            return 0
        for path, content in outputs:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(content, encoding="utf-8", newline="\n")
    except (ConfigurationError, OSError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 2
    for path, _ in outputs:
        print(f"Generated {path}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
