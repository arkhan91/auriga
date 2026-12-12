PYTHON ?= python3
REPO ?= $(abspath ../../../..)
ACT_REPO ?=
ACT_WORKDIR ?= work
ACT_EXTENSIONS ?= I,M
ACT_ELF_DIR ?= $(ACT_REPO)/$(ACT_WORKDIR)/auriga-rv32im/elfs
UVM_SIM ?= ../uvm/build/Vcore_uvm_tb
OBJCOPY ?= riscv64-unknown-elf-objcopy
NM ?= riscv64-unknown-elf-nm

.PHONY: help generate run clean

help:
	@echo "ACT4 RISC-V architectural test flow"
	@echo "  make generate ACT_REPO=/path/to/riscv-arch-test"
	@echo "  make run ACT_ELF_DIR=/path/to/auriga-rv32im/elfs"
	@echo "Set ACT_REPO to an ACT4 checkout and install its documented tools first."

generate:
	@test -n "$(ACT_REPO)" || { echo "Set ACT_REPO to an ACT4 checkout."; exit 1; }
	$(MAKE) -C "$(ACT_REPO)" CONFIG_FILES="$(CURDIR)/test_config.yaml" \
		WORKDIR="$(ACT_WORKDIR)" EXTENSIONS="$(ACT_EXTENSIONS)"

run:
	@test -x "$(UVM_SIM)" || { echo "Build the UVM simulator first (make -C ../uvm build)."; exit 1; }
	$(PYTHON) $(REPO)/scripts/run_core_act.py --elf-dir "$(ACT_ELF_DIR)" --sim "$(UVM_SIM)" \
		--objcopy "$(OBJCOPY)" --nm "$(NM)" --results-dir "../uvm/results/act"

clean:
	@test -n "$(ACT_REPO)" || { echo "Set ACT_REPO to an ACT4 checkout."; exit 1; }
	$(MAKE) -C "$(ACT_REPO)" clean WORKDIR="$(ACT_WORKDIR)"
