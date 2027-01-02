#!/usr/bin/env python3
"""Check the SoC address map against itself, the register specs and the RTL.

Static checks (always):
  * windows are power-of-two sized, aligned, non-overlapping, and no core-local
    memory overlaps a fabric window; every register fits inside its window and
    every register spec validates;
  * the fabric has at most 16 hosts and 16 devices, internal devices come first;
  * for the repository SoC: the generated package, C header and address map are
    current, the host order and internal slots match auriga_tlul_soc, its default
    windows match the JSON, and auriga_soc wires every external device.

--sim builds tlul_interconnect with Verilator, then reads the first and last word
of every window (and the words just outside) from every host, and lets all hosts
hit each device at once. Exit status is non-zero if anything fails.
"""

from __future__ import annotations

import argparse
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO / "tools/reggen"))
sys.path.insert(0, str(REPO / "tools/tilelink_soc_generator"))

import generate_tilelink_soc as socgen  # noqa: E402
from merge_soc_map import DEFAULT_SOC, Region, load_map  # noqa: E402
from regspec import RegSpecError  # noqa: E402

TLUL = REPO / "hw/interconnects/tilelink/rtl"
PACKAGE = REPO / "hw/auriga/rtl/auriga_soc_map_pkg.sv"
HEADER = REPO / "sw/include/auriga_soc_regs.h"
DOC = REPO / "hw/auriga/doc/address_map.md"
SOC_TOP = REPO / "hw/auriga/rtl/auriga_soc.sv"
TLUL_SOC = REPO / "hw/system/rtl/auriga_tlul_soc.sv"
MAX_PORTS = 16


def fabric_devices(config: dict) -> list[dict]:
    """Devices in fabric slot order (internal devices first)."""
    return socgen.internal_slaves(config) + socgen.external_slaves(config)


def check_fabric(config: dict) -> list[str]:
    errors = []
    slaves = config["slaves"]
    internal = len(socgen.internal_slaves(config))
    if any(not slave.get("internal") for slave in slaves[:internal]):
        errors.append("internal devices must be listed first: their position is their fabric slot")
    for kind, ports in (("hosts", config["masters"]), ("devices", slaves)):
        if len(ports) > MAX_PORTS:
            errors.append(f"{len(ports)} {kind}; tlul_interconnect supports {MAX_PORTS}")
    return errors


def _parameter(text: str, name: str) -> int | None:
    match = re.search(rf"\b{name}\s*=\s*(?:32'h([0-9A-Fa-f_]+)|(\d+))", text)
    if not match:
        return None
    return int(match[1].replace("_", ""), 16) if match[1] else int(match[2])


def check_rtl(config: dict, soc_top: str, tlul_soc: str) -> list[str]:
    errors = []
    masters = [master["name"] for master in config["masters"]]
    # auriga_tlul_soc: instruction and data first, then DMA, the debug host last.
    expected = {0: "cpu_instruction", 1: "cpu_data", 2: "dma", len(masters) - 1: "debug_sba"}
    for index, name in expected.items():
        if index >= len(masters) or masters[index] != name:
            errors.append(f"host {index} must be {name!r} (auriga_tlul_soc host order), found {masters}")
            break

    for slot, slave in enumerate(socgen.internal_slaves(config)):
        name = slave["name"].upper()
        rtl_slot = _parameter(tlul_soc, f"FABRIC_{name}")
        if rtl_slot != slot:
            errors.append(f"internal device {slave['name']}: JSON slot {slot}, auriga_tlul_soc slot {rtl_slot}")
        for parameter, value in (
            (f"{name}_BASE_ADDR", socgen._address(slave["base"], "base")),
            (f"{name}_ADDR_MASK", (1 << 32) - socgen._address(slave["size"], "size")),
        ):
            if _parameter(tlul_soc, parameter) != value:
                errors.append(f"auriga_tlul_soc default {parameter} does not match the JSON (0x{value:08X})")
    for memory in socgen.core_local_memories(config):
        parameter = f"CORE_{memory['name'].upper()}_BASE"
        if _parameter(tlul_soc, parameter) != socgen._address(memory["base"], "base"):
            errors.append(f"auriga_tlul_soc default {parameter} does not match the JSON")

    for slave in socgen.external_slaves(config):
        index = f"{socgen._c_identifier(slave['name'])}_INDEX"
        if not re.search(rf"\[{index}\]", soc_top):
            errors.append(f"auriga_soc does not wire device {slave['name']} (no use of [{index}])")
    return errors


