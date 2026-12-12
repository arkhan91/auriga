# Core verification entry point. Run inside Linux/WSL with Verilator and, for the ISA
# targets, a riscv64-unknown-elf toolchain.
#
#   make regress     everything below except the ACT4 flow
#   make unit        standalone core testbenches (core_tb, core_perf_tb, core_debug_tb)
#   make isa         riscv-tests rv32ui/rv32um + directed tests on the bare core
#   make isa-soc     the same tests through the TileLink bridge in auriga_tlul_soc
#   make uvm         UVM directed suite (needs UVM_HOME)
#   make compliance  ACT4 flow (needs ACT_REPO, see compliance/README.md)

VERILATOR ?= verilator
PYTHON    ?= python3
BUILD     ?= build
CORE_RTL  := ../rtl
RTL_FILES := $(addprefix $(CORE_RTL)/,core_pkg.sv core_regfile.sv alu.sv \
	core_decoder_rv32m.sv core_execution.sv core_fetch.sv core_mem.sv \
	core_writeback.sv forwarding_unit.sv hazard_detection_unit.sv \
	core_debug_control.sv mul_div_unit.sv csr_unit.sv core.sv)
DEBUG_WAITS ?= 0 1 4 9

.PHONY: all regress unit isa isa-soc uvm compliance clean

all: regress

regress: unit isa isa-soc uvm

unit:
	@mkdir -p $(BUILD)
	@for t in core_tb core_perf_tb core_debug_tb; do \
		$(VERILATOR) --binary --timing -Wno-fatal --top-module $$t \
			-Mdir $(BUILD)/$$t $(RTL_FILES) ../tb/$$t.sv >$(BUILD)-$$t.log 2>&1 \
			|| { echo "$$t: build failed, see $(BUILD)-$$t.log"; exit 1; }; \
	done
	$(BUILD)/core_tb/Vcore_tb
	$(BUILD)/core_perf_tb/Vcore_perf_tb
	@for w in $(DEBUG_WAITS); do \
		$(BUILD)/core_debug_tb/Vcore_debug_tb +iwait=$$w || exit 1; \
	done

isa:
	$(PYTHON) compliance/isa/run_isa_tests.py --dut core --waits 0:0,3:3,7:5

isa-soc:
	$(PYTHON) compliance/isa/run_isa_tests.py --dut soc

uvm:
	$(MAKE) -C uvm test

compliance:
	$(MAKE) -C compliance generate
	$(MAKE) -C uvm build
	$(MAKE) -C compliance run

clean:
	$(MAKE) -C uvm clean
	rm -rf $(BUILD) $(BUILD)-*.log compliance/isa/work
