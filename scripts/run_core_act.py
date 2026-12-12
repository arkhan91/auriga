#!/usr/bin/env python3
"""Run ACT4 ELF images in the core's Verilator/UVM testbench."""

import argparse
import subprocess
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
DEFAULT_RESULTS = REPO / "hw" / "core" / "verify" / "uvm" / "results" / "act"
RAM_BYTES = 0x40000


def run_checked(command: list[str], *, capture_output: bool = False) -> str:
    result = subprocess.run(
        command,
        check=True,
        text=True,
        stdout=subprocess.PIPE if capture_output else None,
    )
    return result.stdout if capture_output else ""


def find_tohost(nm: str, elf: Path) -> int:
    symbols = run_checked([nm, "-n", str(elf)], capture_output=True)
    for line in symbols.splitlines():
        fields = line.split()
        if len(fields) >= 3 and fields[-1] == "tohost":
            address = int(fields[0], 16)
            if address > RAM_BYTES - 4:
                raise RuntimeError(f"{elf}: tohost address 0x{address:08x} is outside test RAM")
            return address
    raise RuntimeError(f"{elf}: ELF has no 'tohost' symbol")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--elf-dir", required=True, type=Path)
    parser.add_argument("--sim", required=True)
    parser.add_argument("--objcopy", default="riscv64-unknown-elf-objcopy")
    parser.add_argument("--nm", default="riscv64-unknown-elf-nm")
    parser.add_argument("--results-dir", type=Path, default=DEFAULT_RESULTS)
    args = parser.parse_args()

    elf_dir = args.elf_dir.resolve()
    if not elf_dir.is_dir():
        parser.error(f"ELF directory does not exist: {elf_dir}")
    images = sorted(elf_dir.glob("*.elf"))
    if not images:
        parser.error(f"No ACT ELF images found in {elf_dir}")

    simulator = str(Path(args.sim).resolve())
    results_dir = args.results_dir.resolve()
    results_dir.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="auriga-act-") as temp_dir:
        for elf in images:
            hex_image = Path(temp_dir) / f"{elf.stem}.hex"
            tohost = find_tohost(args.nm, elf)
            run_checked([args.objcopy, "-O", "verilog", str(elf), str(hex_image)])
            coverage_file = results_dir / f"{elf.stem}.coverage.dat"
            log_file = results_dir / f"{elf.stem}.log"
            print(f"Running {elf.name} (tohost=0x{tohost:08x})", flush=True)
            result = subprocess.run(
                [
                    simulator,
                    "+UVM_TESTNAME=core_act_test",
                    f"+verilator+coverage+file+{coverage_file}",
                    f"+ACT_IMAGE={hex_image}",
                    f"+TOHOST_ADDR={tohost:08x}",
                ],
                check=False,
                text=True,
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
            )
            log_file.write_text(result.stdout)
            print(result.stdout, end="")
            if result.returncode:
                raise RuntimeError(
                    f"{elf}: simulator exited with status {result.returncode} "
                    f"(see {log_file})"
                )
    print(f"Passed all {len(images)} ACT ELF images.")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except subprocess.CalledProcessError as error:
        raise SystemExit(error.returncode)
    except (OSError, RuntimeError, ValueError) as error:
        raise SystemExit(str(error))
