#!/usr/bin/env python3
"""Render the WaveDrom sources in wavedrom/*.json to figures/*.svg.

The SVG files are committed so the documents display on any Markdown viewer;
run this script after editing a source.

    python3 -m pip install wavedrom
    python3 tools/core_docs/render_waveforms.py
"""

import json
from pathlib import Path

import wavedrom

DOCS = Path(__file__).resolve().parents[2] / "hw" / "core" / "doc"


def main() -> None:
    out_dir = DOCS / "figures"
    out_dir.mkdir(exist_ok=True)
    for source in sorted((DOCS / "wavedrom").glob("*.json")):
        drawing = wavedrom.render(json.dumps(json.loads(source.read_text())))
        target = out_dir / (source.stem + ".svg")
        drawing.saveas(str(target))
        print("wrote", target.relative_to(DOCS))


if __name__ == "__main__":
    main()