def check_generated(config: dict) -> list[str]:
    outputs = (
        (PACKAGE, socgen.render_package(config)),
        (HEADER, socgen.render_driver_header(config)),
        (DOC, socgen.render_markdown(config)),
    )
    return [
        f"{path.relative_to(REPO).as_posix()} is stale; run make -C hw/system/verilator_tb generate"
        for path, text in outputs
        if not path.is_file() or path.read_text(encoding="utf-8") != text
    ]


def static_checks(soc_json: Path) -> tuple[dict, list[Region], list[tuple[str, list[str]]]]:
    config, regions = load_map(soc_json)
    results = [
        ("address windows and register specs", []),
        ("fabric limits and device order", check_fabric(config)),
    ]
    if soc_json.resolve() == DEFAULT_SOC.resolve():
        results.append(
            ("RTL host order, internal slots and wiring",
             check_rtl(config, SOC_TOP.read_text(encoding="utf-8"), TLUL_SOC.read_text(encoding="utf-8")))
        )
        results.append(("generated package, header and document", check_generated(config)))
    return config, regions, results


def probe_addresses(regions: list[Region], devices: list[dict]) -> list[tuple[int, int]]:
    """(address, expected device slot or -1 for a denied response)."""
    windows = [
        (socgen._address(d["base"], "base"), socgen._address(d["size"], "size")) for d in devices
    ]
    addresses = {0xFFFF_FFFC}
    for base, size in [(r.base, r.size) for r in regions]:
        for address in (base, base + size - 4, base - 4, base + size):
            if 0 <= address <= 0xFFFF_FFFF:
                addresses.add(address)
    probes = []
    for address in sorted(addresses):
        slot = next((i for i, (base, size) in enumerate(windows) if base <= address < base + size), -1)
        probes.append((address, slot))
    return probes


def render_testbench(config: dict, regions: list[Region]) -> str:
    devices = fabric_devices(config)
    probes = probe_addresses(regions, devices)
    bases = ", ".join(f"32'h{socgen._address(d['base'], 'base'):08X}" for d in devices)
    masks = ", ".join(f"32'h{(1 << 32) - socgen._address(d['size'], 'size'):08X}" for d in devices)
    addresses = ", ".join(f"32'h{address:08X}" for address, _ in probes)
    slots = ", ".join(str(slot) for _, slot in probes)
    return f"""module tb_bus_matrix;
    import tlul_pkg::*;

    localparam int NM = {len(config['masters'])};
    localparam int NS = {len(devices)};
    localparam int NP = {len(probes)};

    const logic [31:0] BASE [NS] = '{{{bases}}};
    const logic [31:0] MASK [NS] = '{{{masks}}};
    const logic [31:0] PROBE [NP] = '{{{addresses}}};
    const int          SLOT [NP] = '{{{slots}}};

    logic        clk = 1'b0;
    logic        rst_n = 1'b0;
    logic [31:0] base [NS];
    logic [31:0] mask [NS];
    tl_h2d_t     host_i [NM];
    tl_d2h_t     host_o [NM];
    tl_h2d_t     device_o [NS];
    tl_d2h_t     device_i [NS];
    int          errors = 0;

    always #5 clk = ~clk;

    tlul_interconnect #(.NUM_MASTERS(NM), .NUM_SLAVES(NS)) dut (
        .clk_i(clk), .arst_ni(rst_n), .slave_base_i(base), .slave_mask_i(mask),
        .host_i, .host_o, .device_o, .device_i
    );

    for (genvar s = 0; s < NS; s++) begin : gen_device
        logic       busy = 1'b0;
        logic [3:0] source = '0;
        assign base[s] = BASE[s];
        assign mask[s] = MASK[s];
        always_comb begin
            device_i[s] = '0;
            device_i[s].a_ready = !busy;
            device_i[s].d_valid = busy;
            device_i[s].d.opcode = TL_D_ACCESS_ACK_DATA;
            device_i[s].d.size = 2'd2;
            device_i[s].d.source = source;
            device_i[s].d.data = s;
        end
        always @(posedge clk) begin
            if (device_o[s].a_valid && !busy) begin
                busy <= 1'b1;
                source <= device_o[s].a.source;
            end else if (busy && device_o[s].d_ready) begin
                busy <= 1'b0;
            end
        end
    end

    // The hosts in `hosts` read `addr` at the same time.
    task automatic read(input logic [NM-1:0] hosts, input logic [31:0] addr, input int slot);
        logic [NM-1:0] pending = hosts;
        logic [NM-1:0] answered = '0;
        @(negedge clk);
        for (int m = 0; m < NM; m++) begin
            if (!hosts[m])
                continue;
            host_i[m].a_valid = 1'b1;
            host_i[m].a.opcode = TL_A_GET;
            host_i[m].a.size = 2'd2;
            host_i[m].a.address = addr;
            host_i[m].a.mask = 4'hF;
            host_i[m].a.source = 4'(m);
            host_i[m].d_ready = 1'b1;
        end
        for (int cycle = 0; cycle < 8 * NM && answered != hosts; cycle++) begin
            logic [NM-1:0] accepted;
            @(posedge clk);
            accepted = '0;
            for (int m = 0; m < NM; m++) begin
                accepted[m] = pending[m] && host_o[m].a_ready;
                if (hosts[m] && !answered[m] && host_o[m].d_valid) begin
                    answered[m] = 1'b1;
                    if (host_o[m].d.source !== 4'(m) || host_o[m].d.denied !== (slot < 0) ||
                        (slot >= 0 && host_o[m].d.data !== 32'(slot))) begin
                        $display("FAIL host %0d addr %08h: denied=%b device=%0d, expected %0d",
                                 m, addr, host_o[m].d.denied, host_o[m].d.data, slot);
                        errors++;
                    end
                end
            end
            @(negedge clk);
            for (int m = 0; m < NM; m++) begin
                if (accepted[m]) begin
                    pending[m] = 1'b0;
                    host_i[m].a_valid = 1'b0;
                end
            end
        end
        if (answered !== hosts) begin
            $display("FAIL addr %08h: no response for hosts %b", addr, hosts & ~answered);
            errors++;
        end
        @(negedge clk);
    endtask

    initial begin
        for (int m = 0; m < NM; m++)
            host_i[m] = '0;
        repeat (3) @(negedge clk);
        rst_n = 1'b1;
        for (int p = 0; p < NP; p++)
            for (int m = 0; m < NM; m++)
                read(NM'(1) << m, PROBE[p], SLOT[p]);
        for (int s = 0; s < NS; s++)
            read({{NM{{1'b1}}}}, BASE[s], s);
        if (errors != 0)
            $fatal(1, "BUS_MATRIX_FAILED: %0d errors", errors);
        $display("BUS_MATRIX_PASSED: %0d probes x %0d hosts, %0d devices", NP, NM, NS);
        $finish;
    end
endmodule
"""


