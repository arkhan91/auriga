PYTHON ?= python3
VERIBLE ?= verible-verilog-lint
RUN_TAG ?= auriga-slang-check-$(shell date +%Y%m%d-%H%M%S)

.PHONY: all check-sources lint slang-check help

# Default to the project's available, synthesis-grade SystemVerilog frontend.
# Verible remains an optional style-lint target requiring a separate install.
all: check-sources slang-check

check-sources:
	$(PYTHON) lint.py --check

lint: check-sources
	$(PYTHON) lint.py --verible "$(VERIBLE)"

# Use the same Slang frontend configured by the ASIC flow so packages,
# interfaces, macros, and the complete ordered design source list elaborate
# exactly as they do for synthesis.
slang-check:
	$(MAKE) -C ../asic synth RUN_TAG="$(RUN_TAG)"

help:
	@echo "RTL quality targets:"
	@echo "  make check-sources  Validate the RTL list from the ASIC config"
	@echo "  make lint           Run Verible lint on the configured SoC RTL"
	@echo "  make slang-check    Elaborate/check the ASIC design with the Slang frontend"
	@echo "Variables: PYTHON, VERIBLE, RUN_TAG"
