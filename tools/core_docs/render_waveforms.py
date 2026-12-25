#!/usr/bin/env python3
"""Render WaveDrom sources in core and TileLink documentation to SVG.

The SVG files are committed so the documents display on any Markdown viewer;
run this script after editing a source.

    python3 -m pip install wavedrom
    python3 tools/core_docs/render_waveforms.py
"""

import json
from pathlib import Path

import wavedrom

REPO = Path(__file__).resolve().parents[2]
DOCS = (
    REPO / "hw" / "core" / "doc",
    REPO / "hw" / "interconnects" / "tilelink" / "doc",
)


def main() -> None:
    for docs in DOCS:
        out_dir = docs / "figures"
        out_dir.mkdir(exist_ok=True)
        for source in sorted((docs / "wavedrom").glob("*.json")):
            drawing = wavedrom.render(json.dumps(json.loads(source.read_text())))
            target = out_dir / (source.stem + ".svg")
            drawing.saveas(str(target))
            print("wrote", target.relative_to(docs))


if __name__ == "__main__":
    main()
