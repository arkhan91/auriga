SEED ?= 1
ITERATIONS ?= 60
TOP := dma_uvm_tb
VFLAGS := --trace
TLUL_RTL := ../../../interconnects/tilelink/rtl
RTL := $(TLUL_RTL)/tlul_pkg.sv $(TLUL_RTL)/tlul_reg_adapter.sv ../../rtl/tlul_dma.sv
SOURCES = $(UVM_PKG) $(RTL) interfaces/dma_uvm_if.sv pkg/dma_uvm_pkg.sv tb/dma_uvm_tb.sv
PLUSARGS = +verilator+seed+$(SEED) +verilator+rand+reset+2 +DMA_ITERATIONS=$(ITERATIONS)

TESTS := dma_reset_test dma_register_test dma_copy_test dma_fixed_test \
         dma_error_test dma_abort_test dma_reset_transfer_test dma_random_test \
         dma_checker_selfcheck_test
COVERAGE_TESTS := test

.PHONY: all test selfcheck random wave $(TESTS)

all: test

include ../../../../scripts/uvm.mk

# The pass marker also catches a test that ended without running its checks.
RUN = bash "$(RUNNER)" --pass-marker DMA_TEST_PASSED

test: $(TESTS)

$(TESTS): build
	$(RUN) $@ "$(SIM)" $(PLUSARGS)

selfcheck: dma_checker_selfcheck_test

random: dma_random_test

wave: build
	$(RUN) dma_copy_test "$(SIM)" $(PLUSARGS) +WAVE
	@echo "Waveform written to results/dma_uvm_tb.vcd"
