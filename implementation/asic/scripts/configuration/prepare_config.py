#!/usr/bin/env python3
"""Prepare a run-local LibreLane config and normalize the Sky130 SRAM LEF layers."""

import argparse
import json
import re
import sys
from pathlib import Path


MACRO_NAME = "sram_1rw1r_32_256_8_sky130"
MACRO_LEF = "libs.ref/sky130_sram_macros/lef/sram_1rw1r_32_256_8_sky130.lef"


def find_pdk_root(pdk_root: str | None) -> Path:
    if pdk_root:
        root = Path(pdk_root).expanduser().resolve()
        candidates = [root / "sky130A" / MACRO_LEF, root / MACRO_LEF]
    else:
        versions_dirs = [Path.home() / ".ciel/ciel/sky130/versions"]
        home_dirs = Path("/home")
        if home_dirs.is_dir():
            versions_dirs.extend(
                home / ".ciel/ciel/sky130/versions"
                for home in home_dirs.iterdir()
                if home.is_dir()
            )
        versions = {
            version
            for directory in versions_dirs
            for version in directory.glob("*/sky130A")
        }
        candidates = [
            version / MACRO_LEF
            for version in sorted(
                versions,
                key=lambda path: path.stat().st_mtime,
                reverse=True,
            )
        ]

    for candidate in candidates:
        if candidate.is_file():
            return candidate

    raise FileNotFoundError(
        "Cannot locate the Sky130 SRAM LEF. Set PDK_ROOT to a directory "
        "containing sky130A/ or install the Ciel-managed Sky130A PDK."
    )


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--config", type=Path, required=True)
    parser.add_argument("--output-dir", type=Path, required=True)
    parser.add_argument("--pdk-root")
    args = parser.parse_args()

    try:
        config = json.loads(args.config.read_text(encoding="utf-8"))
        source_lef = find_pdk_root(args.pdk_root)
        lef_text = source_lef.read_text(encoding="utf-8")
    except (OSError, json.JSONDecodeError, FileNotFoundError) as error:
        print(f"ERROR: cannot prepare ASIC configuration: {error}", file=sys.stderr)
        return 1

    aliases = set(re.findall(r"\bLAYER (m\d+) ;", lef_text))
    if not aliases:
        print(
            f"ERROR: expected non-standard routing layers in {source_lef}",
            file=sys.stderr,
        )
        return 1
    normalized_lef, replacements = re.subn(
        r"\bLAYER m(\d+) ;",
        lambda match: f"LAYER met{match.group(1)} ;",
        lef_text,
    )

    output_dir = args.output_dir.resolve()
    output_dir.mkdir(parents=True, exist_ok=True)
    normalized_lef_path = output_dir / "sram_1rw1r_32_256_8_sky130.lef"
    config_path = output_dir / "config.json"
    normalized_lef_path.write_text(normalized_lef, encoding="utf-8")

    macro = config.get("MACROS", {}).get(MACRO_NAME)
    if not isinstance(macro, dict):
        print(f"ERROR: missing MACROS.{MACRO_NAME} configuration", file=sys.stderr)
        return 1
    macro["lef"] = [str(normalized_lef_path)]
    config_path.write_text(json.dumps(config, indent=2) + "\n", encoding="utf-8")

    print(
        f"Prepared {config_path} with {replacements} SRAM pin layers mapped "
        "to the Sky130 technology LEF naming"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
