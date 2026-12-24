# Auriga Core Emulator

A fast, cycle-accurate Verilator simulation of the **Auriga core** running a program you compile
with the RISC-V GCC toolchain. Use it to try software, watch the pipeline, and debug the core
with a retirement log or a waveform.

It models the core only: no caches, no peripherals, no interrupts. For the full SoC (UART, timer,
DMA, interrupts, JTAG debug) use the system testbench instead:
`make -C hw/system/verilator_tb test` (see [hw/system/doc/README.md](../hw/system/doc/README.md)).

## Contents

1. [Quick start](#1-quick-start)
2. [How the harness works](#2-how-the-harness-works)
3. [Step-by-step: run your own program](#3-step-by-step-run-your-own-program)
4. [Run-time options](#4-run-time-options)
5. [Reading the output](#5-reading-the-output)
6. [Waveform analysis](#6-waveform-analysis)
7. [Make targets](#7-make-targets)
8. [Troubleshooting](#8-troubleshooting)

## Requirements

| Tool | Used for |
|------|----------|
| Verilator 5.x | Turns the RTL and harness into a C++ model |
| `g++` / `make` | Builds the model |
| `riscv64-unknown-elf-gcc`, `objcopy`, `objdump` | Compiles programs (`rv32im_zicsr`, no compressed code) |
| Python 3 | `scripts/hex_to_mem.py`, `scripts/vcd_translate.py` |
| GTKWave | Waveform viewing (optional) |
| `liblz4-dev` | Only for compact FST waveforms (optional) |

On Windows, run everything inside WSL. All commands below start from the repository root.

## 1. Quick start

```bash
# 1. Build the RV32I smoke test and the default program
make -C sw/simple core_smoke.mem hello_world_ld.mem

# 2. Build the emulator and run the smoke test: it must print RISCV_SMOKE_PASS
make -C emulator smoke

# 3. Run the default program (hello_world_ld.mem) with a per-instruction log
make -C emulator run SIM_ARGS="+trace"
```

`make -C emulator smoke` is the quickest health check of the core, the toolchain and the harness.

## 2. How the harness works

```
 emulator/src/auriga.cpp  (C++ driver)            emulator/harness.sv  (auriga_harness)
 +---------------------------+            +------------------------------------------+
 | clk_i  -------------------+----------->|                                          |
 | arst_ni ------------------+----------->|   core u_core (TRACE_EN = 1)             |
 |                           |            |     inst_*  <---> instruction_memory     |
 | tick(): eval, rise, dump, |            |                   (program, read-only)   |
 |         fall, dump        |            |     data_*  <---> data_memory (RAM)      |
 | loop until $finish        |            |                   reads below 0x1000 hit |
 | writes trace.vcd/.fst     |            |                   the program image     |
 +---------------------------+            |     trace_o  --> +trace log              |
                                          |   smoke check / timeout / $monitor       |
                                          +------------------------------------------+
```

**The C++ driver** ([src/auriga.cpp](src/auriga.cpp)) owns time. It holds reset low for 13 cycles,
releases it (at waveform time 130), then toggles the clock until the
harness calls `$finish`. One clock cycle is 10 waveform time units (rising edge at `10*n`, falling
edge at `10*n+5`). It dumps every signal at each edge into `trace.vcd` (or `trace.fst`).

**The harness** ([harness.sv](harness.sv)) wraps only `core`, plus two behavioural memories:

| Model | Behaviour |
|-------|-----------|
| Instruction memory | `MEM_KB` KiB at `0x0000` (default 4 KB = 1024 words), loaded with `$readmemh` from a `.mem` file. Read combinationally; the grant is always high, so every fetch completes in the cycle it is requested. |
| Data memory | `MEM_KB` KiB starting at `MEM_KB*1024` (`0x1000..0x1FFF` by default, matching `sw/simple/link.ld`). Read combinationally, written on the rising clock edge with byte strobes. Always granted. |
| Reads below the data base | Served from the instruction memory, so `.rodata` (strings, constants) is readable. Stores always go to the data memory. |
| Console | A byte store to `0xF0000000` prints that character (a `putchar` for programs; used by the CoreMark port). It does not touch RAM. |
| Pre-loaded data | `data_memory[1..4]` start as `DEADBEEF`, `CAFEBABE`, `12345678`, `FEDCBA98` (addresses `0x1004..0x1010`); everything else starts at 0. |

Addresses index the memories with the low bits only, so each memory wraps at `MEM_KB` KiB. There is no bus error, no wait
state and no peripheral: a program that touches UART or timer registers just reads or writes RAM.

Things the harness deliberately does not do:

- It does not copy `.data` or clear `.bss`. The shared startup code (`sw/simple/core_smoke.S`) only
  sets `sp` and calls `main`, so write programs that do not rely on initialised globals, or use
  `hello_world_ld.c` as a model that copies `.data` itself.
- The debug interface (`debug_*`) and interrupt inputs (`irq_*`) are tied to 0. To exercise them,
  drive them in the `core u_core (...)` instantiation, or use the SoC testbench and the
  [debug guide](../hw/debug/doc/debug_guide.md).

**Reset and run-time control** are in the harness `initial` block: it loads the program, waits for
reset release, runs `+max_cycles` cycles (default 1000), then prints `Simulation complete.` and
calls `$finish`. With `+riscv_smoke` it also watches the data port: a 32-bit store of `0x5A` to
`0x1000` prints `RISCV_SMOKE_PASS` and finishes; any other value to that address, or no store
before the timeout, is a fatal `RISCV_SMOKE_FAIL`.

**Which program is loaded** (first match wins):

1. `+mem=<file>`: any `.mem` file, path relative to `emulator/`
2. `+riscv_smoke`: `../sw/simple/core_smoke.mem`
3. `+use_default_bench`: `../sw/simple/drystone_nostd.mem`
4. otherwise: `../sw/simple/hello_world_ld.mem`

A `.mem` file is one 32-bit little-endian word per line in hex, produced by
[scripts/hex_to_mem.py](../scripts/hex_to_mem.py) (padded to 1024 words). A missing file only
produces a Verilator `$readmem file not found` warning and the core then executes zeros, which trap
as illegal instructions (`TRAP cause=2` in the `+trace` log).

## 3. Step-by-step: run your own program

This example adds 1..10 and stores the result (55 = `0x37`) at `0x1000`. The source is
[sw/simple/sum_demo.c](../sw/simple/sum_demo.c).

**Step 1. Write the program.** Programs use the linker script `sw/simple/link.ld` (code at
`0x0000`, data and stack at `0x1000..0x1FFF`) and the startup code in `sw/simple/core_smoke.S`.

```c
#include <stdint.h>
#define RESULT ((volatile uint32_t *)0x00001000)

int main(void)
{
    volatile uint32_t sum = 0;
    for (uint32_t i = 1; i <= 10; i++) sum += i;
    *RESULT = sum;
    for (;;) __asm__ volatile ("nop");
}
```

**Step 2. Compile to a `.mem` image.** The Makefile builds `sum_demo` (and the other programs
listed in `BENCHMARKS`) with the right flags for the selected core profile:

```bash
make -C sw/simple sum_demo.mem
```

The same thing by hand, which is what you do for a program of your own:

```bash
cd sw/simple
riscv64-unknown-elf-gcc -march=rv32im_zicsr -mabi=ilp32 -O2 -ffreestanding -nostdlib \
    -Wall -Wextra -Tlink.ld -o my_prog.elf core_smoke.S my_prog.c
riscv64-unknown-elf-objcopy -O binary my_prog.elf my_prog.bin
python3 ../../scripts/hex_to_mem.py my_prog.bin my_prog.mem
```

To build a new program with `make`, add its name to `BENCHMARKS` in `sw/simple/Makefile`.
The image must fit in 4 KB; the converter warns and truncates if it does not.

**Step 3. Read the disassembly** to know what to expect (addresses match the trace):

```bash
riscv64-unknown-elf-objdump -d sw/simple/sum_demo.elf
```

```
00000010 <main>:
  10: ff010113   addi  sp,sp,-16
  14: 00012623   sw    zero,12(sp)       # sum = 0
  18: 00100793   li    a5,1              # i = 1
  1c: 00b00693   li    a3,11
  20: 00c12703   lw    a4,12(sp)         # loop: load sum
  24: 00f70733   add   a4,a4,a5
  28: 00e12623   sw    a4,12(sp)         # store sum
  2c: 00178793   addi  a5,a5,1
  30: fed798e3   bne   a5,a3,20
  34: 00c12703   lw    a4,12(sp)
  38: 000017b7   lui   a5,0x1
  3c: 00e7a023   sw    a4,0(a5)          # *RESULT = sum
```

**Step 4. Build the emulator** (once; rebuild after RTL or harness changes):

```bash
make -C emulator build
```

**Step 5. Run it** with the retirement log. The program is selected with `+mem`, and 120 cycles
are enough for the loop to finish:

```bash
make -C emulator run SIM_ARGS="+mem=../sw/simple/sum_demo.mem +trace +max_cycles=120"
```

**Step 6. Check the result** in the log. The first lines show the startup, then each loop
iteration (load, add, store, increment, branch):

```
[cycle 5]  pc=00000000 insn=00002117 x2<=00002000          auipc sp  (stack pointer = top of RAM)
[cycle 11] pc=00000010 insn=ff010113 x2<=00001ff0          addi sp,sp,-16
[cycle 12] pc=00000014 insn=00012623 store [00001ffc]<=00000000 mask=1111
[cycle 15] pc=00000020 insn=00c12703 x14<=00000000 load [00001ffc]=00000000
[cycle 17] pc=00000024 insn=00f70733 x14<=00000001
[cycle 18] pc=00000028 insn=00e12623 store [00001ffc]<=00000001 mask=1111
[cycle 19] pc=0000002c insn=00178793 x15<=00000002
[cycle 20] pc=00000030 insn=fed798e3
[cycle 24] pc=00000020 insn=00c12703 x14<=00000001 load [00001ffc]=00000001
...
[cycle 75] pc=00000028 insn=00e12623 store [00001ffc]<=00000037 mask=1111   <- running sum = 55
...
[cycle 83] pc=0000003c insn=00e7a023 store [00001000]<=00000037 mask=1111   <- *RESULT = sum
```

The last line is the store to `0x1000` carrying `00000037`. You can also confirm it in the waveform
(section 6).

**Step 7. Pass/fail style check.** To make a program self-checking with the built-in smoke
logic, store `0x5A` to `0x1000` and run with `+riscv_smoke` (`make -C emulator smoke` uses
`core_smoke.mem`, which does exactly that).

Other programs that work the same way: `core_benchmark`, `core_perf_params`, `drystone_nostd`
(`make -C sw/simple bench`). They are timing loops and never finish by themselves; run them for a
fixed number of cycles with `+max_cycles`.

For performance work use the self-checking kernels and the CoreMark port in
[sw/benchmarks](../sw/benchmarks/README.md): `make -C sw/benchmarks report` runs a dozen kernels
and prints cycles, retired instructions and CPI.

## 4. Run-time options

Pass them with `SIM_ARGS` (or directly: `./emulator/Vauriga +trace +max_cycles=500` from `emulator/`).

| Option | Effect |
|--------|--------|
| `+mem=<file>` | Load this `.mem` file (path relative to `emulator/`) |
| `+riscv_smoke` | Load `core_smoke.mem` and require a store of `0x5A` to `0x1000` |
| `+use_default_bench` | Load `drystone_nostd.mem` |
| `+max_cycles=<n>` | Stop after `n` cycles past reset (default 1000) |
| `+bench` | Benchmark mode: when the program stores the status word `0x5A` to the start of data memory, print `BENCH_PASS cycles=.. instret=.. value=..` and stop (any other status is `BENCH_FAIL`). See [sw/benchmarks](../sw/benchmarks/README.md). |
| `+notrace` | Do not write a waveform (much faster for long runs) |
| `+trace` | Print one line per retired instruction |
| `+monitor` | Print the raw bus signals on every change (very verbose) |

Build-time options for `make`:

| Variable | Meaning |
|----------|---------|
| `TRACE_TYPE=VCD` / `FST` | Waveform format. FST is smaller and faster in GTKWave but needs `liblz4-dev`; without it the default falls back to VCD. |
| `SIM_ARGS="..."` | Run-time options above |
| `MEM_KB=<n>` | Size of each memory in KiB (default 4). Rebuild after changing it and build programs for the same size (`sw/benchmarks` does this); `emulator/.mem_kb` records the last build. |
| `GTKSAVEFILE=my.gtkw` | Signal layout for `make wave` |

The core in the harness uses its default parameters (`PROFILE_FULL`: RV32IM, Zicsr, counters, interrupts
enabled in hardware). Compile programs with `-march=rv32im_zicsr` (no compressed instructions);
`make -C sw/simple CORE_PROFILE=<name>` selects the `-march` of another profile.

## 5. Reading the output

**Retirement log (`+trace`).** One line per instruction, in program order, taken from the core's
`trace_o` port (record layout: `trace_t` in [hw/core/rtl/core_pkg.sv](../hw/core/rtl/core_pkg.sv)):

```
[cycle 8] pc=0000000c insn=00e68023 store [00001000]<=00000048 mask=0001
[cycle 9] pc=00000010 insn=0017c703 x14<=00000065 load [000000c5]=6c6c6548
```

| Field | Meaning |
|-------|---------|
| `cycle` | Clock cycles since reset release, when the instruction left the pipeline |
| `pc`, `insn` | Address and encoding |
| `xN<=value` | Register written (not shown for `x0` or when nothing is written) |
| `load [addr]=word` | Load address and the aligned 32-bit word read (a byte load uses one byte of it) |
| `store [addr]<=word mask=` | Store address, data lane value and byte strobes |
| `TRAP cause=N` | Exception: 2 illegal instruction, 11 ecall, 3 ebreak |
| `IRQ cause=N` | Interrupt taken instead of this instruction |

Cycles that do not appear are bubbles: for example `lw` followed by an instruction that uses its
result shows a one-cycle gap (cycles 15 to 17 above), and a mispredicted branch costs three
cycles (20 to 24: the first time round the loop the branch is not yet in the predictor). Later
iterations are predicted and lose nothing.

**Console messages.** `RISCV_SMOKE_PASS` and `Simulation complete.` come from the harness. A failed
smoke test aborts with `$fatal`; the waveform of an aborted run can be incomplete, so rerun without
`+riscv_smoke` and with `+trace` to investigate.

**Exit status.** `0` after `$finish`; non-zero when the harness raises `$fatal`.

**Hello World example.** `hello_world_ld.c` "prints" by storing each character to a volatile at
`0x1000`. `+trace` shows the stores `0x48` (`H`), `0x65` (`e`), `0x6c` (`l`) and so on. There is no
UART in this harness.

## 6. Waveform analysis

Every run writes `emulator/trace.vcd` (or `trace.fst`), overwritten on each run. All signals of the
harness and the core hierarchy are recorded.

### Open it

```bash
make -C emulator wave            # same as: gtkwave emulator/trace.vcd
```

In GTKWave: expand `TOP > auriga_harness` in the SST tree (left), select signals and press
**Append** (or drag them into the signal list), then **View > Zoom Fit**.

### Signals to add first

| Group | Signals (under `TOP.auriga_harness`) | What they tell you |
|-------|--------------------------------------|--------------------|
| Clock/reset | `clk_i`, `arst_ni`, `cycle` | Time base; `cycle` equals the cycle number in the `+trace` log |
| Fetch | `inst_addr_o`, `inst_req_o`, `mock_inst_data`, `u_core.pc_fetch`, `u_core.instruction`, `u_core.instruction_pc`, `u_core.prediction_fetch` | Which instruction is being fetched, and whether fetch predicts a taken branch |
| Decode/execute | `u_core.pc_dec`, `u_core.instruction_dec`, `u_core.operands_fwd.op_a/op_b`, `u_core.alu_result_exe.alu_out`, `u_core.alu_result_exe.branch_taken` | Operands and result of the instruction in execute |
| Hazards | `u_core.pipeline_stall`, `u_core.load_use_stall`, `u_core.branch_redirect`, `u_core.memory_stall`, `u_core.mul_busy` | Why a bubble or stall happened |
| Data port | `data_mem_req_o`, `data_mem_wen_o`, `data_mem_ren_o`, `data_mem_addr_o`, `data_mem_wdata_o`, `data_mem_wstrb_o`, `data_mem_rdata_i` | Every load and store |
| Retirement | `trace.valid`, `trace.pc`, `trace.insn`, `trace.rd_addr`, `trace.rd_wdata`, `trace.mem_*` | The same data as the `+trace` log, as signals |
| Register file | `u_core.u_core_decoder.u_core_regfile.*` | Register contents |

To list every recorded signal: `python3 scripts/vcd_translate.py --vcd emulator/trace.vcd --list-signals`.

### Decode instructions and ASCII in the waveform

[scripts/vcd_translate.py](../scripts/vcd_translate.py) turns raw values into text: RISC-V
instructions, register names, signed/unsigned numbers or ASCII.

In GTKWave: right-click a signal, **Data Format > Translate Filter Process > Enable and Select**,
**Add Filter to List**, pick `scripts/vcd_translate.py` (it must be executable: `chmod +x
scripts/vcd_translate.py`), and select it. Apply it to `u_core.instruction`, `u_core.instruction_dec`
or `trace.insn` to read `sb a4, 0(a3)` instead of `00e68023`. The filter takes `--mode
instruction|hex|unsigned|signed|ascii|register`.

### Without a GUI: query the VCD from the shell

```bash
python3 scripts/vcd_translate.py --vcd emulator/trace.vcd \
    --signal TOP.auriga_harness.u_core.instruction --mode instruction
```

```
130   00001100010000000000011110010011   addi a5, zero, 196
140   00000100100000000000011100010011   addi a4, zero, 72
150   00000000000000000001011010110111   lui a3, 0x00001
160   00000000111001101000000000100011   sb a4, 0(a3)
```

Columns are time, raw value and decoded text. Decode the data written by the program as text:

```bash
python3 scripts/vcd_translate.py --vcd emulator/trace.vcd \
    --signal TOP.auriga_harness.data_mem_wdata_o --mode ascii
# 180   ...01001000   'H...'     250   ...01100101   'e...'
```

### Worked example: follow one instruction

Using `hello_world_ld.mem` (run `make -C emulator run SIM_ARGS="+max_cycles=40"` first):

1. The core leaves reset at t = 130 (`arst_ni` goes high) and `u_core.instruction` shows
   `addi a5, zero, 196` (the pointer to the string "Hello World!").
2. At t = 160 `u_core.instruction` shows `sb a4, 0(a3)`. This is the store of `H`.
3. At t = 180, two cycles later, the same store is on the data port: `data_mem_req_o` and
   `data_mem_wen_o` are 1, `data_mem_addr_o` = `0x00001000`, `data_mem_wdata_o` = `0x48`,
   `data_mem_wstrb_o` = `0001`.
4. In the `+trace` log the same instruction appears as `[cycle 8] pc=0000000c ... store [00001000]<=00000048`.

Typical questions and where to look:

| Question | Look at |
|----------|---------|
| Where does the program go wrong? | Compare `+trace` with `objdump -d`; the first line that differs is the bug |
| Why is an instruction delayed? | `load_use_stall`, `branch_redirect`, `memory_stall`, `mul_busy` around that time |
| Why is a register wrong? | `u_core.operands_fwd` (forwarded operands) in execute, and `trace.rd_addr`/`trace.rd_wdata` at retirement |
| Did the store reach memory? | `data_mem_wen_o` with `data_mem_wstrb_o` and `data_mem_addr_o` |
| Did it trap? | `trace.trap` and `trace.cause` (or `TRAP cause=` in the log); `pc` goes to `TRAP_ADDR` (0 by default) |

### Keep waveforms small

Long runs make large VCD files. Use `+max_cycles` to limit the run, or build with FST
(`sudo apt install liblz4-dev`, then `make -C emulator clean build TRACE_TYPE=FST`) and open
`emulator/trace.fst`. `--trace-max-array` is not enabled, so the memory arrays are not dumped.

## 7. Make targets

Run from `emulator/` (or `make -C emulator <target>`):

| Target | Action |
|--------|--------|
| `make` / `make all` | `build` then `run` with the default program |
| `make compile` | Verilate the RTL and harness into `obj_dir/` |
| `make build` | Compile the C++ model and produce `./Vauriga` |
| `make run` | Run `./Vauriga $(SIM_ARGS)` |
| `make smoke` / `make test` | Build, then run with `+riscv_smoke` |
| `make wave` | Open `trace.vcd`/`trace.fst` in GTKWave |
| `make clean` | Remove `obj_dir/`, `Vauriga` and the trace files |
| `make help` | Show usage |

Software side (`make -C sw/simple <target>`): `all`, `mem_ld`, `core_smoke.mem`, `soc_smoke.mem`,
`soc_irq.mem`, `bench`, `run_smoke`, `run_ld`, `run_soc_smoke`, `run_soc_irq`, `analyze_ld`, `clean`.
`run_soc_smoke` and `run_soc_irq` run the SoC testbench, not this emulator.

## 8. Troubleshooting

| Symptom | Cause and fix |
|---------|---------------|
| `$readmem file not found` | The `.mem` file was not built (they are git-ignored) or the path is wrong. Run `make -C sw/simple <name>.mem`; paths are relative to `emulator/`. |
| `TRAP cause=2` at `pc=00000000` | Empty program memory (see above) or the program jumped to unmapped code |
| `RISCV_SMOKE_FAIL: timed out` | The program never stored to `0x1000`; check the `.mem` file and `+max_cycles` |
| `FST tracing needs lz4.h` | Install `liblz4-dev`, or ignore: the build falls back to VCD |
| `riscv64-unknown-elf-gcc: not found` | Install `gcc-riscv64-unknown-elf` and `binutils-riscv64-unknown-elf` |
| Illegal instruction on a `c.` opcode or `csr` in the trace | Built with the wrong `-march`. The core has no compressed instructions; use `rv32im_zicsr` or the Makefile |
| Garbage in uninitialised globals | `.bss` is not cleared by the shared startup and `0x1004..0x1010` are pre-loaded; initialise variables explicitly |
| Program larger than the memory | The default is 4 KB per memory; build the emulator and program with `MEM_KB=<n>` (see `sw/benchmarks`) |
| Changed RTL or harness but nothing changed | Run `make -C emulator build`; `make run` alone does not rebuild |

## Files

| File | Purpose |
|------|---------|
| [harness.sv](harness.sv) | Core wrapper, memory models, smoke check, retirement log |
| [src/auriga.cpp](src/auriga.cpp) | Verilator driver: clock, reset, waveform dump |
| [Makefile](Makefile) | Build, run, wave targets |
| `harness.sv-`, `src/auriga.cpp_old` | Old backup copies, not used by the build |
