VERILATOR ?= verilator
GTKWAVE ?= gtkwave
MODULE ?= all

COMMON_DIR := $(abspath ..)
RTL_DIR := $(COMMON_DIR)/rtl
BUILD_DIR := build
TESTS := tb_datapath tb_sequential tb_async_ff \
	tb_cdc_modules tb_sync_modules tb_utility_extra \
	tb_control_extra tb_buffer_extra tb_cdc_extra tb_memory_extra tb_apb_extra \
	tb_arbiter_extra tb_soc_extra tb_crc_parity_pipeline
MODULE_TESTS := address_decoder apb_interconnect_lite async_ff async_ff_en \
	async_ff_en_ack async_fifo bin_to_gray bus_interconnect bus_sync \
	cdc_data_stable cdc_gray_ptr cdc_handshake cdc_pulse_sync clk_switch \
	clock_mux counter counter_up counter_val crc demux demux_pipe dp_memory \
	edge_detector fifo_scd gray_to_bin instruction_buffer lfsr \
	multi_address_decoder mux mux_controller mux_pipe parity_checker \
	priority_arbiter pulse_sync reset_sync rv_pipeline sram sync_ff

.PHONY: all build test module-test clean help list modules $(TESTS) wave \
	$(addprefix test_,$(MODULE_TESTS))

all: test

build: $(foreach test,$(TESTS),$(BUILD_DIR)/$(test)/V$(test))

RUN_TESTS_all := $(TESTS)
RUN_TESTS_address_decoder := tb_soc_extra
RUN_TESTS_apb_interconnect_lite := tb_apb_extra
RUN_TESTS_async_ff := tb_async_ff
RUN_TESTS_async_ff_en := tb_cdc_extra
RUN_TESTS_async_ff_en_ack := tb_cdc_extra
RUN_TESTS_async_fifo := tb_memory_extra
RUN_TESTS_bin_to_gray := tb_datapath
RUN_TESTS_bus_interconnect := tb_apb_extra
RUN_TESTS_bus_sync := tb_cdc_extra
RUN_TESTS_cdc_data_stable := tb_cdc_modules
RUN_TESTS_cdc_gray_ptr := tb_cdc_modules
RUN_TESTS_cdc_handshake := tb_cdc_modules
RUN_TESTS_cdc_pulse_sync := tb_cdc_modules
RUN_TESTS_clk_switch := tb_control_extra
RUN_TESTS_clock_mux := tb_control_extra
RUN_TESTS_counter := tb_arbiter_extra
RUN_TESTS_counter_up := tb_sequential
RUN_TESTS_counter_val := tb_control_extra
RUN_TESTS_crc := tb_crc_parity_pipeline
RUN_TESTS_demux := tb_datapath
RUN_TESTS_demux_pipe := tb_buffer_extra
RUN_TESTS_dp_memory := tb_memory_extra
RUN_TESTS_edge_detector := tb_sync_modules
RUN_TESTS_fifo_scd := tb_memory_extra
RUN_TESTS_gray_to_bin := tb_datapath
RUN_TESTS_instruction_buffer := tb_buffer_extra
RUN_TESTS_lfsr := tb_utility_extra
RUN_TESTS_multi_address_decoder := tb_soc_extra
RUN_TESTS_mux := tb_datapath
RUN_TESTS_mux_controller := tb_buffer_extra
RUN_TESTS_mux_pipe := tb_buffer_extra
RUN_TESTS_parity_checker := tb_crc_parity_pipeline
RUN_TESTS_priority_arbiter := tb_arbiter_extra
RUN_TESTS_pulse_sync := tb_control_extra
RUN_TESTS_reset_sync := tb_control_extra
RUN_TESTS_rv_pipeline := tb_crc_parity_pipeline
RUN_TESTS_sram := tb_memory_extra
RUN_TESTS_sync_ff := tb_sequential

test: $(RUN_TESTS_$(MODULE))
	@if [ -z "$(RUN_TESTS_$(MODULE))" ]; then \
		echo "No Verilator test is registered for module '$(MODULE)'."; \
		echo "Run 'make modules' to list available modules."; \
		exit 2; \
	fi

WAVE_TEST := $(firstword $(RUN_TESTS_$(MODULE)))
wave: $(WAVE_TEST)
	@if [ -z "$(WAVE_TEST)" ]; then \
		echo "No Verilator test is registered for module '$(MODULE)'."; \
		exit 2; \
	fi
	@if ! command -v $(GTKWAVE) >/dev/null 2>&1; then \
		echo "GTKWave was not found. Install it or set GTKWAVE=/path/to/gtkwave."; \
		exit 127; \
	fi
	$(GTKWAVE) $(BUILD_DIR)/$(WAVE_TEST)/wave.vcd

DATAPATH_RTL := $(RTL_DIR)/bin_to_gray.sv $(RTL_DIR)/gray_to_bin.sv \
	$(RTL_DIR)/mux.sv $(RTL_DIR)/demux.sv
SEQUENTIAL_RTL := $(RTL_DIR)/counter_up.sv $(RTL_DIR)/sync_ff.sv
ASYNC_FF_RTL := $(RTL_DIR)/async_ff.sv
RTL_tb_cdc_modules := $(RTL_DIR)/cdc_gray_ptr.sv \
	$(RTL_DIR)/cdc_pulse_sync.sv $(RTL_DIR)/cdc_handshake.sv \
	$(RTL_DIR)/cdc_data_stable.sv
