# Makefile for AURIGA Common Library Testbenches - ModelSim Edition
# Runs all testbenches and generates reports using ModelSim

.PHONY: all clean test test_sync test_memory test_control test_soc test_utility test_cdc test_address_decoders gui test_cdc_gui test_sync_gui test_memory_gui test_control_gui test_address_decoders_gui test_soc_gui test_utility_gui coverage help init_build

# ModelSim simulator settings
SIMULATOR = modelsim
VLOG = vlog
VSIM = vsim
VLIB = vlib
VMAP = vmap

# Simulation flags
VLOG_FLAGS = -sv +incdir+$(RTL_DIR)
VSIM_FLAGS = -c -quiet
VSIM_GUI_FLAGS = -quiet
VSIM_RUN = run -all; quit -f

# Testbench modules
TOP_MODULES = tb_sync_modules tb_memory_modules tb_control_modules tb_soc_modules tb_utility_modules
GUI_TOP ?= tb_soc_modules

# Directories
RTL_DIR = ../rtl
TB_DIR = .
BUILD_DIR = ./modelsim_build
LOG_DIR = ./logs
WORK_DIR = $(BUILD_DIR)/work

# Absolute paths for file references
ABS_RTL_DIR = $(shell cd ../rtl && pwd)
ABS_TB_DIR = $(shell pwd)
ABS_BUILD_DIR = $(shell pwd)/modelsim_build
ABS_LOG_DIR = $(shell pwd)/logs

# Output files
RESULTS = $(LOG_DIR)/test_results.log
COVERAGE = $(LOG_DIR)/coverage.txt

# ============================================================================
# Default target
# ============================================================================
all: clean init_build test report

# ============================================================================
# Build targets - Create ModelSim library
# ============================================================================
init_build:
	@echo "[BUILD] Creating ModelSim library and directories..."
	@mkdir -p $(BUILD_DIR) $(LOG_DIR)
	@mkdir -p $(WORK_DIR)
	@cd $(BUILD_DIR) && $(VLIB) work
	@cd $(BUILD_DIR) && $(VMAP) work ./work
	@echo "[BUILD] ModelSim library 'work' created successfully"
	@echo ""

# ============================================================================
# Compile RTL source files
# ============================================================================
compile_src: init_build
	@echo "[COMPILE] Compiling source modules from $(ABS_RTL_DIR)..."
	@cd $(ABS_BUILD_DIR) && $(VLOG) $(VLOG_FLAGS) -work work \
		$(ABS_RTL_DIR)/address_decoder.sv \
		$(ABS_RTL_DIR)/multi_address_decoder.sv \
		$(ABS_RTL_DIR)/apb_interconnect_lite.sv \
		$(ABS_RTL_DIR)/async_ff.sv \
		$(ABS_RTL_DIR)/bin_to_gray.sv \
		$(ABS_RTL_DIR)/bus_interconnect.sv \
		$(ABS_RTL_DIR)/bus_sync.sv \
		$(ABS_RTL_DIR)/cdc_gray_ptr.sv \
		$(ABS_RTL_DIR)/cdc_pulse_sync.sv \
		$(ABS_RTL_DIR)/cdc_handshake.sv \
		$(ABS_RTL_DIR)/cdc_data_stable.sv \
		$(ABS_RTL_DIR)/clk_mux.sv \
		$(ABS_RTL_DIR)/clk_switch.sv \
		$(ABS_RTL_DIR)/counter.sv \
		$(ABS_RTL_DIR)/dp_memory.sv \
		$(ABS_RTL_DIR)/edge_detector.sv \
		$(ABS_RTL_DIR)/fifo_async.sv \
		$(ABS_RTL_DIR)/fifo_scd.sv \
		$(ABS_RTL_DIR)/gray_to_bin.sv \
		$(ABS_RTL_DIR)/instruction_buffer.sv \
		$(ABS_RTL_DIR)/mux.sv \
		$(ABS_RTL_DIR)/demux.sv \
		$(ABS_RTL_DIR)/mux_controller.sv \
		$(ABS_RTL_DIR)/lfsr.sv \
		$(ABS_RTL_DIR)/priority_arbiter.sv \
		$(ABS_RTL_DIR)/pulse_sync.sv \
		$(ABS_RTL_DIR)/reset_sync.sv \
		$(ABS_RTL_DIR)/sram.sv \
		$(ABS_RTL_DIR)/sync_ff.sv
	@echo "[COMPILE] Source modules compiled successfully"
	@echo ""

# ============================================================================
# Test Targets - Run individual testbenches
# ============================================================================

test: compile_src test_cdc test_sync test_memory test_control test_address_decoders test_soc test_utility
	@echo "\n[TEST SUMMARY] All testbenches completed"
	@echo "Results saved to: $(RESULTS)"
	@echo ""

