# Tool and Flags
IVERILOG  = iverilog
VVP       = vvp
WAVEFORM  = waveform.vcd
SRCDIR 	  = ../src
INCDIR 	  = include
SRC_LIST  = fileslist.f  # Filelist (relative to build/)
TOP        ?= core_tb          # Override with: make sim TOP=<tb_module>
# Common alternative top-level testbenches
TOP_PERF   ?= core_perf_tb

# Output Directory
BUILD_DIR = build
EXE_FILE  = $(BUILD_DIR)/core_tb
MODELSIM  = /opt/modelsim/modelsim_ase/bin
WORK_LIB  = work

# Source Files
TB_FILE = $(SRCDIR)/core/tb/core_tb.sv
# ModelSim commands
VLIB       = $(MODELSIM)/vlib
VMAP       = $(MODELSIM)/vmap
VLOG       = $(MODELSIM)/vlog
VSIM       = $(MODELSIM)/vsim
WORK_LIB   = $(BUILD_DIR)/work
TRANSCRIPT = $(BUILD_DIR)/transcript
WAVE       = $(BUILD_DIR)/wave.do

# Flags
VLOG_FLAGS = -sv -timescale=1ns/1ps -work $(WORK_LIB)
VSIM_FLAGS = -c -quiet -do "run -all; quit"

# All (System-)Verilog source files
SRC_FILES	=	$(SRCDIR)/core/rtl/core_pkg.sv \
				$(SRCDIR)/core/rtl/core_regfile.sv \
				$(SRCDIR)/core/rtl/alu.sv \
				$(SRCDIR)/core/rtl/core_decoder_rv32m.sv \
				$(SRCDIR)/core/rtl/core_execution.sv \
				$(SRCDIR)/core/rtl/core_fetch.sv \
				$(SRCDIR)/core/rtl/forwarding_unit.sv \
				$(SRCDIR)/core/rtl/hazard_detection_unit.sv \
				$(SRCDIR)/core/rtl/core_mem.sv \
				$(SRCDIR)/core/rtl/core_writeback.sv \
				$(SRCDIR)/core/rtl/core.sv 



# -------- Targets --------
.PHONY: all compile sim gui clean

all: compile

# Create work library
$(WORK_LIB):
	$(VLIB) $(WORK_LIB)
	$(VMAP) work $(WORK_LIB)

# Compile RTL + TB
compile: $(WORK_LIB)
	$(VLOG) $(VLOG_FLAGS) -f $(SRC_LIST)

# Run simulation in CLI
sim: compile
	$(VSIM) $(VSIM_FLAGS) $(TOP) -l $(TRANSCRIPT)

perf: compile
	$(VSIM) $(VSIM_FLAGS) $(TOP_PERF) -l $(TRANSCRIPT)

# Run simulation in GUI
gui: compile
	$(VSIM) $(TOP)

# Clean build outputs
clean:
	rm -rf $(WORK_LIB) *.wlf vsim.wlf modelsim.ini $(TRANSCRIPT)