LIBRELANE ?= librelane
LIBRELANE_FLAGS ?= --dockerized
PDK ?= sky130A
SCL ?= sky130_fd_sc_hd
FLOW ?= Classic
JOBS ?= 4
RUN_TAG ?=
PDK_ROOT ?=
CONFIG := config.json
ASIC_ARGS = $(LIBRELANE_FLAGS) --flow $(FLOW) --pdk $(PDK) --scl $(SCL) --jobs $(JOBS)
ifneq ($(strip $(RUN_TAG)),)
ASIC_ARGS += --run-tag $(RUN_TAG)
endif
ifneq ($(strip $(PDK_ROOT)),)
ASIC_ARGS += --manual-pdk --pdk-root $(PDK_ROOT)
endif

.PHONY: all check-config lint synth run help

all: run

check-config:
	python3 scripts/check_config.py

lint: check-config
	$(LIBRELANE) $(ASIC_ARGS) --to Checker.LintWarnings $(CONFIG)

synth: check-config
	$(LIBRELANE) $(ASIC_ARGS) --to Checker.YosysSynthChecks $(CONFIG)

run: check-config
	$(LIBRELANE) $(ASIC_ARGS) $(CONFIG)

help:
	@echo "ASIC RTL-to-GDS targets:"
	@echo "  make check-config  Validate RTL and SDC inputs"
	@echo "  make lint          Run RTL lint steps in LibreLane"
	@echo "  make synth         Run RTL lint and synthesis checks"
	@echo "  make run           Run the complete Classic RTL-to-GDS flow"
	@echo "Variables: LIBRELANE, LIBRELANE_FLAGS, PDK, SCL, FLOW, JOBS, RUN_TAG, PDK_ROOT"
