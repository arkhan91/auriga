VERILATOR ?= verilator
BUILD_DIR := build
TL_PKG := ../../interconnects/tilelink/rtl/tlul_pkg.sv

.PHONY: all test clean

all: test

test: $(BUILD_DIR)/Vtb_i2c_tlul
	cd $(BUILD_DIR) && ./Vtb_i2c_tlul

$(BUILD_DIR)/Vtb_i2c_tlul: rtl/i2c_tlul.sv tb/tb_i2c_tlul.sv $(TL_PKG)
	mkdir -p $(BUILD_DIR)
	$(VERILATOR) --binary --timing --timescale 1ns/1ps \
		-Wno-fatal --top-module tb_i2c_tlul -Mdir $(BUILD_DIR) \
		$(TL_PKG) rtl/i2c_tlul.sv tb/tb_i2c_tlul.sv

clean:
	rm -rf $(BUILD_DIR)
