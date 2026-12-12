# Auriga core integration guide

This README is the practical guide for integrating the `core` RTL. The
authoritative design specification is [`doc/riscv_spec.md`](doc/riscv_spec.md);
instruction encodings and latencies are in [`doc/isa_reference.md`](doc/isa_reference.md),
CSRs and performance monitors in [`doc/csr_reference.md`](doc/csr_reference.md), and
verification in [`doc/verify_spec.md`](doc/verify_spec.md).

## Integration summary

`rtl/core.sv` is a five-stage, single-hart RV32IM processor with machine-mode traps
and interrupts, separate instruction and data request/grant ports, hardware
performance monitors, an optional retirement trace and the Xauriga custom
instructions. It expects one rising-edge clock and an active-low asynchronous
reset. Reset deassertion should be synchronized to the core clock by the system
reset controller. The core does not instantiate memories, a bus fabric, clock
generation, or reset synchronization.

The instruction path is 32-bit only and increments the fetch PC by four; there
is no compressed-instruction support, and compressed encodings trap as illegal
instructions. Build firmware with `-march=rv32im_zicsr -mabi=ilp32`.
`misa` reads `0x40801100` (RV32 I, M and the non-standard X bit).

## Tuning options

| Parameter | Default | Effect |
|---|---|---|
| `BOOT_ADDR` | `32'h0` | Reset PC |
| `HART_ID` | `32'h0` | `mhartid` |
| `HPM_COUNTERS` | `4` | Programmable counters `mhpmcounter3`.. (0 to 29) |
| `TRACE_EN` | `0` | Retirement trace port `trace_o` |
| `M_EXT_EN` | `1` | Multiply/divide |
| `XAURIGA_EN` | `1` | Custom-0 instructions |

## Status

The core passes the pinned riscv-tests `rv32ui` and `rv32um` suites and the Auriga
directed tests (183 runs: 61 tests over 3 wait-state profiles; 57 tests through the
TileLink bridge), covering ECALL/EBREAK/MRET, machine interrupts,
illegal-instruction exceptions, CSRs, performance counters, instruction timing and
the custom instructions, plus the UVM and debug regressions. It is not certified
fully RISC-V compliant: access faults, misaligned accesses and Zifencei are not
implemented. Details: [`doc/verify_spec.md`](doc/verify_spec.md).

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
   core stalls while a request is ungranted). Waveforms are in the specification,
   Section 4.
4. **Debug:** If debug is unused, tie halt, resume, GPR-write, and
   `debug_fetch_busy_i` inputs low and leave debug outputs unused. If debug is
   used, connect `debug_fetch_busy_i` to the instruction path's outstanding
   fetch indication; GPR writes are intended for a halted core.
5. **Interrupts:** `irq_external_i`, `irq_timer_i` and `irq_software_i` are level
   machine interrupt requests; tie them low if unused. The core takes an enabled
   one when `mstatus.MIE` is set, squashing the instruction in the decode register
   and saving its address in `mepc`. **Faults:** the interface has no
   memory-fault, protection or translation inputs, and a denied bus response is
   not turned into a trap (a denied instruction fetch returns the word 0, which
   traps as an illegal instruction).
6. **Trace (optional):** with `TRACE_EN = 1` connect `trace_o` to
   [`tb/core_tracer.sv`](tb/core_tracer.sv) in simulation; leave it unconnected
   otherwise.

The core produces byte-addressed load/store accesses. Memories must honor the
little-endian byte-lane strobes for SB, SH, and SW, and return the aligned word
containing a requested byte/halfword. Misalignment/access faults are not
reported by the core interface.

## Source and integration points

- Top-level: [`rtl/core.sv`](rtl/core.sv); filelist [`core.f`](core.f)
- Shared types/constants: [`rtl/core_pkg.sv`](rtl/core_pkg.sv)
- TileLink adapter used by the SoC: [`hw/interconnects/tilelink/rtl/tlul_core_bridge.sv`](../interconnects/tilelink/rtl/tlul_core_bridge.sv)
- SoC integration and address map: [`doc/TILELINK_SOC_GUIDE.md`](../../doc/TILELINK_SOC_GUIDE.md)
- Complete port semantics and current limitations: [`doc/riscv_spec.md`](doc/riscv_spec.md)
- Instruction set and latencies: [`doc/isa_reference.md`](doc/isa_reference.md)
- CSRs and performance monitors: [`doc/csr_reference.md`](doc/csr_reference.md)
- Verification requirements and regression status: [`doc/verify_spec.md`](doc/verify_spec.md)
- Waveform sources and renderer: [`doc/wavedrom/`](doc/wavedrom),
  [`tools/core_docs/render_waveforms.py`](../../tools/core_docs/render_waveforms.py)
- Instruction and CSR boxes are generated and checked against the assembler by
  [`tools/core_docs/gen_reference.py`](../../tools/core_docs/gen_reference.py)
