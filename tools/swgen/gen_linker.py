#!/usr/bin/env python3
"""Generate linker scripts and start-up code that match the hardware memories.

Writes into --out-dir:

  ram.ld   code in the boot memory, data, heap and stack in main RAM
  tcm.ld   .itcm code in the ITCM, data, heap and stack in the DTCM, loaded from
           the boot memory
  crt0.S   sets sp, copies .data and .itcm, clears .bss, calls main; for both

Base addresses and window sizes come from hw/auriga/data/auriga_soc.json. The
fitted sizes and boot address come from, highest priority first: the command
line, an FPGA project's auriga_options.txt (--options), the environment variables
AURIGA_ROM_WORDS, AURIGA_RAM_WORDS, AURIGA_CORE_ITCM_WORDS,
AURIGA_CORE_DTCM_WORDS and AURIGA_BOOT_ADDR, then the --profile:

  sim    boot ROM; 1024 words each of ROM, RAM, ITCM and DTCM (testbenches)
  fpga   main RAM, as the Zynq wrapper boots; 1024 words of RAM, ITCM and DTCM

Linking fails when code, data or the minimum stack (--stack-min) does not fit.
"""

from __future__ import annotations

import argparse
import os
import sys
from dataclasses import dataclass
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "tools/tilelink_soc_generator"))

import generate_tilelink_soc as socgen  # noqa: E402

SOC_JSON = REPO / "hw/auriga/data/auriga_soc.json"
# setting -> (environment variable, command line flag)
SETTINGS = {
    "rom_words": ("AURIGA_ROM_WORDS", "--rom-words"),
    "ram_words": ("AURIGA_RAM_WORDS", "--ram-words"),
    "itcm_words": ("AURIGA_CORE_ITCM_WORDS", "--itcm-words"),
    "dtcm_words": ("AURIGA_CORE_DTCM_WORDS", "--dtcm-words"),
    "boot_addr": ("AURIGA_BOOT_ADDR", "--boot-addr"),
}
PROFILES = {
    "sim": {"rom_words": 1024, "ram_words": 1024, "itcm_words": 1024, "dtcm_words": 1024, "boot": "boot_rom"},
    # The board build keeps a token boot ROM and boots from main RAM.
    "fpga": {"rom_words": 2, "ram_words": 1024, "itcm_words": 1024, "dtcm_words": 1024, "boot": "main_ram"},
}


class LayoutError(ValueError):
    """The requested memory sizes cannot be built or booted."""


@dataclass(frozen=True)
class Memory:
    base: int
    size: int

    @property
    def end(self) -> int:
        return self.base + self.size


@dataclass(frozen=True)
class Layout:
    rom: Memory
    ram: Memory
    itcm: Memory
    dtcm: Memory
    boot: int
    stack_min: int
    heap: int
    summary: str

    @property
    def boots_from_rom(self) -> bool:
        return self.rom.base <= self.boot < self.rom.end

    @property
    def boot_region(self) -> Memory:
        memory = self.rom if self.boots_from_rom else self.ram
        return Memory(self.boot, memory.end - self.boot)


def windows(config: dict) -> dict[str, tuple[int, int]]:
    entries = config["slaves"] + config.get("core_local_memories", [])
    return {
        e["name"]: (socgen._address(e["base"], e["name"]), socgen._address(e["size"], e["name"]))
        for e in entries
    }


def read_options(path: Path) -> dict[str, str]:
    """`NAME value` lines, as auriga_common.tcl records a project's options."""
    values = {}
    for line in path.read_text(encoding="utf-8").splitlines():
        words = line.split()
        if len(words) == 2:
            values[words[0]] = words[1]
    return values


def resolve(profile: str, command_line: dict, options: dict[str, str], environment: dict[str, str]) -> dict:
    """Each setting's value and where it came from."""
    result = {}
    for setting, (variable, _) in SETTINGS.items():
        candidates = (
            (command_line.get(setting), "command line"),
            (options.get(variable), "options file"),
            (environment.get(variable) or None, variable),
            (PROFILES[profile].get(setting), f"{profile} profile"),
        )
        for value, source in candidates:
            if value is not None:
                try:
                    result[setting] = (int(value, 0) if isinstance(value, str) else value, source)
                except ValueError:
                    raise LayoutError(f"{variable}: {value!r} is not a number") from None
                break
    return result


