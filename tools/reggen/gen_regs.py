#!/usr/bin/env python3
"""Generate TileLink-UL SV register files, JSON, IP-XACT XML, Markdown, and C header."""

import argparse
import json
from pathlib import Path
import xml.etree.ElementTree as ET


def parse_bits(bits_str: str) -> tuple[int, int]:
    if ":" in bits_str:
        hi, lo = bits_str.split(":", 1)
        return int(hi), int(lo)
    b = int(bits_str)
    return b, b


def emit_sv_pkg(spec: dict) -> str:
    p = spec["peripheral"]
    lines = [
        f"// Auto-generated from {p} register spec. Do not edit by hand.",
        f"package {p}_reg_pkg;",
        "    import tlul_pkg::*;",
        "",
    ]
    for reg in spec["registers"]:
        rname = reg["name"].upper()
        offset = int(reg["offset"], 0)
        lines.append(f"    localparam logic [7:0] ADDR_{rname} = 8'h{offset:02x};")

    lines += ["", "    typedef struct packed {"]
    for reg in spec["registers"]:
        rname = reg["name"].lower()
        for f in reg.get("fields", []):
            hi, lo = parse_bits(f["bits"])
            w = hi - lo + 1
            if f["access"] in ("RW", "WO"):
                lines.append(f"        logic [{w-1}:0] {rname}_{f['name'].lower()};")
    lines += [f"    }} {p}_reg2hw_t;", "", "    typedef struct packed {{"]
    for reg in spec["registers"]:
        rname = reg["name"].lower()
        for f in reg.get("fields", []):
            hi, lo = parse_bits(f["bits"])
            w = hi - lo + 1
            if f["access"] == "RO":
                lines.append(f"        logic [{w-1}:0] {rname}_{f['name'].lower()};")
    lines += [f"    }} {p}_hw2reg_t;", "endpackage", ""]
    return "\n".join(lines)


