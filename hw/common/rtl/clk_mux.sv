// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// **************************************************************************************
// Module: clock_mux
// Description:
//     This module implements a clock multiplexer that selects one clock signal from 
//     multiple clock sources based on a selection input. The selected clock is output 
//     as the primary clock signal. It is useful in systems with multiple clock domains 
//     or dynamic clock switching for power saving and performance optimization.
//
// Parameters:
//     NUM_CLOCKS - Specifies the number of clock input sources (default: 2).
//                  This parameter allows the design to be scaled for any number of clock inputs.
//
// Ports:
//     clk_in  [INPUT]  - Vector of clock input signals. The width of this vector is defined 
//                        by the NUM_CLOCKS parameter.
//     sel     [INPUT]  - Selection signal to choose which clock input is routed to the output. 
//                        The width is determined by $clog2(NUM_CLOCKS).
//     clk_out [OUTPUT] - The selected clock output signal.
//
// Functionality:
//     - Based on the value of the `sel` signal, the module routes the corresponding clock input 
//       from `clk_in` to the `clk_out` output.
//     - The selection is performed using combinational logic, allowing for minimal latency in clock switching.
//
// Usage Example:
//     clock_mux #(.NUM_CLOCKS(3)) u_clock_mux (
//         .clk_in({clk1, clk2, clk3}), // Clock inputs
//         .sel(sel_signal),            // Selection signal
//         .clk_out(selected_clk)       // Selected clock output
//     );
//
// Notes:
//     - This implementation does not account for glitches during clock switching. If glitch-free 
//       switching is required, additional synchronization or de-glitching circuits should be used.
//     - Ensure that all clock inputs are stable and synchronized if they drive logic in the same 
//       clock domain, to avoid metastability issues.
//
// Limitations:
//     - For glitch-free clock switching, additional measures (e.g., FSM-based switching) need to 
//       be implemented.
//     - Ensure that the selection signal (`sel`) changes only during clock inactivity (if required).
//
// **************************************************************************************

module clock_mux #(
    parameter int NUM_CLOCKS = 2 // Number of clock inputs
)(
    input  logic [NUM_CLOCKS-1:0] clk_in,      // Clock input signals
    input  logic [$clog2(NUM_CLOCKS)-1:0] sel, // Selection signal to choose the clock source
    output logic clk_out                       // Selected clock output
);

    // One-hot encoding of current selected clock path
    logic [NUM_CLOCKS-1:0] sel_one_hot;

    // Registered active select value; update only during a safe transition window.
    logic [NUM_CLOCKS-1:0] active_sel;

    // Derived output clock vector from active selection
    logic [NUM_CLOCKS-1:0] gated_clocks;

    // Safe one-hot from selection.
    assign sel_one_hot = (NUM_CLOCKS == 1) ? {1{1'b1}} : (1'b1 << sel);

    // Glitch-free switching policy: only switch active selection when all source clocks are low.
    // AND should be done via reduction OR and inversion for clarity: low when no clock is active.
    always_latch begin
        if (~|clk_in) begin
            active_sel = sel_one_hot;
        end
        // else active_sel retains previous one-hot value (latch behavior)
    end

    // Gate each clock input by active selection
    genvar i;
    generate
        for (i = 0; i < NUM_CLOCKS; i++) begin : GEN_GATED_CLK
            assign gated_clocks[i] = clk_in[i] & active_sel[i];
        end
    endgenerate

    // Combine gated clocks (only one active at a time due to one-hot) as glitch-free output
    assign clk_out = |gated_clocks;

endmodule
