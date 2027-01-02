#!/usr/bin/env python3
"""Generate TileLink-UL SV register files, JSON, IP-XACT XML, Markdown, and C header.

The specification is validated first (see regspec.py); nothing is written if it
has any error.

Software behaviour of each field access, per accepted write (byte enables apply):

  RO         reads the hardware value `hw2reg.<name>`
  RW         stored; `reg2hw.<name>` is the value
  WO         reads 0; `reg2hw.<name>` pulses the written bits for one cycle
  W1C/RW1C   readable; writing 1 clears; hardware sets with `hw2reg.<name>_set`
             (set wins over a clear in the same cycle)
  W1S        readable; writing 1 sets; hardware clears with `hw2reg.<name>_clr`
             (software set wins over a clear in the same cycle)

Every writable field also has `reg2hw.<name>_qe`, a one-cycle pulse in the
cycle the written value appears. A register without `fields` behaves as one
32-bit field named `data`. The blocks need tlul_pkg and tlul_reg_adapter.
"""

from __future__ import annotations

import argparse
import json
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

from regspec import Peripheral, Register, RegSpecError, parse, read_json

IPXACT_NS = "http://www.spiritconsortium.org/XMLSchema/SPIRIT/1685-2009"
IPXACT_ACCESS = {"RO": "read-only", "WO": "write-only"}
IPXACT_MODIFIED = {"W1C": "oneToClear", "W1S": "oneToSet"}


def address_width(spec: Peripheral) -> int:
    highest = max(reg.offsets[-1] for reg in spec.registers)
    return max(12, highest.bit_length())


def _lit(value: int, width: int) -> str:
    return f"{width}'h{value:0{(width + 3) // 4}X}"


def _struct_members(spec: Peripheral) -> tuple[list[tuple[str, int, int]], list[tuple[str, int, int]]]:
    """(name, width, count) for the reg2hw and hw2reg structs."""
    reg2hw: list[tuple[str, int, int]] = []
    hw2reg: list[tuple[str, int, int]] = []
    for reg in spec.registers:
        for field in reg.hw_fields():
            name = f"{reg.name}_{field.name}".lower()
            if field.kind == "RO":
                hw2reg.append((name, field.width, reg.count))
                continue
            reg2hw.append((name, field.width, reg.count))
            reg2hw.append((f"{name}_qe", 1, reg.count))
            if field.kind == "W1C":
                hw2reg.append((f"{name}_set", field.width, reg.count))
            elif field.kind == "W1S":
                hw2reg.append((f"{name}_clr", field.width, reg.count))
    return reg2hw, hw2reg


def _struct(name: str, members: list[tuple[str, int, int]]) -> list[str]:
    lines = ["    typedef struct packed {"]
    for member, width, count in members:
        dims = f"[{count - 1}:0]" if count > 1 else ""
        dims += f"[{width - 1}:0]" if width > 1 else ""
        lines.append(f"        logic {dims + ' ' if dims else ''}{member};")
    if not members:
        lines.append("        logic unused;")
    lines.append(f"    }} {name};")
    return lines


def emit_sv_pkg(spec: Peripheral) -> str:
    aw = address_width(spec)
    lines = [
        f"// Auto-generated from {spec.name} register spec. Do not edit by hand.",
        f"package {spec.name}_reg_pkg;",
        f"    localparam int unsigned AW = {aw};",
        "",
    ]
    for reg in spec.registers:
        name = reg.name.upper()
        lines.append(f"    localparam logic [{aw - 1}:0] ADDR_{name} = {_lit(reg.offset, aw)};")
        if reg.count > 1:
            lines.append(f"    localparam int unsigned NUM_{name} = {reg.count};")
            lines.append(f"    localparam logic [{aw - 1}:0] STRIDE_{name} = {_lit(reg.stride, aw)};")
    reg2hw, hw2reg = _struct_members(spec)
    lines += ["", *_struct(f"{spec.name}_reg2hw_t", reg2hw)]
    lines += ["", *_struct(f"{spec.name}_hw2reg_t", hw2reg)]
    lines += [f"endpackage : {spec.name}_reg_pkg", ""]
    return "\n".join(lines)


def _slice(field) -> str:
    return f"[{field.msb}:{field.lsb}]" if field.msb != field.lsb else f"[{field.lsb}]"


def _sel(reg: Register) -> str:
    return f"sel_{reg.name.lower()}"


