#!/usr/bin/env make
# SPDX-License-Identifier: Apache-2.0
# Copyright (c) 2026 arkhan91
# Benchmarks for the Auriga core (see README.md in this directory).
#
#   make all                 build every kernel for the emulator
#   make run BENCH=qsort     build and run one kernel, print BENCH_PASS cycles/instret
#   make report              run every kernel, print a table
#   make host-check          run the kernels natively to verify the expected checksums
#   make coremark            fetch CoreMark, build it with the Auriga port (MEM_KB >= 32)
#   make MEM_KB=32 ...       use bigger memories (rebuild the emulator with the same MEM_KB)

CROSS_COMPILE ?= riscv64-unknown-elf-
CC       = $(CROSS_COMPILE)gcc
OBJCOPY  = $(CROSS_COMPILE)objcopy
OBJDUMP  = $(CROSS_COMPILE)objdump
SIZE     = $(CROSS_COMPILE)size
PYTHON  ?= python3
HEX2MEM  = ../../scripts/hex_to_mem.py

# The ISA follows the core profile (scripts/core_profiles.py). The benchmarks read
# mcycle/minstret, so the profile needs Zicsr (everything except "smallest").
CORE_PROFILE ?= performance
CORE_ISA := $(shell $(PYTHON) ../../scripts/core_profiles.py $(CORE_PROFILE) --march)
OPT ?= -O2

# Memory sizes: program memory at 0 and data memory at MEM_KB*1024, MEM_KB KiB each.
# Must match the emulator build (make -C ../../emulator build MEM_KB=...).
MEM_KB    ?= 4
MEM_BYTES := $(shell expr $(MEM_KB) \* 1024)
MEM_WORDS := $(shell expr $(MEM_KB) \* 256)
BUILD     := build/$(MEM_KB)k

CFLAGS = $(CORE_ISA) $(OPT) -ffreestanding -nostdlib -mno-relax -Wall -Wextra \
         -DDMEM_BASE=$(MEM_BYTES)u -I.
LDFLAGS = -T$(BUILD)/bench.ld -Wl,--no-relax -Wl,--gc-sections -nostartfiles

KERNELS := vvadd memcpy median qsort rsort towers matmul crc32 sieve fib listwalk muldiv
MEMS    := $(addprefix $(BUILD)/,$(addsuffix .mem,$(KERNELS)))

BENCH ?= qsort
MAX_CYCLES ?= 2000000

.PHONY: all run report host-check emulator size clean coremark help
.SECONDARY:

all: $(MEMS)

help:
	@echo "make all | run BENCH=<kernel> | report | host-check | size | coremark | clean"
	@echo "kernels: $(KERNELS)"
	@echo "options: MEM_KB=<n> CORE_PROFILE=<name> OPT=<flags> MAX_CYCLES=<n>"

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/bench.ld: bench.ld.in Makefile | $(BUILD)
	$(CC) -E -P -x c -DIMEM_SIZE=$(MEM_BYTES) -DDMEM_BASE=$(MEM_BYTES) \
	      -DDMEM_SIZE=$(MEM_BYTES) $< -o $@

$(BUILD)/%.elf: kernels/%.c bench.h bench_crt0.S $(BUILD)/bench.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ bench_crt0.S $<

$(BUILD)/%.bin: $(BUILD)/%.elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/%.mem: $(BUILD)/%.bin $(HEX2MEM)
	$(PYTHON) $(HEX2MEM) $< $@ --words $(MEM_WORDS) > /dev/null

emulator:
	$(MAKE) -C ../../emulator build MEM_KB=$(MEM_KB)

run: $(BUILD)/$(BENCH).mem
	cd ../../emulator && ./Vauriga +bench +mem=$(CURDIR)/$< +max_cycles=$(MAX_CYCLES)

report: all
	$(PYTHON) run_benchmarks.py --build-dir $(BUILD) --max-cycles $(MAX_CYCLES) $(KERNELS)

size: $(addprefix $(BUILD)/,$(addsuffix .elf,$(KERNELS)))
	@$(SIZE) $^

host-check:
	@mkdir -p build/host
	@rc=0; for k in $(KERNELS); do \
	    gcc -O2 -std=c11 -DBENCH_HOST -I. -o build/host/$$k kernels/$$k.c || exit 1; \
	    printf '%-10s ' $$k; ./build/host/$$k || rc=1; \
	done; exit $$rc

coremark:
	./coremark.sh

clean:
	rm -rf build
