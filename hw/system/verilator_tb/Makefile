VERILATOR ?= verilator
BUILD_DIR := build
RTL_DIR := ../rtl
DEBUG_RTL := ../../debug/jtag/rtl
TL_RTL := ../../interconnects/tilelink/rtl
CORE_RTL := ../../core/rtl
RAM_RTL := ../../memory/ram/rtl
AURIGA_RTL := ../../auriga/rtl
AURIGA_TB := ../../auriga/tb
ASIC_WRAPPER_TB := $(AURIGA_TB)/tb_auriga_asic_wrapper.sv
SMOKE_MEM := ../../../sw/simple/core_smoke.mem
WRAPPER_SMOKE_MEM := ../../../sw/simple/soc_wrapper_smoke.mem
SOC_WRAPPER_RTL := \
	$(TL_RTL)/tlul_pkg.sv \
	$(CORE_RTL)/core_pkg.sv \
	$(CORE_RTL)/core_regfile.sv \
	$(CORE_RTL)/alu.sv \
	$(CORE_RTL)/core_decoder_rv32m.sv \
	$(CORE_RTL)/core_execution.sv \
	$(CORE_RTL)/core_fetch.sv \
	$(CORE_RTL)/core_mem.sv \
	$(CORE_RTL)/core_writeback.sv \
	$(CORE_RTL)/forwarding_unit.sv \
	$(CORE_RTL)/hazard_detection_unit.sv \
	$(CORE_RTL)/core_debug_control.sv \
	$(CORE_RTL)/mul_div_unit.sv \
	$(CORE_RTL)/csr_unit.sv \
	$(CORE_RTL)/core.sv \
	$(TL_RTL)/tlul_core_bridge.sv \
	$(TL_RTL)/tlul_interconnect.sv \
	../../memory/cache/rtl/tlul_cache.sv \
	$(DEBUG_RTL)/riscv_debug_tap.sv \
	$(DEBUG_RTL)/riscv_debug_module.sv \
	$(DEBUG_RTL)/auriga_jtag_debug.sv \
	$(RAM_RTL)/tlul_ram.sv \
	$(RAM_RTL)/tlul_rom.sv \
	../../memory/tcm/rtl/tlul_tcm.sv \
	../../peripherals/gpio/rtl/gpio.sv \
	../../peripherals/timer/rtl/timer.sv \
	../../peripherals/uart/rtl/uart_tlul.sv \
	../../peripherals/spi/rtl/spi_master_tlul.sv \
	../../dma/rtl/tlul_dma.sv \
	$(RTL_DIR)/auriga_cru.sv \
	$(RTL_DIR)/auriga_tlul_soc.sv \
	$(AURIGA_RTL)/auriga_soc_wrapper.sv \
	$(AURIGA_RTL)/auriga_pinpads.sv \
	$(AURIGA_RTL)/auriga_asic_wrapper.sv

.PHONY: all test cru-test clean jtag-debug-test wrapper-smoke asic-wrapper-smoke

all: test

test: $(BUILD_DIR)/Vtb_auriga_cru soc-smoke wrapper-smoke asic-wrapper-smoke jtag-debug-test
	cd $(BUILD_DIR) && ./Vtb_auriga_cru

asic-wrapper-smoke: $(BUILD_DIR)/asic_wrapper/Vtb_auriga_asic_wrapper $(WRAPPER_SMOKE_MEM)
	cd $(BUILD_DIR)/asic_wrapper && ./Vtb_auriga_asic_wrapper \
		+firmware=$(abspath $(WRAPPER_SMOKE_MEM))

cru-test: $(BUILD_DIR)/Vtb_auriga_cru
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
		$(CORE_RTL)/hazard_detection_unit.sv \
		$(CORE_RTL)/core_debug_control.sv $(CORE_RTL)/mul_div_unit.sv \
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
		$(CORE_RTL)/hazard_detection_unit.sv \
		$(CORE_RTL)/core_debug_control.sv $(CORE_RTL)/mul_div_unit.sv \
		$(CORE_RTL)/csr_unit.sv $(CORE_RTL)/core.sv \
		$(DEBUG_RTL)/riscv_debug_tap.sv \
		$(DEBUG_RTL)/riscv_debug_module.sv \
		$(DEBUG_RTL)/auriga_jtag_debug.sv \
		../../debug/jtag/tb/tb_auriga_jtag_debug.sv

soc-smoke: $(BUILD_DIR)/soc_smoke/Vtb_auriga_soc_smoke $(SMOKE_MEM)
	cd $(BUILD_DIR)/soc_smoke && ./Vtb_auriga_soc_smoke \
		+firmware=$(abspath $(SMOKE_MEM))

wrapper-smoke: $(BUILD_DIR)/soc_wrapper_smoke/Vtb_auriga_soc_wrapper $(WRAPPER_SMOKE_MEM)
	cd $(BUILD_DIR)/soc_wrapper_smoke && ./Vtb_auriga_soc_wrapper \
		+firmware=$(abspath $(WRAPPER_SMOKE_MEM))

$(WRAPPER_SMOKE_MEM):
	$(MAKE) -C ../../../sw/simple soc_wrapper_smoke.mem

$(BUILD_DIR)/soc_wrapper_smoke/Vtb_auriga_soc_wrapper: \
		$(AURIGA_TB)/tb_auriga_soc_wrapper.sv $(SOC_WRAPPER_RTL)
	mkdir -p $(BUILD_DIR)/soc_wrapper_smoke
	$(VERILATOR) --binary --timing --trace --timescale 1ns/1ps \
		-Wno-fatal --top-module tb_auriga_soc_wrapper \
		-Mdir $(BUILD_DIR)/soc_wrapper_smoke \
		$(SOC_WRAPPER_RTL) $(AURIGA_TB)/tb_auriga_soc_wrapper.sv

$(BUILD_DIR)/asic_wrapper/Vtb_auriga_asic_wrapper: \
		$(ASIC_WRAPPER_TB) $(SOC_WRAPPER_RTL)
	mkdir -p $(BUILD_DIR)/asic_wrapper
	$(VERILATOR) --binary --timing --trace --timescale 1ns/1ps \
		-Wno-fatal --top-module tb_auriga_asic_wrapper \
		-Mdir $(BUILD_DIR)/asic_wrapper \
		$(SOC_WRAPPER_RTL) $(ASIC_WRAPPER_TB)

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
		$(CORE_RTL)/hazard_detection_unit.sv \
		$(CORE_RTL)/core_debug_control.sv $(CORE_RTL)/mul_div_unit.sv \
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
		$(CORE_RTL)/hazard_detection_unit.sv \
		$(CORE_RTL)/core_debug_control.sv $(CORE_RTL)/mul_div_unit.sv \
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
