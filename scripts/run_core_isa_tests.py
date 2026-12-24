#!/usr/bin/env python3
"""Run the riscv-tests rv32ui/rv32um ISA suites on the Auriga core.

The tests are the standard self-checking RISC-V ISA tests. They are assembled
with the Auriga bare-metal environment in ``env/riscv_test.h`` (no CSR or ecall
bootstrap) and run in ``tb_core_isa.sv``, which models the core's memory ports
with optional random wait states.

The core is configurable (smallest, small, medium, performance, full; RV32I or RV32E).
`--profile` selects the configuration under test, the runner builds the tests for the
matching ISA, runs only the tests that apply to it and checks that the RTL resolved the
same configuration as `scripts/core_profiles.py`.

Example (from the repository root, inside a Linux/WSL shell with Verilator and a
riscv64-unknown-elf toolchain installed)::

    python3 scripts/run_core_isa_tests.py
    python3 scripts/run_core_isa_tests.py --profile smallest --rv32e
    python3 scripts/run_core_isa_tests.py --profile medium --only add,lw --waits 0:0 --trace
"""

import argparse
import concurrent.futures
import json
import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import core_profiles as profiles  # noqa: E402

REPO = Path(__file__).resolve().parents[1]
HW = REPO / "hw"
CORE = HW / "core"
# Testbench sources, directed tests, environment and linker script of the ISA flow.
HERE = CORE / "verify" / "compliance" / "isa"

# RTL comes from the filelists next to each design. The core list is read for the
# bare-core run (so --rtl-dir can point at a modified copy); the SoC run builds the
# whole platform from its filelist.
CORE_FILELIST = CORE / "core.f"
PLATFORM_FILELIST = HW / "system" / "platform_sim.f"


def read_filelist(path: Path) -> list[str]:
    """Plain entries of a one-level filelist (no nested -F), relative to it."""
    return [line.strip() for line in path.read_text().splitlines()
            if line.strip() and not line.lstrip().startswith(("#", "-"))]

RISCV_TESTS_URL = "https://github.com/riscv-software-src/riscv-tests"
# Pinned so that results are reproducible. Override with --riscv-tests-rev.
RISCV_TESTS_REV = "61d7d4863db26c864aeeb84c8381b614b762085e"

# Tests the current core does not claim to support.
EXCLUDED = {
    "fence_i": "Zifencei is not implemented (no instruction-side coherence)",
    "ma_data": "misaligned data accesses are not supported or trapped",
}

# Tests that need the bare-core testbench's interrupt model. On the SoC the
# interrupt path is covered by the soc-irq firmware test instead.
CORE_ONLY = {
    "trap_irq": "uses the core testbench's interrupt lines; see make -C hw/system/verilator_tb soc-irq",
    "timing": "cycle counts hold for the idealised core memory, not the bus bridge",
    "hpm": "event counts depend on the core testbench's memory model",
    "config": "reads the core parameters published by tb_core_isa.sv",
    "trap_addr": "reads the core parameters published by tb_core_isa.sv",
}

RAM_BYTES = 0x40000

