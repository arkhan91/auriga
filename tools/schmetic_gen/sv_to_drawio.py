#!/usr/bin/env python3
"""
sv_to_drawio.py
Parse SystemVerilog module(s) and generate an editable draw.io (.drawio) schematic.

Usage:
  python3 sv_to_drawio.py input1.sv input2.sv -o schematic.drawio
"""

import argparse
import html
import re
import xml.etree.ElementTree as ET
from dataclasses import dataclass, field
from pathlib import Path


@dataclass
class Port:
    name: str
    direction: str  # input, output, inout, unknown
    width: str = ""


@dataclass
class Instance:
    module_type: str
    inst_name: str
    connections: dict[str, str] = field(default_factory=dict)


@dataclass
class SVModule:
    name: str
    params: list[str] = field(default_factory=list)
    ports: list[Port] = field(default_factory=list)
    instances: list[Instance] = field(default_factory=list)


def strip_sv_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.DOTALL)
    text = re.sub(r"//.*?$", "", text, flags=re.MULTILINE)
    return text


def split_top_level(expr: str, sep: str = ",") -> list[str]:
    parts: list[str] = []
    buf: list[str] = []
    depth_paren = 0
    depth_brack = 0
    depth_brace = 0
    for ch in expr:
        if ch == "(":
            depth_paren += 1
        elif ch == ")":
            depth_paren = max(0, depth_paren - 1)
        elif ch == "[":
            depth_brack += 1
        elif ch == "]":
            depth_brack = max(0, depth_brack - 1)
        elif ch == "{":
            depth_brace += 1
        elif ch == "}":
            depth_brace = max(0, depth_brace - 1)

        if (
            ch == sep
            and depth_paren == 0
            and depth_brack == 0
            and depth_brace == 0
        ):
            parts.append("".join(buf).strip())
            buf = []
        else:
            buf.append(ch)
    tail = "".join(buf).strip()
    if tail:
        parts.append(tail)
    return parts


def parse_port_item(item: str) -> Port | None:
    item = re.sub(r"\s+", " ", item).strip()
    if not item:
        return None
    m_dir = re.match(r"^(input|output|inout)\b(.*)$", item)
    direction = m_dir.group(1) if m_dir else "unknown"
    rest = m_dir.group(2).strip() if m_dir else item

    rest = re.sub(r"^(logic|wire|reg|var|signed|unsigned)\b\s*", "", rest).strip()
    widths = re.findall(r"(\[[^\]]+\])", rest)
    width_str = "".join(widths)
    rest_no_brack = re.sub(r"\[[^\]]+\]", "", rest).strip()

    tokens = rest_no_brack.split()
    if not tokens:
        return None
    return Port(name=tokens[-1], direction=direction, width=width_str)


def parse_sv_files(sv_paths: list[Path]) -> list[SVModule]:
    modules: list[SVModule] = []
    keywords_not_inst = {
        "if", "else", "for", "foreach", "while", "case", "casex", "casez",
        "always", "always_ff", "always_comb", "always_latch", "assign",
        "generate", "endgenerate", "begin", "end", "function", "task",
        "typedef", "struct", "enum", "import", "package", "endpackage",
        "localparam", "parameter", "logic", "bit", "int", "integer", "return",
    }

    for path in sv_paths:
        raw = path.read_text(encoding="utf-8", errors="replace")
        clean = strip_sv_comments(raw)

        mod_pattern = re.compile(
            r"\bmodule\s+(?:automatic\s+|static\s+)?([a-zA-Z_][a-zA-Z0-9_$]*)\s*(.*?)\bendmodule\b",
            flags=re.DOTALL,
        )
        for m in mod_pattern.finditer(clean):
            mod_name = m.group(1)
            body = m.group(2)
            sv_mod = SVModule(name=mod_name)

            header_match = re.match(r"^(.*?);", body, flags=re.DOTALL)
            header = header_match.group(1) if header_match else ""
            rest_body = body[len(header) + 1 :] if header_match else body

            p_match = re.search(r"#\s*\((.*?)\)\s*\(", header, flags=re.DOTALL)
            if p_match:
                for p_item in split_top_level(p_match.group(1), ","):
                    p_clean = re.sub(r"\s+", " ", p_item).strip()
                    if p_clean:
                        sv_mod.params.append(p_clean)

            port_list_match = re.search(
                r"(?:#\s*\(.*?\)\s*)?\((.*)\)\s*$",
                header.strip(),
                flags=re.DOTALL,
            )
            if port_list_match:
                for item in split_top_level(port_list_match.group(1), ","):
                    parsed = parse_port_item(item)
                    if parsed:
                        sv_mod.ports.append(parsed)

            inst_pattern = re.compile(
                r"\b([a-zA-Z_][a-zA-Z0-9_$]*)\s*(?:#\s*\((?:[^()]|\([^()]*\))*\))?\s*([a-zA-Z_][a-zA-Z0-9_$]*)\s*\(((?:[^()]|\([^()]*\))*)\)\s*;",
                flags=re.DOTALL,
            )
            for im in inst_pattern.finditer(rest_body):
                mod_type = im.group(1)
                inst_name = im.group(2)
                conn_blob = im.group(3)
                if mod_type in keywords_not_inst:
                    continue
                conns: dict[str, str] = {}
                for c_item in split_top_level(conn_blob, ","):
                    cm = re.match(
                        r"^\.([a-zA-Z_][a-zA-Z0-9_$]*)\s*\((.*)\)$",
                        c_item.strip(),
                        flags=re.DOTALL,
                    )
                    if cm:
                        conns[cm.group(1)] = re.sub(r"\s+", " ", cm.group(2)).strip()
                sv_mod.instances.append(
                    Instance(module_type=mod_type, inst_name=inst_name, connections=conns)
                )

            modules.append(sv_mod)
    return modules


