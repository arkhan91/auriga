
// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// LICENSE
// *****************************************************************************
// Module: async_ff
// Description:
//     Asynchronous dual-clock flip-flop synchronizer for safe data transfer
//     between two independent clock domains. Implements a chain of flip-flops
//     in each clock domain to mitigate metastability issues when crossing
//     asynchronous clock boundaries.
//
// Parameters:
//     LEVELS - Number of synchronization flip-flop stages (default: 2).
//              Increasing LEVELS improves metastability immunity at the cost of latency.
//     WIDTH  - Width of the data path (default: 2 bits).
//              Allows synchronization of multi-bit vectors.
//
// Ports:
//     wclk_i    [INPUT]  - Write clock domain clock signal
//     warst_ni  [INPUT]  - Write domain asynchronous active-low reset
//     stream_i  [INPUT]  - Input data in write clock domain (WIDTH bits)
//     rclk_i    [INPUT]  - Read clock domain clock signal (independent)
//     rarst_ni  [INPUT]  - Read domain asynchronous active-low reset
//     stream_o  [OUTPUT] - Synchronized output in read clock domain (WIDTH bits)
//
// Functionality:
//     - Captures stream_i at the write clock domain rising edge
//     - Propagates through LEVELS stages in read clock domain
//     - Final stage output (stream_o) is safe for use in read domain
//     - Metastability is resolved by LEVELS synchronization stages
//     - Both clock domains can operate at different frequencies
//
// Timing Characteristics:
//     - Propagation delay: LEVELS * Read_Clock_Period
//     - Setup/Hold: Defined by flip-flop characteristics
//     - Metastability MTBF: Exponentially improves with LEVELS
//
// Use Cases: Clock domain crossing, asynchronous input sampling, independent clock interfaces
// *****************************************************************************
module async_ff  #(
    parameter int unsigned LEVELS = 2,
    parameter int unsigned WIDTH  = 2
    
)(
    input  logic                wclk_i,
    input  logic                warst_ni,
    input  logic [WIDTH-1:0]    stream_i,
    input  logic                rclk_i,
    input  logic                rarst_ni,
    output logic [WIDTH-1:0]    stream_o
);

logic [WIDTH-1:0] sync_w;
logic [LEVELS-1:0] [WIDTH-1:0] sync_q;

always_ff @(posedge wclk_i or negedge warst_ni) begin
    if (!warst_ni) begin
        sync_w <= '0;
    end else begin
        sync_w <= stream_i;
    end
end

always_ff @(posedge rclk_i or negedge rarst_ni) begin
    if (!rarst_ni) begin
        sync_q <= '0;
    end else begin
        sync_q[0] <= sync_w;
        for (int i = 1; i < LEVELS; i++) begin
            sync_q[i] <= sync_q[i-1];
        end
    end
end

assign stream_o = sync_q[LEVELS-1];
endmodule :async_ff