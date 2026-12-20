// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Memory subsystem: boot ROM, main RAM and a scratch RAM called "TCM", each a TileLink-UL
// device on the fabric. The "TCM" is tightly coupled in name only: it is reached through
// the bridge and the crossbar like any other device, with bus latency. The core's real
// tightly coupled memories (ITCM, DTCM) are private to the core and live in
// auriga_core_complex (see auriga_core_tcm). The subsystem owns the memory sizes; the SoC
// owns where they sit. Base addresses and decode windows come from the SoC address map
// (hw/auriga/data/auriga_soc.json -> auriga_soc_map_pkg), and this module checks
// at elaboration that every memory fits its window and that the windows are
// naturally aligned and do not overlap.
//
//   boot ROM  READ_ONLY, initialized from BOOT_ROM_INIT_FILE, always behavioral
//   main RAM  writable, technology-replaceable array (SRAM macros in an ASIC)
//   TCM       writable, same array as the main RAM (a second, independent RAM)
module auriga_memory_subsystem #(
    parameter int unsigned ROM_WORDS = 1024,
    parameter int unsigned RAM_WORDS = 1024,
    parameter int unsigned TCM_WORDS = 1024,
    parameter logic [31:0] ROM_BASE = 32'h0000_0000,
    parameter logic [31:0] RAM_BASE = 32'h0000_1000,
    parameter logic [31:0] TCM_BASE = 32'h0000_2000,
    parameter logic [31:0] ROM_WINDOW_BYTES = 32'h0000_1000,
    parameter logic [31:0] RAM_WINDOW_BYTES = 32'h0000_1000,
    parameter logic [31:0] TCM_WINDOW_BYTES = 32'h0000_1000,
    parameter string BOOT_ROM_INIT_FILE = ""
) (
    input  logic              clk_i,
    input  logic              arst_ni,
    input  tlul_pkg::tl_h2d_t rom_host_i,
    output tlul_pkg::tl_d2h_t rom_device_o,
    input  tlul_pkg::tl_h2d_t ram_host_i,
    output tlul_pkg::tl_d2h_t ram_device_o,
    input  tlul_pkg::tl_h2d_t tcm_host_i,
    output tlul_pkg::tl_d2h_t tcm_device_o
);
    function automatic bit window_ok(
        input int unsigned words,
        input logic [31:0] base,
        input logic [31:0] window
    );
        return (window != 0) && ((window & (window - 1)) == 0) &&
               (64'(words) * 4 <= 64'(window)) && ((base & (window - 1)) == 0);
    endfunction

    function automatic bit overlap(
        input logic [31:0] base_a, input logic [31:0] window_a,
        input logic [31:0] base_b, input logic [31:0] window_b
    );
        return (64'(base_a) < 64'(base_b) + 64'(window_b)) &&
               (64'(base_b) < 64'(base_a) + 64'(window_a));
    endfunction

    initial begin
        if (!window_ok(ROM_WORDS, ROM_BASE, ROM_WINDOW_BYTES))
            $fatal(1, "Boot ROM does not fit an aligned power-of-two window");
        if (!window_ok(RAM_WORDS, RAM_BASE, RAM_WINDOW_BYTES))
            $fatal(1, "Main RAM does not fit an aligned power-of-two window");
        if (!window_ok(TCM_WORDS, TCM_BASE, TCM_WINDOW_BYTES))
            $fatal(1, "TCM does not fit an aligned power-of-two window");
        if (overlap(ROM_BASE, ROM_WINDOW_BYTES, RAM_BASE, RAM_WINDOW_BYTES) ||
            overlap(ROM_BASE, ROM_WINDOW_BYTES, TCM_BASE, TCM_WINDOW_BYTES) ||
            overlap(RAM_BASE, RAM_WINDOW_BYTES, TCM_BASE, TCM_WINDOW_BYTES))
            $fatal(1, "Memory windows overlap");
    end

    tlul_rom #(
        .DEPTH(ROM_WORDS),
        .BASE_ADDR(ROM_BASE),
        .INIT_FILE(BOOT_ROM_INIT_FILE)
    ) u_boot_rom (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .host_i(rom_host_i),
        .device_o(rom_device_o)
    );

    tlul_ram #(
        .DEPTH(RAM_WORDS),
        .BASE_ADDR(RAM_BASE)
    ) u_main_ram (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .host_i(ram_host_i),
        .device_o(ram_device_o)
    );

    tlul_tcm #(
        .DEPTH(TCM_WORDS),
        .BASE_ADDR(TCM_BASE)
    ) u_tcm (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .host_i(tcm_host_i),
        .device_o(tcm_device_o)
    );
endmodule : auriga_memory_subsystem