def esc(text: str) -> str:
    return html.escape(text, quote=True)


def build_drawio_xml(modules: list[SVModule]) -> str:
    mxfile = ET.Element(
        "mxfile",
        attrib={
            "host": "app.diagrams.net",
            "agent": "sv_to_drawio.py",
            "version": "24.7.17",
            "type": "device",
        },
    )

    for idx, sv_mod in enumerate(modules):
        diagram = ET.SubElement(
            mxfile,
            "diagram",
            attrib={"id": f"diagram-{idx}-{sv_mod.name}", "name": sv_mod.name},
        )
        model = ET.SubElement(
            diagram,
            "mxGraphModel",
            attrib={
                "dx": "1400",
                "dy": "900",
                "grid": "1",
                "gridSize": "10",
                "guides": "1",
                "tooltips": "1",
                "connect": "1",
                "arrows": "1",
                "fold": "1",
                "page": "1",
                "pageScale": "1",
                "pageWidth": "1600",
                "pageHeight": "1000",
                "math": "0",
                "shadow": "0",
            },
        )
        root = ET.SubElement(model, "root")
        ET.SubElement(root, "mxCell", attrib={"id": "0"})
        ET.SubElement(root, "mxCell", attrib={"id": "1", "parent": "0"})

        cell_counter = 2

        def add_vertex(value: str, style: str, x: int, y: int, w: int, h: int) -> str:
            nonlocal cell_counter
            cid = f"c{cell_counter}"
            cell_counter += 1
            v = ET.SubElement(
                root,
                "mxCell",
                attrib={
                    "id": cid,
                    "value": value,
                    "style": style,
                    "vertex": "1",
                    "parent": "1",
                },
            )
            ET.SubElement(
                v,
                "mxGeometry",
                attrib={"x": str(x), "y": str(y), "width": str(w), "height": str(h), "as": "geometry"},
            )
            return cid

        def add_edge(src: str, dst: str, label: str = "", stroke: str = "#334155") -> None:
            nonlocal cell_counter
            eid = f"e{cell_counter}"
            cell_counter += 1
            e = ET.SubElement(
                root,
                "mxCell",
                attrib={
                    "id": eid,
                    "value": esc(label),
                    "style": f"edgeStyle=orthogonalEdgeStyle;rounded=0;html=1;strokeWidth=1.5;strokeColor={stroke};fontSize=10;endArrow=classic;",
                    "edge": "1",
                    "parent": "1",
                    "source": src,
                    "target": dst,
                },
            )
            ET.SubElement(e, "mxGeometry", attrib={"relative": "1", "as": "geometry"})

        param_summary = f" | Params: {len(sv_mod.params)}" if sv_mod.params else ""
        title_html = (
            f"<b>SystemVerilog Module: {esc(sv_mod.name)}</b>"
            f'<br><font style="font-size:11px;color:#cbd5e1">'
            f"Ports: {len(sv_mod.ports)} | Sub-instances: {len(sv_mod.instances)}{esc(param_summary)}"
            f"</font>"
        )
        add_vertex(
            title_html,
            "rounded=1;whiteSpace=wrap;html=1;fillColor=#0f172a;fontColor=#f8fafc;strokeColor=#1e293b;fontSize=15;align=left;spacingLeft=16;",
            40,
            20,
            1520,
            55,
        )

        in_ports = [p for p in sv_mod.ports if p.direction in ("input", "inout", "unknown")]
        out_ports = [p for p in sv_mod.ports if p.direction == "output"]

        in_lines = ["<b>Inputs / Inouts</b><hr>"] + [
            f"{esc(p.direction)} {esc(p.width)} <b>{esc(p.name)}</b>".strip()
            for p in in_ports
        ]
        in_h = max(120, 36 + 18 * max(1, len(in_ports)))
        in_box = add_vertex(
            "<br>".join(in_lines),
            "rounded=1;whiteSpace=wrap;html=1;fillColor=#eff6ff;strokeColor=#2563eb;fontColor=#1e3a8a;fontSize=10;align=left;spacingLeft=10;verticalAlign=top;spacingTop=8;",
            40,
            100,
            260,
            in_h,
        )

        out_lines = ["<b>Outputs</b><hr>"] + [
            f"{esc(p.direction)} {esc(p.width)} <b>{esc(p.name)}</b>".strip()
            for p in out_ports
        ]
        out_h = max(120, 36 + 18 * max(1, len(out_ports)))
        out_box = add_vertex(
            "<br>".join(out_lines),
            "rounded=1;whiteSpace=wrap;html=1;fillColor=#faf5ff;strokeColor=#9333ea;fontColor=#581c87;fontSize=10;align=left;spacingLeft=10;verticalAlign=top;spacingTop=8;",
            1300,
            100,
            260,
            out_h,
        )

        inst_nodes: dict[str, str] = {}
        cols = 3
        col_w = 270
        row_h = 140
        start_x = 350
        start_y = 100
        gap_x = 30
        gap_y = 30

        if sv_mod.instances:
            for i, inst in enumerate(sv_mod.instances):
                r = i // cols
                c = i % cols
                ix = start_x + c * (col_w + gap_x)
                iy = start_y + r * (row_h + gap_y)
                preview_conns = list(inst.connections.items())[:4]
                conn_html = "<br>".join(
                    f".{esc(k)}({esc(v[:22])}{'...' if len(v) > 22 else ''})"
                    for k, v in preview_conns
                )
                if len(inst.connections) > 4:
                    conn_html += f"<br><i>+{len(inst.connections) - 4} more ports</i>"
                body_html = (
                    f"<b>{esc(inst.inst_name)}</b><br>"
                    f'<font style="color:#475569">({esc(inst.module_type)})</font><hr>'
                    f"{conn_html}"
                )
                nid = add_vertex(
                    body_html,
                    "rounded=1;whiteSpace=wrap;html=1;fillColor=#fffbeb;strokeColor=#d97706;fontColor=#0f172a;fontSize=10;align=left;spacingLeft=8;verticalAlign=top;spacingTop=6;",
                    ix,
                    iy,
                    col_w,
                    row_h,
                )
                inst_nodes[inst.inst_name] = nid

            net_to_insts: dict[str, list[str]] = {}
            for inst in sv_mod.instances:
                for _p, net in inst.connections.items():
                    net_clean = net.strip()
                    if net_clean and net_clean not in ("1'b0", "1'b1", "'0", ""):
                        net_to_insts.setdefault(net_clean, []).append(inst.inst_name)

            seen_pairs: set[tuple[str, str, str]] = set()
            for net, ilist in net_to_insts.items():
                unique_insts = list(dict.fromkeys(ilist))
                for a_i in range(len(unique_insts) - 1):
                    src_id = inst_nodes[unique_insts[a_i]]
                    dst_id = inst_nodes[unique_insts[a_i + 1]]
                    key = (src_id, dst_id, net)
                    if key not in seen_pairs and len(seen_pairs) < 40:
                        seen_pairs.add(key)
                        add_edge(src_id, dst_id, label=net, stroke="#0891b2")

            first_inst = inst_nodes[sv_mod.instances[0].inst_name]
            last_inst = inst_nodes[sv_mod.instances[-1].inst_name]
            add_edge(in_box, first_inst, label="inputs", stroke="#2563eb")
            add_edge(last_inst, out_box, label="outputs", stroke="#9333ea")
        else:
            leaf_box = add_vertex(
                f"<b>{esc(sv_mod.name)}</b><br>(Leaf / Behavioral Module)<hr>No child module instantiations found.",
                "rounded=1;whiteSpace=wrap;html=1;fillColor=#f0fdf4;strokeColor=#16a34a;fontColor=#14532d;fontSize=11;",
                560,
                140,
                460,
                130,
            )
            add_edge(in_box, leaf_box, label="inputs", stroke="#2563eb")
            add_edge(leaf_box, out_box, label="outputs", stroke="#9333ea")

    ET.indent(mxfile, space="  ")
    return ET.tostring(mxfile, encoding="unicode") + "\n"


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Parse SystemVerilog files and emit an editable draw.io (.drawio) schematic."
    )
    parser.add_argument("sv_files", nargs="+", type=Path, help="Input SystemVerilog (.sv) files")
    parser.add_argument("-o", "--output", type=Path, default=Path("schematic.drawio"), help="Output .drawio file")
    args = parser.parse_args()

    modules = parse_sv_files(args.sv_files)
    if not modules:
        raise SystemExit("No SystemVerilog modules found in input files.")

    xml_out = build_drawio_xml(modules)
    args.output.write_text(xml_out, encoding="utf-8")
    print(f"Wrote {args.output} with {len(modules)} module diagram tab(s).")


if __name__ == "__main__":
    main()