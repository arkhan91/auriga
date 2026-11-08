#!/usr/bin/env python3
"""Check that the ASIC flow configuration and its declared inputs are present."""

import json
import re
import sys
from pathlib import Path


def main() -> int:
    config_path = Path(__file__).resolve().parents[1] / "config.json"
    try:
        config = json.loads(config_path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as error:
        print(f"ERROR: cannot read {config_path}: {error}", file=sys.stderr)
        return 1

    errors = []
    rtl_files = config.get("VERILOG_FILES")
    if not isinstance(rtl_files, list) or not rtl_files:
        errors.append("VERILOG_FILES must be a non-empty list")
        rtl_files = []

    for source in rtl_files:
        if not isinstance(source, str) or not source.startswith("dir::"):
            errors.append(f"unsupported RTL path entry: {source!r}")
            continue
        path = (config_path.parent / source.removeprefix("dir::")).resolve()
        if not path.is_file():
            errors.append(f"missing RTL source: {path}")

    sdc_files = []
    for variable in ("PNR_SDC_FILE", "SIGNOFF_SDC_FILE"):
        source = config.get(variable)
        if not isinstance(source, str) or not source.startswith("dir::"):
            errors.append(f"{variable} must use a dir:: path")
            continue
        path = (config_path.parent / source.removeprefix("dir::")).resolve()
        if not path.is_file():
            errors.append(f"missing {variable}: {path}")
        else:
            sdc_files.append((variable, path))

    if config.get("DESIGN_NAME") != "auriga_soc_wrapper":
        errors.append("DESIGN_NAME must be auriga_soc_wrapper")

    clock_port = config.get("CLOCK_PORT")
    clock_period = config.get("CLOCK_PERIOD")
    for variable, path in sdc_files:
        if variable != "PNR_SDC_FILE":
            continue
        sdc = path.read_text(encoding="utf-8")
        clock_match = re.search(
            rf"create_clock\s+-name\s+{re.escape(str(clock_port))}"
            rf"\s+-period\s+([0-9.]+)\s+\[get_ports\s+{re.escape(str(clock_port))}\]",
            sdc,
        )
        if not clock_match:
            errors.append(f"{path} does not define the configured {clock_port} clock")
        elif float(clock_match.group(1)) != float(clock_period):
            errors.append(
                f"CLOCK_PERIOD ({clock_period}) does not match the PnR SDC "
                f"period ({clock_match.group(1)})"
            )

    if errors:
        for error in errors:
            print(f"ERROR: {error}", file=sys.stderr)
        return 1

    print(
        f"ASIC configuration OK: {len(rtl_files)} RTL files, "
        "PnR and signoff SDC files present"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
