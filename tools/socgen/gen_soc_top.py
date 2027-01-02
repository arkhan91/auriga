#!/usr/bin/env python3
"""Generate the SoC top-level wiring from hw/auriga/data/auriga_soc.json.

One command rewrites everything that follows from the SoC description:

  hw/peripherals/subsystem/rtl/auriga_peripheral_subsystem.sv  (whole file)
  hw/auriga/rtl/auriga_soc.sv     (the `gen_soc_top` regions: peripheral pins and
                                   interrupt outputs, clock domains, interrupt
                                   routing, subsystem instance)
  hw/auriga/rtl/auriga_soc_map_pkg.sv, sw/include/auriga_soc_regs.h,
  hw/auriga/doc/address_map.md    (via generate_tilelink_soc.py)

The crossbar needs nothing else: auriga_tlul_soc sizes tlul_interconnect and takes
the device windows from the package.

A peripheral is a slave entry with `"generate": true`. Its module is read from
hw/auriga/auriga_sim.f: `clk_i`, `arst_ni`, `host_i` and `device_o` connect to its
clock domain and bus slot, ports named in `irqs` to the interrupt controller,
ports named in `tie` to a constant, and every other port becomes a pin of
auriga_soc, named by `pins` or `<device>_<port>`.

    gen_soc_top.py            rewrite the files
    gen_soc_top.py --check    fail if any of them is stale
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "tools/tilelink_soc_generator"))
sys.path.insert(0, str(REPO / "tools/filelist"))

import generate_tilelink_soc as socgen  # noqa: E402
from filelist import FilelistError, expand  # noqa: E402

SOC_JSON = "hw/auriga/data/auriga_soc.json"
FILELIST = "hw/auriga/auriga_sim.f"
SOC_TOP = "hw/auriga/rtl/auriga_soc.sv"
CHIP = "hw/auriga/rtl/auriga_chip.sv"
SUBSYSTEM = "hw/peripherals/subsystem/rtl/auriga_peripheral_subsystem.sv"
PACKAGE = "hw/auriga/rtl/auriga_soc_map_pkg.sv"
HEADER = "sw/include/auriga_soc_regs.h"
DOC = "hw/auriga/doc/address_map.md"
SYSCON_REGS = "hw/system/data/syscon_regs.json"
MAX_DOMAINS = 15  # auriga_syscon limit
BUS_TYPES = {"host_i": "tlul_pkg::tl_h2d_t", "device_o": "tlul_pkg::tl_d2h_t"}
STANDARD_PORTS = ("clk_i", "arst_ni", "host_i", "device_o")


class GenerationError(ValueError):
    """The SoC description cannot be turned into RTL."""


@dataclass(frozen=True)
class Port:
    name: str
    direction: str
    type: str
    range: str


@dataclass(frozen=True)
class Domain:
    name: str
    auto: bool = False
    peripheral: bool = False


@dataclass
class Peripheral:
    name: str
    module: str
    instance: str
    domain: str
    parameters: dict[str, str]
    connections: list[tuple[str, str]] = field(default_factory=list)  # (port, signal), module order
    pins: list[tuple[str, Port]] = field(default_factory=list)  # (signal, module port)
    irqs: list[str] = field(default_factory=list)  # interrupt names


@dataclass
class Plan:
    domains: list[Domain]
    peripherals: list[Peripheral]
    slot_domains: list[tuple[str, str]]  # (INDEX constant, domain); the memory domain is the default
    interrupts: list[tuple[str, str]]  # (interrupt name, domain) driven by a device
    sources: list[tuple[str, str]]  # (IRQ constant, signal)
    machine_timer: str
    notes: list[str]


def _balanced(text: str, start: int) -> int:
    """Index just past the parenthesis that closes text[start] == '('."""
    depth = 0
    for index in range(start, len(text)):
        depth += {"(": 1, ")": -1}.get(text[index], 0)
        if depth == 0:
            return index + 1
    raise GenerationError("unbalanced parentheses")


PORT = re.compile(
    r"^(input|output|inout)\s+(?:(?:logic|wire|reg)\b\s*)?(?:(\w+::\w+)\s+)?(\[[^\]]*\])?\s*(\w+)$"
)


def parse_ports(text: str, module: str) -> list[Port] | None:
    """ANSI ports of `module` in SystemVerilog source, or None if it is not there."""
    text = re.sub(r"//[^\n]*|/\*.*?\*/", "", text, flags=re.S)
    match = re.search(rf"^\s*module\s+{module}\b", text, re.M)
    if not match:
        return None
    position = len(text) - len(text[match.end():].lstrip())
    if text.startswith("#", position):
        position = _balanced(text, text.index("(", position))
    opening = text.index("(", position)
    ports = []
    for item in text[opening + 1 : _balanced(text, opening) - 1].split(","):
        item = " ".join(item.split())
        found = PORT.match(item)
        if not found:
            raise GenerationError(f"module {module}: cannot read port declaration {item!r} (one ANSI port each)")
        direction, type_name, packed, name = found.groups()
        packed = (packed or "").replace(" ", "")
        if packed and not re.fullmatch(r"\[\d+:\d+\]", packed):
            raise GenerationError(f"module {module}: port {name} needs a literal range, not {packed}")
        ports.append(Port(name, direction, type_name or "logic", packed))
    return ports


def module_ports(sources: list[Path], module: str) -> list[Port]:
    for source in sources:
        ports = parse_ports(source.read_text(encoding="utf-8", errors="replace"), module)
        if ports is not None:
            return ports
    raise GenerationError(
        f"module {module} is not in {FILELIST}; add its file to tools/filelist/filelists.json "
        "and run scripts/gen_sv_filelist.py"
    )


def _mapping(slave: dict, key: str) -> dict[str, str]:
    value = slave.get(key, {})
    if not isinstance(value, dict) or not all(isinstance(v, str) for v in value.values()):
        raise GenerationError(f"{slave['name']}.{key} must map a module port to a string")
    return value


def _domains(config: dict) -> list[Domain]:
    entries = config.get("clock_domains")
    if not isinstance(entries, list) or not entries:
        raise GenerationError("clock_domains must list the domains in register-bit order")
    domains = []
    for entry in entries:
        name = entry.get("name") if isinstance(entry, dict) else None
        if not isinstance(name, str) or not re.fullmatch(r"[a-z][a-z0-9_]*", name) or name == "core":
            raise GenerationError(f"clock_domains: bad entry {entry!r}")
        domains.append(Domain(name, bool(entry.get("auto")), bool(entry.get("peripheral"))))
    if len({d.name for d in domains}) != len(domains):
        raise GenerationError("clock_domains: duplicate name")
    if [d.auto for d in domains].count(True) != 1:
        raise GenerationError("clock_domains needs exactly one 'auto' domain (the memories)")
    return domains


def _peripheral(slave: dict, domain: str, sources: list[Path]) -> Peripheral:
    name = slave["name"]
    irqs, pins, ties = _mapping(slave, "irqs"), _mapping(slave, "pins"), _mapping(slave, "tie")
    ports = {port.name: port for port in module_ports(sources, slave["module"])}
    for port in STANDARD_PORTS:
        expected = BUS_TYPES.get(port, "logic")
        if port not in ports or ports[port].type != expected:
            raise GenerationError(f"{name}: module {slave['module']} needs a port {expected} {port}")
    for key, table in (("irqs", irqs), ("pins", pins), ("tie", ties)):
        unknown = sorted((set(table) - set(ports)) | (set(table) & set(STANDARD_PORTS)))
        if unknown:
            raise GenerationError(f"{name}.{key}: {slave['module']} has no such port(s): {', '.join(unknown)}")
    for port in irqs:
        if ports[port].direction != "output" or ports[port].range:
            raise GenerationError(f"{name}.irqs.{port} must be a one-bit output")

    peripheral = Peripheral(
        name, slave["module"], slave["instance"], domain,
        {key: str(value) for key, value in slave.get("parameters", {}).items()},
    )
    prefix = name.lower()
    standard = {"clk_i": f"{prefix}_clk_i", "arst_ni": f"{prefix}_rst_ni",
                "host_i": f"{prefix}_host_i", "device_o": f"{prefix}_device_o"}
    for port in ports.values():
        if port.name in standard:
            signal = standard[port.name]
        elif port.name in irqs:
            signal = f"{irqs[port.name]}_irq_o"
            peripheral.irqs.append(irqs[port.name])
        elif port.name in ties:
            signal = ties[port.name]
        else:
            signal = socgen._identifier(pins.get(port.name, f"{prefix}_{port.name}"), f"{name}.pins.{port.name}")
            peripheral.pins.append((signal, port))
        peripheral.connections.append((port.name, signal))
    return peripheral


def build_plan(config: dict, sources: list[Path], soc_top: str) -> Plan:
    domains = _domains(config)
    memory = next(d.name for d in domains if d.auto)
    peripherals: list[Peripheral] = []
    slot_domains: list[tuple[str, str]] = []
    interrupts: list[tuple[str, str]] = []

    for slave in config["slaves"]:
        name = slave["name"]
        generate = slave.get("generate", False)
        if slave.get("internal"):
            if generate:
                raise GenerationError(f"{name}: internal devices belong to auriga_tlul_soc, not the generator")
            continue
        domain = slave.get("clock_domain", name.lower() if generate else memory)
        if domain not in {d.name for d in domains}:
            if not generate:
                raise GenerationError(f"{name}: clock_domain {domain!r} is not in clock_domains")
            domains.append(Domain(domain, peripheral=True))
        index = f"{socgen._c_identifier(name)}_INDEX"
        if domain != memory:
            slot_domains.append((index, domain))
        interrupts += [(irq, domain) for irq in _mapping(slave, "irqs").values()]
        if generate:
            peripherals.append(_peripheral(slave, domain, sources))
        elif f"[{index}]" not in soc_top:
            raise GenerationError(f"{name} is not wired in {SOC_TOP}; add \"generate\": true")

    if len(domains) > MAX_DOMAINS:
        raise GenerationError(f"{len(domains)} clock domains; auriga_syscon supports {MAX_DOMAINS}")
    signals = [signal for p in peripherals for signal, _ in p.pins] + [f"{irq}_irq_o" for irq, _ in interrupts]
    duplicates = sorted({s for s in signals if signals.count(s) > 1})
    if duplicates:
        raise GenerationError(f"more than one device drives the SoC signal(s) {', '.join(duplicates)}")

    driven = {irq for irq, _ in interrupts}
    sources_list: list[tuple[str, str]] = []
    machine_timer = "1'b0"
    for irq in config.get("irqs", []):
        if irq["name"] in driven:
            signal = f"{irq['name']}_irq_o"
        else:
            signal = irq.get("source", "")
            if not re.fullmatch(r"irq_external_i\[\d+\]", signal):
                raise GenerationError(f"interrupt {irq['name']}: no device declares it and it has no 'source'")
        if "id" in irq:
            sources_list.append((f"IRQ_{socgen._c_identifier(irq['name'])}", signal))
        elif irq["route"] == "machine_timer":
            machine_timer = signal
        else:
            raise GenerationError(f"interrupt {irq['name']}: unknown route {irq['route']!r}")
    return Plan(domains, peripherals, slot_domains, interrupts, sources_list, machine_timer, [])


def check_syscon_fields(plan: Plan, syscon_regs: Path) -> None:
    """The syscon register map names domain bits; they must match the domain order."""
    registers = {r["name"]: r for r in json.loads(syscon_regs.read_text(encoding="utf-8"))["registers"]}
    fields = {f["name"]: int(f["bits"].split(":")[0]) for f in registers["CLOCK_EN"].get("fields", [])}
    for bit, domain in enumerate(plan.domains, start=1):
        name = domain.name.upper()
        if name not in fields:
            plan.notes.append(
                f"note: clock domain {domain.name} is CLOCK_EN/RESET_HOLD bit {bit}; "
                f"add a {name} field to {SYSCON_REGS} to document it"
            )
        elif fields[name] != bit:
            raise GenerationError(f"{SYSCON_REGS} puts {name} at bit {fields[name]}, clock_domains at bit {bit}")


def _declare(direction: str, type_name: str, packed: str, name: str, width: int = 18) -> str:
    kind = f"logic {packed}".strip() if type_name == "logic" else type_name
    return f"{direction:<6} {kind:<{width}} {name}"


def _comma_list(items: list[str], indent: str) -> list[str]:
    return [f"{indent}{item}{',' if index < len(items) - 1 else ''}" for index, item in enumerate(items)]


def render_subsystem(plan: Plan) -> str:
    groups: list[list[str]] = [[], [], [], []]
    for p in plan.peripherals:
        prefix = p.name.lower()
        groups[0] += [_declare("input", "logic", "", f"{prefix}_clk_i"),
                      _declare("input", "logic", "", f"{prefix}_rst_ni")]
        groups[1] += [_declare("input", BUS_TYPES["host_i"], "", f"{prefix}_host_i"),
                      _declare("output", BUS_TYPES["device_o"], "", f"{prefix}_device_o")]
        groups[2] += [_declare(port.direction, port.type, port.range, signal) for signal, port in p.pins]
        groups[3] += [_declare("output", "logic", "", f"{irq}_irq_o") for irq in p.irqs]
    lines: list[str] = []
    groups = [group for group in groups if group]
    for number, group in enumerate(groups):
        last = number == len(groups) - 1
        lines += [f"    {port}{'' if last and i == len(group) - 1 else ','}" for i, port in enumerate(group)]
        if not last:
            lines.append("")

    out = [
        "// SPDX-License-Identifier: Apache-2.0",
        "// Copyright (c) 2026 arkhan91",
        "//",
        "// Generated by tools/socgen/gen_soc_top.py from hw/auriga/data/auriga_soc.json.",
        "// Do not edit this file.",
        "//",
        f"// Peripheral subsystem ({', '.join(p.name for p in plan.peripherals)}): TileLink-UL devices with",
        "// their pins and interrupt requests, each on its own clock and reset so it can be",
        "// stopped or reset on its own. The SoC decides that, and where each one sits in the",
        "// address map.",
        "module auriga_peripheral_subsystem (",
        *lines,
        ");",
    ]
    for number, p in enumerate(plan.peripherals):
        if number:
            out.append("")
        if p.parameters:
            out.append(f"    {p.module} #(")
            out += _comma_list([f".{k}({v})" for k, v in p.parameters.items()], "        ")
            out.append(f"    ) {p.instance} (")
        else:
            out.append(f"    {p.module} {p.instance} (")
        out += _comma_list([f".{port}({signal})" for port, signal in p.connections], "        ")
        out.append("    );")
    out += ["endmodule : auriga_peripheral_subsystem", ""]
    return "\n".join(out)


def render_regions(plan: Plan) -> dict[str, list[str]]:
    # auriga_soc aligns its port names after a 12-character type column.
    ports = [f"    {_declare(port.direction, port.type, port.range, signal, 12)},"
             for p in plan.peripherals for signal, port in p.pins]
    ports += [f"    {_declare('output', 'logic', '', f'{irq}_irq_o', 12)}," for irq, _ in plan.interrupts]

    width = max(len(d.name) for d in plan.domains)
    case_width = max([len(index) + 1 for index, _ in plan.slot_domains] + [len("default:")])
    auto = next(d for d in plan.domains if d.auto)
    group = [f"(1 << DOM_{d.name.upper()})" for d in plan.domains if d.peripheral] or ["0"]
    domains = ["    // Device clock/reset domains (the core's is separate); register bit is index + 1."]
    domains += [f"    localparam int unsigned DOM_{d.name.upper():<{width}} = {i};"
                for i, d in enumerate(plan.domains)]
    domains += [
        f"    localparam int unsigned NUM_CLOCK_DOMAINS = {len(plan.domains)};",
        "    localparam logic [NUM_CLOCK_DOMAINS-1:0] AUTO_DOMAIN_MASK =",
        f"        NUM_CLOCK_DOMAINS'(1 << DOM_{auto.name.upper()});",
        "    // Domains that CLOCK_CTRL and RESET_CTRL.PERIPHERAL_RESET_HOLD also control",
        "    localparam logic [NUM_CLOCK_DOMAINS-1:0] PERIPHERAL_DOMAIN_MASK = NUM_CLOCK_DOMAINS'(",
        f"        {' | '.join(group)});",
        "",
        "    function automatic int unsigned slot_domain(input int unsigned slot);",
        "        case (slot)",
        *[f"            {index + ':':<{case_width}} return DOM_{domain.upper()};"
          for index, domain in plan.slot_domains],
        f"            {'default:':<{case_width}} return DOM_{auto.name.upper()};",
        "        endcase",
        "    endfunction",
    ]

    interrupts = [f"    logic {irq}_irq_raw;" for irq, _ in plan.interrupts]
    interrupts += [
        "    logic machine_timer_irq;",
        "    logic [NUM_IRQ_SOURCES-1:0] irq_source;",
        "",
        "    // A stopped block cannot clear its interrupt, so isolation holds it low.",
        *[f"    assign {irq}_irq_o = {irq}_irq_raw && !domain_isolate[DOM_{domain.upper()}];"
          for irq, domain in plan.interrupts],
        "",
        "    always_comb begin",
        "        irq_source = '0;",
        *[f"        irq_source[{constant} - 1] = {signal};" for constant, signal in plan.sources],
        "    end",
        f"    assign machine_timer_irq = {plan.machine_timer};",
    ]

    connections: list[str] = []
    for p in plan.peripherals:
        prefix, domain = p.name.lower(), f"DOM_{p.domain.upper()}"
        index = f"{socgen._c_identifier(p.name)}_INDEX"
        connections += [
            f".{prefix}_clk_i(domain_clk[{domain}])",
            f".{prefix}_rst_ni(domain_reset_n[{domain}])",
            f".{prefix}_host_i(blk_host[{index}])",
            f".{prefix}_device_o(blk_rsp[{index}])",
        ]
    connections += [f".{signal}({signal})" for p in plan.peripherals for signal, _ in p.pins]
    connections += [f".{irq}_irq_o({irq}_irq_raw)" for p in plan.peripherals for irq in p.irqs]
    peripherals = [
        "    auriga_peripheral_subsystem u_peripherals (",
        *_comma_list(connections, "        "),
        "    );",
    ]
    return {"ports": ports, "domains": domains, "interrupts": interrupts, "peripherals": peripherals}


def replace_regions(text: str, regions: dict[str, list[str]]) -> str:
    for name, lines in regions.items():
        pattern = re.compile(
            rf"^([ \t]*// >>> gen_soc_top: {name}\b[^\n]*\n).*?^([ \t]*// <<< gen_soc_top: {name}\b)",
            re.M | re.S,
        )
        body = "".join(f"{line}\n" for line in lines)
        text, count = pattern.subn(lambda m: m[1] + body + m[2], text)
        if count != 1:
            raise GenerationError(f"{SOC_TOP} needs exactly one '// >>> gen_soc_top: {name}' region")
    return text


def unconnected_pins(plan: Plan, chip: str) -> list[str]:
    """auriga_chip and board wrappers are written by hand: say which pins they lack."""
    return [
        f"note: {port.direction} pin {signal} is not connected in {CHIP}"
        + (" (it reads 0 there until you wire it)" if port.direction == "input" else "")
        for p in plan.peripherals for signal, port in p.pins if f".{signal}(" not in chip
    ]


def generate(root: Path = REPO, soc_json: Path | None = None) -> tuple[dict[Path, str], list[str]]:
    """Every generated file as {path: text}, and notes for the user."""
    config = socgen.load_configuration(soc_json or root / SOC_JSON)
    soc_top = (root / SOC_TOP).read_text(encoding="utf-8")
    plan = build_plan(config, expand(root / FILELIST), soc_top)
    check_syscon_fields(plan, root / SYSCON_REGS)
    if not plan.peripherals:
        raise GenerationError('no slave has "generate": true')
    plan.notes.extend(unconnected_pins(plan, (root / CHIP).read_text(encoding="utf-8")))
    outputs = {
        root / SOC_TOP: replace_regions(soc_top, render_regions(plan)),
        root / SUBSYSTEM: render_subsystem(plan),
        root / PACKAGE: socgen.render_package(config),
        root / HEADER: socgen.render_driver_header(config),
        root / DOC: socgen.render_markdown(config),
    }
    return outputs, plan.notes


def stale(outputs: dict[Path, str]) -> list[Path]:
    return [p for p, text in outputs.items() if not p.is_file() or p.read_text(encoding="utf-8") != text]


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--root", type=Path, default=REPO, help="repository to generate into")
    parser.add_argument("--soc", type=Path, help=f"SoC description (default <root>/{SOC_JSON})")
    parser.add_argument("--check", action="store_true", help="write nothing; fail if a file is stale")
    args = parser.parse_args(argv)
    try:
        outputs, notes = generate(args.root.resolve(), args.soc)
    except (GenerationError, socgen.ConfigurationError, FilelistError, OSError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    for note in notes:
        print(note)
    outdated = stale(outputs)
    names = [p.relative_to(args.root.resolve()).as_posix() for p in outdated]
    if args.check:
        for name in names:
            print(f"error: {name} is out of date; run tools/socgen/gen_soc_top.py", file=sys.stderr)
        if not outdated:
            print(f"{len(outputs)} generated files are up to date")
        return int(bool(outdated))
    for path, name in zip(outdated, names):
        path.write_text(outputs[path], encoding="utf-8", newline="\n")
        print(f"wrote {name}")
    print(f"{len(outdated)} of {len(outputs)} files rewritten")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
