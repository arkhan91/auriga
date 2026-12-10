#!/usr/bin/env make
# Auriga RISC-V & TileLink-UL SoC - Top-Level Makefile
#
# Orchestrates builds, register generation, verification, and software across Auriga:
#  - Registers & exports (SV reg bank/pkg, JSON catalog, IP-XACT XML, Markdown, C headers)
#  - Core emulator (Verilator)
#  - SoC / subsystem testbenches (memory, peripherals, system, SPI UVM)
#  - Software (RISC-V bare-metal programs & benchmarks)
#
# See doc/BUILD.md and doc/STRUCTURE.md for project layout and details.

.PHONY: all help info clean distclean status check-tools \
        regs regs-clean \
        emulator emulator-build emulator-run emulator-clean \
        soc-test sim sim-clean \
        software software-clean \
        docs

# Color output
RED    := \033[0;31m
GREEN  := \033[0;32m
YELLOW := \033[1;33m
BLUE   := \033[0;34m
NC     := \033[0m # No Color

# Paths (adjust PROJECT_ROOT if this Makefile lives in a subdirectory like scripts/ or build/)
PROJECT_ROOT ?= $(CURDIR)
EMULATOR_DIR := $(PROJECT_ROOT)/emulator
SIM_DIR      := $(PROJECT_ROOT)/build
SW_DIR       := $(PROJECT_ROOT)/sw
SCRIPTS_DIR  := $(PROJECT_ROOT)/scripts
TOOLS_DIR    := $(PROJECT_ROOT)/tools
BUILD_DIR    := $(PROJECT_ROOT)/build

# Register generator & discovered peripheral specs
REG_GEN      := $(TOOLS_DIR)/reggen/gen_regs.py
REG_SPECS    := $(wildcard $(PROJECT_ROOT)/hw/peripherals/*/data/*_regs.json)

# ============================================================
# Default target
# ============================================================

.DEFAULT_GOAL := help

all: info regs emulator software
	@echo "$(GREEN)✓ Full build complete$(NC)"
	@echo ""
	@echo "Next steps:"
	@echo "  $(BLUE)make emulator-run$(NC)  - Run core emulator"
	@echo "  $(BLUE)make soc-test$(NC)      - Run SoC & peripheral testbenches"
	@echo "  $(BLUE)make status$(NC)        - Check build status"
	@echo "  $(BLUE)make help$(NC)          - Show all targets"

help:
	@echo "$(BLUE)╔════════════════════════════════════════════════════════════╗$(NC)"
	@echo "$(BLUE)║  Auriga RISC-V & TileLink-UL SoC - Build System            ║$(NC)"
	@echo "$(BLUE)╚════════════════════════════════════════════════════════════╝$(NC)"
	@echo ""
	@echo "$(YELLOW)PRIMARY TARGETS:$(NC)"
	@echo "  $(GREEN)make all$(NC)              - Generate regs + build emulator + software"
	@echo "  $(GREEN)make regs$(NC)             - Generate SV regs, JSON, IP-XACT XML, MD & C headers"
	@echo "  $(GREEN)make emulator$(NC)         - Build Verilator emulator"
	@echo "  $(GREEN)make soc-test$(NC)         - Run memory, peripheral & system Verilator suites"
	@echo "  $(GREEN)make software$(NC)         - Build RISC-V software & benchmarks"
	@echo "  $(GREEN)make docs$(NC)             - Show documentation entry points"
	@echo ""
	@echo "$(YELLOW)EMULATOR & SIMULATION TARGETS:$(NC)"
	@echo "  $(GREEN)make emulator-build$(NC)   - Compile Verilator emulator"
	@echo "  $(GREEN)make emulator-run$(NC)     - Run Verilator emulator"
	@echo "  $(GREEN)make emulator-clean$(NC)   - Clean emulator build"
	@echo "  $(GREEN)make sim$(NC)              - Build ModelSim simulation"
	@echo "  $(GREEN)make sim-clean$(NC)        - Clean ModelSim build"
	@echo ""
	@echo "$(YELLOW)REGISTER & SOFTWARE TARGETS:$(NC)"
	@echo "  $(GREEN)make regs-clean$(NC)       - Remove generated register files"
	@echo "  $(GREEN)make software-clean$(NC)   - Clean software build"
	@echo ""
	@echo "$(YELLOW)UTILITY TARGETS:$(NC)"
	@echo "  $(GREEN)make info$(NC)             - Show project directories and specs"
	@echo "  $(GREEN)make status$(NC)           - Check built artifacts and tools"
	@echo "  $(GREEN)make check-tools$(NC)      - Verify required tools"
	@echo "  $(GREEN)make clean$(NC)            - Clean build & generated artifacts"
	@echo "  $(GREEN)make distclean$(NC)        - Deep clean including obj_dir, work & logs"
	@echo ""
	@echo "$(YELLOW)EXAMPLE WORKFLOWS:$(NC)"
	@echo "  Regs + SoC tests:               $(BLUE)make regs soc-test$(NC)"
	@echo "  Build & run emulator:           $(BLUE)make emulator emulator-run$(NC)"
	@echo "  Clean rebuild:                  $(BLUE)make clean && make all$(NC)"
	@echo ""

info:
	@echo "$(BLUE)Project: Auriga RISC-V & TileLink-UL SoC$(NC)"
	@echo "Location: $(PROJECT_ROOT)"
	@echo ""
	@echo "$(YELLOW)Components:$(NC)"
	@echo "  Emulator:   $(EMULATOR_DIR)"
	@echo "  Sim/Build:  $(SIM_DIR)"
	@echo "  Software:   $(SW_DIR)"
	@echo "  Scripts:    $(SCRIPTS_DIR)"
	@echo "  Tools:      $(TOOLS_DIR)"
	@echo "  Reg specs:  $(if $(REG_SPECS),$(REG_SPECS),none found under hw/peripherals/*/data/*_regs.json)"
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
# REGISTER GENERATION Targets
# ============================================================

regs: check-tools
	@echo "$(YELLOW)Generating peripheral register interfaces & exports...$(NC)"
	@if [ ! -f "$(REG_GEN)" ]; then \
		echo "$(RED)✗ Register generator not found: $(REG_GEN)$(NC)"; \
		exit 1; \
	fi
	@if [ -z "$(strip $(REG_SPECS))" ]; then \
		echo "$(YELLOW)○ No *_regs.json specs found under hw/peripherals/*/data/$(NC)"; \
	else \
		for spec in $(REG_SPECS); do \
			pdir=$$(dirname "$$(dirname "$$spec")"); \
			pname=$$(basename "$$pdir"); \
			echo "  -> $$pname ($$spec)"; \
			python3 "$(REG_GEN)" "$$spec" \
				--rtl-dir "$$pdir/rtl/generated" \
				--doc-dir "$$pdir/doc/generated" \
				--sw-dir "$(SW_DIR)/include/generated"; \
		done; \
	fi
	@echo "$(GREEN)✓ Register generation complete$(NC)"

regs-clean:
	@echo "$(YELLOW)Cleaning generated register files...$(NC)"
	@rm -rf $(PROJECT_ROOT)/hw/peripherals/*/rtl/generated \
	       $(PROJECT_ROOT)/hw/peripherals/*/doc/generated \
	       $(SW_DIR)/include/generated
	@echo "$(GREEN)✓ Generated register files cleaned$(NC)"

# ============================================================
# EMULATOR Targets (Verilator)
# ============================================================

emulator: emulator-build
	@echo "$(GREEN)✓ Emulator ready$(NC)"

emulator-build: check-tools
	@echo "$(YELLOW)Building Verilator emulator...$(NC)"
	@mkdir -p $(BUILD_DIR)
	@$(MAKE) -C $(EMULATOR_DIR) compile
	@$(MAKE) -C $(EMULATOR_DIR) build
	@echo "$(GREEN)✓ Emulator build complete$(NC)"

emulator-run:
	@echo "$(YELLOW)Running emulation...$(NC)"
	@$(MAKE) -C $(EMULATOR_DIR) run
	@echo "$(GREEN)✓ Emulation complete$(NC)"

emulator-clean:
	@echo "$(YELLOW)Cleaning emulator...$(NC)"
	@$(MAKE) -C $(EMULATOR_DIR) clean 2>/dev/null || true
	@rm -rf $(BUILD_DIR)/emulator
	@echo "$(GREEN)✓ Emulator cleaned$(NC)"

# ============================================================
# SOC / SUBSYSTEM & MODELSIM Targets
# ============================================================

soc-test: regs check-tools
	@echo "$(YELLOW)Running Auriga TileLink-UL verification suites...$(NC)"
	@$(MAKE) -C $(PROJECT_ROOT)/hw/memory/verilator_tb test
	@$(MAKE) -C $(PROJECT_ROOT)/hw/peripherals/verilator_tb test
	@$(MAKE) -C $(PROJECT_ROOT)/hw/system/verilator_tb test
	@echo "$(GREEN)✓ SoC verification suites complete$(NC)"

sim: check-tools
	@echo "$(YELLOW)Building ModelSim simulation...$(NC)"
	@if [ -f "$(SIM_DIR)/Makefile" ]; then \
		$(MAKE) -C $(SIM_DIR); \
		echo "$(GREEN)✓ Simulation build complete$(NC)"; \
	else \
		echo "$(RED)✗ Simulation Makefile not found at $(SIM_DIR)/Makefile$(NC)"; \
	fi

sim-clean:
	@echo "$(YELLOW)Cleaning simulation...$(NC)"
	@if [ -f "$(SIM_DIR)/Makefile" ]; then \
		$(MAKE) -C $(SIM_DIR) clean 2>/dev/null || true; \
	fi
	@rm -rf $(BUILD_DIR)/sim $(SIM_DIR)/work
	@echo "$(GREEN)✓ Simulation cleaned$(NC)"

# ============================================================
# SOFTWARE Targets
# ============================================================

software: check-tools
	@echo "$(YELLOW)Building software...$(NC)"
	@mkdir -p $(BUILD_DIR)/software
	@if [ -f "$(SW_DIR)/Makefile" ]; then \
		$(MAKE) -C $(SW_DIR); \
	elif [ -x "$(SW_DIR)/simple/benchmark_runner.sh" ]; then \
		$(SW_DIR)/simple/benchmark_runner.sh --all; \
	fi
	@echo "$(GREEN)✓ Software build complete$(NC)"

software-clean:
	@echo "$(YELLOW)Cleaning software...$(NC)"
	@if [ -f "$(SW_DIR)/Makefile" ]; then \
		$(MAKE) -C $(SW_DIR) clean 2>/dev/null || true; \
	fi
	@rm -rf $(BUILD_DIR)/software
	@echo "$(GREEN)✓ Software cleaned$(NC)"

# ============================================================
# DOCUMENTATION Targets
# ============================================================

docs:
	@echo "$(YELLOW)Documentation structure:$(NC)"
	@echo "  Project:  doc/"
	@echo "  Modules:  hw/*/doc/"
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
		echo "  Size: $$(stat -f%z '$(EMULATOR_DIR)/Vauriga' 2>/dev/null || stat -c%s '$(EMULATOR_DIR)/Vauriga' 2>/dev/null) bytes"; \
	else \
		echo "  $(RED)✗ Not built (run: make emulator-build)$(NC)"; \
	fi
	@echo ""
	@echo "$(YELLOW)Generated Registers:$(NC)"
	@if [ -n "$(strip $(REG_SPECS))" ]; then \
		echo "  Specs found: $(words $(REG_SPECS))"; \
	else \
		echo "  $(YELLOW)○ No *_regs.json specs found$(NC)"; \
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
	@command -v verilator >/dev/null 2>&1 && echo "  $(GREEN)✓ verilator$(NC)" || echo "  $(RED)✗ verilator$(NC)"
	@command -v riscv64-unknown-elf-gcc >/dev/null 2>&1 && echo "  $(GREEN)✓ RISC-V gcc$(NC)" || echo "  $(RED)✗ RISC-V gcc$(NC)"
	@echo ""

# ============================================================
# Cleanup Targets
# ============================================================

clean: emulator-clean sim-clean software-clean regs-clean
	@echo "$(YELLOW)Removing build artifacts...$(NC)"
	@if [ "$(CURDIR)" != "$(BUILD_DIR)" ]; then \
		rm -rf "$(BUILD_DIR)"; \
	fi
	@find "$(PROJECT_ROOT)" -name "*.o" -delete 2>/dev/null || true
	@find "$(PROJECT_ROOT)" -name "*.a" -delete 2>/dev/null || true
	@echo "$(GREEN)✓ Full clean complete$(NC)"

distclean: clean
	@echo "$(YELLOW)Removing all generated files...$(NC)"
	@rm -rf "$(EMULATOR_DIR)/obj_dir"
	@rm -rf "$(SIM_DIR)/work"
	@rm -f "$(PROJECT_ROOT)"/*.log
	@echo "$(GREEN)✓ Distribution clean complete$(NC)"

# ============================================================
# Information Targets
# ============================================================

.PHONY: print-%
print-%:
	@echo $* = $($*)

# ============================================================
# Silent by default, verbose with V=1
# ============================================================

ifneq ($(V),1)
MAKEFLAGS += --silent
endif