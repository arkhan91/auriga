// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

// **************************************************************************************
// Module: async_ff_en_ack
// Description:
//     Dual-clock handshake data transfer module across a write clock domain
//     (`wclk_i`) and a read clock domain (`rclk_i`) using a 4-phase (request/
//     acknowledge) CDC protocol with `LEVELS`-stage synchronizers.
//
// Parameters:
//     LEVELS - Number of synchronizer flip-flop stages (must be >= 2; default: 2).
//     WIDTH  - Width of `stream_i` and `stream_o` data buses in bits (must be >= 1;
//              default: 2).
//
// Ports:
//     wclk_i   [INPUT]  - Write clock domain clock signal.
//     warst_ni [INPUT]  - Asynchronous active-low reset for `wclk_i` domain.
//     stream_i [INPUT]  - Input data bus in the `wclk_i` domain.
//     en_i     [INPUT]  - Transfer request enable in the `wclk_i` domain.
//     ack_o    [OUTPUT] - Synchronized acknowledge in the `wclk_i` domain.
//     rclk_i   [INPUT]  - Read clock domain clock signal.
//     rarst_ni [INPUT]  - Asynchronous active-low reset for `rclk_i` domain.
//     stream_o [OUTPUT] - Captured output data bus in the `rclk_i` domain.
//     en_o     [OUTPUT] - Single-cycle output strobe in the `rclk_i` domain when
//                         `stream_i` is captured.
//
// Functionality:
//     - Latches `req_w_q` in `wclk_i` when `en_i` is asserted and no handshake
//       is active, clearing it once `ack_w_sync` is observed.
//     - Synchronizes `req_w_q` into `rclk_i` via `req_sync_r_q` (`LEVELS` stages)
//       and detects a rising edge (`req_r_rise`) to capture `stream_i` into
//       `stream_r_q`, pulse `en_r_q` for one `rclk_i` cycle, and assert `ack_r_q`.
//     - Synchronizes `ack_r_q` back into `wclk_i` via `ack_sync_w_q` (`LEVELS`
//       stages) to drive `ack_o` and complete the handshake; `ack_r_q` drops
//       once `req_r_sync` returns low.
//
// Notes:
//     - Keep `stream_i` stable until `ack_o` is asserted so the `rclk_i`
//       capture sees valid data.
//     - Elaboration checks enforce `LEVELS >= 2` and `WIDTH >= 1`.
// **************************************************************************************

module async_ff_en_ack #(
    parameter int unsigned LEVELS = 2,
    parameter int unsigned WIDTH  = 2
) (
    input  logic             wclk_i,
    input  logic             warst_ni,
    input  logic [WIDTH-1:0] stream_i,
    input  logic             en_i,
    output logic             ack_o,

    input  logic             rclk_i,
    input  logic             rarst_ni,
    output logic [WIDTH-1:0] stream_o,
    output logic             en_o
);

    initial begin : p_param_check
        if (LEVELS < 2) begin
            $fatal(1, "async_ff_en_ack: LEVELS must be >= 2 for CDC synchronization (got %0d)", LEVELS);
        end
        if (WIDTH < 1) begin
            $fatal(1, "async_ff_en_ack: WIDTH must be >= 1 (got %0d)", WIDTH);
        end
    end

    // -------------------------------------------------------------------------
    // Write clock domain (wclk_i): Request generation & ACK synchronizer
    // -------------------------------------------------------------------------
    logic              req_w_q;
    logic [LEVELS-1:0] ack_sync_w_q;
    logic              ack_w_sync;
    logic              ack_w_q;

    // Latch request when en_i is asserted and no handshake is currently active
    always_ff @(posedge wclk_i or negedge warst_ni) begin
        if (!warst_ni) begin
            req_w_q <= 1'b0;
        end else if (ack_w_sync) begin
            req_w_q <= 1'b0;
        end else if (en_i && !req_w_q) begin
            req_w_q <= 1'b1;
        end
    end

    // Synchronize rclk_i acknowledge back into wclk_i domain
    logic ack_r_q;

    always_ff @(posedge wclk_i or negedge warst_ni) begin
        if (!warst_ni) begin
            ack_sync_w_q <= '0;
        end else begin
            ack_sync_w_q <= {ack_sync_w_q[LEVELS-2:0], ack_r_q};
        end
    end

    assign ack_w_sync = ack_sync_w_q[LEVELS-1];

    always_ff @(posedge wclk_i or negedge warst_ni) begin
        if (!warst_ni) begin
            ack_w_q <= 1'b0;
        end else begin
            ack_w_q <= ack_w_sync;
        end
    end

    assign ack_o = ack_w_q;

    // -------------------------------------------------------------------------
    // Read clock domain (rclk_i): REQ synchronizer, data capture & ACK pulse
    // -------------------------------------------------------------------------
    logic [LEVELS-1:0] req_sync_r_q;
    logic              req_r_sync;
    logic              req_r_d;
    logic              req_r_rise;

    logic [WIDTH-1:0]  stream_r_q;
    logic              en_r_q;

    always_ff @(posedge rclk_i or negedge rarst_ni) begin
        if (!rarst_ni) begin
            req_sync_r_q <= '0;
            req_r_d      <= 1'b0;
        end else begin
            req_sync_r_q <= {req_sync_r_q[LEVELS-2:0], req_w_q};
            req_r_d      <= req_sync_r_q[LEVELS-1];
        end
    end

    assign req_r_sync = req_sync_r_q[LEVELS-1];
    assign req_r_rise = req_r_sync && !req_r_d;

    always_ff @(posedge rclk_i or negedge rarst_ni) begin
        if (!rarst_ni) begin
            stream_r_q <= '0;
            en_r_q     <= 1'b0;
            ack_r_q    <= 1'b0;
        end else begin
            en_r_q <= 1'b0;

            if (req_r_rise && !ack_r_q) begin
                stream_r_q <= stream_i;
                en_r_q     <= 1'b1;
                ack_r_q    <= 1'b1;
            end else if (!req_r_sync && ack_r_q) begin
                // Drop ack once wclk_i deasserts req_w_q
                ack_r_q    <= 1'b0;
            end
        end
    end

    assign stream_o = stream_r_q;
    assign en_o     = en_r_q;

endmodule : async_ff_en_ack