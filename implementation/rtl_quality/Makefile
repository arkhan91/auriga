PYTHON ?= python3
VERIBLE ?= verible-verilog-lint

.PHONY: all check-sources lint help

all: lint

check-sources:
	$(PYTHON) lint.py --check

lint: check-sources
	$(PYTHON) lint.py --verible "$(VERIBLE)"

help:
	@echo "RTL quality targets:"
	@echo "  make check-sources  Validate the RTL list from the ASIC config"
	@echo "  make lint           Run Verible lint on the configured SoC RTL"
	@echo "Variables: PYTHON, VERIBLE"