# Which configurations each directed test applies to. Tests that are not listed need
# Zicsr (they install a trap handler). A test checks one configuration-specific
# behavior, so it only runs where its assumptions hold; config.S is the generic check
# of every knob. Tests with a ``halt_pc`` label expect the core to stop at that address.
BASE_ONLY = lambda c: True                                         # noqa: E731
NEEDS = {
    "branch_pred": BASE_ONLY,
    "control_flow": lambda c: c["ZICSR_EN"] and c["M_LEVEL"] == 2,    # also reads a CSR and multiplies
    "load_use": BASE_ONLY,
    "same_address": BASE_ONLY,
    "config": lambda c: c["ZICSR_EN"] and not c["RV32E_EN"],
    "csr_access": lambda c: (c["ZICSR_EN"] and c["ZICNTR_EN"] and c["M_LEVEL"] == 2 and
                             c["XAURIGA_EN"] and c["HPM_COUNTERS"] == 4 and not c["RV32E_EN"]),
    "x0_and_csr": lambda c: (c["ZICSR_EN"] and c["M_LEVEL"] == 2 and c["XAURIGA_EN"] and
                           not c["RV32E_EN"]),                          # asserts misa.I
    "hpm": lambda c: c["ZICSR_EN"] and c["ZICNTR_EN"] and c["HPM_COUNTERS"] >= 4 and c["M_LEVEL"] == 2,
    "timing": lambda c: (c["ZICSR_EN"] and c["ZICNTR_EN"] and c["M_LEVEL"] == 2 and
                         c["MULDIV_STYLE"] == 1),
    "illegal_inst": lambda c: (c["ZICSR_EN"] and c["M_LEVEL"] == 2 and c["XAURIGA_EN"] and
                             c["HPM_COUNTERS"] == 4),
    "trap_irq": lambda c: c["ZICSR_EN"] and c["IRQ_EN"],
    "muldiv_forward": lambda c: c["M_LEVEL"] == 2,
    "xauriga": lambda c: c["XAURIGA_EN"] and c["ZICSR_EN"],
    "zmmul": lambda c: c["ZICSR_EN"] and c["M_LEVEL"] == 1,
    "trap_addr": lambda c: c["ZICSR_EN"],
    "rv32e_zicsr": lambda c: c["ZICSR_EN"] and c["RV32E_EN"],
    "halt_ecall": lambda c: not c["ZICSR_EN"],
    "halt_ebreak": lambda c: not c["ZICSR_EN"],
    "halt_illegal": lambda c: not c["ZICSR_EN"],
    "halt_csr": lambda c: not c["ZICSR_EN"],
    "halt_mret": lambda c: not c["ZICSR_EN"],
    "halt_fencei": lambda c: not c["ZICSR_EN"],
    "halt_rv32e_dest": lambda c: not c["ZICSR_EN"] and c["RV32E_EN"],
    "halt_rv32e_src": lambda c: not c["ZICSR_EN"] and c["RV32E_EN"],
}
# Tests written for every base ISA width: they only use x0..x15 and assemble for RV32E.
RV32E_NATIVE = ({"branch_pred", "zmmul", "trap_addr", "rv32e_zicsr"} |
                {n for n in NEEDS if n.startswith("halt_")})
CORE_ONLY.update({name: "the SoC testbench has no debug-halt observer" for name in NEEDS
                  if name.startswith("halt_")})



def run(cmd, **kwargs):
    return subprocess.run(cmd, text=True, capture_output=True, **kwargs)


def ensure_riscv_tests(path: Path, rev: str) -> None:
    if (path / "isa" / "rv32ui").is_dir():
        return
    path.mkdir(parents=True, exist_ok=True)
    for step in (
        ["git", "init", "-q"],
        ["git", "remote", "add", "origin", RISCV_TESTS_URL],
        ["git", "fetch", "-q", "--depth", "1", "origin", rev],
        ["git", "checkout", "-q", "--detach", "FETCH_HEAD"],
    ):
        result = run(step, cwd=path)
        if result.returncode:
            raise RuntimeError("%s failed: %s" % (" ".join(step), result.stderr.strip()))


def applies(suite, name, cfg) -> bool:
    if suite == "um":
        return cfg["M_LEVEL"] == 2
    if suite == "au":
        return bool(NEEDS.get(name, lambda c: c["ZICSR_EN"])(cfg))
    return True


def discover(tests_dir: Path, suites, only, cfg):
    names = []
    for suite in suites:
        if suite == "au":
            # Auriga directed tests live beside this script.
            sources = sorted((HERE / "directed").glob("*.S"))
        else:
            sources = sorted((tests_dir / "isa" / ("rv32" + suite)).glob("*.S"))
        for source in sources:
            name = source.stem
            if only and name not in only:
                continue
            if not applies(suite, name, cfg):
                continue
            names.append((suite, name, source))
    return names


def find_symbol(nm: str, elf: Path, symbol: str) -> int:
    for line in run([nm, "-n", str(elf)]).stdout.splitlines():
        fields = line.split()
        if len(fields) >= 3 and fields[-1] == symbol:
            return int(fields[0], 16)
    raise RuntimeError("%s: no '%s' symbol" % (elf, symbol))


def bin_to_hex(binary: Path, hex_file: Path) -> None:
    data = binary.read_bytes()
    if len(data) > RAM_BYTES:
        raise RuntimeError("%s: image of %d bytes exceeds the 256 KiB memory" % (binary, len(data)))
    data += b"\0" * (-len(data) % 4)
    words = ["%08x" % int.from_bytes(data[i:i + 4], "little") for i in range(0, len(data), 4)]
    hex_file.write_text("\n".join(words) + "\n")


