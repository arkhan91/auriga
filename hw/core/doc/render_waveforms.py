#!/usr/bin/env python3
"""Render the WaveDrom sources in wavedrom/*.json to figures/*.svg.

The SVG files are committed so the documents display on any Markdown viewer;
run this script after editing a source.

    python3 -m pip install wavedrom
    python3 hw/core/doc/render_waveforms.py
"""

import json
from pathlib import Path

import wavedrom

HERE = Path(__file__).resolve().parent


def main() -> None:
    out_dir = HERE / "figures"
    out_dir.mkdir(exist_ok=True)
    for source in sorted((HERE / "wavedrom").glob("*.json")):
        drawing = wavedrom.render(json.dumps(json.loads(source.read_text())))
        target = out_dir / (source.stem + ".svg")
        drawing.saveas(str(target))
        print("wrote", target.relative_to(HERE))


if __name__ == "__main__":
    main()