def emit_sv_tlul(spec: Peripheral) -> str:
    p = spec.name
    decode: list[str] = []
    declarations: list[str] = []
    resets: list[str] = []
    updates: list[str] = []
    reads: list[str] = []
    outputs: list[str] = []

    for reg in spec.registers:
        name = reg.name.upper()
        sel = _sel(reg)
        array = reg.count > 1
        if array:
            decode += [
                f"    logic [NUM_{name}-1:0] {sel};",
                f"    for (genvar i = 0; i < NUM_{name}; i++) begin : gen_{sel}",
                f"        assign {sel}[i] = reg_addr == ADDR_{name} + AW'(i) * STRIDE_{name};",
                "    end",
            ]
        else:
            decode += [f"    logic {sel};", f"    assign {sel} = reg_addr == ADDR_{name};"]

        index = "[i]" if array else ""
        hit = f"{sel}{index}"
        element_updates: list[str] = []
        element_reads: list[str] = []
        for field in reg.hw_fields():
            base = f"{reg.name}_{field.name}".lower()
            bits = _slice(field)
            if field.kind == "RO":
                element_reads.append(f"reg_rdata{bits} = hw2reg_i.{base}{index};")
                continue
            q = f"{base}_q"
            qe = f"{base}_qe_q"
            dims = f"[NUM_{name}-1:0]" if array else ""
            vdims = dims + (f"[{field.width - 1}:0]" if field.width > 1 else "")
            declarations.append(f"    logic {vdims + ' ' if vdims else ''}{q};")
            declarations.append(f"    logic {dims + ' ' if dims else ''}{qe};")
            value = _lit(field.reset if field.kind != "WO" else 0, field.width)
            resets.append(f"{q} <= " + (f"{{NUM_{name}{{{value}}}}};" if array else f"{value};"))
            resets.append(f"{qe} <= '0;")
            write = f"wr && {hit}"
            data = f"wbits{bits}"
            gated = f"({{{field.width}{{{write}}}}} & {data})"
            if field.kind == "RW":
                element_updates.append(f"if ({write}) {q}{index} <= ({q}{index} & ~wmask{bits}) | {data};")
            elif field.kind == "WO":
                element_updates.append(f"{q}{index} <= {gated};")
            elif field.kind == "W1C":
                element_updates.append(f"{q}{index} <= ({q}{index} & ~{gated}) | hw2reg_i.{base}_set{index};")
            else:
                element_updates.append(f"{q}{index} <= ({q}{index} & ~hw2reg_i.{base}_clr{index}) | {gated};")
            lanes = f"wmask{bits} != '0" if field.width > 1 else f"wmask{bits}"
            element_updates.append(f"{qe}{index} <= {write} && {lanes};")
            if field.kind != "WO":
                element_reads.append(f"reg_rdata{bits} = {q}{index};")
            outputs.append(f"        reg2hw_o.{base} = {q};")
            outputs.append(f"        reg2hw_o.{base}_qe = {qe};")

        if element_updates:
            if array:
                updates.append(f"            for (int i = 0; i < NUM_{name}; i++) begin")
                updates += [f"                {s}" for s in element_updates]
                updates.append("            end")
            else:
                updates += [f"            {s}" for s in element_updates]
        if element_reads:
            if array:
                reads.append(f"        for (int i = 0; i < NUM_{name}; i++) begin")
                reads.append(f"            if ({hit}) begin")
                reads += [f"                {s}" for s in element_reads]
                reads.append("            end")
                reads.append("        end")
            else:
                reads.append(f"        if ({hit}) begin")
                reads += [f"            {s}" for s in element_reads]
                reads.append("        end")

    def any_of(registers: list[Register]) -> str:
        terms = [f"(|{_sel(r)})" if r.count > 1 else _sel(r) for r in registers]
        return " ||\n        ".join(terms) or "1'b0"

    storage: list[str] = []
    if resets:
        storage = [
            "",
            *declarations,
            "",
            "    always_ff @(posedge clk_i or negedge arst_ni) begin",
            "        if (!arst_ni) begin",
            *[f"            {r}" for r in resets],
            "        end else begin",
            *updates,
            "        end",
            "    end",
        ]
    lines = [
        f"// Auto-generated TileLink-UL register block for {p}. Do not edit by hand.",
        f"module {p}_reg_tlul (",
        "    input  logic              clk_i,",
        "    input  logic              arst_ni,",
        "    input  tlul_pkg::tl_h2d_t host_i,",
        "    output tlul_pkg::tl_d2h_t device_o,",
        f"    output {p}_reg_pkg::{p}_reg2hw_t reg2hw_o,",
        f"    input  {p}_reg_pkg::{p}_hw2reg_t hw2reg_i",
        ");",
        f"    import {p}_reg_pkg::*;",
        "",
        "    logic          reg_we;",
        "    logic          reg_re;",
        "    logic [AW-1:0] reg_addr;",
        "    logic [31:0]   reg_wdata;",
        "    logic [3:0]    reg_be;",
        "    logic [31:0]   reg_rdata;",
        "    logic          reg_error;",
        "    logic [31:0]   wmask;",
        "    logic [31:0]   wbits;",
        "    logic          wr;",
        "",
        "    tlul_reg_adapter #(",
        "        .ADDR_WIDTH(AW)",
        "    ) u_adapter (",
        "        .clk_i,",
        "        .arst_ni,",
        "        .host_i,",
        "        .device_o,",
        "        .reg_we_o(reg_we),",
        "        .reg_re_o(reg_re),",
        "        .reg_addr_o(reg_addr),",
        "        .reg_wdata_o(reg_wdata),",
        "        .reg_be_o(reg_be),",
        "        .reg_rdata_i(reg_rdata),",
        "        .reg_error_i(reg_error)",
        "    );",
        "",
        "    assign wmask = {{8{reg_be[3]}}, {8{reg_be[2]}}, {8{reg_be[1]}}, {8{reg_be[0]}}};",
        "    assign wbits = reg_wdata & wmask;",
        "",
        *decode,
        "",
        "    logic hit;",
        "    logic read_only;",
        f"    assign hit = {any_of(list(spec.registers))};",
        f"    assign read_only = {any_of([r for r in spec.registers if r.kind == 'RO'])};",
        "    assign reg_error = !hit || (reg_we && read_only);",
        "    assign wr = reg_we && !reg_error;",
        *storage,
        "",
        "    always_comb begin",
        "        reg_rdata = '0;",
        *reads,
        "    end",
        "",
        "    always_comb begin",
        *(outputs or ["        reg2hw_o = '0;"]),
        "    end",
        "",
        "    logic unused;",
        "    assign unused = &{1'b0, reg_re, wr, wbits, wmask, hw2reg_i};",
        f"endmodule : {p}_reg_tlul",
        "",
    ]
    return "\n".join(lines)


