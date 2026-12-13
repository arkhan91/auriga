// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

// **************************************************************************************
// Module: async_ff_en
// Description:
//     Dual-clock enable/data transfer block across a write clock domain (`wclk_i`)
//     and a read clock domain (`rclk_i`), using an `edge_detector` instance on
//     `en_i` and multi-stage flip-flop arrays (`LEVELS` stages) for `stream_i` and
//     `en_i`.
//
// Parameters:
//     LEVELS - Number of synchronization/pipeline stages (default: 2).
//     WIDTH  - Width of `stream_i` and `stream_o` in bits (default: 2).
//
// Ports:
//     wclk_i   [INPUT]  - Write clock domain clock signal.
//     warst_ni [INPUT]  - Asynchronous active-low reset for `wclk_i` domain.
//     stream_i [INPUT]  - Input data bus in the `wclk_i` domain.
//     en_i     [INPUT]  - Input enable signal in the `wclk_i` domain.
//     rclk_i   [INPUT]  - Read clock domain clock signal.
//     rarst_ni [INPUT]  - Asynchronous active-low reset for `rclk_i` domain.
//     stream_o [OUTPUT] - Output data bus from stage `LEVELS-1`.
//     en_o     [OUTPUT] - Output enable signal from stage `LEVELS-1`.
//
// Functionality:
//     - Instantiates `edge_detector` on `wclk_i` to monitor `en_i` and generate
//       `rising_edge` and `falling_edge` indicators.
//     - Captures `sync_data_q[0]` and `sync_en_q[0]` on `posedge wclk_i`
//       (asynchronously reset by `warst_ni`).
//     - Updates `sync_data_q[LEVELS-1:1]` and `sync_en_q[LEVELS-1:1]` on
//       `posedge rclk_i` (asynchronously reset by `rarst_ni`) when `rising_edge`
//       is asserted.
//
// Notes:
//     - `rising_edge` is generated in the `wclk_i` domain and sampled in the
//       `rclk_i` domain `always_ff` block, and `sync_data_d[1]` reads `wclk_i`
//       state (`sync_data_q[0]`) across the clock boundary. If `wclk_i` and
//       `rclk_i` are asynchronous, CDC synchronization/handshake logic and
//       parameter bounds checks (`LEVELS >= 2`, `WIDTH >= 1`) should be
//       reviewed for metastability and cross-domain timing.
// **************************************************************************************

module async_ff_en #(
    parameter int unsigned LEVELS = 2,
    parameter int unsigned WIDTH  = 2
) (
    input  logic             wclk_i,
    input  logic             warst_ni,
    input  logic [WIDTH-1:0] stream_i,
    input  logic             en_i,

    input  logic             rclk_i,
    input  logic             rarst_ni,
    output logic [WIDTH-1:0] stream_o,
    output logic             en_o
);

    logic [LEVELS-1:0][WIDTH-1:0] sync_data_q, sync_data_d;
    logic [LEVELS-1:0]            sync_en_q, sync_en_d;
    logic                         falling_edge, rising_edge;

    edge_detector #(
        .LEVELS(LEVELS)
    ) u_edge_detector (
        .clk_i         (wclk_i),
        .arst_ni       (warst_ni),
        .data_i        (en_i),
        .data_o        (),
        .pulse_o       (),
        .falling_edge_o(falling_edge),
        .rising_edge_o (rising_edge)
    );

    always_comb begin
        sync_data_d[0] = stream_i;
        sync_en_d[0]   = en_i;
        for (int stage = 1; stage < LEVELS; stage++) begin
            sync_data_d[stage] = sync_data_q[stage-1];
            sync_en_d[stage]   = sync_en_q[stage-1];
        end
    end

    always_ff @(posedge wclk_i or negedge warst_ni) begin
        if (!warst_ni) begin
            sync_data_q[0] <= '0;
            sync_en_q[0]   <= '0;
        end else begin
            sync_data_q[0] <= sync_data_d[0];
            sync_en_q[0]   <= sync_en_d[0];
        end
    end

    always_ff @(posedge rclk_i or negedge rarst_ni) begin
        if (!rarst_ni) begin
            sync_data_q[LEVELS-1:1] <= '0;
            sync_en_q[LEVELS-1:1]   <= '0;
        end else begin
            if (rising_edge) begin
                sync_data_q[LEVELS-1:1] <= sync_data_d[LEVELS-1:1];
                sync_en_q[LEVELS-1:1]   <= sync_en_d[LEVELS-1:1];
            end
        end
    end

    assign stream_o = sync_data_q[LEVELS-1];
    assign en_o     = sync_en_q[LEVELS-1];

endmodule : async_ff_en