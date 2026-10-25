VERILATOR ?= verilator
BUILD_DIR := build
RTL_DIR := ../rtl
DEBUG_RTL := ../../debug/jtag/rtl
TL_RTL := ../../interconnects/tilelink/rtl
CORE_RTL := ../../core/rtl
RAM_RTL := ../../memory/ram/rtl
SMOKE_MEM := ../../../sw/simple/core_smoke.mem

.PHONY: all test clean jtag-debug-test

all: test

test: $(BUILD_DIR)/Vtb_auriga_cru soc-smoke jtag-debug-test
	cd $(BUILD_DIR) && ./Vtb_auriga_cru

jtag-debug-test: $(BUILD_DIR)/jtag_debug/Vtb_auriga_jtag_debug
	cd $(BUILD_DIR)/jtag_debug && ./Vtb_auriga_jtag_debug

$(BUILD_DIR)/jtag_debug/Vtb_auriga_jtag_debug: \
		../../debug/jtag/tb/tb_auriga_jtag_debug.sv \
		$(CORE_RTL)/core_pkg.sv $(CORE_RTL)/core_regfile.sv \
		$(CORE_RTL)/alu.sv $(CORE_RTL)/core_decoder_rv32m.sv \
		$(CORE_RTL)/core_execution.sv $(CORE_RTL)/core_fetch.sv \
		$(CORE_RTL)/BranchPredictionUnit.sv $(CORE_RTL)/core_mem.sv \
		$(CORE_RTL)/core_writeback.sv $(CORE_RTL)/forwarding_unit.sv \
		$(CORE_RTL)/hazard_detection_unit.sv $(CORE_RTL)/mul_div_unit.sv \
		$(CORE_RTL)/csr_unit.sv $(CORE_RTL)/core.sv \
		$(DEBUG_RTL)/riscv_debug_tap.sv \
		$(DEBUG_RTL)/riscv_debug_module.sv \
		$(DEBUG_RTL)/auriga_jtag_debug.sv
	mkdir -p $(BUILD_DIR)/jtag_debug
	$(VERILATOR) --binary --timing --trace --timescale 1ns/1ps \
		-Wno-fatal --top-module tb_auriga_jtag_debug \
		-Mdir $(BUILD_DIR)/jtag_debug \
		$(CORE_RTL)/core_pkg.sv $(CORE_RTL)/core_regfile.sv \
		$(CORE_RTL)/alu.sv $(CORE_RTL)/core_decoder_rv32m.sv \
		$(CORE_RTL)/core_execution.sv $(CORE_RTL)/core_fetch.sv \
		$(CORE_RTL)/BranchPredictionUnit.sv $(CORE_RTL)/core_mem.sv \
		$(CORE_RTL)/core_writeback.sv $(CORE_RTL)/forwarding_unit.sv \
		$(CORE_RTL)/hazard_detection_unit.sv $(CORE_RTL)/mul_div_unit.sv \
		$(CORE_RTL)/csr_unit.sv $(CORE_RTL)/core.sv \
		$(DEBUG_RTL)/riscv_debug_tap.sv \
		$(DEBUG_RTL)/riscv_debug_module.sv \
		$(DEBUG_RTL)/auriga_jtag_debug.sv \
		../../debug/jtag/tb/tb_auriga_jtag_debug.sv

soc-smoke: $(BUILD_DIR)/soc_smoke/Vtb_auriga_soc_smoke $(SMOKE_MEM)
	cd $(BUILD_DIR)/soc_smoke && ./Vtb_auriga_soc_smoke \
		+firmware=$(abspath $(SMOKE_MEM))

$(BUILD_DIR)/Vtb_auriga_cru: ../tb/tb_auriga_cru.sv \
		$(RTL_DIR)/auriga_cru.sv $(TL_RTL)/tlul_pkg.sv
	mkdir -p $(BUILD_DIR)
	$(VERILATOR) --binary --timing --trace --timescale 1ns/1ps \
		-Wno-fatal --top-module tb_auriga_cru -Mdir $(BUILD_DIR) \
		$(TL_RTL)/tlul_pkg.sv $(RTL_DIR)/auriga_cru.sv \
		../tb/tb_auriga_cru.sv

$(BUILD_DIR)/soc_smoke/Vtb_auriga_soc_smoke: ../tb/tb_auriga_soc_smoke.sv \
		$(RTL_DIR)/auriga_cru.sv $(RTL_DIR)/auriga_tlul_soc.sv \
		$(DEBUG_RTL)/riscv_debug_tap.sv \
		$(DEBUG_RTL)/riscv_debug_module.sv \
		$(DEBUG_RTL)/auriga_jtag_debug.sv \
		$(TL_RTL)/tlul_pkg.sv $(TL_RTL)/tlul_interconnect.sv \
		$(TL_RTL)/tlul_core_bridge.sv $(RAM_RTL)/tlul_ram.sv \
		../../memory/cache/rtl/tlul_cache.sv \
		$(CORE_RTL)/core_pkg.sv $(CORE_RTL)/core_regfile.sv \
		$(CORE_RTL)/alu.sv $(CORE_RTL)/core_decoder_rv32m.sv \
		$(CORE_RTL)/core_execution.sv $(CORE_RTL)/core_fetch.sv \
		$(CORE_RTL)/BranchPredictionUnit.sv $(CORE_RTL)/core_mem.sv \
		$(CORE_RTL)/core_writeback.sv $(CORE_RTL)/forwarding_unit.sv \
		$(CORE_RTL)/hazard_detection_unit.sv $(CORE_RTL)/mul_div_unit.sv \
		$(CORE_RTL)/csr_unit.sv $(CORE_RTL)/core.sv
	mkdir -p $(BUILD_DIR)
	$(VERILATOR) --binary --timing --trace --timescale 1ns/1ps \
		-Wno-fatal --top-module tb_auriga_soc_smoke -Mdir $(BUILD_DIR)/soc_smoke \
		$(TL_RTL)/tlul_pkg.sv $(TL_RTL)/tlul_interconnect.sv \
		$(TL_RTL)/tlul_core_bridge.sv $(RAM_RTL)/tlul_ram.sv \
		../../memory/cache/rtl/tlul_cache.sv \
		$(CORE_RTL)/core_pkg.sv $(CORE_RTL)/core_regfile.sv \
		$(CORE_RTL)/alu.sv $(CORE_RTL)/core_decoder_rv32m.sv \
		$(CORE_RTL)/core_execution.sv $(CORE_RTL)/core_fetch.sv \
		$(CORE_RTL)/BranchPredictionUnit.sv $(CORE_RTL)/core_mem.sv \
		$(CORE_RTL)/core_writeback.sv $(CORE_RTL)/forwarding_unit.sv \
		$(CORE_RTL)/hazard_detection_unit.sv $(CORE_RTL)/mul_div_unit.sv \
		$(CORE_RTL)/csr_unit.sv $(CORE_RTL)/core.sv \
		$(DEBUG_RTL)/riscv_debug_tap.sv \
		$(DEBUG_RTL)/riscv_debug_module.sv \
		$(DEBUG_RTL)/auriga_jtag_debug.sv \
		$(RTL_DIR)/auriga_cru.sv $(RTL_DIR)/auriga_tlul_soc.sv \
		../tb/tb_auriga_soc_smoke.sv

$(SMOKE_MEM):
	$(MAKE) -C ../../../sw/simple core_smoke.mem

clean:
	rm -rf $(BUILD_DIR)