def build_layout(config: dict, settings: dict, profile: str, stack_min: int, heap: int) -> Layout:
    known = windows(config)

    def memory(name: str, setting: str, power_of_two: bool = False) -> Memory:
        base, window = known[name]
        words = settings[setting][0]
        if words < 0 or words * 4 > window:
            raise LayoutError(f"{setting} = {words} does not fit the {name} window of {window // 4} words")
        if power_of_two and words & (words - 1):
            raise LayoutError(f"{setting} = {words} must be 0 or a power of two")
        return Memory(base, words * 4)

    rom = memory("boot_rom", "rom_words")
    ram = memory("main_ram", "ram_words")
    itcm = memory("itcm", "itcm_words", True)
    dtcm = memory("dtcm", "dtcm_words", True)
    boot = settings["boot_addr"][0] if "boot_addr" in settings else known[PROFILES[profile]["boot"]][0]
    if boot % 4 or not (rom.base <= boot < rom.end or ram.base <= boot < ram.end):
        raise LayoutError(f"boot address 0x{boot:08X} is not in the fitted boot ROM or main RAM")
    parts = [f"{name} {settings[name][0]} ({settings[name][1]})" for name in SETTINGS if name in settings]
    summary = f"profile {profile}, boot 0x{boot:08X}; " + ", ".join(parts)
    return Layout(rom, ram, itcm, dtcm, boot, stack_min, heap, summary)


def _header(layout: Layout) -> str:
    return (
        "/* Generated by tools/swgen/gen_linker.py. Do not edit; rerun it.\n"
        f" * {layout.summary}\n */\n"
        "OUTPUT_ARCH(riscv)\nENTRY(_start)\n"
    )


def _memories(entries: list[tuple[str, str, Memory]]) -> str:
    lines = [f"    {name:<4} ({flags:<3}) : ORIGIN = 0x{m.base:08X}, LENGTH = {m.size}" for name, flags, m in entries]
    return "MEMORY\n{\n" + "\n".join(lines) + "\n}\n"


def _data_and_bss(region: str, load: str | None, previous: str) -> str:
    """.data (copied by crt0 unless it already sits at its address), .bss and heap."""
    at = f" AT(ALIGN(LOADADDR({previous}) + SIZEOF({previous}), 4))" if load else ""
    return f"""
    .data :{at}
    {{
        . = ALIGN(4);
        _sdata = .;
        *(.data .data.* .sdata .sdata.*)
        . = ALIGN(4);
        _edata = .;
    }} > {region}
    _data_lma = LOADADDR(.data);

    .bss (NOLOAD) :
    {{
        . = ALIGN(4);
        _sbss = .;
        *(.bss .bss.* .sbss .sbss.* COMMON)
        . = ALIGN(4);
        _ebss = .;
    }} > {region}
"""


def _stack(region: str, layout: Layout) -> str:
    return f"""
    .heap (NOLOAD) :
    {{
        . = ALIGN(16);
        _heap_start = .;
        . += {layout.heap};
        _heap_end = .;
    }} > {region}

    _stack_top = ORIGIN({region}) + LENGTH({region});

    /DISCARD/ : {{ *(.comment) *(.gnu*) *(.note*) *(.eh_frame*) }}
}}

ASSERT(_stack_top - _heap_end >= {layout.stack_min},
       "less than {layout.stack_min} bytes left for the stack in {region}: shrink data or the heap")
"""


def render_ram_ld(layout: Layout) -> str:
    rom = layout.boots_from_rom
    if rom:
        memories = [("ROM", "rx", layout.boot_region), ("RAM", "rw", layout.ram)]
    else:
        memories = [("RAM", "rwx", layout.boot_region)]
    code = "ROM" if rom else "RAM"
    return (
        _header(layout)
        + _memories(memories)
        + f"""
SECTIONS
{{
    .text :
    {{
        KEEP(*(.text.startup))
        *(.text .text.*)
        *(.itcm .itcm.*)        /* no TCM in this layout: run from {code} */
    }} > {code}

    .rodata :
    {{
        *(.rodata .rodata.* .srodata .srodata.*)
        . = ALIGN(4);
    }} > {code}

    _itcm_start = 0;
    _itcm_end = 0;
    _itcm_load = 0;
"""
        + _data_and_bss("RAM", "load" if rom else None, ".rodata")
        + _stack("RAM", layout)
    )


