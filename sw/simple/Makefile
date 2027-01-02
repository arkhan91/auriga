#!/usr/bin/env make
# Makefile for Auriga RV32IM Software
# 
# Targets:
#   make hello_simple   - Compile hello_world.c (simple approach, no linker script)
#   make hello_ld       - Compile hello_world_ld.c with linker script
#   make all            - Build both
#   make run_simple     - Compile and run simple version
#   make run_ld         - Compile and run linker script version
#   make clean          - Remove generated files

CROSS_COMPILE ?= riscv64-unknown-elf-
HEX2MEM ?= ../../scripts/hex_to_mem.py
CC = $(CROSS_COMPILE)gcc
OBJCOPY = $(CROSS_COMPILE)objcopy
OBJDUMP = $(CROSS_COMPILE)objdump

# The ISA follows the core profile the software runs on (scripts/core_profiles.py):
#   make CORE_PROFILE=smallest|small|medium|performance|full [CORE_RV32E=1]
# The default is the SoC default, the performance profile (RV32IM + Zicsr). The core has
# no compressed-instruction support. The smallest profile has no CSRs, so the programs
# that need them (soc_irq, benchmarks using counters) do not build for it.
CORE_PROFILE ?= performance
CORE_RV32E ?= 0
PYTHON ?= python3
CORE_ISA := $(shell $(PYTHON) ../../scripts/core_profiles.py $(CORE_PROFILE) $(if $(filter 1,$(CORE_RV32E)),--rv32e) --march)
CFLAGS = $(CORE_ISA) -O2
CFLAGS += -ffreestanding -nostdlib -Wall -Wextra

# Simple approach flags (no linker script, just freestanding)
CFLAGS_SIMPLE = $(CFLAGS)

# Linker scripts and start-up code are generated for the hardware memories by
# tools/swgen/gen_linker.py. The sizes follow the simulation profile unless the
# AURIGA_* variables (or LD_ARGS, e.g. LD_ARGS=--profile=fpga) say otherwise.
LD_DIR ?= build/ld
GEN_LD := ../../tools/swgen/gen_linker.py
RAM_LD := $(LD_DIR)/ram.ld
TCM_LD := $(LD_DIR)/tcm.ld
CRT0 := $(LD_DIR)/crt0.S

# Linker script approach flags
CFLAGS_LD = $(CFLAGS) -T$(RAM_LD)
LDFLAGS_LD = -T$(RAM_LD) -nodefaultlibs

# ============================================
# Default target
# ============================================
.PHONY: all clean run_simple run_ld run_smoke run_soc_smoke run_soc_irq run_soc_tcm help check_toolchain bench ld

all: check_toolchain hello_simple hello_ld
	@echo "✓ Build complete"
	@echo "  - hello_world.elf (simple approach)"
	@echo "  - hello_world_ld.elf (linker script approach)"

ld: $(RAM_LD) $(TCM_LD) $(CRT0)

# Regenerated only when the content changes, so make relinks only then.
$(RAM_LD): FORCE
	@$(PYTHON) $(GEN_LD) --out-dir $(LD_DIR) $(LD_ARGS)

$(TCM_LD) $(CRT0): $(RAM_LD) ;

.PHONY: FORCE
FORCE:

help:
	@echo "Auriga RV32IM Software Build"
	@echo "Targets:"
	@echo "  make all           - Build both approaches"
	@echo "  make hello_simple  - Compile simple version"
	@echo "  make hello_ld      - Compile with linker script"
	@echo "  make run_simple    - Build and run simple on emulator"
	@echo "  make run_ld        - Build and run linker script on emulator"
	@echo "  make run_smoke     - Check an RV32I C program in the emulator"
	@echo "  make run_soc_smoke - Build and run the integrated SoC peripheral/DMA firmware"
	@echo "  make run_soc_irq   - Build and run the SoC interrupt firmware"
	@echo "  make run_soc_tcm   - Build and run the core-local ITCM/DTCM firmware"
	@echo "  make mem_simple    - Generate .mem file (simple)"
	@echo "  make mem_ld        - Generate .mem file (linker script)"
	@echo "  make bench         - Build the core_benchmark, core_perf_params, drystone_nostd and sum_demo .mem files"
	@echo "  make analyze_simple - Show ELF details (simple)"
	@echo "  make analyze_ld    - Show ELF details (linker script)"
	@echo "  make clean         - Remove all generated files"

