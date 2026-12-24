# Core verification entry point. Run inside Linux/WSL with Verilator and, for the ISA
# targets, a riscv64-unknown-elf toolchain.
#
#   make regress     everything below except the ACT4 flow
#   make unit        standalone core testbenches (core_tb, core_perf_tb, core_debug_tb,
#                    mul_div_tb for the three multiply/divide implementations)
#   make isa         riscv-tests rv32ui/rv32um + directed tests on the bare core (full profile)
#   make profiles    the ISA flow on every profile, with RV32I and RV32E, plus knob overrides
#   make isa-soc     the same tests through the TileLink bridge in auriga_tlul_soc
#   make isa-tcm     the same tests running from the core-local ITCM (no bus access at all)
#   make uvm         UVM directed suite (needs UVM_HOME)
#   make compliance  ACT4 flow (needs ACT_REPO, see compliance/README.md)

VERILATOR ?= verilator
PYTHON    ?= python3
REPO      ?= $(abspath ../../..)
BUILD     ?= build
CORE_LIST := ../core.f
DEBUG_WAITS ?= 0 1 4 9
ISA_ARGS  ?=
RUNNER    := $(PYTHON) $(REPO)/scripts/run_core_isa_tests.py $(ISA_ARGS)
PROFILES  := smallest small medium performance full

.PHONY: all regress unit isa profiles isa-soc isa-tcm uvm compliance clean

all: regress

regress: unit isa profiles isa-soc isa-tcm uvm

unit:
	@mkdir -p $(BUILD)
	@for t in core_tb core_perf_tb core_debug_tb mul_div_tb; do \
		$(VERILATOR) --binary --timing -Wno-fatal --top-module $$t \
			-Mdir $(BUILD)/$$t -F $(CORE_LIST) ../tb/$$t.sv >$(BUILD)-$$t.log 2>&1 \
			|| { echo "$$t: build failed, see $(BUILD)-$$t.log"; exit 1; }; \
	done
	$(BUILD)/core_tb/Vcore_tb
	$(BUILD)/core_perf_tb/Vcore_perf_tb
	$(BUILD)/mul_div_tb/Vmul_div_tb
	@for w in $(DEBUG_WAITS); do \
		$(BUILD)/core_debug_tb/Vcore_debug_tb +iwait=$$w || exit 1; \
	done

isa:
	$(RUNNER) --dut core --waits 0:0,3:3,7:5

# Every profile with the RV32I and the RV32E base, then individual knobs: the legacy
# four-counter configuration, a handler at TRAP_ADDR, and Zmmul.
profiles:
	@for p in $(PROFILES); do \
		$(RUNNER) --profile $$p --waits 0:0,3:3,7:5 || exit 1; \
		$(RUNNER) --profile $$p --rv32e --waits 0:0,3:3,7:5 || exit 1; \
	done
	$(RUNNER) --profile full --core-param HPM_COUNTERS=4 --waits 0:0,3:3
	$(RUNNER) --profile small --core-param TRAP_ADDR=0x100 --only trap_addr
	$(RUNNER) --profile small --rv32e --core-param TRAP_ADDR=0x100 --only trap_addr
	$(RUNNER) --profile medium --core-param M_LEVEL=1 --only zmmul --waits 0:0,3:3
	$(RUNNER) --profile performance --rv32e --core-param M_LEVEL=1 --only zmmul --waits 0:0,3:3
	$(RUNNER) --profile performance --core-param MULDIV_STYLE=2 --waits 0:0,3:3,7:5
	$(RUNNER) --profile full --core-param BTB_ENTRIES=0 --waits 0:0,3:3
	$(RUNNER) --profile full --core-param BTB_ENTRIES=2 --waits 0:0,3:3,7:5
	$(RUNNER) --profile small --core-param BTB_ENTRIES=64 --waits 0:0,3:3

isa-soc:
	$(RUNNER) --dut soc
	$(RUNNER) --dut soc --profile smallest
	$(RUNNER) --dut soc --profile small
	$(RUNNER) --dut soc --profile medium
	$(RUNNER) --dut soc --profile full

isa-tcm:
	$(RUNNER) --dut soc-tcm
	$(RUNNER) --dut soc-tcm --profile small

uvm:
	$(MAKE) -C uvm test

compliance:
	$(MAKE) -C compliance generate
	$(MAKE) -C uvm build
	$(MAKE) -C compliance run

clean:
	$(MAKE) -C uvm clean
	rm -rf $(BUILD) $(BUILD)-*.log compliance/isa/work
