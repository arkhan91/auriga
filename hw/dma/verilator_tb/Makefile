VERILATOR ?= verilator
BUILD_DIR := build
TL_RTL := ../../interconnects/tilelink/rtl
DMA_RTL := ../rtl

.PHONY: all test clean

all: test

test: $(BUILD_DIR)/tb_tlul_dma/Vtb_tlul_dma
	cd $(BUILD_DIR)/tb_tlul_dma && ./Vtb_tlul_dma

$(BUILD_DIR)/tb_tlul_dma/Vtb_tlul_dma: \
		../tb/tb_tlul_dma.sv $(DMA_RTL)/tlul_dma.sv \
		$(TL_RTL)/tlul_pkg.sv $(TL_RTL)/tlul_interconnect.sv \
		../../memory/ram/rtl/tlul_ram.sv
	mkdir -p $(BUILD_DIR)/tb_tlul_dma
	$(VERILATOR) --binary --timing --trace --timescale 1ns/1ps \
		-Wno-fatal --top-module tb_tlul_dma \
		-Mdir $(BUILD_DIR)/tb_tlul_dma \
		$(TL_RTL)/tlul_pkg.sv $(TL_RTL)/tlul_interconnect.sv \
		$(DMA_RTL)/tlul_dma.sv \
		../../memory/ram/rtl/tlul_ram.sv \
		../tb/tb_tlul_dma.sv

clean:
	rm -rf $(BUILD_DIR)