check_toolchain:
	@command -v $(CC) >/dev/null || { echo "Missing $(CC); install gcc-riscv64-unknown-elf and binutils-riscv64-unknown-elf"; exit 1; }
	@command -v $(OBJCOPY) >/dev/null || { echo "Missing $(OBJCOPY); install binutils-riscv64-unknown-elf"; exit 1; }
	@command -v $(OBJDUMP) >/dev/null || { echo "Missing $(OBJDUMP); install binutils-riscv64-unknown-elf"; exit 1; }
	@echo "Using RISC-V toolchain: $$($(CC) --version | head -1)"

# ============================================
# Simple Approach (no linker script)
# ============================================

hello_world.elf: hello_world.c | check_toolchain
	@echo "[SIMPLE] Compiling hello_world.c..."
	$(CC) $(CFLAGS_SIMPLE) -o $@ $<

hello_simple: hello_world.elf
	@echo "✓ Simple version compiled: $<"

hello_world.bin: hello_world.elf
	@echo "[SIMPLE] Converting to binary..."
	$(OBJCOPY) -O binary $< $@

hello_world.mem: hello_world.bin $(HEX2MEM)
	@echo "[SIMPLE] Generating .mem file..."
	python3 $(HEX2MEM) $< $@

mem_simple: check_toolchain hello_world.mem
	@echo "✓ Memory file: $(lastword $^)"

analyze_simple: hello_world.elf
	@echo "[SIMPLE] ELF Analysis:"
	@$(OBJDUMP) -h $< | grep -E "Idx|text|data|rodata|bss"
	@echo ""
	@echo "[SIMPLE] Entry point:"
	@$(OBJDUMP) -f $< | grep "start"
	@echo ""
	@echo "[SIMPLE] Disassembly (first 10 instructions):"
	@$(OBJDUMP) -d $< | head -20

# ============================================
# Linker Script Approach
# ============================================

hello_world_ld.elf: hello_world_ld.c $(RAM_LD) | check_toolchain
	@echo "[LINKER] Compiling hello_world_ld.c with ram.ld..."
	$(CC) $(CFLAGS_LD) -o $@ hello_world_ld.c

hello_ld: hello_world_ld.elf
	@echo "✓ Linker script version compiled: $<"

hello_world_ld.bin: hello_world_ld.elf
	@echo "[LINKER] Converting to binary..."
	$(OBJCOPY) -O binary $< $@

hello_world_ld.mem: hello_world_ld.bin $(HEX2MEM)
	@echo "[LINKER] Generating .mem file..."
	python3 $(HEX2MEM) $< $@

mem_ld: check_toolchain hello_world_ld.mem
	@echo "✓ Memory file: $(lastword $^)"

core_smoke.elf: core_smoke.c $(CRT0) $(RAM_LD) | check_toolchain
	@echo "[SMOKE] Building RV32I core test..."
	$(CC) $(CFLAGS_LD) -march=rv32i -o $@ $(CRT0) core_smoke.c

core_smoke.bin: core_smoke.elf
	$(OBJCOPY) -O binary $< $@

core_smoke.mem: core_smoke.bin $(HEX2MEM)
	python3 $(HEX2MEM) $< $@

soc_smoke.elf: auriga_soc_smoke.c $(CRT0) $(RAM_LD) ../include/auriga_soc_regs.h | check_toolchain
	@echo "[SMOKE] Building integrated SoC test..."
	$(CC) $(CFLAGS_LD) -march=rv32i -I../include -o $@ $(CRT0) auriga_soc_smoke.c

soc_smoke.bin: soc_smoke.elf
	$(OBJCOPY) -O binary $< $@

soc_smoke.mem: soc_smoke.bin $(HEX2MEM)
	python3 $(HEX2MEM) $< $@

# Interrupt firmware: needs the CSR instructions (Zicsr) and the M extension; the
# core has no compressed instructions, so -march must not include C.
soc_irq.elf: auriga_soc_irq.c $(CRT0) $(RAM_LD) ../include/auriga_soc_regs.h | check_toolchain
	@echo "[IRQ] Building SoC interrupt firmware..."
	$(CC) $(CFLAGS_LD) -I../include -o $@ $(CRT0) auriga_soc_irq.c

soc_irq.bin: soc_irq.elf
	$(OBJCOPY) -O binary $< $@

soc_irq.mem: soc_irq.bin $(HEX2MEM)
	python3 $(HEX2MEM) $< $@

# Core-local TCM firmware: code linked for the ITCM is stored in the ROM image and copied
# at start-up (tcm.ld). Needs Zicsr for the cycle counter.
soc_tcm.elf: auriga_soc_tcm.c $(CRT0) $(TCM_LD) ../include/auriga_soc_regs.h | check_toolchain
	@echo "[TCM] Building core-local TCM firmware..."
	$(CC) $(CFLAGS) -mno-relax -T$(TCM_LD) -I../include -o $@ $(CRT0) auriga_soc_tcm.c