def _element(parent: ET.Element, tag: str, text: str | None = None) -> ET.Element:
    element = ET.SubElement(parent, f"{{{IPXACT_NS}}}{tag}")
    if text is not None:
        element.text = text
    return element


def ipxact_component(library: str, name: str, version: str) -> tuple[ET.Element, ET.Element]:
    """Component skeleton and its memory map (IEEE 1685-2009 element order)."""
    ET.register_namespace("spirit", IPXACT_NS)
    component = ET.Element(f"{{{IPXACT_NS}}}component")
    _element(component, "vendor", "auriga")
    _element(component, "library", library)
    _element(component, "name", name)
    _element(component, "version", version)
    memory_map = _element(_element(component, "memoryMaps"), "memoryMap")
    _element(memory_map, "name", "map")
    return component, memory_map


def ipxact_block(
    memory_map: ET.Element, name: str, base: int, size: int, registers: tuple[Register, ...], usage: str = "register"
) -> None:
    block = _element(memory_map, "addressBlock")
    _element(block, "name", name)
    _element(block, "baseAddress", f"{base:#x}")
    _element(block, "range", f"{size:#x}")
    _element(block, "width", "32")
    _element(block, "usage", usage)
    for reg in registers:
        # `dim` can only describe contiguous arrays, so other strides are expanded.
        if reg.count > 1 and reg.stride != 4:
            copies = [(f"{reg.name}_{index}", offset, 1) for index, offset in enumerate(reg.offsets)]
        else:
            copies = [(reg.name, reg.offset, reg.count)]
        for copy_name, offset, dim in copies:
            element = _element(block, "register")
            _element(element, "name", copy_name)
            _element(element, "description", reg.description)
            if dim > 1:
                _element(element, "dim", str(dim))
            _element(element, "addressOffset", f"{offset:#x}")
            _element(element, "size", "32")
            _element(element, "access", IPXACT_ACCESS.get(reg.kind, "read-write"))
            _element(_element(element, "reset"), "value", f"{reg.reset:#010x}")
            # IP-XACT 2009 can only express write-one semantics on a field.
            for field in reg.hw_fields() if reg.kind in IPXACT_MODIFIED else reg.fields:
                child = _element(element, "field")
                _element(child, "name", field.name)
                _element(child, "description", field.description)
                _element(child, "bitOffset", str(field.lsb))
                _element(child, "bitWidth", str(field.width))
                _element(child, "access", IPXACT_ACCESS.get(field.kind, "read-write"))
                if field.kind in IPXACT_MODIFIED:
                    _element(child, "modifiedWriteValue", IPXACT_MODIFIED[field.kind])


def ipxact_text(component: ET.Element) -> str:
    ET.indent(component, space="  ")
    return ET.tostring(component, encoding="unicode") + "\n"