def emit_sv_tlul(spec: dict) -> str:
    p = spec["peripheral"]
    regs = spec["registers"]
    known_expr = " ||\n                        ".join(
        f"(host_i.a.address[7:0] == ADDR_{r['name'].upper()})" for r in regs
    )
    ro_expr = " ||\n                                 ".join(
        f"(host_i.a.address[7:0] == ADDR_{r['name'].upper()})"
        for r in regs
        if r["access"] == "RO"
    ) or "1'b0"

    read_cases = []
    write_cases = []
    sw_resets = []
    sw_assigns = []
    sw_decls = []

    for reg in regs:
        uname = reg["name"].upper()
        lname = reg["name"].lower()
        acc = reg["access"]

        if acc == "WO":
            read_cases.append(f"                        ADDR_{uname}: d_q.data <= 32'h0;")
        else:
            parts = []
            for f in reg.get("fields", []):
                hi, lo = parse_bits(f["bits"])
                w = hi - lo + 1
                fname = f["name"].lower()
                if f["access"] == "RO":
                    parts.append(f"(32'({w}'(hw2reg_i.{lname}_{fname}))) << {lo}")
                else:
                    sw_name = f"{lname}_{fname}_q"
                    sw_decls.append(f"    logic [{w-1}:0] {sw_name};")
                    sw_resets.append(f"            {sw_name} <= {w}'d{int(f['reset'], 0)};")
                    sw_assigns.append(f"        reg2hw_o.{lname}_{fname} = {sw_name};")
                    parts.append(f"(32'({w}'({sw_name}))) << {lo}")
            expr = " | ".join(parts) if parts else "32'h0"
            read_cases.append(f"                        ADDR_{uname}: d_q.data <= {expr};")

        if acc in ("RW", "WO"):
            w_lines = []
            for f in reg.get("fields", []):
                if f["access"] in ("RW", "WO"):
                    hi, lo = parse_bits(f["bits"])
                    fname = f["name"].lower()
                    sw_name = f"{lname}_{fname}_q"
                    mask_cond = " || ".join(
                        f"host_i.a.mask[{b}]" for b in range(lo // 8, (hi // 8) + 1)
                    )
                    w_lines.append(
                        f"                            if ({mask_cond}) {sw_name} <= host_i.a.data[{hi}:{lo}];"
                    )
            if w_lines:
                write_cases.append(
                    f"                        ADDR_{uname}: begin\n"
                    + "\n".join(w_lines)
                    + "\n                        end"
                )

    return f"""// Auto-generated TileLink-UL register block for {p}. Do not edit by hand.
module {p}_reg_tlul (
    input  logic                      clk_i,
    input  logic                      arst_ni,
    input  tlul_pkg::tl_h2d_t         host_i,
    output tlul_pkg::tl_d2h_t         device_o,
    output {p}_reg_pkg::{p}_reg2hw_t reg2hw_o,
    input  {p}_reg_pkg::{p}_hw2reg_t hw2reg_i
);
    import tlul_pkg::*;
    import {p}_reg_pkg::*;

    logic       d_valid_q;
    tl_d_chan_t d_q;
    logic       a_known;
    logic       a_is_write;
    logic       a_aligned;
    logic       a_accept;

{chr(10).join(sw_decls)}

    assign device_o.a_ready = !d_valid_q;
    assign device_o.d_valid = d_valid_q;
    assign device_o.d       = d_q;

    assign a_is_write = (host_i.a.opcode == TL_A_PUT_FULL) ||
                        (host_i.a.opcode == TL_A_PUT_PARTIAL);
    assign a_known    = {known_expr};
    assign a_aligned  = (host_i.a.size == 2'd2) && (host_i.a.address[1:0] == 2'b00);
    assign a_accept   = host_i.a_valid && device_o.a_ready;

    always_comb begin
        reg2hw_o = '0;
{chr(10).join(sw_assigns)}
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            d_valid_q <= 1'b0;
            d_q       <= '0;
{chr(10).join(sw_resets)}
        end else begin
            if (d_valid_q && host_i.d_ready)
                d_valid_q <= 1'b0;

            if (a_accept) begin
                d_valid_q  <= 1'b1;
                d_q        <= '0;
                d_q.opcode <= (host_i.a.opcode == TL_A_GET) ?
                              TL_D_ACCESS_ACK_DATA : TL_D_ACCESS_ACK;
                d_q.size   <= host_i.a.size;
                d_q.source <= host_i.a.source;
                d_q.denied <= !a_known || host_i.a.corrupt || !a_aligned ||
                              !(host_i.a.opcode == TL_A_GET || a_is_write) ||
                              (a_is_write && ({ro_expr}));

                if (host_i.a.opcode == TL_A_GET) begin
                    case (host_i.a.address[7:0])
{chr(10).join(read_cases)}
                        default: d_q.data <= 32'h0;
                    endcase
                end

                if (a_is_write && !host_i.a.corrupt && a_aligned && !({ro_expr})) begin
                    case (host_i.a.address[7:0])
{chr(10).join(write_cases)}
                        default: ;
                    endcase
                end
            end
        end
    end
endmodule
"""


def emit_ipxact(spec: dict) -> str:
    ns = "http://www.spiritconsortium.org/XMLSchema/SPIRIT/1685-2009"
    ET.register_namespace("spirit", ns)
    comp = ET.Element(f"{{{ns}}}component")
    ET.SubElement(comp, f"{{{ns}}}vendor").text = "auriga"
    ET.SubElement(comp, f"{{{ns}}}library").text = "peripherals"
    ET.SubElement(comp, f"{{{ns}}}name").text = spec["peripheral"]
    ET.SubElement(comp, f"{{{ns}}}version").text = "1.0"

    ablock = ET.SubElement(
        ET.SubElement(ET.SubElement(comp, f"{{{ns}}}memoryMaps"), f"{{{ns}}}memoryMap"),
        f"{{{ns}}}addressBlock",
    )
    ET.SubElement(ablock, f"{{{ns}}}name").text = "regs"
    ET.SubElement(ablock, f"{{{ns}}}baseAddress").text = "0x0"
    ET.SubElement(ablock, f"{{{ns}}}range").text = "0x100"
    ET.SubElement(ablock, f"{{{ns}}}width").text = str(spec.get("reg_width", 32))

    for reg in spec["registers"]:
        r_el = ET.SubElement(ablock, f"{{{ns}}}register")
        ET.SubElement(r_el, f"{{{ns}}}name").text = reg["name"]
        ET.SubElement(r_el, f"{{{ns}}}description").text = reg.get("description", "")
        ET.SubElement(r_el, f"{{{ns}}}addressOffset").text = reg["offset"]
        ET.SubElement(r_el, f"{{{ns}}}size").text = str(spec.get("reg_width", 32))
        ET.SubElement(r_el, f"{{{ns}}}access").text = reg["access"].lower()

        for f in reg.get("fields", []):
            hi, lo = parse_bits(f["bits"])
            f_el = ET.SubElement(r_el, f"{{{ns}}}field")
            ET.SubElement(f_el, f"{{{ns}}}name").text = f["name"]
            ET.SubElement(f_el, f"{{{ns}}}description").text = f.get("description", "")
            ET.SubElement(f_el, f"{{{ns}}}bitOffset").text = str(lo)
            ET.SubElement(f_el, f"{{{ns}}}bitWidth").text = str(hi - lo + 1)

    ET.indent(comp, space="  ")
    return ET.tostring(comp, encoding="unicode") + "\n"


def emit_markdown(spec: dict) -> str:
    p = spec["peripheral"]
    out = [
        f"# {p} Registers",
        "",
        spec.get("description", ""),
        "",
        "| Offset | Register | Access | Reset | Description |",
        "| :--- | :--- | :--- | :--- | :--- |",
    ]
    for r in spec["registers"]:
        out.append(
            f"| `{r['offset']}` | `{r['name']}` | {r['access']} | `{r['reset']}` | {r.get('description', '')} |"
        )
    return "\n".join(out) + "\n"


def emit_c_header(spec: dict) -> str:
    p = spec["peripheral"].upper()
    lines = [
        f"/* Auto-generated from {spec['peripheral']} register spec. Do not edit by hand. */",
        f"#ifndef AURIGA_{p}_REGS_H",
        f"#define AURIGA_{p}_REGS_H",
        "",
    ]
    for r in spec["registers"]:
        rname = r["name"].upper()
        lines.append(f"#define {p}_{rname}_OFFSET ({int(r['offset'], 0):#04x}u)")
        for f in r.get("fields", []):
            hi, lo = parse_bits(f["bits"])
            w = hi - lo + 1
            mask = ((1 << w) - 1) << lo
            fname = f["name"].upper()
            lines.append(f"#define {p}_{rname}_{fname}_MASK ({mask:#010x}u)")
            lines.append(f"#define {p}_{rname}_{fname}_SHIFT ({lo}u)")
    lines += ["", "#endif", ""]
    return "\n".join(lines)


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("spec_json", type=Path)
    parser.add_argument("--rtl-dir", type=Path, required=True)
    parser.add_argument("--doc-dir", type=Path, required=True)
    parser.add_argument("--sw-dir", type=Path, required=True)
    args = parser.parse_args()

    spec = json.loads(args.spec_json.read_text())
    p = spec["peripheral"]

    args.rtl_dir.mkdir(parents=True, exist_ok=True)
    args.doc_dir.mkdir(parents=True, exist_ok=True)
    args.sw_dir.mkdir(parents=True, exist_ok=True)

    (args.rtl_dir / f"{p}_reg_pkg.sv").write_text(emit_sv_pkg(spec))
    (args.rtl_dir / f"{p}_reg_tlul.sv").write_text(emit_sv_tlul(spec))
    (args.doc_dir / f"{p}_regs.json").write_text(json.dumps(spec, indent=2) + "\n")
    (args.doc_dir / f"{p}_ipxact.xml").write_text(emit_ipxact(spec))
    (args.doc_dir / f"{p}_regs.md").write_text(emit_markdown(spec))
    (args.sw_dir / f"{p}_regs.h").write_text(emit_c_header(spec))


if __name__ == "__main__":
    main()