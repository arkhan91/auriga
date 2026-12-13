// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// **************************************************************************************
// Module: sync_ff
// Description:
//     This module implements a multi-stage synchronizer using flip-flops. It is used to
//     safely synchronize an input signal (`stream_i`) from one clock domain to another
//     to avoid metastability issues. The module uses a parameterized number of synchronization
//     levels for robustness.
//
// Parameter:
//     LEVELS - The number of synchronization stages (default: 4). A higher value increases
//              metastability protection but adds latency.
//
// Ports:
//     clk_i     [INPUT]  - Clock signal for the synchronizer.
//     arst_ni   [INPUT]  - Asynchronous active-low reset.
//     stream_i  [INPUT]  - Input signal to be synchronized.
//     stream_o  [OUTPUT] - Synchronized output signal.
//
// Functionality:
//     - On each clock edge, the input signal (`stream_i`) propagates through the specified
//       number of flip-flops (`LEVELS`).
//     - The output signal (`stream_o`) is taken from the last flip-flop in the chain.
//     - The asynchronous reset (`arst_ni`) initializes all flip-flops to 0 when de-asserted.
//
// Notes:
//     - Ensure that the input signal (`stream_i`) changes slowly relative to the `clk_i`
//       to prevent metastability.
//     - Properly size `LEVELS` based on the target application and the desired MTBF (Mean Time Between Failure).
//
// **************************************************************************************

module sync_ff #(
    parameter int unsigned LEVELS = 4 // Number of synchronization levels
)(
    input  logic clk_i,                // Clock input
    input  logic arst_ni,              // Asynchronous active-low reset
    input  logic stream_i,             // Input signal to synchronize
    output logic stream_o              // Synchronized output signal
);

    // Internal signals for synchronization stages
    logic [LEVELS-1:0] sync_q, sync_d;

    // Combinational logic for the synchronization chain
    always_comb begin
        sync_d = {sync_q[LEVELS-2:0], stream_i}; // Shift in the input signal
    end

    // Sequential logic for flip-flop stages
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            sync_q <= '0; // Reset all synchronization stages
        end else begin
            sync_q <= sync_d; // Propagate the signal through the chain
        end     
    end

    // Assign the synchronized output
    assign stream_o = sync_q[LEVELS-1]; // Take the output from the last flip-flop

endmodule