test_cdc: compile_src
	@echo "[TEST] Running CDC Module Tests..."
	@echo "======================================" >> $(RESULTS)
	@echo "CDC Modules Test (NEWLY SEPARATED)" >> $(RESULTS)
	@echo "======================================" >> $(RESULTS)
	@echo "Modules tested:" >> $(RESULTS)
	@echo "  - cdc_gray_ptr" >> $(RESULTS)
	@echo "  - cdc_pulse_sync" >> $(RESULTS)
	@echo "  - cdc_handshake" >> $(RESULTS)
	@echo "  - cdc_data_stable" >> $(RESULTS)
	@echo "" >> $(RESULTS)
	@cd $(ABS_BUILD_DIR) && $(VLOG) $(VLOG_FLAGS) -work work $(ABS_TB_DIR)/tb_cdc_modules.sv 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@cd $(ABS_BUILD_DIR) && $(VSIM) $(VSIM_FLAGS) -work work tb_cdc_modules -do "$(VSIM_RUN)" 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@echo "" >> $(RESULTS)

test_sync: compile_src
	@echo "[TEST] Running Synchronization Module Tests..."
	@echo "======================================" >> $(RESULTS)
	@echo "Synchronization Modules Test" >> $(RESULTS)
	@echo "======================================" >> $(RESULTS)
	@echo "Modules tested:" >> $(RESULTS)
	@echo "  - async_ff" >> $(RESULTS)
	@echo "  - sync_ff" >> $(RESULTS)
	@echo "  - edge_detector" >> $(RESULTS)
	@echo "" >> $(RESULTS)
	@cd $(ABS_BUILD_DIR) && $(VLOG) $(VLOG_FLAGS) -work work $(ABS_TB_DIR)/tb_sync_modules.sv 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@cd $(ABS_BUILD_DIR) && $(VSIM) $(VSIM_FLAGS) -work work tb_sync_modules -do "$(VSIM_RUN)" 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@echo "" >> $(RESULTS)

test_memory: compile_src
	@echo "[TEST] Running Memory Module Tests..."
	@echo "======================================" >> $(RESULTS)
	@echo "Memory Modules Test" >> $(RESULTS)
	@echo "======================================" >> $(RESULTS)
	@echo "Modules tested:" >> $(RESULTS)
	@echo "  - sram" >> $(RESULTS)
	@echo "  - dp_memory" >> $(RESULTS)
	@echo "  - fifo_scd" >> $(RESULTS)
	@echo "  - fifo_async" >> $(RESULTS)
	@echo "" >> $(RESULTS)
	@cd $(ABS_BUILD_DIR) && $(VLOG) $(VLOG_FLAGS) -work work $(ABS_TB_DIR)/tb_memory_modules.sv 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@cd $(ABS_BUILD_DIR) && $(VSIM) $(VSIM_FLAGS) -work work tb_memory_modules -do "$(VSIM_RUN)" 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@echo "" >> $(RESULTS)

test_control: compile_src
	@echo "[TEST] Running Control Module Tests..."
	@echo "======================================" >> $(RESULTS)
	@echo "Control Modules Test" >> $(RESULTS)
	@echo "======================================" >> $(RESULTS)
	@echo "Modules tested:" >> $(RESULTS)
	@echo "  - counter" >> $(RESULTS)
	@echo "  - priority_arbiter" >> $(RESULTS)
	@echo "  - mux_demux" >> $(RESULTS)
	@echo "" >> $(RESULTS)
	@cd $(ABS_BUILD_DIR) && $(VLOG) $(VLOG_FLAGS) -work work $(ABS_TB_DIR)/tb_control_modules.sv 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@cd $(ABS_BUILD_DIR) && $(VSIM) $(VSIM_FLAGS) -work work tb_control_modules -do "$(VSIM_RUN)" 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@echo "" >> $(RESULTS)

test_address_decoders: compile_src
	@echo "[TEST] Running Address Decoder Tests..."
	@echo "======================================" >> $(RESULTS)
	@echo "Address Decoder Modules Test (NEWLY SEPARATED)" >> $(RESULTS)
	@echo "======================================" >> $(RESULTS)
	@echo "Modules tested:" >> $(RESULTS)
	@echo "  - address_decoder" >> $(RESULTS)
	@echo "  - multi_address_decoder" >> $(RESULTS)
	@echo "" >> $(RESULTS)
	@cd $(ABS_BUILD_DIR) && $(VLOG) $(VLOG_FLAGS) -work work $(ABS_TB_DIR)/tb_address_decoders.sv 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@cd $(ABS_BUILD_DIR) && $(VSIM) $(VSIM_FLAGS) -work work tb_address_decoder -do "$(VSIM_RUN)" 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@echo "" >> $(RESULTS)

test_soc: compile_src
	@echo "[TEST] Running SOC Module Tests..."
	@echo "======================================" >> $(RESULTS)
	@echo "SOC Modules Test" >> $(RESULTS)
	@echo "======================================" >> $(RESULTS)
	@echo "Modules tested:" >> $(RESULTS)
	@echo "  - address_decoder" >> $(RESULTS)
	@echo "  - bus_interconnect" >> $(RESULTS)
	@echo "" >> $(RESULTS)
	@cd $(ABS_BUILD_DIR) && $(VLOG) $(VLOG_FLAGS) -work work $(ABS_TB_DIR)/tb_soc_modules.sv 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@cd $(ABS_BUILD_DIR) && $(VSIM) $(VSIM_FLAGS) -work work tb_soc_modules -do "$(VSIM_RUN)" 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@echo "" >> $(RESULTS)

