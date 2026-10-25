VERILATOR ?= verilator
PYTHON ?= python3
BUILD_DIR := build
TILELINK_DIR := ../..
TL_RTL := $(TILELINK_DIR)/interconnects/tilelink/rtl
TL_TOOL_DIR := $(TILELINK_DIR)/../tools/tilelink_soc_generator
TL_EXAMPLE_DIR := $(TILELINK_DIR)/interconnects/tilelink/examples
RAM_RTL := $(TILELINK_DIR)/memory/ram/rtl
TCM_RTL := $(TILELINK_DIR)/memory/tcm/rtl
CACHE_RTL := $(TILELINK_DIR)/memory/cache/rtl
PERIPH_RTL := $(TILELINK_DIR)/peripherals
DMA_RTL := $(TILELINK_DIR)/dma/rtl
TESTS := tb_tlul_memory tb_tlul_interconnect tb_tlul_core_bridge tb_tlul_generated_fabric

.PHONY: all test clean $(TESTS) test_tlul_generator

all: test

test: $(TESTS)

test_tlul_generator:
	$(PYTHON) $(TL_TOOL_DIR)/test_generate_tilelink_soc.py

test: test_tlul_generator

$(BUILD_DIR)/auriga_custom_tlul_fabric.sv: \
		$(TL_TOOL_DIR)/generate_tilelink_soc.py \
		$(TL_EXAMPLE_DIR)/auriga_custom_soc.json
	mkdir -p $(BUILD_DIR)
	$(PYTHON) $(TL_TOOL_DIR)/generate_tilelink_soc.py \
		$(TL_EXAMPLE_DIR)/auriga_custom_soc.json --output $@ \
		--driver-header $(BUILD_DIR)/auriga_custom_tilelink_regs.h

$(BUILD_DIR)/tb_tlul_generated_fabric/Vtb_tlul_generated_fabric: \
		../../interconnects/tilelink/tb/tb_tlul_generated_fabric.sv \
		$(BUILD_DIR)/auriga_custom_tlul_fabric.sv \
		$(TL_RTL)/tlul_pkg.sv $(TL_RTL)/tlul_interconnect.sv \
		$(RAM_RTL)/tlul_ram.sv $(DMA_RTL)/tlul_dma.sv
	mkdir -p $(BUILD_DIR)/tb_tlul_generated_fabric
	$(VERILATOR) --binary --timing --trace --timescale 1ns/1ps \
		-Wno-fatal --top-module tb_tlul_generated_fabric \
		-Mdir $(BUILD_DIR)/tb_tlul_generated_fabric \
		$(TL_RTL)/tlul_pkg.sv $(TL_RTL)/tlul_interconnect.sv \
		$(DMA_RTL)/tlul_dma.sv $(BUILD_DIR)/auriga_custom_tlul_fabric.sv \
		$(RAM_RTL)/tlul_ram.sv \
		../../interconnects/tilelink/tb/tb_tlul_generated_fabric.sv

tb_tlul_generated_fabric: $(BUILD_DIR)/tb_tlul_generated_fabric/Vtb_tlul_generated_fabric
	cd $(BUILD_DIR)/tb_tlul_generated_fabric && ./Vtb_tlul_generated_fabric

$(BUILD_DIR)/tb_tlul_memory/Vtb_tlul_memory: ../tb/tb_tlul_memory.sv \
		$(TL_RTL)/tlul_pkg.sv $(RAM_RTL)/tlul_ram.sv \
		$(RAM_RTL)/tlul_rom.sv $(TCM_RTL)/tlul_tcm.sv \
		$(CACHE_RTL)/tlul_cache.sv
	mkdir -p $(BUILD_DIR)/tb_tlul_memory
	$(VERILATOR) --binary --timing --trace --timescale 1ns/1ps \
		-Wno-fatal --top-module tb_tlul_memory \
		-Mdir $(BUILD_DIR)/tb_tlul_memory \
		$(TL_RTL)/tlul_pkg.sv $(RAM_RTL)/tlul_ram.sv \
		$(RAM_RTL)/tlul_rom.sv $(TCM_RTL)/tlul_tcm.sv \
		$(CACHE_RTL)/tlul_cache.sv ../tb/tb_tlul_memory.sv

$(BUILD_DIR)/tb_tlul_interconnect/Vtb_tlul_interconnect: \
		../../interconnects/tilelink/tb/tb_tlul_interconnect.sv \
		$(TL_RTL)/tlul_pkg.sv $(TL_RTL)/tlul_interconnect.sv \
		$(RAM_RTL)/tlul_ram.sv
	mkdir -p $(BUILD_DIR)/tb_tlul_interconnect
	$(VERILATOR) --binary --timing --trace --timescale 1ns/1ps \
		-Wno-fatal --top-module tb_tlul_interconnect \
		-Mdir $(BUILD_DIR)/tb_tlul_interconnect \
		$(TL_RTL)/tlul_pkg.sv $(TL_RTL)/tlul_interconnect.sv \
		$(RAM_RTL)/tlul_ram.sv \
		../../interconnects/tilelink/tb/tb_tlul_interconnect.sv

tb_tlul_memory: $(BUILD_DIR)/tb_tlul_memory/Vtb_tlul_memory
	cd $(BUILD_DIR)/tb_tlul_memory && ./Vtb_tlul_memory

tb_tlul_interconnect: $(BUILD_DIR)/tb_tlul_interconnect/Vtb_tlul_interconnect
	cd $(BUILD_DIR)/tb_tlul_interconnect && ./Vtb_tlul_interconnect

$(BUILD_DIR)/tb_tlul_core_bridge/Vtb_tlul_core_bridge: \
		../../interconnects/tilelink/tb/tb_tlul_core_bridge.sv \
		$(TL_RTL)/tlul_pkg.sv $(TL_RTL)/tlul_core_bridge.sv \
		$(RAM_RTL)/tlul_ram.sv
	mkdir -p $(BUILD_DIR)/tb_tlul_core_bridge
	$(VERILATOR) --binary --timing --trace --timescale 1ns/1ps \
		-Wno-fatal --top-module tb_tlul_core_bridge \
		-Mdir $(BUILD_DIR)/tb_tlul_core_bridge \
		$(TL_RTL)/tlul_pkg.sv $(TL_RTL)/tlul_core_bridge.sv \
		$(RAM_RTL)/tlul_ram.sv \
		../../interconnects/tilelink/tb/tb_tlul_core_bridge.sv

tb_tlul_core_bridge: $(BUILD_DIR)/tb_tlul_core_bridge/Vtb_tlul_core_bridge
	cd $(BUILD_DIR)/tb_tlul_core_bridge && ./Vtb_tlul_core_bridge

clean:
	rm -rf $(BUILD_DIR)
