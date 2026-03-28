#!/usr/bin/env make
# Makefile for Auriga RV32IMC Software
# 
# Targets:
#   make hello_simple   - Compile hello_world.c (simple approach, no linker script)
#   make hello_ld       - Compile hello_world_ld.c with linker script
#   make all            - Build both
#   make run_simple     - Compile and run simple version
#   make run_ld         - Compile and run linker script version
#   make clean          - Remove generated files

CROSS_COMPILE = riscv64-unknown-elf-
CC = $(CROSS_COMPILE)gcc
OBJCOPY = $(CROSS_COMPILE)objcopy
OBJDUMP = $(CROSS_COMPILE)objdump

# Compilation flags for RV32IMC
CFLAGS = -march=rv32imc -mabi=ilp32 -O2
CFLAGS += -ffreestanding -nostdlib -Wall -Wextra

# Simple approach flags (no linker script, just freestanding)
CFLAGS_SIMPLE = $(CFLAGS)

# Linker script approach flags
CFLAGS_LD = $(CFLAGS) -Tlink.ld
LDFLAGS_LD = -Tlink.ld -nodefaultlibs

# ============================================
# Default target
# ============================================
.PHONY: all clean run_simple run_ld help

all: hello_simple hello_ld
	@echo "✓ Build complete"
	@echo "  - hello_world.elf (simple approach)"
	@echo "  - hello_world_ld.elf (linker script approach)"

help:
	@echo "Auriga RV32IMC Software Build"
	@echo "Targets:"
	@echo "  make all           - Build both approaches"
	@echo "  make hello_simple  - Compile simple version"
	@echo "  make hello_ld      - Compile with linker script"
	@echo "  make run_simple    - Build and run simple on emulator"
	@echo "  make run_ld        - Build and run linker script on emulator"
	@echo "  make mem_simple    - Generate .mem file (simple)"
	@echo "  make mem_ld        - Generate .mem file (linker script)"
	@echo "  make analyze_simple - Show ELF details (simple)"
	@echo "  make analyze_ld    - Show ELF details (linker script)"
	@echo "  make clean         - Remove all generated files"

# ============================================
# Simple Approach (no linker script)
# ============================================

hello_world.elf: hello_world.c
	@echo "[SIMPLE] Compiling hello_world.c..."
	$(CC) $(CFLAGS_SIMPLE) -o $@ $<

hello_simple: hello_world.elf
	@echo "✓ Simple version compiled: $<"

hello_world.bin: hello_world.elf
	@echo "[SIMPLE] Converting to binary..."
	$(OBJCOPY) -O binary $< $@

hello_world.mem: hello_world.bin
	@echo "[SIMPLE] Generating .mem file..."
	python3 ../../hex_to_mem.py $< $@

mem_simple: hello_world.mem
	@echo "✓ Memory file: $<"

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

hello_world_ld.elf: hello_world_ld.c link.ld
	@echo "[LINKER] Compiling hello_world_ld.c with link.ld..."
	$(CC) $(CFLAGS_LD) -o $@ hello_world_ld.c

hello_ld: hello_world_ld.elf
	@echo "✓ Linker script version compiled: $<"

hello_world_ld.bin: hello_world_ld.elf
	@echo "[LINKER] Converting to binary..."
	$(OBJCOPY) -O binary $< $@

hello_world_ld.mem: hello_world_ld.bin
	@echo "[LINKER] Generating .mem file..."
	python3 ../../hex_to_mem.py $< $@

mem_ld: hello_world_ld.mem
	@echo "✓ Memory file: $<"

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
# Run on Emulator (requires updating harness)
# ============================================

run_simple: hello_simple mem_simple
	@echo "[SIMPLE] Ready to run on emulator"
	@echo "  .mem file: hello_world.mem"
	@echo "  Update emulator harness to load this file"

run_ld: hello_ld mem_ld
	@echo "[LINKER] Ready to run on emulator"
	@echo "  .mem file: hello_world_ld.mem"
	@echo "  Update emulator harness to load this file"

# ============================================
# Cleanup
# ============================================

clean:
	@echo "Cleaning..."
	rm -f hello_world.elf hello_world.bin hello_world.mem
	rm -f hello_world_ld.elf hello_world_ld.bin hello_world_ld.mem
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
