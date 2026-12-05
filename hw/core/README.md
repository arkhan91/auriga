# Auriga core integration guide

This README is the practical guide for integrating the `core` RTL. The
authoritative behavioral/design specification is
[`doc/RV32IMCSR_SPEC.md`](doc/RV32IMCSR_SPEC.md). Verification scope, test
commands, and evidence status are in the shared
[`doc/CORE_VERIFICATION_SPEC.md`](../../doc/CORE_VERIFICATION_SPEC.md).

## Integration summary

`rtl/core.sv` is a fixed-width, five-stage, single-hart processor with separate
instruction and data memory ports. It expects one rising-edge clock and an
active-low asynchronous reset. Reset deassertion should be synchronized to the
core clock by the system reset controller. The core does not instantiate
memories, a bus fabric, clock generation, or reset synchronization.

The current integrated instruction path is 32-bit only and increments the
fetch PC by four. `rvc_decoder.sv` exists as a standalone module but is not
connected to the `core` top level. Do not configure firmware or memory as if
compressed instructions were supported by this integration.

## Required connections

1. **Clock/reset:** Connect `clk_i` to the system clock. Drive `arst_ni` from
   the system's active-low reset with asynchronous assertion and synchronized
   release.
2. **Instruction port:** Provide a 32-bit instruction at `inst_addr_o` and
   assert `inst_grnt_i` when the request is accepted. Qualify returned
   `inst_data_i` with `inst_valid_i`. The core has no instruction error input.
3. **Data port:** Observe `data_mem_req_o`/`data_mem_valid_o`, operation
   qualifiers, address, write data, and byte strobes. `data_mem_grnt_i` accepts
   the request. Supply an aligned 32-bit read word in time for the core's
   memory-stage capture; this interface has no response-valid or fault input.
   A bridge to a variable-latency protocol must adapt to this contract and
   hold the core stalled until grant.
4. **Debug:** If debug is unused, tie halt, resume, GPR-write, and
   `debug_fetch_busy_i` inputs low and leave debug outputs unused. If debug is
   used, connect `debug_fetch_busy_i` to the instruction path's outstanding
   fetch indication; GPR writes are intended for a halted core.
5. **Interrupts/faults:** The current public core interface has no interrupt,
   memory-fault, protection, or translation inputs. The CSR block's interrupt
   inputs are tied low internally; external logic cannot deliver interrupts
   through this core top today.

The core produces byte-addressed load/store accesses. Memories must honor the
little-endian byte-lane strobes for SB, SH, and SW, and return the aligned word
containing a requested byte/halfword. Misalignment/access faults are not
reported by the core interface.

## Source and integration points

- Top-level: [`rtl/core.sv`](rtl/core.sv)
- Shared types/constants: [`rtl/core_pkg.sv`](rtl/core_pkg.sv)
- TileLink adapter used by the SoC: [`hw/interconnects/tilelink/rtl/tlul_core_bridge.sv`](../interconnects/tilelink/rtl/tlul_core_bridge.sv)
- SoC integration and address map: [`doc/TILELINK_SOC_GUIDE.md`](../../doc/TILELINK_SOC_GUIDE.md)
- Complete port semantics and current limitations: [`doc/RV32IMCSR_SPEC.md`](doc/RV32IMCSR_SPEC.md)
- Verification requirements and regression status: [`doc/CORE_VERIFICATION_SPEC.md`](../../doc/CORE_VERIFICATION_SPEC.md)

When changing ports or timing behavior, update the design specification and
the verification specification together. Do not use module count, decoder
contents, estimated area/frequency, or a passing focused test as evidence of
full ISA compliance or silicon performance.
