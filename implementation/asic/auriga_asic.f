# ASIC filelist for the Auriga chip: the technology-independent design plus the
# Sky130 implementation files. Paths are relative to this file. This list is the
# source of truth for VERILOG_FILES in config.json (make sync-filelist updates it,
# make check-config verifies it).
#
# The design never mentions a technology. The Sky130 SRAM macros and I/O pad cells
# enter only through the two files at the end: the RAM array replaces the
# behavioral one (hw/memory/memory_sim.f is deliberately not listed) and the pad
# ring wraps auriga_chip.
-F ../../hw/interconnects/tilelink/tilelink.f
-F ../../hw/core/core.f
-F ../../hw/debug/jtag/jtag.f
-F ../../hw/memory/memory.f
-F ../../hw/dma/dma.f
-F ../../hw/peripherals/peripherals.f
-F ../../hw/system/system.f
-F ../../hw/auriga/auriga.f
rtl/auriga_ram_array_sky130.sv
rtl/auriga_asic_wrapper.sv
