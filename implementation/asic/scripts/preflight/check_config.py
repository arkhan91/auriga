#!/usr/bin/env python3
"""Check that the ASIC flow configuration and its declared inputs are present."""

import json
import re
import sys
from pathlib import Path


def read_top_level_pins(rtl_paths: list[Path], design_name: str) -> set[str]:
    module_pattern = re.compile(
        rf"\bmodule\s+{re.escape(design_name)}\b"
        r"\s*(?:#\s*\([^;]*?\)\s*)?\((.*?)\)\s*;",
        re.DOTALL,
    )
    pins = set()
    for path in rtl_paths:
        source = path.read_text(encoding="utf-8")
        source = re.sub(r"/\*.*?\*/|//[^\n]*", "", source, flags=re.DOTALL)
        module = module_pattern.search(source)
        if not module:
            continue

        for declaration in module.group(1).split(","):
            if not re.search(r"\b(input|output|inout)\b", declaration):
                continue
            name_match = re.search(r"([A-Za-z_]\w*)\s*$", declaration)
            if not name_match:
                continue

            name = name_match.group(1)
            packed_range = re.search(
                r"\[\s*(-?\d+)\s*:\s*(-?\d+)\s*\]", declaration
            )
            if packed_range:
                left, right = map(int, packed_range.groups())
                step = -1 if left > right else 1
                pins.update(f"{name}[{index}]" for index in range(left, right + step, step))
            else:
                pins.add(name)
        return pins

    return pins


def check_pin_order(path: Path, pins: set[str]) -> list[str]:
    errors = []
    patterns = []
    for line_number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        entry = line.strip()
        if not entry or entry.startswith("#") and entry not in {"#N", "#S", "#E", "#W"}:
            continue
        if entry in {"#N", "#S", "#E", "#W"}:
            continue
        try:
            pattern = re.compile(entry)
        except re.error as error:
            errors.append(f"{path}:{line_number}: invalid pin regex {entry!r}: {error}")
            continue
        patterns.append((line_number, entry, pattern))

    matches = {pin: [] for pin in pins}
    for line_number, entry, pattern in patterns:
        matched_pins = [pin for pin in pins if pattern.fullmatch(pin)]
        if not matched_pins:
            errors.append(f"{path}:{line_number}: pin regex matches no top-level pins: {entry!r}")
        for pin in matched_pins:
            matches[pin].append((line_number, entry))

    for pin, pin_matches in sorted(matches.items()):
        if not pin_matches:
            errors.append(f"{path}: top-level pin is not assigned to a side: {pin}")
        elif len(pin_matches) > 1:
            entries = ", ".join(f"{line}:{pattern}" for line, pattern in pin_matches)
            errors.append(f"{path}: top-level pin {pin} is assigned more than once ({entries})")
    return errors


def check_local_paths(
    value: object, config_dir: Path, location: str = "config"
) -> list[str]:
    errors = []
    if isinstance(value, dict):
        for key, child in value.items():
            errors.extend(check_local_paths(child, config_dir, f"{location}.{key}"))
    elif isinstance(value, list):
        for index, child in enumerate(value):
            errors.extend(
                check_local_paths(child, config_dir, f"{location}[{index}]")
            )
    elif isinstance(value, str) and value.startswith("dir::"):
        relative = value.removeprefix("dir::")
        path = (config_dir / relative).resolve()
        if not relative or not path.is_file():
            errors.append(f"{location}: missing workspace input {path}")
    return errors


def main() -> int:
    config_path = Path(__file__).resolve().parents[2] / "config.json"
    try:
        config = json.loads(config_path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as error:
        print(f"ERROR: cannot read {config_path}: {error}", file=sys.stderr)
        return 1

    errors = check_local_paths(config, config_path.parent)

    # VERILOG_FILES must equal the ASIC filelist (the single source of truth)
    sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "configuration"))
    try:
        from sync_filelist import expected_entries  # noqa: E402

        if config.get("VERILOG_FILES") != expected_entries():
            errors.append(
                "VERILOG_FILES does not match auriga_asic.f; run make sync-filelist"
            )
    except Exception as error:  # FilelistError or a missing source
        errors.append(f"filelist: {error}")

    rtl_files = config.get("VERILOG_FILES")
    if not isinstance(rtl_files, list) or not rtl_files:
        errors.append("VERILOG_FILES must be a non-empty list")
        rtl_files = []

    rtl_paths = []
    for source in rtl_files:
        if not isinstance(source, str) or not source.startswith("dir::"):
            errors.append(f"unsupported RTL path entry: {source!r}")
            continue
        path = (config_path.parent / source.removeprefix("dir::")).resolve()
        if path.is_file():
            rtl_paths.append(path)

    sdc_files = []
    for variable in ("PNR_SDC_FILE", "SIGNOFF_SDC_FILE"):
        source = config.get(variable)
        if not isinstance(source, str) or not source.startswith("dir::"):
            errors.append(f"{variable} must use a dir:: path")
            continue
        path = (config_path.parent / source.removeprefix("dir::")).resolve()
        if path.is_file():
            sdc_files.append((variable, path))

    design_name = config.get("DESIGN_NAME")
    if not isinstance(design_name, str) or not design_name:
        errors.append("DESIGN_NAME must be a non-empty module name")

    pin_order_path = None
    pin_order_source = config.get("IO_PIN_ORDER_CFG")
    if not isinstance(pin_order_source, str) or not pin_order_source.startswith("dir::"):
        errors.append("IO_PIN_ORDER_CFG must use a dir:: path")
    else:
        pin_order_path = (
            config_path.parent / pin_order_source.removeprefix("dir::")
        ).resolve()
        if pin_order_path.is_file():
            top_pins = read_top_level_pins(rtl_paths, design_name or "")
            if not top_pins:
                errors.append(
                    f"could not find top-level ports for {config.get('DESIGN_NAME')}"
                )
            else:
                errors.extend(check_pin_order(pin_order_path, top_pins))

    clock_port = config.get("CLOCK_PORT")
    clock_period = config.get("CLOCK_PERIOD")
    if not isinstance(clock_port, str) or not clock_port:
        errors.append("CLOCK_PORT must be a non-empty port name")
    if not isinstance(clock_period, (int, float)) or isinstance(clock_period, bool):
        errors.append("CLOCK_PERIOD must be a number")
    if (
        isinstance(clock_port, str)
        and clock_port
        and isinstance(clock_period, (int, float))
        and not isinstance(clock_period, bool)
    ):
        for variable, path in sdc_files:
            if variable != "PNR_SDC_FILE":
                continue
            sdc = path.read_text(encoding="utf-8")
            clock_match = re.search(
                rf"create_clock\s+-name\s+{re.escape(clock_port)}"
                rf"\s+-period\s+([0-9.]+)\s+\[get_ports\s+{re.escape(clock_port)}\]",
                sdc,
            )
            if not clock_match:
                errors.append(
                    f"{path} does not define the configured {clock_port} clock"
                )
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
        f"{len(top_pins)} top-level pins assigned, PnR and signoff SDC files present"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
