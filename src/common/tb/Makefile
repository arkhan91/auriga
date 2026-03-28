# Makefile for AURIGA Common Library Testbenches
# Runs all testbenches and generates reports

.PHONY: all clean test test_sync test_memory test_control test_soc test_utility coverage help

# Simulation tool settings
SIM_TOOL ?= iverilog
VVPFLAGS ?= -vvp
TOP_MODULES = tb_sync_modules tb_memory_modules tb_control_modules tb_soc_modules tb_utility_modules

# Directories
SRC_DIR = ../src
TB_DIR = .
BUILD_DIR = ./build
LOG_DIR = ./logs

# Output files
RESULTS = $(LOG_DIR)/test_results.log
COVERAGE = $(LOG_DIR)/coverage.txt

# ============================================================================
# Default target
# ============================================================================
all: clean build test report

# ============================================================================
# Build targets
# ============================================================================
build:
	@echo "[BUILD] Creating output directories..."
	@mkdir -p $(BUILD_DIR) $(LOG_DIR)
	@echo "[BUILD] Completed"

# ============================================================================
# Test Targets
# ============================================================================

test: build test_sync test_memory test_control test_soc test_utility
	@echo "\n[TEST SUMMARY] All testbenches completed"
	@echo "Results saved to: $(RESULTS)"

test_sync: build
	@echo "\n[TEST] Running Synchronization Module Tests..."
	@echo "======================================" >> $(RESULTS)
	@echo "Synchronization Modules Test" >> $(RESULTS)
	@echo "======================================" >> $(RESULTS)
	@echo "Modules tested:" >> $(RESULTS)
	@echo "  - async_ff" >> $(RESULTS)
	@echo "  - sync_ff" >> $(RESULTS)
	@echo "  - edge_detector" >> $(RESULTS)
	@echo "" >> $(RESULTS)
	@cd $(BUILD_DIR) && $(SIM_TOOL) -o tb_sync $(TB_DIR)/tb_sync_modules.sv -I$(SRC_DIR) 2>&1 | tee -a $(RESULTS)
	@cd $(BUILD_DIR) && vvp tb_sync $(VVPFLAGS) 2>&1 | tee -a $(RESULTS)

test_memory: build
	@echo "\n[TEST] Running Memory Module Tests..."
	@echo "======================================" >> $(RESULTS)
	@echo "Memory Modules Test" >> $(RESULTS)
	@echo "======================================" >> $(RESULTS)
	@echo "Modules tested:" >> $(RESULTS)
	@echo "  - sram" >> $(RESULTS)
	@echo "  - dp_memory" >> $(RESULTS)
	@echo "  - fifo_scd" >> $(RESULTS)
	@echo "  - fifo_async" >> $(RESULTS)
	@echo "" >> $(RESULTS)
	@cd $(BUILD_DIR) && $(SIM_TOOL) -o tb_memory $(TB_DIR)/tb_memory_modules.sv -I$(SRC_DIR) 2>&1 | tee -a $(RESULTS)
	@cd $(BUILD_DIR) && vvp tb_memory $(VVPFLAGS) 2>&1 | tee -a $(RESULTS)

test_control: build
	@echo "\n[TEST] Running Control Module Tests..."
	@echo "======================================" >> $(RESULTS)
	@echo "Control Modules Test" >> $(RESULTS)
	@echo "======================================" >> $(RESULTS)
	@echo "Modules tested:" >> $(RESULTS)
	@echo "  - counter" >> $(RESULTS)
	@echo "  - priority_arbiter" >> $(RESULTS)
	@echo "  - mux_demux" >> $(RESULTS)
	@echo "" >> $(RESULTS)
	@cd $(BUILD_DIR) && $(SIM_TOOL) -o tb_control $(TB_DIR)/tb_control_modules.sv -I$(SRC_DIR) 2>&1 | tee -a $(RESULTS)
	@cd $(BUILD_DIR) && vvp tb_control $(VVPFLAGS) 2>&1 | tee -a $(RESULTS)

