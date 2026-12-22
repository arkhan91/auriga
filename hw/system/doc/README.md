# Auriga system blocks

The blocks under `hw/system/`: the platform top, the core complex, the system
controller with its reset controller, and the interrupt controller. How they fit
the rest of the SoC is in [`doc/SOC_ARCHITECTURE.md`](../../../doc/SOC_ARCHITECTURE.md).
Status of everything here is simulation only.

| Module | File | Role |
| --- | --- | --- |
| `auriga_tlul_soc` | [`rtl/auriga_tlul_soc.sv`](../rtl/auriga_tlul_soc.sv) | Platform: hosts, internal devices, crossbar; external device windows are inputs |
| `auriga_core_complex` | [`rtl/auriga_core_complex.sv`](../rtl/auriga_core_complex.sv) | Core, TileLink bridge, optional core-local ITCM/DTCM and data cache, JTAG debug (halt, step, registers, CSRs, system bus access host) |
| `auriga_syscon` | [`rtl/auriga_syscon.sv`](../rtl/auriga_syscon.sv) | TileLink registers: reset, clock enable, cause, ID, scratch, software interrupt; forwards the debug monitor window |
| `auriga_reset_ctrl` | [`rtl/auriga_reset_ctrl.sv`](../rtl/auriga_reset_ctrl.sv) | Reset synchronizer and software reset domains |
| `auriga_irq_ctrl` | [`rtl/auriga_irq_ctrl.sv`](../rtl/auriga_irq_ctrl.sv) | PLIC-style interrupt controller |
| `auriga_debug_monitor` | [`rtl/auriga_debug_monitor.sv`](../rtl/auriga_debug_monitor.sv) | Passive monitors on every fabric host and device, sticky error flags, retirement history; register decode |
| `auriga_link_monitor` | [`rtl/auriga_link_monitor.sv`](../rtl/auriga_link_monitor.sv) | One TileLink link: last/first-denied request, counters, outstanding-request age, latency |
| `auriga_trace_buffer` | [`rtl/auriga_trace_buffer.sv`](../rtl/auriga_trace_buffer.sv) | Ring buffer of the last retired instructions |

## Debug

Each block can be inspected through JTAG without stopping the core (system bus access) and
the core can be halted, stepped and inspected; how, per block, is in the
[debug guide](../../debug/doc/debug_guide.md). `auriga_tlul_soc` adds the system bus access
host as the **last** fabric host (`ENABLE_DEBUG_SBA`, default 1), `ENABLE_DEBUG_MONITOR` (default 1)
can leave the monitor out, and `TRACE_DEPTH` (default 0)
sizes the retirement history. `SOC_CONFIG.HOSTS` counts the debug host.

## Core-local memories

The memories that belong to the core are configured in `auriga_core_complex`, not in the
memory subsystem: an instruction TCM (`ITCM_WORDS`, `ITCM_BASE`, `ITCM_INIT_FILE`), a data TCM
(`DTCM_*`) and the data cache (`ENABLE_DCACHE`). Each port is routed by address: a TCM hit is
answered inside the core complex (`auriga_core_tcm`) and never reaches the bridge or the
crossbar; every other access takes the bridge, or the data cache on the data side. The
platform and the SoC pass the sizes through as `CORE_ITCM_WORDS`, `CORE_DTCM_WORDS` (0 = not
fitted, the default) and the init files; the windows come from the `core_local_memories`
section of `auriga_soc.json`. The TCMs are not on the fabric: DMA cannot reach them, the
JTAG system bus access can (through a debug port on each TCM), and the debug monitor does not see
their accesses. Behaviour, timing, limits and tests are in [`hw/memory/doc/README.md`](../../memory/doc/README.md).

## Core configuration

`auriga_tlul_soc` and `auriga_core_complex` pass the core configuration through the
`CORE_PROFILE` parameter (0 smallest, 1 small, 2 medium, 3 performance, 4 full; the
default is `performance`, which matches the previous SoC configuration except for eight
instead of four event counters) and the `CORE_*` knobs that override it
(`CORE_RV32E_EN`, `CORE_ZICSR_EN`, `CORE_M_LEVEL`, `CORE_TRAP_ADDR` and others; `-1`
keeps the profile value). All profiles have the same bus ports and address map. Software
must be built for the profile (`python3 scripts/core_profiles.py <profile> [--rv32e]
--march`); the smallest profile has no CSRs, so it cannot run the interrupt firmware, and
an exception stops the core until the JTAG debug module resumes it. The profiles, knobs
and their verification are specified in
[`hw/core/doc/configuration.md`](../../core/doc/configuration.md).

Register offsets are defined in RTL (`OFF_*`) and in
[`data/syscon_regs.json`](../data/syscon_regs.json) and
[`data/irq_ctrl_regs.json`](../data/irq_ctrl_regs.json); a unit test keeps the two
equal. Addresses of the instances are in the generated
[address map](../../auriga/doc/address_map.md).

