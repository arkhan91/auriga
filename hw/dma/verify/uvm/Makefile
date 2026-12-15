VERILATOR ?= verilator
# First Accellera UVM source tree found in the usual places; override with UVM_HOME=
UVM_HOME ?= $(firstword $(wildcard $(CURDIR)/.deps/uvm-core $(HOME)/.local/share/uvm-core /usr/local/share/uvm /usr/share/uvm /opt/uvm))
BUILD_DIR ?= build
BUILD_JOBS ?= 4
SEED ?= 1
ITERATIONS ?= 60
SIM := $(BUILD_DIR)/Vdma_uvm_tb
UVM_SRC := $(UVM_HOME)/src
UVM_PKG := $(UVM_SRC)/uvm_pkg.sv
TLUL_RTL := ../../../interconnects/tilelink/rtl
RTL := $(TLUL_RTL)/tlul_pkg.sv $(TLUL_RTL)/tlul_reg_adapter.sv ../../rtl/tlul_dma.sv
RUNNER := $(abspath ../../../../scripts/run_dma_uvm_test.sh)
PLUSARGS := +verilator+seed+$(SEED) +verilator+rand+reset+2 +DMA_ITERATIONS=$(ITERATIONS)

TESTS := dma_reset_test dma_register_test dma_copy_test dma_fixed_test \
         dma_error_test dma_abort_test dma_reset_transfer_test dma_random_test \
         dma_checker_selfcheck_test

.PHONY: all build check-uvm test coverage selfcheck random wave clean clean-results $(TESTS)

all: test

check-uvm:
	@test -f "$(UVM_PKG)" || { echo "Set UVM_HOME to an Accellera UVM source installation (the directory that contains src/uvm_pkg.sv)."; exit 1; }

build: check-uvm
	mkdir -p "$(BUILD_DIR)" results
	$(VERILATOR) --binary --build-jobs $(BUILD_JOBS) --timing --assert --coverage --trace \
		-Wno-fatal -DUVM_NO_DPI +incdir+"$(UVM_SRC)" +incdir+. \
		--top-module dma_uvm_tb --Mdir "$(BUILD_DIR)" \
		"$(UVM_PKG)" $(RTL) interfaces/dma_uvm_if.sv pkg/dma_uvm_pkg.sv \
		tb/dma_uvm_tb.sv

test: $(TESTS)

$(TESTS): build
	bash "$(RUNNER)" $@ "$(SIM)" $(PLUSARGS)

selfcheck: dma_checker_selfcheck_test

random: dma_random_test

coverage: test
	verilator_coverage --report summary,hier results/*.coverage.dat
	verilator_coverage --write results/merged.coverage.dat results/*.coverage.dat
	verilator_coverage --write-info results/coverage.info results/*.coverage.dat

wave: build
	bash "$(RUNNER)" dma_copy_test "$(SIM)" $(PLUSARGS) +WAVE
	@echo "Waveform written to results/dma_uvm_tb.vcd"

clean:
	rm -rf "$(BUILD_DIR)"

clean-results:
	rm -f results/*.log results/*.coverage.dat results/coverage.info results/*.vcd
