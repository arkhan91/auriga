# System-level Verilator tests. Run from this directory or with
#   make -C hw/system/verilator_tb <target>
#
# RTL comes from the filelists next to each design (see hw/auriga/auriga_sim.f
# and hw/system/platform_sim.f), so there is one list of files per block.
#
#   syscon-test         system controller and reset controller
#   irq-ctrl-test       interrupt controller
#   platform-smoke      core + platform (syscon, irq, fabric) running firmware from a RAM
#   soc-smoke           full SoC: one operation on every device
#   soc-irq             full SoC: DMA, timer and software interrupts through the
#                       interrupt controller and the core's trap logic
#   asic-wrapper-smoke  the ASIC top with behavioral pad models
#   jtag-debug-test     JTAG halt/resume of the core
#   generate / check-generated   address map, register header and doc from
#                       hw/auriga/data/auriga_soc.json
#
# Firmware images are built by sw/simple and need riscv64-unknown-elf-gcc.

VERILATOR ?= verilator
PYTHON ?= python3
VFLAGS := --binary --timing --trace --timescale 1ns/1ps -Wno-fatal
BUILD_DIR := build

HW := ../..
TL := $(HW)/interconnects/tilelink/rtl
SYS := ../rtl
PLATFORM_FILES := -F $(HW)/system/platform_sim.f
AURIGA_FILES := -F $(HW)/auriga/auriga_sim.f
SW := ../../../sw/simple
CORE_SMOKE_MEM := $(SW)/core_smoke.mem
SOC_SMOKE_MEM := $(SW)/soc_smoke.mem
SOC_IRQ_MEM := $(SW)/soc_irq.mem
ASIC_DIR := ../../../implementation/asic
GENERATOR := ../../../tools/tilelink_soc_generator/generate_tilelink_soc.py
SOC_JSON := $(HW)/auriga/data/auriga_soc.json
GEN_ARGS := --package $(HW)/auriga/rtl/auriga_soc_map_pkg.sv \
	--driver-header ../../../sw/include/auriga_soc_regs.h \
	--doc $(HW)/auriga/doc/address_map.md

.PHONY: all test clean generate check-generated syscon-test irq-ctrl-test \
	platform-smoke soc-smoke soc-irq asic-wrapper-smoke jtag-debug-test

all: test

test: syscon-test irq-ctrl-test platform-smoke soc-smoke soc-irq \
	asic-wrapper-smoke jtag-debug-test check-generated

generate:
	$(PYTHON) $(GENERATOR) $(SOC_JSON) $(GEN_ARGS)

check-generated:
	$(PYTHON) $(GENERATOR) $(SOC_JSON) $(GEN_ARGS) --check

# build_tb <name> <top> <verilator inputs>
define build_tb
	mkdir -p $(BUILD_DIR)/$(1)
	$(VERILATOR) $(VFLAGS) --top-module $(2) -Mdir $(BUILD_DIR)/$(1) $(3)
endef

syscon-test:
	$(call build_tb,syscon,tb_auriga_syscon,$(TL)/tlul_pkg.sv $(TL)/tlul_reg_adapter.sv \
		$(SYS)/auriga_reset_ctrl.sv $(SYS)/auriga_syscon.sv ../tb/tb_auriga_syscon.sv)
	cd $(BUILD_DIR)/syscon && ./Vtb_auriga_syscon

irq-ctrl-test:
	$(call build_tb,irq_ctrl,tb_auriga_irq_ctrl,$(TL)/tlul_pkg.sv $(TL)/tlul_reg_adapter.sv \
		$(SYS)/auriga_irq_ctrl.sv ../tb/tb_auriga_irq_ctrl.sv)
	cd $(BUILD_DIR)/irq_ctrl && ./Vtb_auriga_irq_ctrl

platform-smoke: $(CORE_SMOKE_MEM)
	$(call build_tb,platform_smoke,tb_auriga_soc_smoke,$(PLATFORM_FILES) ../tb/tb_auriga_soc_smoke.sv)
	cd $(BUILD_DIR)/platform_smoke && ./Vtb_auriga_soc_smoke +firmware=$(abspath $(CORE_SMOKE_MEM))

soc-smoke: $(SOC_SMOKE_MEM) $(BUILD_DIR)/soc/Vtb_auriga_soc
	cd $(BUILD_DIR)/soc && ./Vtb_auriga_soc +test=smoke +firmware=$(abspath $(SOC_SMOKE_MEM))

soc-irq: $(SOC_IRQ_MEM) $(BUILD_DIR)/soc/Vtb_auriga_soc
	cd $(BUILD_DIR)/soc && ./Vtb_auriga_soc +test=irq +firmware=$(abspath $(SOC_IRQ_MEM))

.PHONY: $(BUILD_DIR)/soc/Vtb_auriga_soc
$(BUILD_DIR)/soc/Vtb_auriga_soc:
	$(call build_tb,soc,tb_auriga_soc,$(AURIGA_FILES) $(HW)/auriga/tb/tb_auriga_soc.sv)

asic-wrapper-smoke: $(SOC_SMOKE_MEM)
	$(call build_tb,asic_wrapper,tb_auriga_asic_wrapper,$(AURIGA_FILES) \
		$(ASIC_DIR)/rtl/auriga_asic_wrapper.sv $(ASIC_DIR)/tb/tb_auriga_asic_wrapper.sv)
	cd $(BUILD_DIR)/asic_wrapper && ./Vtb_auriga_asic_wrapper +firmware=$(abspath $(SOC_SMOKE_MEM))

jtag-debug-test:
	$(call build_tb,jtag_debug,tb_auriga_jtag_debug,-F $(HW)/core/core.f -F $(HW)/debug/jtag/jtag.f \
		$(HW)/debug/jtag/tb/tb_auriga_jtag_debug.sv)
	cd $(BUILD_DIR)/jtag_debug && ./Vtb_auriga_jtag_debug

$(CORE_SMOKE_MEM):
	$(MAKE) -C $(SW) core_smoke.mem

$(SOC_SMOKE_MEM):
	$(MAKE) -C $(SW) soc_smoke.mem

$(SOC_IRQ_MEM):
	$(MAKE) -C $(SW) soc_irq.mem

clean:
	rm -rf $(BUILD_DIR)