# Test sources are assembled with every instruction they use, including ones the configuration
# lacks (those tests probe that the core rejects them), so the assembler gets the widest
# ISA of the base; whether a test applies is decided by NEEDS, not by the assembler.
def test_march(cfg) -> str:
    return ("rv32e" if cfg["RV32E_EN"] else "rv32i") + "m_zicsr"


def build_test(entry, tests_dir, out_dir, args, cfg):
    suite, name, source = entry
    elf = out_dir / ("rv32%s-%s.elf" % (suite, name))
    cmd = [
        args.gcc, "-march=%s" % test_march(cfg), "-mabi=%s" % profiles.mabi(cfg), "-static", "-mcmodel=medany",
        "-DAURIGA_M_LEVEL=%d" % cfg["M_LEVEL"], "-fvisibility=hidden", "-nostdlib", "-nostartfiles", "-mno-relax",
        "-I", str(HERE / "env"), "-I", str(tests_dir / "isa" / "macros" / "scalar"),
        "-T", str(HERE / "link.ld"), "-o", str(elf), str(source),
    ]
    if args.boot_addr:
        cmd.insert(1, "-Wl,--defsym=__boot=0x%x" % args.boot_addr)
    result = run(cmd)
    if result.returncode:
        if cfg["RV32E_EN"] and name not in RV32E_NATIVE:
            return None        # uses x16..x31: not an RV32E program
        raise RuntimeError("compile failed for %s:\n%s" % (name, result.stderr.strip()))
    binary = elf.with_suffix(".bin")
    objcopy = run([args.objcopy, "-O", "binary", str(elf), str(binary)])
    if objcopy.returncode:
        raise RuntimeError("objcopy failed for %s: %s" % (name, objcopy.stderr.strip()))
    hex_file = elf.with_suffix(".hex")
    bin_to_hex(binary, hex_file)
    test = {"suite": suite, "name": name, "hex": hex_file, "tohost": find_symbol(args.nm, elf, "tohost")}
    try:
        test["halt_pc"] = find_symbol(args.nm, elf, "halt_pc")
    except RuntimeError:
        test["halt_pc"] = None
    return test


def build_model(work: Path, args) -> Path:
    top = "tb_core_isa" if args.dut == "core" else "tb_soc_isa"
    obj = work / ("obj_" + args.dut)
    cmd_params = ["-GPROFILE=%d" % profiles.PROFILES.index(args.profile),
                  "-GRV32E_EN=%d" % args.cfg["RV32E_EN"]]
    cmd = ["verilator", "--binary", "--timing", "--assert", "-Wno-fatal",
           "--top-module", top, "-Mdir", str(obj)]
    if args.trace:
        cmd.append("--trace")
    cmd += cmd_params
    if args.dut == "soc-tcm":
        cmd.append("-GUSE_TCM=1")
    if args.dut == "core":
        for name, value in args.overrides.items():
            cmd.append("-G%s=%d" % (name, value))
        if args.boot_addr:
            cmd.append("-GBOOT_ADDR=%d" % args.boot_addr)
        core_files = [str(args.rtl_dir / Path(name).name) for name in read_filelist(CORE_FILELIST)]
        files = core_files + [str(CORE / "tb" / "core_tracer.sv"), str(HERE / "tb_core_isa.sv")]
    else:
        files = ["-F", str(PLATFORM_FILELIST), str(HERE / "tb_soc_isa.sv")]
    result = run(cmd + files, cwd=CORE)
    (work / ("verilator_%s.log" % args.dut)).write_text(result.stdout + result.stderr)
    if result.returncode:
        errors = [l for l in (result.stdout + result.stderr).splitlines() if "%Error" in l]
        raise RuntimeError("Verilator build failed:\n" + "\n".join(errors[:20]))
    return obj / ("V" + top)


