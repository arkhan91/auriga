# Shared build and coverage rules of the Verilator UVM benches.
#
# A bench Makefile sets, before including this file:
#   TOP             testbench top module; the simulator is $(BUILD_DIR)/V$(TOP)
#   SOURCES         Verilator source arguments in compile order (files or -F lists)
#   VFLAGS          extra Verilator options (optional)
#   COVERAGE_TESTS  targets that `make coverage` runs first
#
# Targets added here: check-uvm, build, coverage, coverage-report, clean,
# clean-results. The build is incremental: Verilator writes its dependencies
# (--MMD), so sources, `include files and the command line are all tracked.

SCRIPTS_DIR := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
BENCH_MAKEFILES := $(MAKEFILE_LIST)

VERILATOR ?= verilator
VERILATOR_COVERAGE ?= verilator_coverage
PYTHON ?= python3
# First Accellera UVM source tree found in the usual places; override with UVM_HOME=
UVM_HOME ?= $(firstword $(wildcard $(CURDIR)/.deps/uvm-core $(HOME)/.local/share/uvm-core /usr/local/share/uvm /usr/share/uvm /opt/uvm))
BUILD_DIR ?= build
BUILD_JOBS ?= 4

UVM_SRC := $(UVM_HOME)/src
UVM_PKG := $(UVM_SRC)/uvm_pkg.sv
SIM := $(BUILD_DIR)/V$(TOP)
RUNNER := $(SCRIPTS_DIR)/run_test.sh
DEPS := $(BUILD_DIR)/deps.mk
BUILD_STAMP := $(BUILD_DIR)/build_command
# --build-jobs is left out so that changing the parallelism does not rebuild.
BUILD_COMMAND = $(VERILATOR) --binary --timing --assert --coverage $(VFLAGS) \
	--MMD --MP -Wno-fatal -DUVM_NO_DPI +incdir+$(UVM_SRC) +incdir+. \
	--top-module $(TOP) --Mdir $(BUILD_DIR) $(SOURCES)

.PHONY: build check-uvm coverage coverage-report clean clean-results FORCE

check-uvm:
	@test -f "$(UVM_PKG)" || { echo "Set UVM_HOME to an Accellera UVM source installation (the directory that contains src/uvm_pkg.sv)."; exit 1; }

# Rewritten only when the command line changes, e.g. another UVM_HOME.
$(BUILD_STAMP): FORCE
	@mkdir -p "$(BUILD_DIR)"
	@printf '%s\n' '$(BUILD_COMMAND)' | cmp -s - "$@" || printf '%s\n' '$(BUILD_COMMAND)' > "$@"

$(SIM): $(BUILD_STAMP) $(BENCH_MAKEFILES) | check-uvm
	mkdir -p "$(BUILD_DIR)" results
	$(BUILD_COMMAND) --build-jobs $(BUILD_JOBS)
	sed '1s|^[^:]*:|$(SIM):|' "$(BUILD_DIR)/V$(TOP)__ver.d" > "$(DEPS)"
	@touch "$(SIM)"

build: check-uvm $(SIM)
	@mkdir -p results

-include $(DEPS)

coverage: $(COVERAGE_TESTS)
	@$(MAKE) --no-print-directory coverage-report

# Merge whatever is in results/ and write the HTML report and test ranking.
coverage-report:
	@rm -f results/merged.coverage.dat
	@ls results/*.coverage.dat >/dev/null 2>&1 || { echo "No coverage data in results/; run a test first."; exit 1; }
	$(VERILATOR_COVERAGE) --report summary,hier results/*.coverage.dat
	$(PYTHON) "$(SCRIPTS_DIR)/coverage_html.py" --verilator-coverage "$(VERILATOR_COVERAGE)" \
		--merged results/merged.coverage.dat --info results/coverage.info \
		--out results/coverage_html --exclude '$(UVM_SRC)/*' --exclude '*/verilator/include/*' \
		results/*.coverage.dat

clean:
	rm -rf "$(BUILD_DIR)"

clean-results:
	rm -rf results/coverage_html
	rm -f results/*.log results/*.coverage.dat results/coverage.info results/*.vcd
