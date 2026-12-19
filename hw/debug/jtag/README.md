# Auriga RISC-V JTAG Debug

The JTAG debug block gives a single-hart external debug path to `auriga_tlul_soc`. The
complete debugging story (what can be debugged in each block, recipes, the debug monitor,
limits) is in [`../doc/debug_guide.md`](../doc/debug_guide.md); this page describes the
block itself.

- IEEE 1149.1 TAP state machine with IDCODE, DTMCS, DMI, and BYPASS registers.
- RISC-V Debug Transport Module DMI transactions, with a toggle-based
  clock-domain crossing between JTAG TCK and the SoC clock.
- Debug Module (Debug Specification 0.13, standard DMI addresses) with control/status
  registers for activation, halt, resume and single-step.
- Abstract 32-bit access to `x0`-`x31`, every CSR the core implements, `dpc` and `dcsr`
  (`step`, `ebreakm`, `cause`).
- System bus access (SBA): 8/16/32-bit reads and writes of the whole address map through a
  TileLink host, with auto-increment, read-on-address and read-on-data. Works while the core
  runs. `ENABLE_SBA` = 0 removes it.
- Pipeline drain before halt and pipeline hold while halted; EBREAK-to-debug.

| File | Module | Role |
| --- | --- | --- |
| [`rtl/riscv_debug_tap.sv`](rtl/riscv_debug_tap.sv) | `riscv_debug_tap` | TAP and DTM, crosses TCK to `clk_i` |
| [`rtl/riscv_debug_module.sv`](rtl/riscv_debug_module.sv) | `riscv_debug_module` | DMI registers, abstract commands, SBA host |
| [`rtl/auriga_jtag_debug.sv`](rtl/auriga_jtag_debug.sv) | `auriga_jtag_debug` | Wrapper used by `auriga_core_complex` |
| [`openocd/auriga.cfg`](openocd/auriga.cfg) | | OpenOCD target description (not run against OpenOCD here) |
| [`tb/jtag_dmi_driver.svh`](tb/jtag_dmi_driver.svh) | | JTAG/DMI driver tasks shared by the test benches |

The module implements the single-hart register-access subset: no program buffer, triggers,
`abstractauto`, hart reset (`ndmreset`), authentication, or more than hart 0. Debug access is
unauthenticated; the module reports `authenticated=1`. Production systems must disable or
physically protect the JTAG interface.

## DMI register map

| Address | Register |
| ---: | --- |
| `0x04` | `data0` |
| `0x10` | `dmcontrol` (`haltreq`, `resumereq`, `dmactive`) |
| `0x11` | `dmstatus` |
| `0x12` | `hartinfo` (0) |
| `0x16` | `abstractcs` (`cmderr` write-1-to-clear) |
| `0x17` | `command` (Access Register) |
| `0x38` | `sbcs` |
| `0x39` | `sbaddress0` |
| `0x3C` | `sbdata0` |
| `0x40` | `haltsum0` |

Other addresses read zero and ignore writes. Field details and the error codes are in the
[debug guide](../doc/debug_guide.md#debug-module-registers). This layout replaces an earlier
non-standard one (`data0` at `0x10`, `dmcontrol` at `0x20`).

## Ports of `auriga_jtag_debug`

| Group | Ports |
| --- | --- |
| JTAG | `jtag_tck_i`, `jtag_tms_i`, `jtag_tdi_i`, `jtag_trst_ni`, `jtag_tdo_o`, `jtag_tdo_oe_o` |
| Hart control | `hart_halted_i`, `hart_pc_i`, `hart_halt_req_o`, `hart_resume_o`, `hart_resume_pc_o`, `hart_step_o`, `hart_ebreakm_o` |
| Registers | `hart_gpr_*` (read combinational, write one cycle later), `hart_csr_req_o/we_o/addr_o/wdata_o`, `hart_csr_rdata_i`, `hart_csr_exists_i` |
| System bus | `sba_tl_o`, `sba_tl_i` (TileLink-UL host, source `SBA_SOURCE_ID`) |

The TDO output-enable is asserted while a TAP shift register is selected for shifting.

## SoC integration

The JTAG block sits in `auriga_core_complex`, inside `auriga_tlul_soc`; the SBA host is the last
host of the fabric. In the chip the JTAG pins share GPIO pads 0 to 6, see
[`hw/auriga/doc/README.md`](../../auriga/doc/README.md). Connect them to the board's JTAG header
and include the files listed in [`jtag.f`](jtag.f) after
`hw/interconnects/tilelink/tilelink.f` (the debug module uses `tlul_pkg`) and
`hw/core/core.f`. The DTM reports DMI address width 7, DTM version 1 and an idle hint of 7 TCK
cycles for the asynchronous DMI crossing.

## Verification

```sh
make -C hw/system/verilator_tb jtag-debug-test soc-debug-test
make -C hw/core/verify unit
```

`jtag-debug-test` drives the TAP pins with a core and a TileLink memory behind the debug
module; `soc-debug-test` debugs the complete SoC. See the
[verification table](../doc/debug_guide.md#verification).
