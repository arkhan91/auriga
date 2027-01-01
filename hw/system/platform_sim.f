# Platform for simulation: core, debug, TileLink, memories (behavioral arrays) and
# the system blocks. Add an external device and host to build a SoC around it.
# Used by the platform tests; auriga_sim.f builds on it.
-F ../interconnects/tilelink/tilelink.f
-F ../core/core.f
-F ../debug/jtag/jtag.f
-F ../memory/memory.f
-F ../memory/memory_sim.f
-F system_sim.f
-F system.f
