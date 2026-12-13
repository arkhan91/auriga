// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// **************************************************************************************
// Module: bus_sync
// Description:
//     This module synchronizes a data stream and a pulse signal between two asynchronous
//     clock domains (write clock domain `wclk_i` and read clock domain `rclk_i`). It uses 
//     multi-level synchronizers and edge detectors to ensure safe and reliable transfer of 
//     data and pulse signals across clock domains.
//
// Parameters:
//     LEVELS     - Number of synchronization levels for flip-flop chains (default: 2).
//     WIDTH      - Width of the data bus to be synchronized (default: 2).
//
// Ports:
//     wclk_i        [INPUT]  - Write clock signal (write clock domain).
//     warst_ni      [INPUT]  - Asynchronous active-low reset for the write domain.
//     stream_i      [INPUT]  - Data bus input in the write domain.
//     wpulse_i      [INPUT]  - Pulse signal in the write domain.
//     wack_o        [OUTPUT] - Acknowledgment signal for the write domain.
//     rclk_i        [INPUT]  - Read clock signal (read clock domain).
//     rarst_ni      [INPUT]  - Asynchronous active-low reset for the read domain.
//     stream_o      [OUTPUT] - Synchronized data bus output in the read domain.
//     pulse_o       [OUTPUT] - Pulse signal synchronized to the read domain.
//
// Functionality:
//     - Synchronizes a pulse signal (`wpulse_i`) and a data bus (`stream_i`) from the 
//       write clock domain (`wclk_i`) to the read clock domain (`rclk_i`).
//     - Uses an edge detector to capture rising and falling edges of the synchronized 
//       pulse in the read clock domain.
//     - Provides acknowledgment (`wack_o`) in the write domain when data synchronization 
//       is complete.
//
// Notes:
//     - Ensure `wclk_i` and `rclk_i` are asynchronous.
//     - The module uses the `sync_ff` and `edge_detector` modules to ensure robust 
//       synchronization and edge detection across clock domains.
// **************************************************************************************

module bus_sync #(
    parameter int unsigned LEVELS = 2, // Number of synchronization levels
    parameter int unsigned EDGE_TYPE = 0,
    parameter int unsigned WIDTH  = 2  // Width of the data bus
)(
    input  logic                wclk_i,         // Write clock
    input  logic                warst_ni,       // Write domain asynchronous reset
    input  logic [WIDTH-1:0]    stream_i,       // Write domain data bus input
    input  logic                wpulse_i,       // Write domain pulse signal
    output logic                wack_o,         // Write domain acknowledgment
    input  logic                rclk_i,         // Read clock
    input  logic                rarst_ni,       // Read domain asynchronous reset
    output logic [WIDTH-1:0]    stream_o,       // Read domain data bus output
    output logic                pulse_o         // Read domain pulse signal
);

    logic request_toggle_q;
    logic request_sync;
    logic request_seen_q;
    logic acknowledge_toggle_q;
    logic acknowledge_sync;
    logic [WIDTH-1:0] write_data_q;
    logic [WIDTH-1:0] read_data_q;
    logic pulse_q;

    sync_ff #(
        .LEVELS(LEVELS)
    ) u_request_sync (
        .clk_i(rclk_i),
        .arst_ni(rarst_ni),
        .stream_i(request_toggle_q),
        .stream_o(request_sync)
    );

    sync_ff #(
        .LEVELS(LEVELS)
    ) u_acknowledge_sync (
        .clk_i(wclk_i),
        .arst_ni(warst_ni),
        .stream_i(acknowledge_toggle_q),
        .stream_o(acknowledge_sync)
    );

    always_ff @(posedge wclk_i or negedge warst_ni) begin
        if (!warst_ni) begin
            request_toggle_q <= 1'b0;
            write_data_q <= '0;
        end else if (wpulse_i && wack_o) begin
            write_data_q <= stream_i;
            request_toggle_q <= ~request_toggle_q;
        end
    end

    always_ff @(posedge rclk_i or negedge rarst_ni) begin
        if (!rarst_ni) begin
            request_seen_q <= 1'b0;
            acknowledge_toggle_q <= 1'b0;
            read_data_q <= '0;
            pulse_q <= 1'b0;
        end else begin
            pulse_q <= request_sync != request_seen_q;
            if (request_sync != request_seen_q) begin
                read_data_q <= write_data_q;
                request_seen_q <= request_sync;
                acknowledge_toggle_q <= request_sync;
            end
        end
    end

    assign wack_o = acknowledge_sync == request_toggle_q;
    assign stream_o = read_data_q;
    assign pulse_o = pulse_q;

endmodule