test_soc: build
	@echo "\n[TEST] Running SOC Module Tests..."
	@echo "======================================" >> $(RESULTS)
	@echo "SOC Modules Test" >> $(RESULTS)
	@echo "======================================" >> $(RESULTS)
	@echo "Modules tested:" >> $(RESULTS)
	@echo "  - address_decoder" >> $(RESULTS)
	@echo "  - bus_interconnect" >> $(RESULTS)
	@echo "" >> $(RESULTS)
	@cd $(BUILD_DIR) && $(SIM_TOOL) -o tb_soc $(TB_DIR)/tb_soc_modules.sv -I$(SRC_DIR) 2>&1 | tee -a $(RESULTS)
	@cd $(BUILD_DIR) && vvp tb_soc $(VVPFLAGS) 2>&1 | tee -a $(RESULTS)

test_utility: build
	@echo "\n[TEST] Running Utility Module Tests..."
	@echo "======================================" >> $(RESULTS)
	@echo "Utility Modules Test" >> $(RESULTS)
	@echo "======================================" >> $(RESULTS)
	@echo "Modules tested:" >> $(RESULTS)
	@echo "  - bin_to_gray" >> $(RESULTS)
	@echo "  - gray_to_bin" >> $(RESULTS)
	@echo "  - clk_mux" >> $(RESULTS)
	@echo "  - lfsr" >> $(RESULTS)
	@echo "" >> $(RESULTS)
	@cd $(BUILD_DIR) && $(SIM_TOOL) -o tb_utility $(TB_DIR)/tb_utility_modules.sv -I$(SRC_DIR) 2>&1 | tee -a $(RESULTS)
	@cd $(BUILD_DIR) && vvp tb_utility $(VVPFLAGS) 2>&1 | tee -a $(RESULTS)

# ============================================================================
# Report and Coverage
# ============================================================================

report:
	@echo "\n[REPORT] Test Summary"
	@echo "====================="
	@grep -c "\[PASS\]" $(RESULTS) > /tmp/pass_count.txt || true
	@grep -c "\[FAIL\]" $(RESULTS) > /tmp/fail_count.txt || true
	@echo "Pass count: $$(cat /tmp/pass_count.txt || echo '0')"
	@echo "Fail count: $$(cat /tmp/fail_count.txt || echo '0')"
	@echo "\nFull results: $(RESULTS)"

# ============================================================================
# Clean
# ============================================================================

clean:
	@echo "[CLEAN] Removing build artifacts..."
	@rm -rf $(BUILD_DIR) $(LOG_DIR) *.vcd *.evcd
	@echo "[CLEAN] Completed"

# ============================================================================
# Help
# ============================================================================

help:
	@echo "AURIGA Common Library Test Suite"
	@echo "=================================="
	@echo ""
	@echo "Available targets:"
	@echo "  all          - Build and run all tests (default)"
	@echo "  test         - Run all testbenches"
	@echo "  test_sync    - Run synchronization module tests"
	@echo "  test_memory  - Run memory module tests"
	@echo "  test_control - Run control module tests"
	@echo "  test_soc     - Run SOC infrastructure tests"
	@echo "  test_utility - Run utility module tests"
	@echo "  report       - Display test summary"
	@echo "  clean        - Remove build artifacts"
	@echo "  help         - Show this help message"
	@echo ""
	@echo "Variables:"
	@echo "  SIM_TOOL     - Simulator tool (default: iverilog)"
	@echo "  VVPFLAGS     - VVP flags (default: -vvp)"
	@echo ""
	@echo "Examples:"
	@echo "  make test            # Run all tests"
	@echo "  make test_sync       # Run specific test suite"
	@echo "  make clean           # Clean build artifacts"
	@echo "  make SIM_TOOL=xvlog  # Use Vivado simulator"