def run_one(model: Path, test, wait, args):
    iwait, dwait = wait
    cmd = [str(model), "+firmware=%s" % test["hex"], "+tohost=%x" % test["tohost"],
           "+maxcyc=%d" % args.max_cycles, "+iwait=%d" % iwait, "+dwait=%d" % dwait,
           "+seed=%d" % args.seed]
    if args.dut == "core":
        cmd.append("+cfg=%x" % profiles.packed(args.cfg))
        if test["halt_pc"] is not None:
            cmd.append("+haltpc=%x" % test["halt_pc"])
    if args.trace:
        cmd.append("+vcd")
    if args.itrace:
        cmd.append("+itrace")
    try:
        result = run(cmd, cwd=model.parent, timeout=args.timeout)
    except subprocess.TimeoutExpired:
        return {"status": "TIMEOUT", "detail": "wall-clock"}
    text = result.stdout + result.stderr
    if args.itrace:
        print(text)
    for line in text.splitlines():
        if line.startswith("ISA_PASS"):
            return {"status": "PASS", "detail": line}
        if line.startswith("ISA_FAIL"):
            return {"status": "FAIL", "detail": line}
        if line.startswith("ISA_TIMEOUT"):
            return {"status": "TIMEOUT", "detail": line}
        if line.startswith("ISA_ERROR"):
            return {"status": "ERROR", "detail": line}
    return {"status": "ERROR", "detail": text.strip().splitlines()[-1] if text.strip() else "no output"}