test_utility: compile_src
	@echo "[TEST] Running Utility Module Tests..."
	@echo "======================================" >> $(RESULTS)
	@echo "Utility Modules Test" >> $(RESULTS)
	@echo "======================================" >> $(RESULTS)
	@echo "Modules tested:" >> $(RESULTS)
	@echo "  - bin_to_gray" >> $(RESULTS)
	@echo "  - gray_to_bin" >> $(RESULTS)
	@echo "  - clk_mux" >> $(RESULTS)
	@echo "  - lfsr" >> $(RESULTS)
	@echo "" >> $(RESULTS)
	@cd $(ABS_BUILD_DIR) && $(VLOG) $(VLOG_FLAGS) -work work $(ABS_TB_DIR)/tb_utility_modules.sv 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@cd $(ABS_BUILD_DIR) && $(VSIM) $(VSIM_FLAGS) -work work tb_utility_modules -do "$(VSIM_RUN)" 2>&1 | tee -a $(ABS_LOG_DIR)/test_results.log
	@echo "" >> $(RESULTS)

# GUI / waveform inspection target
# Usage: make gui             (defaults to $(GUI_TOP))
#        make gui GUI_TOP=tb_sync_modules
#        make test_cdc_gui to run cdc test + waves
# This launches the selected testbench in interactive ModelSim GUI mode.
gui: compile_src
	@echo "[GUI] Launching ModelSim GUI for $(GUI_TOP)..."
	@cd $(ABS_BUILD_DIR) && $(VSIM) $(VSIM_GUI_FLAGS) -work work $(GUI_TOP)

# Per-suite GUI shortcuts
test_cdc_gui: test_cdc
	$(MAKE) gui GUI_TOP=tb_cdc_modules

test_sync_gui: test_sync
	$(MAKE) gui GUI_TOP=tb_sync_modules

test_memory_gui: test_memory
	$(MAKE) gui GUI_TOP=tb_memory_modules

test_control_gui: test_control
	$(MAKE) gui GUI_TOP=tb_control_modules

test_address_decoders_gui: test_address_decoders
	$(MAKE) gui GUI_TOP=tb_address_decoder

test_soc_gui: test_soc
	$(MAKE) gui GUI_TOP=tb_soc_modules

test_utility_gui: test_utility
	$(MAKE) gui GUI_TOP=tb_utility_modules

# ============================================================================
# Report and Coverage
# ============================================================================

report:
	@echo "\n[REPORT] Test Summary"
	@echo "====================="
	@if [ -f "$(RESULTS)" ]; then \
		echo "[PASS Count]: $$(grep -c '\[PASS\]' $(RESULTS) || echo '0')"; \
		echo "[FAIL Count]: $$(grep -c '\[FAIL\]' $(RESULTS) || echo '0')"; \
		echo "\nTest Results File: $(RESULTS)"; \
		echo "\nTop 30 lines of test output:"; \
		head -30 $(RESULTS); \
	else \
		echo "No test results found. Run 'make test' first."; \
	fi

# ============================================================================
# Clean
# ============================================================================

clean:
	@echo "[CLEAN] Removing ModelSim artifacts..."
	@rm -rf $(BUILD_DIR)
	@rm -rf $(LOG_DIR)
	@rm -f *.vcd *.evcd *.wdb
	@rm -f transcript modelsim.ini
	@rm -f .modelsiminit
	@echo "[CLEAN] Completed"

# ============================================================================
# Help
# ============================================================================

help:
	@echo "AURIGA Common Library Test Suite - ModelSim Edition"
	@echo "====================================================="
	@echo ""
	@echo "Available targets:"
	@echo "  all           - Clean, build, compile and run all tests (default)"
	@echo "  build         - Create ModelSim library structure"
	@echo "  compile_src   - Compile all source modules"
	@echo "  test          - Run all testbenches"
	@echo "  test_sync     - Run synchronization module tests"
	@echo "  test_memory   - Run memory module tests"
	@echo "  test_control  - Run control module tests"
	@echo "  test_soc      - Run SOC infrastructure tests"
	@echo "  test_utility  - Run utility module tests"
	@echo "  report        - Display test summary"
	@echo "  clean         - Remove all build artifacts"
	@echo "  help          - Show this help message"
	@echo ""
	@echo "Requirements:"
	@echo "  - ModelSim/QuestaSim installed and in PATH"
	@echo "  - SystemVerilog 2012 support enabled"
	@echo ""
	@echo "Examples:"
	@echo "  make                    # Run all tests"
	@echo "  make test_sync          # Run specific test suite"
	@echo "  make clean              # Clean build artifacts"
	@echo "  make report             # View test summary"
	@echo ""
	@echo "Directory Structure:"
	@echo "  modelsim_build/         - Build directory with ModelSim library"
	@echo "  modelsim_build/work/    - ModelSim work library"
	@echo "  logs/                   - Test result logs"
