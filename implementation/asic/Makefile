LIBRELANE ?= librelane
REPO_ROOT := $(abspath ../..)
LIBRELANE_FLAGS ?= --docker-mount $(REPO_ROOT) --docker-no-tty --dockerized
PDK ?= sky130A
SCL ?= sky130_fd_sc_hd
FLOW ?= Classic
JOBS ?= 4
RUN_TAG ?= $(shell date +%Y%m%d-%H%M%S)
RUN_TAG := $(RUN_TAG)
RUNS_DIR ?= $(CURDIR)/runs
ASIC_RUN_DIR := $(abspath $(RUNS_DIR)/$(RUN_TAG))
PDK_ROOT ?=
BOOT_ROM_INIT_FILE ?=
ifneq ($(strip $(BOOT_ROM_INIT_FILE)),)
BOOT_ROM_INIT_ABS := $(if $(filter /%,$(BOOT_ROM_INIT_FILE)),$(BOOT_ROM_INIT_FILE),$(abspath $(REPO_ROOT)/$(BOOT_ROM_INIT_FILE)))
endif
CONFIG := config.json
ASIC_CONFIG := $(ASIC_RUN_DIR)/config.json
ASIC_ARGS = $(LIBRELANE_FLAGS) --flow $(FLOW) --pdk $(PDK) --scl $(SCL) --jobs $(JOBS)
ASIC_ARGS += --design-dir $(CURDIR)
ASIC_ARGS += --run-tag $(RUN_TAG)
ASIC_ARGS += --force-run-dir $(ASIC_RUN_DIR)
ifneq ($(strip $(BOOT_ROM_INIT_FILE)),)
ASIC_ARGS += --override-config 'SYNTH_PARAMETERS=BOOT_ROM_INIT_FILE="$(BOOT_ROM_INIT_ABS)"'
endif
ifneq ($(strip $(PDK_ROOT)),)
ASIC_ARGS += --manual-pdk --pdk-root $(PDK_ROOT)
endif

.PHONY: all check-config check-rom-image prepare-run-dir lint synth run rtl2gds help

all: run

check-config: check-rom-image
	python3 scripts/check_config.py

ifneq ($(strip $(BOOT_ROM_INIT_FILE)),)
check-rom-image:
	@test -f "$(BOOT_ROM_INIT_ABS)" || { echo "ERROR: ROM image not found: $(BOOT_ROM_INIT_ABS)" >&2; exit 1; }
else
check-rom-image:
	@:
endif

prepare-run-dir:
	mkdir -p "$(ASIC_RUN_DIR)"
	python3 scripts/prepare_config.py --config "$(CONFIG)" --output-dir "$(ASIC_RUN_DIR)" $(if $(strip $(PDK_ROOT)),--pdk-root "$(PDK_ROOT)")

lint: check-config prepare-run-dir
	$(LIBRELANE) $(ASIC_ARGS) --to Checker.LintWarnings "$(ASIC_CONFIG)"

synth: check-config prepare-run-dir
	$(LIBRELANE) $(ASIC_ARGS) --to Checker.YosysSynthChecks "$(ASIC_CONFIG)"

run: check-config prepare-run-dir
	$(LIBRELANE) $(ASIC_ARGS) "$(ASIC_CONFIG)"

rtl2gds: run

help:
	@echo "ASIC RTL-to-GDS targets:"
	@echo "  make check-config  Validate RTL and SDC inputs"
	@echo "  make lint          Run RTL lint steps in LibreLane"
	@echo "  make synth         Run RTL lint and synthesis checks"
	@echo "  make run           Run the complete Classic RTL-to-GDS flow"
	@echo "  make rtl2gds       Alias for the complete RTL-to-GDS flow"
	@echo "Variables: LIBRELANE, LIBRELANE_FLAGS, PDK, SCL, FLOW, JOBS, RUN_TAG, RUNS_DIR, PDK_ROOT, BOOT_ROM_INIT_FILE"