def simulate(config: dict, regions: list[Region], verilator: str = "verilator") -> tuple[bool, str]:
    if not shutil.which(verilator):
        return False, f"{verilator} not found"
    with tempfile.TemporaryDirectory() as directory:
        testbench = Path(directory) / "tb_bus_matrix.sv"
        testbench.write_text(render_testbench(config, regions))
        build = subprocess.run(
            [verilator, "--binary", "--timing", "-Wno-fatal", "--Mdir", "obj", "--top-module", "tb_bus_matrix",
             str(TLUL / "tlul_pkg.sv"), str(TLUL / "tlul_interconnect.sv"), str(testbench)],
            cwd=directory, capture_output=True, text=True,
        )
        if build.returncode:
            return False, build.stdout + build.stderr
        run = subprocess.run([str(Path(directory) / "obj/Vtb_bus_matrix")], capture_output=True, text=True)
        lines = [line for line in run.stdout.splitlines() if "BUS_MATRIX" in line or line.startswith("FAIL")]
        return run.returncode == 0 and "BUS_MATRIX_PASSED" in run.stdout, "\n".join(lines)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("soc_json", type=Path, nargs="?", default=DEFAULT_SOC)
    parser.add_argument("--sim", action="store_true", help="also simulate tlul_interconnect with Verilator")
    args = parser.parse_args(argv)
    try:
        config, regions, results = static_checks(args.soc_json)
    except (RegSpecError, socgen.ConfigurationError) as error:
        print(f"FAIL  address windows and register specs\n      {error}")
        return 1

    failed = False
    if args.soc_json.resolve() != DEFAULT_SOC.resolve():
        print("SKIP  RTL and generated-file checks (not the repository SoC)")
    for name, errors in results:
        print(f"{'FAIL' if errors else 'PASS'}  {name}")
        for error in errors:
            print(f"      {error}")
        failed |= bool(errors)
    if args.sim:
        passed, output = simulate(config, regions)
        print(f"{'PASS' if passed else 'FAIL'}  tlul_interconnect decode simulation")
        for line in output.splitlines():
            print(f"      {line}")
        failed |= not passed
    return int(failed)


if __name__ == "__main__":
    raise SystemExit(main())
