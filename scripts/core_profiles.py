#!/usr/bin/env python3
"""Auriga core profiles: the software and verification view of the core's knobs.

The numbers are the presets of ``hw/core/rtl/core_pkg.sv`` (``cfg_pick`` calls in
``hw/core/rtl/core.sv``). The ISA test runner checks the resolved values against
the RTL on every run, so a mismatch between this table and the hardware fails the
tests instead of going unnoticed.

Command line::

    python3 scripts/core_profiles.py                 # table of all profiles
    python3 scripts/core_profiles.py medium          # one profile as key=value
    python3 scripts/core_profiles.py small --rv32e --march   # GCC flags for it
"""

import argparse
import sys

PROFILES = ("smallest", "small", "medium", "performance", "full")

# Knob names are the RTL parameter names of module ``core``.
PRESETS = {
    #              ZICSR ZICNTR IRQ  M  STYLE XAUR  HPM REGRST BTB
    "smallest":    (0,    0,     0,   0, 0,    0,    0,  0,     0),
    "small":       (1,    0,     1,   0, 0,    0,    0,  0,     0),
    "medium":      (1,    1,     1,   2, 0,    0,    2,  0,     16),
    "performance": (1,    1,     1,   2, 1,    1,    8,  1,     16),
    "full":        (1,    1,     1,   2, 1,    1,    29, 1,     16),
}

KNOBS = ("ZICSR_EN", "ZICNTR_EN", "IRQ_EN", "M_LEVEL", "MULDIV_STYLE",
         "XAURIGA_EN", "HPM_COUNTERS", "REGFILE_RESET", "BTB_ENTRIES")

DESCRIPTION = {
    "smallest": "RV32I or RV32E only; no CSRs, interrupts or counters; exceptions halt the core",
    "small": "base ISA + Zicsr traps, MRET and machine interrupts; no counters, no M",
    "medium": "adds Zicntr, M with a serial multiply/divide unit, branch prediction and 2 event counters",
    "performance": "single-cycle multiply/divide, Xauriga, 8 event counters",
    "full": "everything the core implements; 29 event counters",
}


def resolve(profile, overrides=None, rv32e=False):
    """Return the resolved configuration of ``profile`` with RTL-name overrides."""
    if profile not in PRESETS:
        raise ValueError("unknown profile %r (choose from %s)" % (profile, ", ".join(PROFILES)))
    config = dict(zip(KNOBS, PRESETS[profile]))
    for name, value in (overrides or {}).items():
        if name == "RV32E_EN":
            rv32e = bool(int(value))
        elif name in config:
            if int(value) >= 0:
                config[name] = int(value)
        elif name not in ("PROFILE", "TRAP_ADDR", "BOOT_ADDR", "HART_ID", "TRACE_EN"):
            raise ValueError("unknown core knob %s" % name)
    config["RV32E_EN"] = int(rv32e)
    if not config["ZICSR_EN"] and (config["IRQ_EN"] or config["ZICNTR_EN"] or config["HPM_COUNTERS"]):
        raise ValueError("interrupts, Zicntr and performance counters need Zicsr")
    return config


def packed(config):
    """Configuration word that tb_core_isa.sv compares with the resolved RTL parameters."""
    return (config["RV32E_EN"] | config["ZICSR_EN"] << 1 | config["ZICNTR_EN"] << 2 |
            config["IRQ_EN"] << 3 | config["M_LEVEL"] << 4 | config["XAURIGA_EN"] << 6 |
            (config["MULDIV_STYLE"] & 1) << 7 | config["HPM_COUNTERS"] << 8 |
            config["REGFILE_RESET"] << 16 | config["BTB_ENTRIES"].bit_length() << 20 |
            (config["MULDIV_STYLE"] >> 1) << 24)


def march(config):
    """GCC -march string for software that runs on this configuration."""
    text = "rv32e" if config["RV32E_EN"] else "rv32i"
    if config["M_LEVEL"] == 2:
        text += "m"
    elif config["M_LEVEL"] == 1:
        text += "_zmmul"
    if config["ZICSR_EN"]:
        text += "_zicsr"
    return text


def mabi(config):
    return "ilp32e" if config["RV32E_EN"] else "ilp32"


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("profile", nargs="?", choices=PROFILES)
    parser.add_argument("--rv32e", action="store_true", help="16-register base")
    parser.add_argument("--march", action="store_true", help="print only '-march=... -mabi=...'")
    args = parser.parse_args()
    if args.profile is None:
        print("%-12s %s" % ("profile", "description"))
        for name in PROFILES:
            print("%-12s %s" % (name, DESCRIPTION[name]))
        return 0
    config = resolve(args.profile, rv32e=args.rv32e)
    if args.march:
        print("-march=%s -mabi=%s" % (march(config), mabi(config)))
    else:
        for key in ("RV32E_EN",) + KNOBS:
            print("%s=%d" % (key, config[key]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