RTL_tb_sync_modules := $(RTL_DIR)/async_ff.sv $(RTL_DIR)/sync_ff.sv \
	$(RTL_DIR)/edge_detector.sv
RTL_tb_control_extra := $(RTL_DIR)/counter_val.sv $(RTL_DIR)/clk_mux.sv \
	$(RTL_DIR)/clk_switch.sv $(RTL_DIR)/pulse_sync.sv \
	$(RTL_DIR)/edge_detector.sv $(RTL_DIR)/sync_ff.sv $(RTL_DIR)/reset_sync.sv
RTL_tb_buffer_extra := $(RTL_DIR)/mux_pipe.sv $(RTL_DIR)/priority_arbiter.sv \
	$(RTL_DIR)/instruction_buffer.sv
RTL_tb_cdc_extra := $(RTL_DIR)/async_ff_en.sv $(RTL_DIR)/async_ff_en_ack.sv \
	$(RTL_DIR)/bus_sync.sv $(RTL_DIR)/edge_detector.sv $(RTL_DIR)/sync_ff.sv
RTL_tb_memory_extra := $(RTL_DIR)/fifo_async.sv $(RTL_DIR)/sram.sv \
	$(RTL_DIR)/dp_memory.sv $(RTL_DIR)/fifo_scd.sv
RTL_tb_apb_extra := $(RTL_DIR)/apb_interconnect_lite.sv \
	$(RTL_DIR)/bus_interconnect.sv $(RTL_DIR)/address_decoder.sv \
	$(RTL_DIR)/priority_arbiter.sv
RTL_tb_utility_extra := $(RTL_DIR)/lfsr.sv
RTL_tb_arbiter_extra := $(RTL_DIR)/counter.sv $(RTL_DIR)/priority_arbiter.sv
RTL_tb_soc_extra := $(RTL_DIR)/address_decoder.sv $(RTL_DIR)/multi_address_decoder.sv
RTL_tb_crc_parity_pipeline := $(RTL_DIR)/crc.sv $(RTL_DIR)/parity_checker.sv \
	$(RTL_DIR)/rv_pipeline.sv
TB_tb_cdc_modules := $(COMMON_DIR)/tb/tb_cdc_modules.sv
TB_tb_sync_modules := $(COMMON_DIR)/tb/tb_sync_modules.sv
TB_tb_control_extra := tb_control_extra.sv
TB_tb_buffer_extra := tb_buffer_extra.sv
TB_tb_cdc_extra := tb_cdc_extra.sv
TB_tb_memory_extra := tb_memory_extra.sv
TB_tb_apb_extra := tb_apb_extra.sv
TB_tb_utility_extra := tb_utility_extra.sv
TB_tb_arbiter_extra := tb_arbiter_extra.sv
TB_tb_soc_extra := tb_soc_extra.sv
TB_tb_crc_parity_pipeline := tb_crc_parity_pipeline.sv

define TEST_template
$(BUILD_DIR)/$(1)/V$(1): $$(TB_$(1)) $$(RTL_$(1))
	@mkdir -p $(BUILD_DIR)/$(1)
	$(VERILATOR) --binary --timing --trace --timescale 1ns/1ps \
		-Wno-fatal $$(VERILATOR_FLAGS_$(1)) --top-module $$(or $$(TOP_$(1)),$(1)) \
		-I$(COMMON_DIR)/tb -Mdir $(BUILD_DIR)/$(1) $$(RTL_$(1)) $$(TB_$(1))

$(1): $(BUILD_DIR)/$(1)/V$(1)
	@cd $(BUILD_DIR)/$(1) && ./V$(1)
endef

RTL_tb_datapath := $(DATAPATH_RTL)
RTL_tb_sequential := $(SEQUENTIAL_RTL)
VERILATOR_FLAGS_tb_sequential := -Wno-WIDTHEXPAND -Wno-COMBDLY
RTL_tb_async_ff := $(ASYNC_FF_RTL)
TB_tb_datapath := tb_datapath.sv
TB_tb_sequential := tb_sequential.sv
TB_tb_async_ff := tb_async_ff.sv
VERILATOR_FLAGS_tb_arbiter_extra := -Wno-WIDTHEXPAND -Wno-COMBDLY

$(foreach test,$(TESTS),$(eval $(call TEST_template,$(test))))

define MODULE_TEST_template
test_$(1): $$(RUN_TESTS_$(1))
endef

$(foreach module,$(MODULE_TESTS),$(eval $(call MODULE_TEST_template,$(module))))

module-test:
	@$(MAKE) test MODULE=$(MODULE)

modules:
	@echo "RTL modules with Verilator test targets:"
	@printf "  %s\n" $(MODULE_TESTS)

list: modules

help:
	@echo "Common RTL Verilator tests"
	@echo ""
	@echo "Targets:"
	@echo "  make test                     Build and run all testbenches (default)"
	@echo "  make build                    Build all testbench executables"
	@echo "  make test MODULE=<module>     Run the bench covering one module"
	@echo "  make test_<module>            Run the bench covering one module"
	@echo "  make wave MODULE=<module>     Run its bench and open the VCD waveform"
	@echo "  make modules                  List module test targets"
	@echo "  make clean                    Remove generated build files"
	@echo ""
	@echo "Example: make test_mux"

clean:
	rm -rf $(BUILD_DIR)
