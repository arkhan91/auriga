VERILATOR ?= verilator
BUILD_DIR := build
TILELINK_DIR := ../..
TL_RTL := $(TILELINK_DIR)/interconnects/tilelink/rtl
RAM_RTL := $(TILELINK_DIR)/memory/ram/rtl
TCM_RTL := $(TILELINK_DIR)/memory/tcm/rtl
CACHE_RTL := $(TILELINK_DIR)/memory/cache/rtl
PERIPH_RTL := $(TILELINK_DIR)/peripherals
TESTS := tb_tlul_memory tb_tlul_interconnect tb_tlul_core_bridge

.PHONY: all test clean $(TESTS)

all: test

test: $(TESTS)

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