def parse_waits(text: str):
    waits = []
    for item in text.split(","):
        iwait, dwait = item.split(":")
        waits.append((int(iwait), int(dwait)))
    return waits


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--riscv-tests", type=Path, help="riscv-tests checkout (default: <work>/riscv-tests)")
    parser.add_argument("--riscv-tests-rev", default=RISCV_TESTS_REV)
    parser.add_argument("--work-dir", type=Path, default=HERE / "work")
    parser.add_argument("--rtl-dir", type=Path, default=CORE / "rtl",
                        help="directory holding the core RTL (default: hw/core/rtl)")
    parser.add_argument("--dut", choices=("core", "soc", "soc-tcm"), default="core",
                        help="core: core with an idealised memory model; "
                             "soc: core inside auriga_tlul_soc with tlul_ram over TileLink; "
                             "soc-tcm: the same SoC with the test running from the core-local "
                             "ITCM (no bus access)")
    parser.add_argument("--suites", default="ui,um,au",
                        help="comma-separated: ui, um (riscv-tests) and au (Auriga directed tests)")
    parser.add_argument("--only", default="", help="comma-separated test names to run")
    parser.add_argument("--profile", choices=profiles.PROFILES, default=None,
                        help="core configuration preset (default: full for the core, performance for the SoC)")
    parser.add_argument("--rv32e", action="store_true", help="16-register base (RV32E) instead of RV32I")
    parser.add_argument("--core-param", action="append", default=[], metavar="NAME=VALUE",
                        help="override a core knob on top of the profile: ZICSR_EN, ZICNTR_EN, IRQ_EN, "
                             "M_LEVEL, MULDIV_STYLE, XAURIGA_EN, HPM_COUNTERS, REGFILE_RESET, BTB_ENTRIES, "
                             "TRAP_ADDR, HART_ID; repeatable; core DUT only")
    parser.add_argument("--boot-addr", type=lambda v: int(v, 0), default=0,
                        help="link the tests at this address and set BOOT_ADDR (core DUT only)")
    parser.add_argument("--waits", default="0:0,3:3,7:5",
                        help="comma-separated iwait:dwait pairs (0:0 is the ideal memory)")
    parser.add_argument("--seed", type=int, default=1)
    parser.add_argument("--max-cycles", type=int, default=None,
                        help="timeout in cycles (default: 200000 for core, 1000000 for soc)")
    parser.add_argument("--timeout", type=int, default=120, help="wall-clock seconds per run")
    parser.add_argument("--jobs", type=int, default=os.cpu_count() or 2)
    parser.add_argument("--trace", action="store_true", help="build with --trace and dump isa.vcd")
    parser.add_argument("--itrace", action="store_true",
                        help="print a per-cycle pipeline trace (use with --only and one --waits entry)")
    parser.add_argument("--list-asm", action="store_true",
                        help="print the disassembly of each selected test and exit")
    parser.add_argument("--gcc", default="riscv64-unknown-elf-gcc")
    parser.add_argument("--objcopy", default="riscv64-unknown-elf-objcopy")
    parser.add_argument("--nm", default="riscv64-unknown-elf-nm")
    parser.add_argument("--objdump", default="riscv64-unknown-elf-objdump")
    args = parser.parse_args()
    args.rtl_dir = args.rtl_dir.resolve()
    if args.profile is None:
        args.profile = "full" if args.dut == "core" else "performance"
    try:
        args.overrides = {item.split("=", 1)[0]: int(item.split("=", 1)[1], 0) for item in args.core_param}
        args.cfg = profiles.resolve(args.profile, args.overrides, args.rv32e)
    except (ValueError, IndexError) as error:
        parser.error(str(error))
    if args.dut != "core" and args.overrides:
        parser.error("--core-param applies to the core DUT only; the SoC takes --profile and --rv32e")
    if args.cfg["RV32E_EN"] != int(args.rv32e) and "RV32E_EN" not in args.overrides:
        parser.error("inconsistent RV32E selection")
    tag = args.profile + ("_e" if args.cfg["RV32E_EN"] else "")
    for name, value in sorted(args.overrides.items()):
        tag += "_%s%d" % (name.lower(), value)
    if args.max_cycles is None:
        args.max_cycles = 200000 if args.dut == "core" else 1000000
    work = args.work_dir.resolve() / tag
    out_dir = work / "images"
    out_dir.mkdir(parents=True, exist_ok=True)
    tests_dir = (args.riscv_tests or args.work_dir.resolve() / "riscv-tests").resolve()
    ensure_riscv_tests(tests_dir, args.riscv_tests_rev)

    only = {n for n in args.only.split(",") if n}
    excluded = dict(EXCLUDED)
    if args.dut != "core":
        excluded.update(CORE_ONLY)
    entries = [e for e in discover(tests_dir, args.suites.split(","), only, args.cfg) if e[1] not in excluded]
    skipped = sorted(excluded) if not only else []
    if not entries:
        parser.error("no tests selected")

    tests = [t for t in (build_test(e, tests_dir, out_dir, args, args.cfg) for e in entries) if t]
    not_rv32e = len(entries) - len(tests)
    if not tests:
        parser.error("no tests apply to this configuration")
    if args.list_asm:
        for e in entries:
            elf = out_dir / ("rv32%s-%s.elf" % (e[0], e[1]))
            print(run([args.objdump, "-d", str(elf)]).stdout)
        return 0
    model = build_model(work, args)
    # The SoC memory has its own fixed bus latency; per-port wait states do not apply.
    waits = [(0, 0)] if args.dut != "core" else parse_waits(args.waits)

    jobs = [(t, w) for w in waits for t in tests]
    results = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futures = {pool.submit(run_one, model, t, w, args): (t, w) for t, w in jobs}
        for future in concurrent.futures.as_completed(futures):
            test, wait = futures[future]
            outcome = future.result()
            outcome.update(suite=test["suite"], name=test["name"], iwait=wait[0], dwait=wait[1])
            results.append(outcome)

    results.sort(key=lambda r: (r["iwait"], r["dwait"], r["suite"], r["name"]))
    print("riscv-tests revision: %s" % args.riscv_tests_rev)
    print("configuration: profile=%s %s (firmware -march=%s)" % (
        args.profile, "RV32E" if args.cfg["RV32E_EN"] else "RV32I", profiles.march(args.cfg)))
    print("  " + " ".join("%s=%d" % (k, v) for k, v in sorted(args.cfg.items())))
    if not_rv32e:
        print("  %d tests use registers x16..x31 and do not apply to RV32E" % not_rv32e)
    for wait in waits:
        subset = [r for r in results if (r["iwait"], r["dwait"]) == wait]
        passed = [r for r in subset if r["status"] == "PASS"]
        label = {"soc": "SoC bus", "soc-tcm": "SoC core-local ITCM"}.get(args.dut) or "memory wait states iwait<=%d dwait<=%d" % wait
        print("\n%s: %d/%d passed" % (label, len(passed), len(subset)))
        for r in subset:
            if r["status"] != "PASS":
                print("  %-8s rv32%s-%-10s %s" % (r["status"], r["suite"], r["name"], r["detail"]))
    if skipped:
        print("\nExcluded: " + ", ".join("%s (%s)" % (n, excluded[n]) for n in skipped))

    (work / "results.json").write_text(json.dumps(
        {"riscv_tests_rev": args.riscv_tests_rev, "excluded": excluded, "results": results}, indent=2))
    failed = [r for r in results if r["status"] != "PASS"]
    print("\nTOTAL: %d/%d passed" % (len(results) - len(failed), len(results)))
    return 1 if failed else 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except RuntimeError as error:
        sys.exit(str(error))
