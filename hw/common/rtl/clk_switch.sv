// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// LICENSE
// *****************************************************************************
// Module: clk_switch
// Description:
//     Glitch-free 2:1 clock switch. Each clock is gated by an enable that is
//     updated only on that clock's falling edge. The interlocked enables
//     guarantee that the two clock paths are never active simultaneously.
//
// Ports:
//     clk_a_i - First clock source
//     clk_b_i - Second clock source
//     sel_i   - Select 0 for clk_a_i, 1 for clk_b_i
//     rst_ni  - Active-low reset, sampled on each source's falling edge
//     clk_o   - Selected clock output
//
// Switching waits for the currently enabled clock to fall before disabling
// it, then waits for the newly selected clock to fall before enabling it.
// Consequently, a switch can introduce a pause in clk_o, but cannot create
// a shortened high pulse. Both source clocks must be free-running for a
// pending selection to complete.
// *****************************************************************************

module clk_switch (
    input  logic clk_a_i,
    input  logic clk_b_i,
    input  logic sel_i,
    input  logic rst_ni,
    output logic clk_o
);

    logic en_a_q;
    logic en_b_q;

    always_ff @(negedge clk_a_i) begin
        if (!rst_ni) begin
            en_a_q <= 1'b0;
        end else begin
            en_a_q <= !sel_i && !en_b_q;
        end
    end

    always_ff @(negedge clk_b_i) begin
        if (!rst_ni) begin
            en_b_q <= 1'b0;
        end else begin
            en_b_q <= sel_i && !en_a_q;
        end
    end

    assign clk_o = (clk_a_i && en_a_q) || (clk_b_i && en_b_q);

endmodule : clk_switch