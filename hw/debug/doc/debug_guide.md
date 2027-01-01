# Auriga debug guide

How to debug the Auriga SoC and each block in it. Everything here is simulation-verified
(`make -C hw/system/verilator_tb jtag-debug-test soc-debug-test`); nothing has been run on
silicon or an FPGA, and the OpenOCD configuration has not been run against a real OpenOCD
build (see [Limits](#limits)).

## Overview

One JTAG port reaches the whole SoC. Three mechanisms cooperate:

| Mechanism | Reaches | Needs the core halted? |
| --- | --- | --- |
| **Hart control** (abstract commands) | Core: halt, resume, single-step, `x0`-`x31`, CSRs, `dpc`, `dcsr`, EBREAK-to-debug | Register access: yes |
| **System bus access** (SBA) | Every address of the SoC: boot ROM, RAM, scratch TCM, the core-local ITCM and DTCM (when fitted), GPIO, timer, UART, SPI, DMA, interrupt controller, system controller | No |
| **Debug monitor** (read through SBA) | Per-host and per-device traffic counters, last/first-denied access, hung-request detection, core error flags, history of the last retired instructions | No |

```mermaid
flowchart LR
    JTAG["JTAG pins"] --> TAP["riscv_debug_tap<br/>TAP + DTM"]
    TAP -- "DMI" --> DM["riscv_debug_module"]
    DM -- "halt, resume, step,<br/>GPR, CSR, ebreakm" --> CORE["core"]
    DM -- "TileLink host 3" --> ROUTE{{"address in a<br/>core-local TCM?"}}
    ROUTE -- "no" --> XBAR["tlul_interconnect"]
    ROUTE -- "yes" --> TCM["ITCM / DTCM<br/>(debug port)"]
    CORE -- "hosts 0, 1" --> XBAR
    CORE <--> TCM
    DMA["tlul_dma"] -- "host 2" --> XBAR
    XBAR --> DEV["ROM, RAM, scratch TCM, GPIO, timer,<br/>UART, SPI, DMA regs,<br/>syscon, irq_ctrl"]
    XBAR -. "observed" .-> MON["auriga_debug_monitor"]
    CORE -. "trace port" .-> MON
    MON -- "registers in the<br/>syscon window" --> DEV
```

The debug module implements the RISC-V Debug Specification 0.13 with the standard DMI
register addresses, so standard debuggers speak to it. The debug module and the monitor
run on the system clock `clk_i`; only the TAP uses `TCK` (it crosses with a toggle
handshake). Debug access is unauthenticated.

## Debugging each module

| Block | What you can do | How |
| --- | --- | --- |
| Core | Halt, resume, single-step, read/write `x0`-`x31`, CSRs (`mstatus`, `mepc`, `mcause`, counters, ...), `dpc`, `dcsr`; stop at `EBREAK`; see the last instructions it retired and whether it took a bus error | [Hart control](#hart-control), [retirement history](#retirement-history) |
| JTAG TAP / debug module | `dmstatus`, `abstractcs.cmderr`, `sbcs.sberror`, DTM `dmistat` tell what the debugger last did wrong | [Debug module registers](#debug-module-registers) |
| System controller | Read `STATUS` (reset state, debug halt, software interrupt), `RESET_CAUSE`, `SOC_CONFIG`; write `SW_IRQ`, `SCRATCH*`, `RESET_CTRL` to force a reset or a software interrupt | SBA at `0xF000_0000` |
| Reset controller | Read the three reset states in syscon `STATUS`; hold the peripherals in reset with `RESET_CTRL.PERIPHERAL_RESET_HOLD` | SBA |
| Interrupt controller | Read `PENDING`, `ENABLE`, `ACTIVE`, `THRESHOLD`, priorities; pend a source with `PENDING_SET`. **Reading `CLAIM` claims a source: avoid it unless you mean to** | SBA at `0xF000_1000` |
| Boot ROM, RAM, scratch TCM | Read and write memory without halting the core (ROM is read-only) | SBA at `0x0000_0000`, `0x0000_1000`, `0x0000_2000`; the data cache is not coherent with SBA |
| Core-local ITCM, DTCM (when fitted) | Load code into the ITCM, read and write the DTCM, without halting the core; halt, set `dpc` into the ITCM and single-step there | SBA at `0x1000_0000` (ITCM) and `0x1001_0000` (DTCM), fitted size only (anything above is unmapped and denied). These accesses stay inside the core complex, so the **debug monitor does not count them** (they are not on the fabric). Example: [`hw/auriga/tb/tb_auriga_soc_tcm_debug.sv`](../../auriga/tb/tb_auriga_soc_tcm_debug.sv) |
| GPIO, timer, UART, SPI | Read every register, drive GPIO outputs, start a UART/SPI transfer | SBA at `0x4000_0000`...`0x4000_3000`; register maps in each block's spec |
| DMA | Read/write `SRC`, `DST`, `LENGTH`, `CTRL`, `STATUS`; watch its host port in the host monitor | SBA at `0x4000_4000`; host 2 monitor |
| Interconnect | Per-host and per-device counters, last request, first denied request, outstanding-request age, longest latency | [Debug monitor](#debug-monitor) |
| Any device | `ACCESSES`/`LAST_ADDR` of its device monitor show whether requests reach it | Device monitor `d` = fabric slot (syscon 0, irq 1, boot ROM 2, RAM 3, TCM 4, GPIO 5, timer 6, UART 7, SPI 8, DMA 9) |

Fabric slots and hosts are listed in the generated [address map](../../auriga/doc/address_map.md).

## Connecting

The chip shares JTAG with GPIO pads 0 to 6 (`TCK`, `TMS`, `TDI`, `TRST_N`, `TDO`); see
[`hw/auriga/doc/README.md`](../../auriga/doc/README.md). `GPIO.ALT_FUNC` bit 0 resets to 1,
so JTAG is available until firmware clears it. At the SoC boundary the pins are
`jtag_tck_i`, `jtag_tms_i`, `jtag_tdi_i`, `jtag_trst_ni`, `jtag_tdo_o` and `jtag_tdo_oe_o`.

| TAP item | Value |
| --- | --- |
| IR length | 5 bits |
| `IDCODE` (IR `0x01`) | `0x10E31913` |
| `DTMCS` (IR `0x10`) | version 1, 7 address bits, idle hint 7 |
| `DMI` (IR `0x11`) | 7-bit address, 32-bit data, 2-bit op; 41-bit scan |
| `BYPASS` (IR `0x1F`) | |

Keep the TAP in Run-Test/Idle for at least the 7 cycles `DTMCS` reports after each DMI scan
(more at a fast `TCK`); a scan started too early returns op 3 (busy) and `dmistat` records it.

### OpenOCD and GDB

[`openocd/auriga.cfg`](../jtag/openocd/auriga.cfg) describes the target. It needs
no program buffer: registers and CSRs go through abstract commands, memory through system bus
access.

```sh
openocd -f interface/<your-adapter>.cfg -f hw/debug/jtag/openocd/auriga.cfg
riscv64-unknown-elf-gdb app.elf -ex "target extended-remote :3333"
(gdb) monitor halt
(gdb) load
(gdb) break main                # software breakpoint (EBREAK in RAM), see Limits
(gdb) continue
(gdb) stepi
(gdb) info registers
(gdb) x/8wx 0x40000000          # peripheral registers, read over SBA
```

There is no reset line behind `monitor reset halt`; to restart a program, halt, set the pc
and registers, and continue.

## Debug module registers

DMI addresses (Debug Specification 0.13). Unimplemented addresses read as zero and ignore
writes, as the specification requires.

| Address | Register | Notes |
| ---: | --- | --- |
| `0x04` | `data0` | Abstract command data |
| `0x10` | `dmcontrol` | `haltreq` [31], `resumereq` [30], `dmactive` [0]. `dmactive` = 0 resets the debug module state (and resumes a halted hart) |
| `0x11` | `dmstatus` | version 2, `authenticated`, `anyhalted`/`allhalted`, `anyrunning`/`allrunning`, `anyresumeack`/`allresumeack` |
| `0x12` | `hartinfo` | 0 |
| `0x16` | `abstractcs` | `datacount` 1, `progbufsize` 0, `cmderr` [10:8] (write 1 to clear) |
| `0x17` | `command` | Access Register, 32-bit transfers only |
| `0x38` | `sbcs` | System bus access control and status |
| `0x39` | `sbaddress0` | |
| `0x3C` | `sbdata0` | |
| `0x40` | `haltsum0` | bit 0: hart 0 is halted |

### Hart control

Halt: write `dmcontrol` = `0x80000001`, poll `dmstatus.allhalted`, then write `0x00000001`.
The core finishes the instructions in flight before halting, so every instruction runs
exactly once across a halt and resume. Resume: `dmcontrol` = `0x40000001`.

Abstract Access Register `command` (`cmdtype` 0, `aarsize` 2, `transfer` 1, `write` as needed):

| `regno` | Target | Notes |
| --- | --- | --- |
| `0x1000`-`0x101F` | `x0`-`x31` | `x0` ignores writes; on RV32E the upper 16 read zero |
| `0x0000`-`0x0FFF` | CSRs of the core | A CSR the configuration does not have, or a write to a read-only CSR, sets `cmderr` = 2. The smallest profile has no CSRs |
| `0x07B0` | `dcsr` | Debug version 4, `prv` = M. `step` [2] and `ebreakm` [15] are writable; `cause` [8:6] is 1 (EBREAK), 3 (halt request) or 4 (step); `stepie` is 0 |
| `0x07B1` | `dpc` | Address of the next instruction (or of the `EBREAK`); write it to resume elsewhere |

Errors: `cmderr` 2 = not supported (other `regno`, `aarsize` != 2, post-increment/post-exec,
nonexistent CSR); 4 = hart not halted. Commands are ignored while `cmderr` is non-zero; write
`0x700` to `abstractcs` to clear it. A `command` with `transfer` = 0 does nothing.

**Single-step.** Set `dcsr.step`, then resume. The core executes exactly one instruction
(a taken branch, load or store completes) and halts with `dcsr.cause` = 4; `dpc` is the next
instruction. Interrupts are masked while the step is in flight and taken after the next
resume. Clear `dcsr.step` to run freely.

**EBREAK to debug.** With `dcsr.ebreakm` set an `EBREAK` halts the core at the `EBREAK` with
`dpc` pointing at it and takes no trap (`mepc`, `mcause` unchanged); `dcsr.cause` is 1.
Without it `EBREAK` traps to `mtvec`. The smallest profile (no CSRs) always halts on
`ECALL`, `EBREAK` and illegal instructions, whatever `ebreakm` says.

### System bus access

`sbcs` fields: `sbversion` 1, `sbbusyerror` [22], `sbbusy` [21], `sbreadonaddr` [20],
`sbaccess` [19:17] (0 = 8, 1 = 16, 2 = 32 bit), `sbautoincrement` [16], `sbreadondata` [15],
`sberror` [14:12], `sbasize` 32, `sbaccess32/16/8` set. Reset value `0x20040407`.

| Operation | Sequence |
| --- | --- |
| Write a word | `sbcs` = `0x00040000`; `sbaddress0` = A; `sbdata0` = V; poll `sbbusy` = 0 |
| Read a word | `sbcs` = `0x00140000` (`sbreadonaddr`); `sbaddress0` = A; poll `sbbusy` = 0; read `sbdata0` |
| Stream N words | `sbcs` = `0x00158000` (read-on-address, auto-increment, read-on-data); `sbaddress0` = A; then read `sbdata0` N times (each read returns the previous word and starts the next) |

| `sberror` | Meaning |
| ---: | --- |
| 2 | Bad address: the fabric or the device returned a denied response (unmapped window, read-only register, protocol violation) |
| 3 | Address not aligned to the access size |
| 4 | Unsupported `sbaccess` |
| 7 | Corrupt response |

Starting an access, or reading `sbdata0`, while `sbbusy` is set sets `sbbusyerror`. While
`sberror` or `sbbusyerror` is set no new access starts; clear them by writing 1 to their
bits. The SBA host is the **last** host on the fabric (index 3 in the Auriga SoC) and takes
its turn in the crossbar's round-robin arbitration like the others.

A request to a block that is disabled or held in reset (`CLOCK_EN`, `CLOCK_CTRL`,
`RESET_HOLD`, `PERIPHERAL_RESET_HOLD`) is answered with `denied` by its isolation cell, so SBA
reports `sberror` and the monitor records the error against that device. Re-enable the block
through the system controller, which stays reachable.

## Debug monitor

`auriga_debug_monitor` watches every host port and device port of the fabric and the core
error outputs. It never drives a bus. Its registers live in the system controller window
(`0xF000_0000`); `auriga_syscon` forwards offsets `0x028`-`0x030` and `0x100` upward to it.
The register tables are in [`hw/system/doc/README.md`](../../system/doc/README.md) and the
generated [address map](../../auriga/doc/address_map.md).

| Offset | Register | Use |
| ---: | --- | --- |
| `0x028` | `DEBUG_STATUS` | Sticky: bit h = host h got a denied response; bit 16+d = device d answered with one. Write 1 to clear |
| `0x02C` | `DEBUG_CORE` | Sticky: instruction fetch denied, load/store denied. Write 1 to clear |
| `0x030` | `DEBUG_CTRL` | Write 1 to clear every counter and capture |
| `0x100 + 0x20*h` | host `h` monitor | see below |
| `0x300 + 0x20*d` | device `d` monitor | see below |

Per-link registers, at `+0x00` ... `+0x1C`:

| Offset | Register | Content |
| ---: | --- | --- |
| `+0x00` | `LAST_ADDR` | Address of the latest request |
| `+0x04` | `LAST_INFO` | 0 write, 1 last response was denied, 3:2 log2 size, 7:4 source, 8 request outstanding |
| `+0x08` | `ACCESSES` | Requests accepted since the last clear |
| `+0x0C` | `ERRORS` | Denied responses |
| `+0x10` | `ERROR_ADDR` | Address of the first denied request |
| `+0x14` | `ERROR_INFO` | 0 write, 3:2 log2 size, 7:4 source, 8 valid |
| `+0x18` | `PENDING_AGE` | Cycles the outstanding request has waited; 0 if none |
| `+0x1C` | `MAX_LATENCY` | Longest request-to-response time, in cycles |

Hosts are numbered in fabric order: 0 instruction fetch, 1 core data, 2 DMA, then any
external hosts, then the debug SBA host. Reading monitor registers over SBA is itself counted
by the SBA host monitor and the system controller's device monitor.

### Retirement history

`TRACE_DEPTH` (parameter of `auriga_soc`, 0 = off, else a power of two up to 64) keeps the last
instructions the core retired or trapped on. It costs about `TRACE_DEPTH` x 128 flip-flops plus
the core trace port (`TRACE_EN`), so it is off by default.

| Offset | Register | Content |
| ---: | --- | --- |
| `0x500` | `TRACE_CTRL` | 0 record (resets to 1), 1 write 1 to empty the history |
| `0x504` | `TRACE_STATUS` | 6:0 valid entries, 14:8 depth, 16 implemented |
| `0x508` | `TRACE_TOTAL` | Instructions recorded since the last clear |
| `0x510 + 0x10*i` | entry `i`, newest first | `+0` PC, `+4` instruction, `+8` info, `+C` data |

`info`: 0 trap, 1 interrupt taken in place of the instruction, 6:2 cause, 11:7 destination
register written, 15:12 load byte mask, 19:16 store byte mask. `data` is the memory address for a
load or store, otherwise the value written to the destination register. The history is kept
while the core is halted. After a single step the newest entry is the stepped instruction.

## Recipes

**Why did the core stop making progress?** Halt it; read `dpc` and the history; read host 0 and
host 1 `PENDING_AGE`. A non-zero, growing age on host 1 with a device whose `PENDING_AGE` is also
growing points at that device (for example a peripheral in reset); `LAST_ADDR` tells which.

**Which access was denied?** Read `DEBUG_STATUS` (which host, which device), then that host's
`ERROR_ADDR` and `ERROR_INFO` (address, read or write, source). `DEBUG_CORE` says whether it was an
instruction fetch or a data access. The core also raises
`instruction_access_error_o` / `data_access_error_o`.

**Is a peripheral being reached?** Clear the monitors, run the code, read the device monitor's
`ACCESSES` and `LAST_ADDR`.

**Look at memory or a peripheral while the program runs.** Use SBA; the core is not disturbed.
Do not read the interrupt controller's `CLAIM` register.

**Step through code.** Halt, write `dcsr` = 4, then repeat: resume, wait for `allhalted`, read `dpc` and the
registers.

**Catch a software fault.** Write `dcsr` = `0x8000` before resuming: the first `EBREAK`
halts the core with the trap state (`mepc`, `mcause`) untouched.

## Configuration and cost

| Parameter | Where | Default | Effect |
| --- | --- | --- | --- |
| `ENABLE_DEBUG_SBA` | `auriga_soc`, `auriga_tlul_soc`, `auriga_core_complex` | 1 | 0 removes the SBA host: `sbcs` reads 0 and the fabric has one host fewer (`SOC_CONFIG.HOSTS` changes) |
| `ENABLE_DEBUG_MONITOR` | `auriga_soc`, `auriga_tlul_soc` | 1 | 0 leaves out the debug monitor: its syscon offsets (`0x028`-`0x030`, `0x100` and up) are denied and `TRACE_DEPTH` has no effect |
| `TRACE_DEPTH` | `auriga_soc`, `auriga_tlul_soc` | 0 | Retirement history depth |
| `SBA_SOURCE_ID` / `DEBUG_SBA_SOURCE_ID` | debug module, core complex | host index | TileLink source of SBA requests |

The link monitors cost about 210 flip-flops per monitored link (one per host and one per fabric device
slot), counted from the RTL; synthesis results are not claimed. A small FPGA that is short of flip-flops
can set `ENABLE_DEBUG_MONITOR` to 0 and still keep JTAG halt, step and system bus access.
Software that uses `SOC_CONFIG` to find the number of hosts sees the SBA host too.

## Limits

* One hart; no program buffer, no triggers (hardware breakpoints and watchpoints), no hart or
  non-debug-module reset (`ndmreset`), no `abstractauto`, no 64-bit accesses, no authentication.
* Software breakpoints are `EBREAK` instructions written to RAM; they cannot be placed in the
  read-only boot ROM. GDB's `reset halt` has no hardware behind it.
* The debug module and the SBA host run on the system clock. If the clock is stopped nothing
  is reachable except the TAP registers.
* SBA bypasses the core's data cache; with `ENABLE_DCACHE` a debugger can see stale data
  (the cache is also not coherent with DMA).
* A request to a block that is held in reset is never answered (see above).
* `openocd/auriga.cfg` is written against the 0.13 protocol and the OpenOCD RISC-V driver
  options as documented, but it was not run against OpenOCD in this repository.
* Debug access is unauthenticated. Disable or physically protect JTAG in a product.
* The DMI register addresses changed from the earlier non-standard layout (`data0` was `0x10`,
  `dmcontrol` `0x20`, `dmstatus` `0x21`, `hartinfo` `0x22`) to the standard one above; scripts
  written for the old layout must be updated.

## Verification

```sh
make -C hw/core/verify unit              # core_debug_tb: halt/resume, single-step, CSR access, ebreakm
make -C hw/system/verilator_tb jtag-debug-test soc-debug-test syscon-test
```

| Test | Covers |
| --- | --- |
| `core_debug_tb` | Halt at many moments with and without fetch wait states, GPR write, PC redirect, jump loop, single-step of sequential code and a jump loop, CSR read/write/nonexistent, EBREAK-to-debug and the trapping `EBREAK` |
| `jtag-debug-test` | Through the JTAG pins: `dmcontrol`/`dmstatus`, unimplemented registers, GPR and CSR abstract access and their errors, `dcsr`/`dpc`, single-step and cause, `ebreakm`, SBA 8/16/32-bit accesses, streaming, denied/misaligned/unsupported/busy errors, SBA while the core runs |
| `soc-debug-test` | Full SoC on the smoke firmware: SBA reads of syscon and GPIO while running and halted, `SOC_CONFIG`, the history against the boot ROM contents, single step recorded in the history, device and host monitor counters, denied access in `DEBUG_STATUS` and the host monitor, clear, and that the firmware still completes after the session |
| `syscon-test` | Forwarding of the debug window and denial of rejected offsets |
