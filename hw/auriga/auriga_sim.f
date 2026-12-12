# Complete Auriga chip for simulation (behavioral memory arrays, no pad cells).
# Add a top-level testbench to build it with Verilator:
#   verilator --binary --timing -F hw/auriga/auriga_sim.f <testbench>
-F ../system/platform_sim.f
-F ../dma/dma.f
-F ../peripherals/peripherals.f
-F auriga.f
