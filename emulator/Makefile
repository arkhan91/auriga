
VERILATOR = verilator
GTKWAVE = gtkwave
#VERILATOR_FLAGS := -Wall --cc --exe --build --trace --timing --no-timing
VERILATOR_ROOT ?= $(shell bash -c 'verilator -V|grep VERILATOR_ROOT | head -1 | sed -e "s/^.*=\s*//"')
VERILATOR_FLAGS := --cc --exe --no-timing --timing 
RTLDIR = ../hw
SRCDIR 	= src
INCDIR 	= include

THREADS = 1

# -O3 gives fastest simulator but takes _veeery_ long for compiling
OPTLVL  = 

OPTASS  = 
#~ OPTASS  = --assert

CFLAGS 	= $(OPTLVL) -std=c++20 -DVL_DEBUG -I../$(INCDIR) -lm
LDFLAGS	=	'-lpthread'

VDEFS		=	+define+SIMULATION

# Tracing Settings ##############################################

# set TRACE_TYPE to FST for generating FST traces or to anything else for VCD.
# FST can be processed much faster by Gtkwave and has many advantages (e.g. symbolic state names in FSM),
# but can be interpreted my Gtkwave only.
TRACE_TYPE ?= FST

ifeq ($(TRACE_TYPE),FST)
LZ4_HEADERS := $(shell printf '#include <lz4.h>\n' | $(CXX) -x c++ -E - >/dev/null 2>&1 && echo yes)
ifneq ($(LZ4_HEADERS),yes)
ifneq ($(origin TRACE_TYPE),file)
$(error TRACE_TYPE=FST requires the LZ4 development headers (e.g. install liblz4-dev))
else
$(warning FST tracing needs lz4.h; defaulting TRACE_TYPE to VCD. Install liblz4-dev to use FST.)
TRACE_TYPE := VCD
endif
endif
endif

ifeq ($(TRACE_TYPE),FST)
	TRACE_OPTS = --trace-fst --trace-structs
	CFLAGS += -DTRACE_FST
	TRACEFILE = trace.fst
else
	TRACE_OPTS = --trace
	TRACEFILE = trace.vcd
endif

TRACE_OPTS += --no-trace-params --trace-structs 

# Uncommment the following for tracing TCDM or IMEM memory array contents. This will slowdown simulation.
# TRACE_OPTS += --trace-max-array 32768

# single threaded
#VOPTS		= --trace -Wno-lint -Wno-UNPACKED -Wno-UNOPTFLAT  -Wno-SHORTREAL --clk harness.clk_i 

# multithreaded
VOPTS		= --threads $(THREADS) $(TRACE_OPTS) -Wno-lint -Wno-UNPACKED -Wno-UNOPTFLAT -Wno-UNOPTTHREADS  -Wno-SHORTREAL

VINCS		= 

TOPLEVEL = auriga_harness
TB_NAME  = auriga
SIM_ARGS ?=

# Size in KiB of the program memory (at 0) and of the data memory (starting at MEM_KB*1024).
# Rebuild after changing it, and build programs for the same size (see sw/benchmarks).
MEM_KB ?= 4
# Optional GTKWave save file (signal set), e.g. make wave GTKSAVEFILE=my.gtkw
GTKSAVEFILE ?=

# All C++ source file
CFILES	=		$(SRCDIR)/$(TB_NAME).cpp

# All (System-)Verilog source files
VFILES	=	$(RTLDIR)/core/rtl/core_pkg.sv \
			$(RTLDIR)/core/rtl/core_regfile.sv \
			$(RTLDIR)/core/rtl/alu.sv \
			$(RTLDIR)/core/rtl/core_decoder_rv32m.sv \
			$(RTLDIR)/core/rtl/core_execution.sv \
			$(RTLDIR)/core/rtl/core_branch_predictor.sv \
			$(RTLDIR)/core/rtl/core_fetch.sv \
			$(RTLDIR)/core/rtl/core_mem.sv \
			$(RTLDIR)/core/rtl/core_writeback.sv \
			$(RTLDIR)/core/rtl/forwarding_unit.sv \
			$(RTLDIR)/core/rtl/hazard_detection_unit.sv \
			$(RTLDIR)/core/rtl/core_debug_control.sv \
			$(RTLDIR)/core/rtl/mul_div_unit.sv \
			$(RTLDIR)/core/rtl/csr_unit.sv \
			$(RTLDIR)/core/rtl/core_trace.sv \
			$(RTLDIR)/core/rtl/core.sv \
			harness.sv

.PHONY: all help compile build run smoke test wave clean

all: build run

# Quick usage (from the emulator directory)
#   make                       build and run the default program (hello_world_ld.mem)
#   make smoke                 build and run core_smoke.mem, check RISCV_SMOKE_PASS
#   make run SIM_ARGS="+mem=../sw/simple/soc_irq.mem +trace"
#   make wave                  open the waveform in GTKWave

help:
	@echo "Usage: make [all|compile|build|run|smoke|test|wave|clean]"
	@echo "  all     - build + run"
	@echo "  compile - verilate the RTL into C++ (obj_dir/)"
	@echo "  build   - compile the C++ model into ./V$(TB_NAME)"
	@echo "  run     - run ./V$(TB_NAME) with SIM_ARGS (writes $(TRACEFILE))"
	@echo "  smoke   - build + run the RV32I core smoke test (needs ../sw/simple/core_smoke.mem)"
	@echo "  test    - same as smoke"
	@echo "  wave    - open $(TRACEFILE) in GTKWave (optional GTKSAVEFILE=<file>.gtkw)"
	@echo "  clean   - remove obj_dir, V$(TB_NAME) and the trace files"
	@echo "Run-time plusargs (SIM_ARGS): +mem=<file> +riscv_smoke +bench +use_default_bench +max_cycles=<n> +trace +monitor"
	@echo "Build option: MEM_KB=<n> sets the program and data memory size (default 4)"

# compile verilog into C++
compile: $(CFILES) $(VFILES)
	@echo "\nCompiling..."
	@echo $(CFLAGS)
	$(VERILATOR) $(VERILATOR_FLAGS) $(OPTASS) $(VOPTS) $(VINCS) -GMEM_KB=$(MEM_KB) -CFLAGS '$(CFLAGS)' -LDFLAGS $(LDFLAGS) $(VDEFS) --top-module $(TOPLEVEL) $(VFILES) --cc --exe $(CFILES) -o V$(TB_NAME)

# compile C++ model into executable
build: compile
	@echo "\nBuilding..............."
	$(MAKE) --no-print-directory -C obj_dir -f V$(TOPLEVEL).mk
	if [ -f obj_dir/V$(TB_NAME) ]; then mv obj_dir/V$(TB_NAME) .; fi
	echo $(MEM_KB) > .mem_kb

# execute simulation
run: V$(TB_NAME)
	@echo "Executing model.................."
	./V$(TB_NAME) $(SIM_ARGS)
	@echo "Done."

smoke: build
	$(MAKE) --no-print-directory run SIM_ARGS="+riscv_smoke $(SIM_ARGS)"

test: smoke
	@echo "\nTest complete."

# start gtkwave to show vcd waveform dump
wave: $(TRACEFILE)
	$(GTKWAVE) $(TRACEFILE) $(if $(GTKSAVEFILE),-a $(GTKSAVEFILE)) &

# cleanup	
clean:
	rm -rf obj_dir
	rm -f V$(TB_NAME) .mem_kb
	rm -f trace.vcd trace.fst
