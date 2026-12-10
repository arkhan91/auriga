# ==============================================================================
# SPI UVM Verification Makefile (Verilator)
# Builds and runs the UVM testbench for the TileLink-UL SPI peripheral,
# collects functional/line coverage, and generates VCD/FST waveforms.
# ==============================================================================

# Tool binaries and directory configuration (overridable on command line or env)
VERILATOR ?= verilator
# Auto-detect the first existing Accellera UVM source tree from common locations
UVM_HOME ?= $(firstword $(wildcard $(CURDIR)/.deps/uvm-core $(HOME)/.local/share/uvm-core /usr/local/share/uvm /usr/share/uvm /opt/uvm))
BUILD_DIR ?= build
BUILD_JOBS ?= 4

# Derived simulation binary, UVM source paths, RTL/TB sources, and test runner
SIM := $(BUILD_DIR)/Vspi_uvm_tb
UVM_SRC := $(UVM_HOME)/src
UVM_PKG := $(UVM_SRC)/uvm_pkg.sv
RTL := ../../rtl/spi_slave.sv \
	../../rtl/spi_master_tlul.sv
TLUL_PKG := ../../../../interconnects/tilelink/rtl/tlul_pkg.sv
RUNNER := scripts/run_test.sh

.PHONY: all check-uvm build test smoke coverage wave view-wave clean clean-results

# Default target: run the smoke test suite
all: test

# Verify that UVM_PKG exists before attempting compilation; fail with helpful hint
check-uvm:
	@test -f "$(UVM_PKG)" || { echo "Accellera UVM source not found. Set UVM_HOME to its source root (containing src/uvm_pkg.sv)."; echo "Searched .deps/uvm-core, ~/.local/share/uvm-core, /usr/local/share/uvm, /usr/share/uvm, and /opt/uvm."; exit 1; }

# Compile SystemVerilog RTL, UVM package, and UVM testbench into a Verilator binary
build: check-uvm
	mkdir -p "$(BUILD_DIR)" results
	$(VERILATOR) --binary --build-jobs $(BUILD_JOBS) --timing --assert --coverage --trace \
		-Wno-fatal -DUVM_NO_DPI +incdir+"$(UVM_SRC)" +incdir+. \
		--top-module spi_uvm_tb --Mdir "$(BUILD_DIR)" \
		"$(TLUL_PKG)" interfaces/spi_uvm_if.sv "$(UVM_PKG)" env/spi_uvm_pkg.sv \
		$(RTL) tb/spi_uvm_tb.sv

# Alias for running the default regression/smoke test
test: smoke

# Build (if needed) and execute the SPI smoke test via the runner script
smoke: build
	bash "$(RUNNER)" spi_smoke_test "$(SIM)"

# Run smoke test and print a summary + hierarchy coverage report
coverage: smoke
	verilator_coverage --report summary,hier results/spi_smoke_test.coverage.dat

# Run smoke test with +WAVE enabled to dump VCD waveform output
wave: build
	bash "$(RUNNER)" spi_smoke_test "$(SIM)" +WAVE
	@echo "Waveform written to results/spi_uvm_tb.vcd"

# Generate waveform (if out of date) and open it in GTKWave
view-wave: wave
	@command -v gtkwave >/dev/null 2>&1 || { echo "GTKWave not found. Install gtkwave in WSL or open results/spi_uvm_tb.fst with another FST viewer."; exit 1; }
	gtkwave results/spi_uvm_tb.vcd

# Remove compiled Verilator build artifacts
clean:
	rm -rf "$(BUILD_DIR)"

# Remove generated test logs, coverage data, and waveform files
clean-results:
	rm -f results/*.log results/*.coverage.dat results/*.vcd