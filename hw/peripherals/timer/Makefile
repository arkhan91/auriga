VERILATOR ?= verilator
BUILD_DIR := build
TL_PKG := ../../interconnects/tilelink/rtl/tlul_pkg.sv

.PHONY: all test clean

all: test

test: $(BUILD_DIR)/Vtb_timer
	cd $(BUILD_DIR) && ./Vtb_timer

$(BUILD_DIR)/Vtb_timer: rtl/timer.sv tb/tb_timer.sv $(TL_PKG)
	mkdir -p $(BUILD_DIR)
	$(VERILATOR) --binary --timing --timescale 1ns/1ps \
		-Wno-fatal --top-module tb_timer -Mdir $(BUILD_DIR) \
		$(TL_PKG) rtl/timer.sv tb/tb_timer.sv

clean:
	rm -rf $(BUILD_DIR)
