# TileLink memories, data cache and the memory subsystem. Paths are relative to
# this file. The RAM array primitive is technology-replaceable and therefore NOT
# listed here: simulation and FPGA flows add memory_sim.f, an ASIC flow adds its
# own auriga_ram_array (for example from an implementation repository).
cache/rtl/tlul_cache.sv
ram/rtl/auriga_rom_array.sv
ram/rtl/tlul_ram.sv
ram/rtl/tlul_rom.sv
tcm/rtl/tlul_tcm.sv
tcm/rtl/auriga_core_tcm.sv
subsystem/rtl/auriga_memory_subsystem.sv
