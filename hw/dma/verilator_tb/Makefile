# DMA test. Run from this directory or with
#   make -C hw/dma/verilator_tb test
# RTL comes from the filelists next to each block.
VERILATOR ?= verilator
BUILD_DIR := build
HW := ../..
VFLAGS := --binary --timing --trace --timescale 1ns/1ps -Wno-fatal

.PHONY: all test clean

all: test

test:
	mkdir -p $(BUILD_DIR)/tb_tlul_dma
	$(VERILATOR) $(VFLAGS) --top-module tb_tlul_dma -Mdir $(BUILD_DIR)/tb_tlul_dma \
		-F $(HW)/interconnects/tilelink/tilelink.f -F $(HW)/memory/memory.f \
		-F $(HW)/memory/memory_sim.f -F $(HW)/dma/dma.f ../tb/tb_tlul_dma.sv
	cd $(BUILD_DIR)/tb_tlul_dma && ./Vtb_tlul_dma

clean:
	rm -rf $(BUILD_DIR)