## Clock and reset

Auriga uses an externally supplied system clock `clk_i` and an active-low
asynchronous reset `arst_ni`. The clock tree is the physical flow's job; no RTL
creates, divides or gates a clock. `jtag_tck_i` is a separate external clock
domain handled inside the JTAG debug block. The ASIC SDC uses a 25 ns period as a
bring-up constraint only; it is not a characterized frequency. The clock must be
running and stable before reset is released.

`auriga_reset_ctrl` generates three resets. All of them come straight from flip-flops, so no
glitching logic drives an asynchronous reset pin:

| Reset | Released | Asserted by |
| --- | --- | --- |
| system (`system_reset_ni_o`) | two `clk_i` edges after `arst_ni` is released | `arst_ni` only |
| core (`core_reset_ni_o`) | with system | system reset, or a software reset of `SOFT_RESET_CYCLES` (2) cycles |
| peripheral (`peripheral_reset_ni_o`) | with system | system reset, or `RESET_CTRL.PERIPHERAL_RESET_HOLD` (one cycle after the write) |

The system reset covers the interconnect, memories, DMA, the interrupt controller
and the JTAG debug logic; the core reset covers the core, the core-local TCM control state (their contents are kept) and the data cache; the
peripheral reset covers GPIO, timer, UART and SPI. The core's TileLink bridge follows the
system reset and is only *flushed* by the core reset: a request already in the fabric is
completed and its response is taken and dropped, because the interconnect and devices keep
running and would otherwise wait forever for a response nobody accepts (a software core reset
while the core was fetching used to hang the fabric this way). The optional data cache is
reset by the core reset and has no such protection, so do not soft-reset the core with
`ENABLE_DCACHE` while it is accessing memory. The system controller itself
and its reset-cause and scratch registers use the external reset directly, so
they stay readable across a core or peripheral reset. Assertion is asynchronous
from `arst_ni`; a software reset is synchronous and needs a running clock. The
external source must meet its electrical requirements; the synchronizer reduces
reset-removal risk but is not a substitute for board-level power-on reset design
or CDC analysis.

## System controller registers

Window `0xF000_0000` (4 KiB), 32-bit aligned full-word or byte-enabled accesses.
Writes to read-only registers and unmapped offsets are denied; a denied access
changes nothing.

| Offset | Register | Access | Reset | Fields |
| ---: | --- | --- | --- | --- |
| `0x00` | `STATUS` | RO | `0x9` | 0 system reset released, 1 core soft reset active or pending, 2 peripheral reset active, 3 peripheral clock enable, 4 core halted by debug, 5 software interrupt |
| `0x04` | `RESET_CTRL` | RW | 0 | 0 write 1: soft-reset the core (reads 0); 1 hold peripherals in reset |
| `0x08` | `CLOCK_CTRL` | RW | 1 | 0 peripheral clock enable (output only) |
| `0x0C` | `RESET_CAUSE` | W1C | 1 | 0 external reset since last cleared, 1 software core reset since last cleared |
| `0x10` | `SOC_ID` | RO | `0x41555247` | "AURG" |
| `0x14` | `SOC_VERSION` | RO | param | `{8'd0, major, minor, patch}` from `soc.version` |
| `0x18` | `SOC_CONFIG` | RO | param | 7:0 interrupt sources, 11:8 hosts, 15:12 device slots, 19:16 DMA hosts |
| `0x1C` | `SW_IRQ` | RW | 0 | 0 drives the core's machine software interrupt |
| `0x20` | `SCRATCH0` | RW | 0 | survives a core soft reset |
| `0x24` | `SCRATCH1` | RW | 0 | survives a core soft reset |
| `0x28` | `DEBUG_STATUS` | W1C | 0 | sticky: 15:0 host h received a denied response, 31:16 device d answered with one |
| `0x2C` | `DEBUG_CORE` | W1C | 0 | sticky: 0 instruction access error, 1 data access error |
| `0x30` | `DEBUG_CTRL` | WO | 0 | 0 write 1: clear every monitor counter and capture |
| `0x100 + 0x20*h` | host `h` monitor | RO | 0 | `LAST_ADDR`, `LAST_INFO`, `ACCESSES`, `ERRORS`, `ERROR_ADDR`, `ERROR_INFO`, `PENDING_AGE`, `MAX_LATENCY` |
| `0x300 + 0x20*d` | device `d` monitor | RO | 0 | same layout, `d` = fabric slot |
| `0x500` | `TRACE_CTRL` | RW | 1 | 0 record, 1 write 1 to empty the history |
| `0x504` | `TRACE_STATUS` | RO | | 6:0 valid entries, 14:8 depth, 16 implemented |
| `0x508` | `TRACE_TOTAL` | RO | 0 | instructions recorded since the last clear |
| `0x510 + 0x10*i` | trace entry `i` | RO | 0 | newest first: `PC`, `INSN`, `INFO`, `DATA` |

