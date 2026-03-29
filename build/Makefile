#!/usr/bin/env make
# Auriga RV32IMC RISC-V Core - Top-Level Makefile
#
# This Makefile orchestrates builds for the entire project:
#  - Emulator (Verilator simulation)
#  - Simulator (ModelSim)  
#  - Software (C programs, benchmarks)
#
# See docs/BUILD.md for detailed information
# See docs/STRUCTURE.md for project organization

.PHONY: all help info clean \
        emulator emulator-build emulator-run emulator-clean \
        sim sim-clean \
        software software-clean \
        docs scripts \
        check-tools status

# Color output
RED    := \033[0;31m
GREEN  := \033[0;32m
YELLOW := \033[1;33m
BLUE   := \033[0;34m
NC     := \033[0m # No Color

PROJECT_ROOT := $(abspath $(CURDIR)/..)
EMULATOR_DIR := $(PROJECT_ROOT)/emulator
SIM_DIR      := $(PROJECT_ROOT)/sim
SW_DIR       := $(PROJECT_ROOT)/sw
SCRIPTS_DIR  := $(PROJECT_ROOT)/scripts
BUILD_DIR    := $(PROJECT_ROOT)/build

# ============================================================
# Default target
# ============================================================

all: info emulator software
	@echo "$(GREEN)✓ Full build complete$(NC)"
	@echo ""
	@echo "Next steps:"
	@echo "  $(BLUE)make emulator-run$(NC)   - Run emulation"
	@echo "  $(BLUE)make status$(NC)         - Check build status"
	@echo "  $(BLUE)make help$(NC)           - Show all targets"

help:
	@echo "$(BLUE)╔════════════════════════════════════════════════════════════╗$(NC)"
	@echo "$(BLUE)║  Auriga RV32IMC RISC-V Core - Build System                ║$(NC)"
	@echo "$(BLUE)╚════════════════════════════════════════════════════════════╝$(NC)"
	@echo ""
	@echo "$(YELLOW)PRIMARY TARGETS:$(NC)"
	@echo "  $(GREEN)make all$(NC)              - Full build (emulator + software)"
	@echo "  $(GREEN)make emulator$(NC)         - Build Verilator emulator"
	@echo "  $(GREEN)make software$(NC)         - Build all C programs"
	@echo "  $(GREEN)make docs$(NC)             - Generate documentation"
	@echo ""
	@echo "$(YELLOW)EMULATOR TARGETS:$(NC)"
	@echo "  $(GREEN)make emulator-build$(NC)   - Compile Verilator emulator"
	@echo "  $(GREEN)make emulator-run$(NC)     - Run emulation"
	@echo "  $(GREEN)make emulator-clean$(NC)   - Clean emulator build"
	@echo ""
	@echo "$(YELLOW)SIMULATION TARGETS:$(NC)"
	@echo "  $(GREEN)make sim$(NC)              - Build ModelSim simulation"
	@echo "  $(GREEN)make sim-clean$(NC)        - Clean ModelSim build"
	@echo ""
	@echo "$(YELLOW)SOFTWARE TARGETS:$(NC)"
	@echo "  $(GREEN)make software$(NC)         - Build all C programs"
	@echo "  $(GREEN)make software-clean$(NC)   - Clean software build"
	@echo ""
	@echo "$(YELLOW)UTILITY TARGETS:$(NC)"
	@echo "  $(GREEN)make info$(NC)             - Show project information"
	@echo "  $(GREEN)make status$(NC)           - Check build status"
	@echo "  $(GREEN)make check-tools$(NC)      - Verify required tools"
	@echo "  $(GREEN)make clean$(NC)            - Clean all builds"
	@echo ""
	@echo "$(YELLOW)EXAMPLE WORKFLOWS:$(NC)"
	@echo "  Build emulator and run:         $(BLUE)make emulator emulator-run$(NC)"
	@echo "  Build software only:            $(BLUE)make software$(NC)"
	@echo "  Full clean rebuild:             $(BLUE)make clean && make all$(NC)"
	@echo ""

info:
	@echo "$(BLUE)Project: Auriga RV32IMC RISC-V Core$(NC)"
	@echo "Location: $(PROJECT_ROOT)"
	@echo ""
	@echo "$(YELLOW)Components:$(NC)"
	@echo "  Emulator:   $(EMULATOR_DIR)"
	@echo "  Simulator:  $(SIM_DIR)"
	@echo "  Software:   $(SW_DIR)"
	@echo "  Scripts:    $(SCRIPTS_DIR)"
	@echo "  Build:      $(BUILD_DIR)"
	@echo ""

# ============================================================
# Check required tools
# ============================================================

check-tools:
	@echo "$(YELLOW)Checking required tools...$(NC)"
	@command -v verilator >/dev/null 2>&1 && echo "$(GREEN)✓ verilator$(NC)" || echo "$(RED)✗ verilator$(NC)"
	@command -v riscv64-unknown-elf-gcc >/dev/null 2>&1 && echo "$(GREEN)✓ riscv64-unknown-elf-gcc$(NC)" || echo "$(RED)✗ riscv64-unknown-elf-gcc$(NC)"
	@command -v python3 >/dev/null 2>&1 && echo "$(GREEN)✓ python3$(NC)" || echo "$(RED)✗ python3$(NC)"
	@command -v vsim >/dev/null 2>&1 && echo "$(GREEN)✓ modelsim$(NC)" || echo "$(YELLOW)○ modelsim (optional)$(NC)"
	@echo ""

# ============================================================
# EMULATOR Targets
# ============================================================

emulator: emulator-build
	@echo "$(GREEN)✓ Emulator ready$(NC)"

emulator-build: check-tools
	@echo "$(YELLOW)Building Verilator emulator...$(NC)"
	@mkdir -p $(BUILD_DIR)
	@cd $(EMULATOR_DIR) && $(MAKE) compile
	@cd $(EMULATOR_DIR) && $(MAKE) build
	@echo "$(GREEN)✓ Emulator build complete$(NC)"

emulator-run:
	@echo "$(YELLOW)Running emulation...$(NC)"
	@cd $(EMULATOR_DIR) && $(MAKE) run
	@echo "$(GREEN)✓ Emulation complete$(NC)"

emulator-clean:
	@echo "$(YELLOW)Cleaning emulator...$(NC)"
	@cd $(EMULATOR_DIR) && $(MAKE) clean
	@rm -rf $(BUILD_DIR)/emulator
	@echo "$(GREEN)✓ Emulator cleaned$(NC)"

# ============================================================
# SIMULATOR Targets (ModelSim)
# ============================================================

sim: check-tools
	@echo "$(YELLOW)Building ModelSim simulation...$(NC)"
	@if [ -f "$(SIM_DIR)/Makefile" ]; then \
		cd $(SIM_DIR) && $(MAKE); \
		echo "$(GREEN)✓ Simulation build complete$(NC)"; \
	else \
		echo "$(RED)✗ Simulation Makefile not found$(NC)"; \
	fi

sim-clean:
	@echo "$(YELLOW)Cleaning simulation...$(NC)"
	@if [ -f "$(SIM_DIR)/Makefile" ]; then \
		cd $(SIM_DIR) && $(MAKE) clean; \
	fi
	@rm -rf $(BUILD_DIR)/sim $(SIM_DIR)/work
	@echo "$(GREEN)✓ Simulation cleaned$(NC)"

# ============================================================
# SOFTWARE Targets
# ============================================================

software: check-tools
	@echo "$(YELLOW)Building software...$(NC)"
	@mkdir -p $(BUILD_DIR)/software
	@cd $(SW_DIR) && if [ -f "Makefile" ]; then $(MAKE); fi
	@echo "$(GREEN)✓ Software build complete$(NC)"

software-clean:
	@echo "$(YELLOW)Cleaning software...$(NC)"
	@cd $(SW_DIR) && if [ -f "Makefile" ]; then $(MAKE) clean; fi
	@rm -rf $(BUILD_DIR)/software
	@echo "$(GREEN)✓ Software cleaned$(NC)"

# ============================================================
# DOCUMENTATION Targets
# ============================================================

docs:
	@echo "$(YELLOW)Documentation structure:$(NC)"
	@echo "  Main:     doc/"
	@echo "  Meta:     docs/"
	@echo "  By topic: src/*/doc/"
	@echo ""
	@echo "$(GREEN)Documentation is ready for viewing$(NC)"
	@echo "  Start with: $(BLUE)doc/README.md$(NC)"

# ============================================================
# Build Status & Verification
# ============================================================

status:
	@echo "$(BLUE)╔════════════════════════════════════════════════════════════╗$(NC)"
	@echo "$(BLUE)║  Build Status                                              ║$(NC)"
	@echo "$(BLUE)╚════════════════════════════════════════════════════════════╝$(NC)"
	@echo ""
	@echo "$(YELLOW)Emulator:$(NC)"
	@if [ -f "$(EMULATOR_DIR)/Vauriga" ]; then \
		echo "  $(GREEN)✓ Executable exists$(NC)"; \
		echo "  Size: $$(stat -f%z $(EMULATOR_DIR)/Vauriga 2>/dev/null || stat -c%s $(EMULATOR_DIR)/Vauriga 2>/dev/null) bytes"; \
	else \
		echo "  $(RED)✗ Not built (run: make emulator-build)$(NC)"; \
	fi
	@echo ""
	@echo "$(YELLOW)Software:$(NC)"
	@if [ -f "$(SW_DIR)/simple/hello_world_ld.elf" ]; then \
		echo "  $(GREEN)✓ hello_world_ld.elf exists$(NC)"; \
	else \
		echo "  $(RED)✗ Not built (run: make software)$(NC)"; \
	fi
	@echo ""
	@echo "$(YELLOW)Tools:$(NC)"
	@command -v verilator >/dev/null && echo "  $(GREEN)✓ verilator$$NC" || echo "  $(RED)✗ verilator$(NC)"
	@command -v riscv64-unknown-elf-gcc >/dev/null && echo "  $(GREEN)✓ RISC-V gcc$(NC)" || echo "  $(RED)✗ RISC-V gcc$(NC)"
	@echo ""

# ============================================================
# Cleanup Targets
# ============================================================

clean: emulator-clean sim-clean software-clean
	@echo "$(YELLOW)Removing build artifacts...$(NC)"
	@if [ "$(CURDIR)" != "$(BUILD_DIR)" ]; then \
		rm -rf "$(BUILD_DIR)"; \
	fi
	@find . -name "*.o" -delete 2>/dev/null
	@find . -name "*.a" -delete 2>/dev/null
	@echo "$(GREEN)✓ Full clean complete$(NC)"

distclean: clean
	@echo "$(YELLOW)Removing all generated files...$(NC)"
	@rm -rf emulator/obj_dir
	@rm -rf sim/work
	@rm -f *.log
	@echo "$(GREEN)✓ Distribution clean complete$(NC)"

# ============================================================
# Information Targets
# ============================================================

.PHONY: print-%
print-%:
	@echo $* = $($*)

# ============================================================
# Default goals
# ============================================================

.DEFAULT_GOAL := help

# ============================================================
# Silent by default, verbose with V=1
# ============================================================

ifneq ($(V),1)
MAKEFLAGS += --silent
endif
