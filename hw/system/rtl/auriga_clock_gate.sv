// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
//
// Integrated clock gate: a latch that is transparent while the clock is low, ANDed
// with the clock, so a change of en_i can never shorten or split a high pulse.
//
// This is the behavioral model and the only technology-dependent cell of the clock
// controller. It is listed in system_sim.f, not system.f: an implementation supplies its
// own module of the same name and ports (a library clock-gating cell on an ASIC, a
// global clock buffer with clock enable on an FPGA), or sets ENABLE_CLOCK_GATING = 0.
module auriga_clock_gate (
    input  logic clk_i,
    input  logic en_i,
    input  logic test_en_i,     // scan mode: pass the clock
    output logic clk_o
);
    logic en_latched;

    always_latch begin
        if (!clk_i)
            en_latched = en_i || test_en_i;
    end

    assign clk_o = clk_i && en_latched;
endmodule : auriga_clock_gate