Offsets `0x028`-`0x030` and `0x100` upward belong to `auriga_debug_monitor`, which the
system controller forwards them to; the field layouts are in the
[debug guide](../../debug/doc/debug_guide.md#debug-monitor). Other offsets above `0x24` are
denied.

A core reset requested through `RESET_CTRL` starts after the response to that
write has been accepted and lasts two cycles; it also sets `RESET_CAUSE[1]`.
`peripheral_clock_enable_o` is `system released && CLOCK_CTRL.0 && !peripheral hold`.
It is a control request: the design passes `clk_i` straight through, and a real
clock gate or PLL would be a characterized cell with its own constraints.

## Interrupt controller registers

Window `0xF000_1000` (4 KiB). Sources are numbered 1..`NUM_SOURCES` (8 in the
SoC); source n is bit n-1 of every bit-vector register.

| Offset | Register | Access | Reset | Description |
| ---: | --- | --- | --- | --- |
| `0x000` | `PENDING` | RO | 0 | Pending sources |
| `0x004` | `ENABLE` | RW | 0 | Enabled sources |
| `0x008` | `TRIGGER` | RW | 0 | 1 = edge triggered, 0 = level triggered |
| `0x00C` | `THRESHOLD` | RW | 0 | `[3:0]`; a source needs priority greater than this |
| `0x010` | `CLAIM` | R / W | 0 | Read: claim the best pending source, 0 if none. Write: complete a source; out-of-range values are ignored |
| `0x014` | `ACTIVE` | RO | 0 | Claimed and not yet completed |
| `0x018` | `PENDING_SET` | WO | 0 | Write 1 to pend sources from software |
| `0x080 + 4*(n-1)` | `PRIORITY[n]` | RW | 1 | `[3:0]`; 0 disables the source |

Gateways: a **level** source pends while its line is high and it is not in
service, and pends again after completion if the line is still high. An **edge**
source pends on every rising edge, also while in service, so no event is lost
(an edge in the same cycle as a claim is kept for the next claim). The output is
high while an enabled, pending source has priority above the threshold. A handler
reads `CLAIM`, services the source, then writes the number back to `CLAIM`.

Interrupt numbers: 1 `uart_tx`, 2 `uart_rx`, 3 `spi`, 4 `dma`, 5..8
`external0..3`. The timer compare interrupt is wired directly to the core's
machine timer interrupt and the system controller's `SW_IRQ` to the machine
software interrupt.

## Verification

From the repository root:

```sh
make -C hw/system/verilator_tb syscon-test irq-ctrl-test platform-smoke
make -C hw/system/verilator_tb soc-smoke soc-irq chip-smoke jtag-debug-test soc-debug-test
make -C hw/system/verilator_tb test          # everything above + check-generated
make -C hw/core/verify isa-soc               # riscv-tests through the SoC, every core profile
```

- `syscon-test`: reset defaults and release sequencing, ID/version/config, status,
  clock enable and peripheral reset, reset cause (power-on, software, clear),
  scratch with byte enables, software interrupt, soft core reset timing and that
  it waits for the response, scratch surviving it, denied accesses leaving no
  trace, asynchronous assertion and two-edge release, and that an external reset
  clears scratch and records its cause, and that the debug window (`0x028`-`0x030`,
  `0x100` up) is forwarded and offsets the monitor rejects are denied.
- `jtag-debug-test`, `soc-debug-test`: JTAG halt, resume, step, `EBREAK`, register, CSR
  and system bus access, and the whole SoC debugged through JTAG with the debug monitor
  (see the [debug guide](../../debug/doc/debug_guide.md#verification)). `soc-debug-test` ends
  with software core resets while the core is fetching; the firmware must start again each time
  (with the bridge reset by the core reset again, it hangs the fabric).
  `tb_tlul_core_bridge` also checks the bridge flush with slow slaves.
- `irq-ctrl-test`: defaults, disabled sources, claim and in-service behavior,
  level re-pend after completion, priority and tie ordering, threshold, priority 0,
  edge gateways (also a held line and an edge during service), out-of-range
  complete, and denied accesses.
- `soc-irq`: C firmware on the full SoC (DMA interrupt through the controller,
  threshold mask and release, machine timer and software interrupts).
- Mutating the control logic of the system controller and the interrupt
  controller (cause reset value, read-only enforcement, the reset-after-response
  ordering, tie-break, threshold, gateway and claim behavior) is caught by these
  tests; one mutant that only widens a write guard for scratch registers cannot
  be distinguished and is equivalent.

Reset and interrupt checks are simulation, not CDC analysis or electrical signoff.
