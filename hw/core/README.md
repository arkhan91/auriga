# Auriga core integration guide

This README is the practical guide for integrating the `core` RTL. The
authoritative behavioral/design specification, with pipeline, hazard, memory
handshake and debug figures, is [`doc/riscv_spec.md`](doc/riscv_spec.md).
Verification flow, results and the ISA compliance evidence are in
[`doc/verify_spec.md`](doc/verify_spec.md).

## Integration summary

`rtl/core.sv` is a fixed-width, five-stage, single-hart RV32IM processor with
separate instruction and data memory ports. It expects one rising-edge clock and
an active-low asynchronous reset. Reset deassertion should be synchronized to
the core clock by the system reset controller. The core does not instantiate
memories, a bus fabric, clock generation, or reset synchronization.

The instruction path is 32-bit only and increments the fetch PC by four; there
is no compressed-instruction support. `misa` reads `0x40001100` (RV32 I and M).

## Status

The core passes the pinned riscv-tests `rv32ui` and `rv32um` suites and the
Auriga directed tests (55 tests, 3 wait-state profiles, and 54 of them through the
TileLink bridge), including ECALL/EBREAK/MRET and machine interrupts, and the UVM
and debug regressions. It is not certified fully RISC-V compliant:
illegal-instruction exceptions, access faults, misaligned accesses and Zifencei
are not implemented or not covered. Details: [`doc/verify_spec.md`](doc/verify_spec.md).

```sh
make -C hw/core/verify regress UVM_HOME=/path/to/uvm
```

## Required connections

1. **Clock/reset:** Connect `clk_i` to the system clock. Drive `arst_ni` from
   the system's active-low reset with asynchronous assertion and synchronized
   release.
2. **Instruction port:** Provide a 32-bit instruction at `inst_addr_o` and
   assert `inst_grnt_i` when the request is accepted. Qualify returned
   `inst_data_i` with `inst_valid_i`. The core has no instruction error input.
3. **Data port:** Observe `data_mem_req_o`/`data_mem_valid_o`, operation
   qualifiers, address, write data, and byte strobes. `data_mem_grnt_i` accepts
   the request. **Return the aligned 32-bit read word in the same cycle as the
   grant**; this interface has no response-valid or fault input. A bridge to a
   variable-latency protocol must hold grant low until the data is ready (the
   core stalls while a request is ungranted).
4. **Debug:** If debug is unused, tie halt, resume, GPR-write, and
   `debug_fetch_busy_i` inputs low and leave debug outputs unused. If debug is
   used, connect `debug_fetch_busy_i` to the instruction path's outstanding
   fetch indication; GPR writes are intended for a halted core.
5. **Interrupts:** `irq_external_i`, `irq_timer_i` and `irq_software_i` are level
   machine interrupt requests; tie them low if unused. The core takes an enabled
   one when `mstatus.MIE` is set, squashing the instruction in the decode register
   and saving its address in `mepc`. **Faults:** the interface has no
   memory-fault, protection or translation inputs, and a denied bus response is
   not turned into a trap.

The core produces byte-addressed load/store accesses. Memories must honor the
little-endian byte-lane strobes for SB, SH, and SW, and return the aligned word
containing a requested byte/halfword. Misalignment/access faults are not
reported by the core interface.

## Source and integration points

- Top-level: [`rtl/core.sv`](rtl/core.sv)
- Shared types/constants: [`rtl/core_pkg.sv`](rtl/core_pkg.sv)
- TileLink adapter used by the SoC: [`hw/interconnects/tilelink/rtl/tlul_core_bridge.sv`](../interconnects/tilelink/rtl/tlul_core_bridge.sv)
- SoC integration and address map: [`doc/TILELINK_SOC_GUIDE.md`](../../doc/TILELINK_SOC_GUIDE.md)
- Complete port semantics and current limitations: [`doc/riscv_spec.md`](doc/riscv_spec.md)
- Verification requirements and regression status: [`doc/verify_spec.md`](doc/verify_spec.md)

When changing ports or timing behavior, update the design specification and
the verification specification together. Do not use module count, decoder
contents, estimated area/frequency, or a passing focused test as evidence of
full ISA compliance or silicon performance.
