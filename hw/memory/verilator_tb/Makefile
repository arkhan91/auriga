# Memory and TileLink infrastructure tests. Run from this directory or with
#   make -C hw/memory/verilator_tb <target>
#
# RTL comes from the filelists next to each block (tilelink.f, memory.f,
# memory_sim.f, dma.f). The generated-fabric test also runs the TileLink SoC
# generator and its unit tests.
VERILATOR ?= verilator
PYTHON ?= python3
BUILD_DIR := build
HW := ../..
TL_FILES := -F $(HW)/interconnects/tilelink/tilelink.f
MEM_FILES := -F $(HW)/memory/memory.f -F $(HW)/memory/memory_sim.f
DMA_FILES := -F $(HW)/dma/dma.f
TL_TB := $(HW)/interconnects/tilelink/tb
TL_TOOL_DIR := $(HW)/../tools/tilelink_soc_generator
TL_EXAMPLE_DIR := $(HW)/interconnects/tilelink/examples
VFLAGS := --binary --timing --trace --timescale 1ns/1ps -Wno-fatal

TESTS := tb_tlul_memory tb_auriga_memory_subsystem tb_auriga_core_tcm tb_tlul_interconnect \
	tb_tlul_core_bridge tb_tlul_reg_adapter tb_tlul_generated_fabric

.PHONY: all test clean $(TESTS) test_tlul_generator

all: test

test: $(TESTS) test_tlul_generator

test_tlul_generator:
	$(PYTHON) $(TL_TOOL_DIR)/test_generate_tilelink_soc.py

# build <test> <sources>
define build
	mkdir -p $(BUILD_DIR)/$(1)
	$(VERILATOR) $(VFLAGS) --top-module $(1) -Mdir $(BUILD_DIR)/$(1) $(2)
	cd $(BUILD_DIR)/$(1) && ./V$(1)
endef

tb_tlul_memory:
	$(call build,tb_tlul_memory,$(TL_FILES) $(MEM_FILES) $(HW)/memory/tb/tb_tlul_memory.sv)

tb_auriga_memory_subsystem:
	$(call build,tb_auriga_memory_subsystem,$(TL_FILES) $(MEM_FILES) \
		$(HW)/memory/tb/tb_auriga_memory_subsystem.sv)

tb_auriga_core_tcm:
	$(call build,tb_auriga_core_tcm,$(TL_FILES) $(MEM_FILES) $(HW)/memory/tb/tb_auriga_core_tcm.sv)

tb_tlul_interconnect:
	$(call build,tb_tlul_interconnect,$(TL_FILES) $(MEM_FILES) $(TL_TB)/tb_tlul_interconnect.sv)

tb_tlul_core_bridge:
	$(call build,tb_tlul_core_bridge,$(TL_FILES) $(MEM_FILES) $(TL_TB)/tb_tlul_core_bridge.sv)

tb_tlul_reg_adapter:
	$(call build,tb_tlul_reg_adapter,$(TL_FILES) $(TL_TB)/tb_tlul_reg_adapter.sv)

$(BUILD_DIR)/auriga_custom_tlul_fabric.sv: \
		$(TL_TOOL_DIR)/generate_tilelink_soc.py \
		$(TL_EXAMPLE_DIR)/auriga_custom_soc.json
	mkdir -p $(BUILD_DIR)
	$(PYTHON) $(TL_TOOL_DIR)/generate_tilelink_soc.py \
		$(TL_EXAMPLE_DIR)/auriga_custom_soc.json --output $@ \
		--driver-header $(BUILD_DIR)/auriga_custom_tilelink_regs.h

tb_tlul_generated_fabric: $(BUILD_DIR)/auriga_custom_tlul_fabric.sv
	$(call build,tb_tlul_generated_fabric,$(TL_FILES) $(MEM_FILES) $(DMA_FILES) \
		$(BUILD_DIR)/auriga_custom_tlul_fabric.sv $(TL_TB)/tb_tlul_generated_fabric.sv)

clean:
	rm -rf $(BUILD_DIR)