def render_tcm_ld(layout: Layout) -> str:
    if not layout.itcm.size or not layout.dtcm.size:
        return (
            _header(layout)
            + 'ASSERT(0, "this memory profile has no core-local ITCM and DTCM: link with ram.ld")\n'
        )
    rom = layout.boots_from_rom
    memories = [("ROM" if rom else "RAM", "rx" if rom else "rwx", layout.boot_region)]
    if rom:
        memories.append(("RAM", "rw", layout.ram))
    memories += [("ITCM", "rwx", layout.itcm), ("DTCM", "rw", layout.dtcm)]
    code = "ROM" if rom else "RAM"
    return (
        _header(layout)
        + _memories(memories)
        + f"""
SECTIONS
{{
    .text :
    {{
        KEEP(*(.text.startup))
        *(.text .text.*)
    }} > {code}

    .rodata :
    {{
        *(.rodata .rodata.* .srodata .srodata.*)
        . = ALIGN(4);
    }} > {code}

    /* Linked at the ITCM address, stored in the boot image after the constants */
    .itcm : AT(ALIGN(LOADADDR(.rodata) + SIZEOF(.rodata), 4))
    {{
        . = ALIGN(4);
        _itcm_start = .;
        *(.itcm .itcm.*)
        . = ALIGN(4);
        _itcm_end = .;
    }} > ITCM
    _itcm_load = LOADADDR(.itcm);

    .ram_data (NOLOAD) :
    {{
        *(.ram_data .ram_data.*)
    }} > RAM

    .dtcm (NOLOAD) :
    {{
        *(.dtcm.results)        /* the testbench reads this block at the DTCM base */
        *(.dtcm .dtcm.*)
    }} > DTCM
"""
        + _data_and_bss("DTCM", "load", ".itcm")
        + _stack("DTCM", layout)
    )


CRT0 = """\
/* Generated by tools/swgen/gen_linker.py. Do not edit; rerun it.
 * Start-up for ram.ld and tcm.ld: stack, .data, ITCM code, .bss, then main().
 * Only registers that RV32E has are used.
 */
    .section .text.startup, "ax", @progbits
    .globl _start
    .type _start, @function
_start:
    la   sp, _stack_top

    la   a0, _data_lma
    la   a1, _sdata
    la   a2, _edata
    beq  a0, a1, 2f             /* already in place */
1:
    bgeu a1, a2, 2f
    lw   a3, 0(a0)
    sw   a3, 0(a1)
    addi a0, a0, 4
    addi a1, a1, 4
    j    1b
2:
    la   a0, _itcm_load
    la   a1, _itcm_start
    la   a2, _itcm_end
3:
    bgeu a1, a2, 4f
    lw   a3, 0(a0)
    sw   a3, 0(a1)
    addi a0, a0, 4
    addi a1, a1, 4
    j    3b
4:
    la   a1, _sbss
    la   a2, _ebss
5:
    bgeu a1, a2, 6f
    sw   zero, 0(a1)
    addi a1, a1, 4
    j    5b
6:
    call main
7:
    j    7b
    .size _start, .-_start
"""


def render(layout: Layout) -> dict[str, str]:
    return {"ram.ld": render_ram_ld(layout), "tcm.ld": render_tcm_ld(layout), "crt0.S": CRT0}


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--out-dir", type=Path, required=True)
    parser.add_argument("--profile", choices=sorted(PROFILES), default="sim")
    parser.add_argument("--soc", type=Path, default=SOC_JSON)
    parser.add_argument("--options", type=Path, help="auriga_options.txt of an FPGA project")
    for setting, (variable, flag) in SETTINGS.items():
        parser.add_argument(flag, dest=setting, metavar="N", help=f"overrides {variable}")
    parser.add_argument("--stack-min", type=int, default=512, help="bytes the stack needs (default 512)")
    parser.add_argument("--heap", type=int, default=256, help="heap bytes (default 256)")
    args = parser.parse_args(argv)
    try:
        config = socgen.load_configuration(args.soc)
        options = read_options(args.options) if args.options else {}
        settings = resolve(args.profile, vars(args), options, dict(os.environ))
        layout = build_layout(config, settings, args.profile, args.stack_min, args.heap)
    except (LayoutError, socgen.ConfigurationError, OSError) as error:
        print(f"error: {error}", file=sys.stderr)
        return 1
    args.out_dir.mkdir(parents=True, exist_ok=True)
    changed = False
    for name, text in render(layout).items():
        path = args.out_dir / name
        # Unchanged files keep their time stamp, so make does not relink for nothing.
        if not path.is_file() or path.read_text(encoding="utf-8") != text:
            path.write_text(text, encoding="utf-8", newline="\n")
            changed = True
    if changed:
        print(f"linker files in {args.out_dir}: {layout.summary}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