soc_tcm.bin: soc_tcm.elf
	$(OBJCOPY) -O binary $< $@

soc_tcm.mem: soc_tcm.bin $(HEX2MEM)
	python3 $(HEX2MEM) $< $@

# Program the debugger loads into the ITCM (tb_auriga_soc_tcm_debug.sv); linked at the ITCM base.
tcm_prog.elf: auriga_soc_tcm_prog.c ../include/auriga_soc_regs.h | check_toolchain
	$(CC) $(CFLAGS) -mno-relax -nostartfiles -Wl,-Ttext=0x10000000 -I../include -o $@ $<

tcm_prog.bin: tcm_prog.elf
	$(OBJCOPY) -O binary $< $@

tcm_prog.mem: tcm_prog.bin $(HEX2MEM)
	python3 $(HEX2MEM) $< $@

run_soc_smoke: check_toolchain soc_smoke.mem
	$(MAKE) -C ../../hw/system/verilator_tb soc-smoke

run_soc_irq: check_toolchain soc_irq.mem
	$(MAKE) -C ../../hw/system/verilator_tb soc-irq

run_soc_tcm: check_toolchain soc_tcm.mem
	$(MAKE) -C ../../hw/system/verilator_tb soc-tcm

run_smoke: check_toolchain core_smoke.mem
	$(MAKE) -C ../../emulator clean all SIM_ARGS=+riscv_smoke

# Benchmarks and demos share the generated start-up (crt0.S) and ram.ld.
# Run one with: make -C ../../emulator run SIM_ARGS="+mem=../sw/simple/<name>.mem +max_cycles=5000"
BENCHMARKS = core_benchmark core_perf_params drystone_nostd sum_demo

$(addsuffix .elf,$(BENCHMARKS)): %.elf: %.c $(CRT0) $(RAM_LD) | check_toolchain
	$(CC) $(CFLAGS_LD) -o $@ $(CRT0) $*.c

$(addsuffix .bin,$(BENCHMARKS)): %.bin: %.elf
	$(OBJCOPY) -O binary $< $@

$(addsuffix .mem,$(BENCHMARKS)): %.mem: %.bin $(HEX2MEM)
	python3 $(HEX2MEM) $< $@

bench: $(addsuffix .mem,$(BENCHMARKS))
	@echo "✓ Benchmark memory files: $(addsuffix .mem,$(BENCHMARKS))"

analyze_ld: hello_world_ld.elf
	@echo "[LINKER] ELF Analysis:"
	@$(OBJDUMP) -h $< | grep -E "Idx|text|data|rodata|bss"
	@echo ""
	@echo "[LINKER] Entry point:"
	@$(OBJDUMP) -f $< | grep "start"
	@echo ""
	@echo "[LINKER] Disassembly (first 10 instructions):"
	@$(OBJDUMP) -d $< | head -20

# ============================================
# Run on Emulator
# ============================================

run_simple: hello_simple mem_simple
	@echo "[SIMPLE] The emulator harness currently loads the linker-script image; use run_ld."

run_ld: check_toolchain hello_ld mem_ld
	$(MAKE) -C ../../emulator clean all

# ============================================
# Cleanup
# ============================================

clean:
	@echo "Cleaning..."
	rm -f hello_world.elf hello_world.bin hello_world.mem
	rm -f hello_world_ld.elf hello_world_ld.bin hello_world_ld.mem
	rm -f core_smoke.elf core_smoke.bin core_smoke.mem
	rm -f soc_smoke.elf soc_smoke.bin soc_smoke.mem
	rm -f soc_irq.elf soc_irq.bin soc_irq.mem
	rm -f soc_tcm.elf soc_tcm.bin soc_tcm.mem
	rm -f tcm_prog.elf tcm_prog.bin tcm_prog.mem
	rm -f $(foreach b,$(BENCHMARKS),$(b).elf $(b).bin $(b).mem)
	rm -rf $(LD_DIR)
	@echo "✓ Clean complete"

# ============================================
# Comparison target
# ============================================

.PHONY: compare
compare: analyze_simple analyze_ld
	@echo ""
	@echo "================================"
	@echo "COMPARISON SUMMARY"
	@echo "================================"
	@wc -c hello_world.elf hello_world_ld.elf
	@echo ""
	@echo "Simple approach:   hello_world.elf"
	@echo "Linker approach:   hello_world_ld.elf"
	@echo ""
	@echo "Use 'make analyze_simple' or 'make analyze_ld' for detailed ELF info"

.PHONY: hello_simple hello_ld mem_simple mem_ld analyze_simple analyze_ld
