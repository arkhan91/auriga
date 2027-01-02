TOP := core_uvm_tb
SOURCES = $(UVM_PKG) interfaces/core_uvm_if.sv pkg/core_uvm_pkg.sv -F ../../core.f tb/core_uvm_tb.sv
TESTS := smoke memory-stall load-use subword-memory m-extension debug
COVERAGE_TESTS := test

.PHONY: all test act $(TESTS)

all: test

include ../../../../scripts/uvm.mk

test: $(TESTS)

smoke: UVM_TEST := core_smoke_test
memory-stall: UVM_TEST := core_memory_stall_test
load-use: UVM_TEST := core_load_use_test
subword-memory: UVM_TEST := core_subword_memory_test
m-extension: UVM_TEST := core_m_extension_test
debug: UVM_TEST := core_debug_test

$(TESTS): build
	bash "$(RUNNER)" $(UVM_TEST) "$(SIM)"

act: build
	bash "$(RUNNER)" core_act_test "$(SIM)" $(ACT_PLUSARGS)
