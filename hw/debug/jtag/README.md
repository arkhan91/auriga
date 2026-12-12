# Auriga RISC-V JTAG Debug

The JTAG debug block provides a single-hart external debug path for
`auriga_tlul_soc`:

- IEEE 1149.1 TAP state machine with IDCODE, DTMCS, DMI, and BYPASS registers.
- RISC-V Debug Transport Module DMI transactions, with a toggle-based
  clock-domain crossing between JTAG TCK and the SoC clock.
- Debug Module control/status registers for activation, halt, and resume.
- Abstract 32-bit access to `x0`-`x31`, `dpc`, and read-only `dcsr`.
- Pipeline drain before halt and pipeline hold while halted.

The DMI module implements the single-hart, register-access subset needed to
halt, inspect, modify, and resume the current Auriga core. It does not
implement program-buffer execution, abstract CSR access beyond `dcsr`/`dpc`,
system-bus access, stepping, triggers, authentication, hart reset controls, or
more than hart 0. Debug access is unauthenticated; the module reports
`authenticated=1`. Production systems must disable or physically protect the
JTAG interface. `dcsr` reports the implementation's debug version and halt
cause; ebreak-to-debug and single-step behavior are not implemented.

## SoC integration

The SoC exposes `jtag_tck_i`, `jtag_tms_i`, `jtag_tdi_i`,
`jtag_trst_ni`, `jtag_tdo_o`, and `jtag_tdo_oe_o` (the JTAG block sits in
`auriga_core_complex`, inside `auriga_tlul_soc`; in the chip these share GPIO pads
0 to 6, see [`hw/auriga/doc/README.md`](../../auriga/doc/README.md)). The TDO output-enable is
asserted while a TAP shift register is selected for shifting. Connect these
signals to the board's JTAG header and include the three RTL files listed in
[`jtag.f`](jtag.f):

- `riscv_debug_tap.sv`
- `riscv_debug_module.sv`
- `auriga_jtag_debug.sv`

Use an OpenOCD RISC-V target configuration compatible with a 32-bit,
single-hart DMI target. The DTM reports DMI address width 7, DTM version 1,
and an idle hint of 7 TCK cycles for the asynchronous DMI crossing.

Run the integrated TAP/DM/core test and SoC smoke test with:

```sh
make -C hw/system/verilator_tb test
```
