// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// **************************************************************************************
// Module: edge_detector
// Description:
//     Synchronizes an input signal to `clk_i` via `sync_ff` and generates
//     single-cycle `rising_edge_o`, `falling_edge_o`, and `pulse_o` indicators
//     on consecutive clock cycles.
//
// Parameters:
//     LEVELS - Number of synchronization stages in `sync_ff` (must be >= 2; default: 2).
//
// Ports:
//     clk_i          [INPUT]  - Destination clock signal.
//     arst_ni        [INPUT]  - Asynchronous active-low reset.
//     data_i         [INPUT]  - Input data signal (potentially asynchronous to `clk_i`).
//     data_o         [OUTPUT] - Synchronized version of `data_i`.
//     pulse_o        [OUTPUT] - Single-cycle pulse asserted on any transition of `data_o`.
//     falling_edge_o [OUTPUT] - Single-cycle pulse asserted on a 1 -> 0 transition.
//     rising_edge_o  [OUTPUT] - Single-cycle pulse asserted on a 0 -> 1 transition.
//
// Notes:
//     - Because `data_i` is synchronized through `LEVELS` flip-flops, edge and pulse
//       outputs appear `LEVELS + 1` clock cycles after an asynchronous transition on
//       `data_i`, and pulses shorter than ~1 `clk_i` period may be filtered out.
// **************************************************************************************

module edge_detector #(
    parameter int unsigned LEVELS = 2
) (
    input  logic clk_i,
    input  logic arst_ni,
    input  logic data_i,
    output logic data_o,
    output logic pulse_o,
    output logic falling_edge_o,
    output logic rising_edge_o
);

    initial begin : p_param_check
        if (LEVELS < 2) begin
            $fatal(1, "edge_detector: LEVELS must be >= 2 (got %0d)", LEVELS);
        end
    end

    logic sync_data;
    logic data_q;

    sync_ff #(
        .LEVELS(LEVELS)
    ) u_sync_ff (
        .clk_i   (clk_i),
        .arst_ni (arst_ni),
        .stream_i(data_i),
        .stream_o(sync_data)
    );

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            data_q <= 1'b0;
        end else begin
            data_q <= sync_data;
        end
    end

    assign data_o         = sync_data;
    assign rising_edge_o  =  sync_data & ~data_q;
    assign falling_edge_o = ~sync_data &  data_q;
    assign pulse_o        =  sync_data ^  data_q;

endmodule : edge_detector