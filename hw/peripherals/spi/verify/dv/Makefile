# ==============================================================================
# SPI UVM verification Makefile (Verilator)
# Builds and runs the unified master/slave SPI RTL and UVM smoke test.
# Build and coverage rules are shared: scripts/uvm.mk.
# ==============================================================================

TOP := spi_uvm_tb
VFLAGS := --trace
RTL := ../../rtl/spi.sv
TLUL_PKG := ../../../../interconnects/tilelink/rtl/tlul_pkg.sv
SOURCES = $(TLUL_PKG) interfaces/spi_uvm_if.sv $(UVM_PKG) env/spi_uvm_pkg.sv $(RTL) tb/spi_uvm_tb.sv
COVERAGE_TESTS := smoke

.PHONY: all test smoke wave view-wave

# Default target: run the smoke test suite
all: test

include ../../../../../scripts/uvm.mk

# Alias for running the default regression/smoke test
test: smoke

# Build (if needed) and execute the SPI smoke test via the runner script
smoke: build
	bash "$(RUNNER)" spi_smoke_test "$(SIM)"

# Run smoke test with +WAVE enabled to dump VCD waveform output
wave: build
	bash "$(RUNNER)" spi_smoke_test "$(SIM)" +WAVE
	@echo "Waveform written to results/spi_uvm_tb.vcd"

# Generate waveform (if out of date) and open it in GTKWave
view-wave: wave
	@command -v gtkwave >/dev/null 2>&1 || { echo "GTKWave not found. Install gtkwave in WSL or open results/spi_uvm_tb.vcd with another viewer."; exit 1; }
	gtkwave results/spi_uvm_tb.vcd
