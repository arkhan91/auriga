VERILATOR ?= verilator
UVM_HOME ?= $(firstword $(wildcard $(CURDIR)/.deps/uvm-core $(HOME)/.local/share/uvm-core /usr/local/share/uvm /usr/share/uvm /opt/uvm))
BUILD_DIR ?= build
BUILD_JOBS ?= 4
SIM := $(BUILD_DIR)/Vspi_uvm_tb
UVM_SRC := $(UVM_HOME)/src
UVM_PKG := $(UVM_SRC)/uvm_pkg.sv
RTL := ../../rtl/spi_slave.sv \
	../../rtl/spi_master_tlul.sv
TLUL_PKG := ../../../../interconnects/tilelink/rtl/tlul_pkg.sv
RUNNER := scripts/run_test.sh

.PHONY: all check-uvm build test smoke coverage wave view-wave clean clean-results

all: test

check-uvm:
	@test -f "$(UVM_PKG)" || { echo "Accellera UVM source not found. Set UVM_HOME to its source root (containing src/uvm_pkg.sv)."; echo "Searched .deps/uvm-core, ~/.local/share/uvm-core, /usr/local/share/uvm, /usr/share/uvm, and /opt/uvm."; exit 1; }

build: check-uvm
	mkdir -p "$(BUILD_DIR)" results
	$(VERILATOR) --binary --build-jobs $(BUILD_JOBS) --timing --assert --coverage --trace \
		-Wno-fatal -DUVM_NO_DPI +incdir+"$(UVM_SRC)" +incdir+. \
		--top-module spi_uvm_tb --Mdir "$(BUILD_DIR)" \
		"$(TLUL_PKG)" interfaces/spi_uvm_if.sv "$(UVM_PKG)" pkg/spi_uvm_pkg.sv \
		$(RTL) tb/spi_uvm_tb.sv

test: smoke

smoke: build
	bash "$(RUNNER)" spi_smoke_test "$(SIM)"

coverage: smoke
	verilator_coverage --report summary,hier results/spi_smoke_test.coverage.dat

wave: build
	bash "$(RUNNER)" spi_smoke_test "$(SIM)" +WAVE
	@echo "Waveform written to results/spi_uvm_tb.vcd"

view-wave: wave
	@command -v gtkwave >/dev/null 2>&1 || { echo "GTKWave not found. Install gtkwave in WSL or open results/spi_uvm_tb.fst with another FST viewer."; exit 1; }
	gtkwave results/spi_uvm_tb.vcd

clean:
	rm -rf "$(BUILD_DIR)"

clean-results:
	rm -f results/*.log results/*.coverage.dat results/*.vcd
