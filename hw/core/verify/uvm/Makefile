VERILATOR ?= verilator
UVM_HOME ?=
BUILD_DIR ?= build
BUILD_JOBS ?= 4
SIM := $(BUILD_DIR)/Vcore_uvm_tb
RTL := ../../rtl/core_pkg.sv \
       ../../rtl/core_regfile.sv \
       ../../rtl/alu.sv \
       ../../rtl/core_decoder_rv32m.sv \
       ../../rtl/core_execution.sv \
       ../../rtl/core_branch_predictor.sv \
       ../../rtl/core_fetch.sv \
       ../../rtl/core_mem.sv \
       ../../rtl/core_writeback.sv \
       ../../rtl/forwarding_unit.sv \
       ../../rtl/hazard_detection_unit.sv \
       ../../rtl/core_debug_control.sv \
       ../../rtl/mul_div_unit.sv \
       ../../rtl/csr_unit.sv \
       ../../rtl/core_trace.sv \
       ../../rtl/core.sv
UVM_SRC := $(UVM_HOME)/src
UVM_PKG := $(UVM_SRC)/uvm_pkg.sv
RUNNER := $(abspath ../../../../scripts/run_core_uvm_test.sh)

.PHONY: all build check-uvm test coverage smoke memory-stall load-use subword-memory m-extension debug act clean clean-results

all: test

check-uvm:
	@test -f "$(UVM_PKG)" || { echo "Set UVM_HOME to an Accellera UVM source installation."; exit 1; }

build: check-uvm
	mkdir -p "$(BUILD_DIR)" results
	$(VERILATOR) --binary --build-jobs $(BUILD_JOBS) --timing --assert --coverage \
		-Wno-fatal -DUVM_NO_DPI +incdir+"$(UVM_SRC)" +incdir+. \
		--top-module core_uvm_tb --Mdir "$(BUILD_DIR)" \
		"$(UVM_PKG)" interfaces/core_uvm_if.sv pkg/core_uvm_pkg.sv \
		$(RTL) tb/core_uvm_tb.sv

test: smoke memory-stall load-use subword-memory m-extension debug

coverage: test
	verilator_coverage --report summary,hier results/*.coverage.dat
	verilator_coverage --write results/merged.coverage.dat results/*.coverage.dat
	verilator_coverage --write-info results/coverage.info results/*.coverage.dat

smoke: build
	bash "$(RUNNER)" core_smoke_test "$(SIM)"

memory-stall: build
	bash "$(RUNNER)" core_memory_stall_test "$(SIM)"

load-use: build
	bash "$(RUNNER)" core_load_use_test "$(SIM)"

subword-memory: build
	bash "$(RUNNER)" core_subword_memory_test "$(SIM)"

m-extension: build
	bash "$(RUNNER)" core_m_extension_test "$(SIM)"

debug: build
	bash "$(RUNNER)" core_debug_test "$(SIM)"

act: build
	bash "$(RUNNER)" core_act_test "$(SIM)" $(ACT_PLUSARGS)

clean:
	rm -rf "$(BUILD_DIR)"

clean-results:
	rm -f results/*.log results/*.coverage.dat results/coverage.info
