VERILATOR ?= verilator
BUILD_DIR := build
TL_RTL := ../../interconnects/tilelink/rtl
GPIO_RTL := ../gpio/rtl/gpio.sv
TIMER_RTL := ../timer/rtl/timer.sv
UART_RTL := ../uart/rtl/uart_tlul.sv
SPI_RTL := ../spi/rtl/spi_master_tlul.sv
TB := ../tb/tb_tlul_peripherals.sv

.PHONY: all test clean

all: test

test: $(BUILD_DIR)/Vtb_tlul_peripherals
	cd $(BUILD_DIR) && ./Vtb_tlul_peripherals

$(BUILD_DIR)/Vtb_tlul_peripherals: $(TB) $(TL_RTL)/tlul_pkg.sv \
		$(GPIO_RTL) $(TIMER_RTL) $(UART_RTL) $(SPI_RTL)
	mkdir -p $(BUILD_DIR)
	$(VERILATOR) --binary --timing --trace --timescale 1ns/1ps \
		-Wno-fatal --top-module tb_tlul_peripherals -Mdir $(BUILD_DIR) \
		$(TL_RTL)/tlul_pkg.sv $(GPIO_RTL) $(TIMER_RTL) \
		$(UART_RTL) $(SPI_RTL) $(TB)

clean:
	rm -rf $(BUILD_DIR)