def emit_ipxact(spec: Peripheral) -> str:
    component, memory_map = ipxact_component("peripherals", spec.name, "1.0")
    end = max(reg.offsets[-1] for reg in spec.registers) + 4
    ipxact_block(memory_map, "regs", 0, max(0x100, 1 << (end - 1).bit_length()), spec.registers)
    return ipxact_text(component)


def _escape(text: str) -> str:
    return text.replace("|", "\\|")


def address_text(reg: Register, base: int = 0, digits: int = 3) -> str:
    text = f"0x{base + reg.offset:0{digits}X}"
    return f"{text} + n*{reg.stride:#x}" if reg.count > 1 else text


def markdown_registers(registers: tuple[Register, ...], base: int | None = None, heading: str = "##") -> list[str]:
    """Register table, then one field table per register that has fields.

    With `base`, the first column holds absolute addresses instead of offsets.
    """
    column, digits = ("Offset", 3) if base is None else ("Address", 8)
    out = [
        f"| {column} | Register | Access | Reset | Description |",
        "| :--- | :--- | :--- | :--- | :--- |",
    ]
    for reg in registers:
        name = f"{reg.name}[{reg.count}]" if reg.count > 1 else reg.name
        out.append(
            f"| `{address_text(reg, base or 0, digits)}` | `{name}` | {reg.access} | `0x{reg.reset:08X}` | "
            f"{_escape(reg.description)} |"
        )
    for reg in registers:
        if not reg.fields:
            continue
        out += [
            "",
            f"{heading} `{reg.name}` fields",
            "",
            "| Bits | Field | Access | Reset | Description |",
            "| :--- | :--- | :--- | :--- | :--- |",
        ]
        for field in sorted(reg.fields, key=lambda f: f.lsb):
            out.append(
                f"| `{field.bits}` | `{field.name}` | {field.access} | `{field.reset:#x}` | "
                f"{_escape(field.description)} |"
            )
    return out


def emit_markdown(spec: Peripheral) -> str:
    out = [f"# {spec.name} Registers", "", spec.description, ""]
    return "\n".join(out + markdown_registers(spec.registers)) + "\n"


def emit_c_header(spec: Peripheral) -> str:
    p = spec.name.upper()
    lines = [
        f"/* Auto-generated from {spec.name} register spec. Do not edit by hand. */",
        f"#ifndef AURIGA_{p}_REGS_H",
        f"#define AURIGA_{p}_REGS_H",
        "",
    ]
    for reg in spec.registers:
        rname = f"{p}_{reg.name.upper()}"
        lines.append(f"#define {rname}_OFFSET ({reg.offset:#04x}u)")
        if reg.count > 1:
            lines.append(f"#define {rname}_COUNT ({reg.count}u)")
            lines.append(f"#define {rname}_STRIDE ({reg.stride:#04x}u)")
        for field in reg.fields:
            fname = f"{rname}_{field.name.upper()}"
            lines.append(f"#define {fname}_MASK ({field.mask:#010x}u)")
            lines.append(f"#define {fname}_SHIFT ({field.lsb}u)")
    lines += ["", "#endif", ""]
    return "\n".join(lines)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("spec_json", type=Path)
    parser.add_argument("--rtl-dir", type=Path)
    parser.add_argument("--doc-dir", type=Path)
    parser.add_argument("--sw-dir", type=Path)
    parser.add_argument("--validate-only", action="store_true", help="check the spec and write nothing")
    args = parser.parse_args(argv)
    if not args.validate_only and not (args.rtl_dir and args.doc_dir and args.sw_dir):
        parser.error("--rtl-dir, --doc-dir and --sw-dir are required unless --validate-only is given")

    try:
        data = read_json(args.spec_json)
        spec = parse(data, str(args.spec_json))
    except RegSpecError as error:
        print(error, file=sys.stderr)
        return 1
    if args.validate_only:
        print(f"{args.spec_json}: valid ({len(spec.registers)} registers)")
        return 0

    # Render everything before writing, so a failure leaves no partial output.
    outputs = {
        args.rtl_dir / f"{spec.name}_reg_pkg.sv": emit_sv_pkg(spec),
        args.rtl_dir / f"{spec.name}_reg_tlul.sv": emit_sv_tlul(spec),
        args.doc_dir / f"{spec.name}_regs.json": json.dumps(data, indent=2) + "\n",
        args.doc_dir / f"{spec.name}_ipxact.xml": emit_ipxact(spec),
        args.doc_dir / f"{spec.name}_regs.md": emit_markdown(spec),
        args.sw_dir / f"{spec.name}_regs.h": emit_c_header(spec),
    }
    for path, text in outputs.items():
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8", newline="\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
