// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: cdc_handshake
// Description:
//     Full request-acknowledge handshake protocol for multi-cycle data transfer
//     across clock domains with flow control. Implements 4-phase handshake
//     suitable for low-frequency CDC or when data must cross clock boundary.
//
// Parameters:
//     DATA_WIDTH  - Width of data bus (default: 8)
//     SYNC_LEVELS - Number of synchronization stages (default: 2)
//
// Ports:
//     Source Side (Requestor):
//         src_clk_i   - Source clock
//         src_arst_ni - Source reset (active low)
//         req_i       - Request signal (data valid)
//         ack_o       - Acknowledge signal (data accepted)
//         data_i      - Data to transfer
//
//     Destination Side (Responder):
//         dst_clk_i   - Destination clock
//         dst_arst_ni - Destination reset (active low)
//         req_valid_o - Request valid in destination domain
//         resp_i      - Response signal (ready for next data)
//         data_o      - Data received
//
// Design Pattern: 4-Phase Handshake CDC
// Implements full acknowledgment-based flow control for multi-clock domain data.
//
// Use Cases:
//     - Configuration register updates across domains
//     - Message passing between clock domains
//     - Control flow with backpressure
// *****************************************************************************

module cdc_handshake #(
    parameter int unsigned DATA_WIDTH = 8,
    parameter int unsigned SYNC_LEVELS = 2
)(
    // Source side (requestor)
    input  logic                    src_clk_i,
    input  logic                    src_arst_ni,
    input  logic                    req_i,
    output logic                    ack_o,
    input  logic [DATA_WIDTH-1:0]   data_i,
    
    // Destination side (responder)
    input  logic                    dst_clk_i,
    input  logic                    dst_arst_ni,
    output logic                    req_valid_o,
    input  logic                    resp_i,
    output logic [DATA_WIDTH-1:0]   data_o
);

    // =====================================================================
    // Request Synchronization (Source -> Destination)
    // =====================================================================
    
    logic [SYNC_LEVELS-1:0] req_sync_q;
    logic req_sync_out;
    
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            req_sync_q <= '0;
        end else begin
            req_sync_q <= {req_sync_q[SYNC_LEVELS-2:0], req_i};
        end
    end
    
    assign req_sync_out = req_sync_q[SYNC_LEVELS-1];
    assign req_valid_o = req_sync_out;
    
    // =====================================================================
    // Response Synchronization (Destination -> Source)
    // =====================================================================
    
    logic [SYNC_LEVELS-1:0] resp_sync_q;
    logic resp_sync_out;
    
    always_ff @(posedge src_clk_i or negedge src_arst_ni) begin
        if (!src_arst_ni) begin
            resp_sync_q <= '0;
        end else begin
            resp_sync_q <= {resp_sync_q[SYNC_LEVELS-2:0], resp_i};
        end
    end
    
    assign resp_sync_out = resp_sync_q[SYNC_LEVELS-1];
    assign ack_o = resp_sync_out;
    
    // =====================================================================
    // Data Capture (Stable During Transaction)
    // =====================================================================
    // Capture data when request is valid and response not yet given
    
    logic [DATA_WIDTH-1:0] data_stable_q;
    
    always_ff @(posedge dst_clk_i or negedge dst_arst_ni) begin
        if (!dst_arst_ni) begin
            data_stable_q <= '0;
        end else if (req_sync_out && !resp_sync_out) begin
            data_stable_q <= data_i;
        end
    end
    
    assign data_o = data_stable_q;

endmodule : cdc_handshake
