# ===================================================
# Filelist for ModelSim/QuestaSim
# ===================================================

# Include directories
+incdir+../src/common/rtl/
+incdir+../src/core/rtl/
+incdir+../src/controller/rtl/
+incdir+../src/interconnects/rtl/
+incdir+../src/memory/rtl/
+incdir+../src/peripherals/rtl/
+incdir+../src/system/rtl/

# RTL source files

# ---------- Core RTL ----------
../src/core/rtl/alu_pkg.sv
../src/core/rtl/alu.sv
../src/core/rtl/BranchPredictionUnit.sv
../src/core/rtl/cache.sv
../src/core/rtl/core_pkg.sv
../src/core/rtl/core_decoder_rv32m.sv
../src/core/rtl/core_execution.sv
../src/core/rtl/core_fetch.sv
../src/core/rtl/core_if.sv
../src/core/rtl/core_mem.sv
../src/core/rtl/core_regfile.sv
../src/core/rtl/core.sv
../src/core/rtl/core_writeback.sv
../src/core/rtl/forwarding_unit.sv
../src/core/rtl/hazard_detection_unit.sv
../src/core/rtl/pipelinemanager.sv

#../src/common/defines.sv
#../src/common/utils.sv
#
#../src/core/core_top.sv
#../src/core/decoder.sv
#../src/core/execution_unit.sv
#../src/core/register_file.sv
#
#../src/controller/controller_top.sv
#../src/controller/state_machine.sv
#
#../src/interconnects/axi_interconnect.sv
#../src/interconnects/apb_bridge.sv
#
#../src/memory/memory_if.sv
#../src/memory/ram.sv
#
#../src/peripherals/timer.sv
#../src/peripherals/uart.sv
#
#../src/system/system_top.sv
#
# Testbench files
../src/core/tb/core_tb.sv
#../src/core/tb/memory_model.sv
