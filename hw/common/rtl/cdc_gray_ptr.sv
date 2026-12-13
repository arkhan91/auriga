// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: cdc_gray_ptr
// Description:
//     Synchronizes write/read pointers between clock domains using Gray coding.
//     Essential for asynchronous FIFO implementations. Only one bit toggles
//     between consecutive Gray codes, reducing metastability vulnerability window.
//
// Parameters:
//     PTR_WIDTH    - Width of pointer signals (default: 4)
//     SYNC_LEVELS  - Number of synchronization stages (default: 2)
//
// Ports:
//     Write Domain:
//         wclk_i      - Write clock
//         warst_ni    - Write reset (active low)
//         wptr_i      - Write pointer (binary)
//     Read Domain:
//         rclk_i      - Read clock
//         rarst_ni    - Read reset (active low)
//     Outputs:
//         wptr_gray_o - Write pointer in read domain (Gray-coded)
//         rptr_gray_o - Read pointer in write domain (Gray-coded)
//
// Design Pattern: CDC Gray Pointer Synchronization
// Implements IEEE 1364 CDC guidelines for pointer synchronization.
// 
// Use Cases:
//     - Asynchronous FIFO empty/full detection
//     - CDC-safe pointer comparison
//     - Multi-clock domain buffer management
// *****************************************************************************

module cdc_gray_ptr #(
    parameter int unsigned PTR_WIDTH = 4,
    parameter int unsigned SYNC_LEVELS = 2
)(
    // Write domain
    input  logic                    wclk_i,
    input  logic                    warst_ni,
    input  logic [PTR_WIDTH-1:0]    wptr_i,        // Write pointer (binary)
    
    // Read domain
    input  logic                    rclk_i,
    input  logic                    rarst_ni,
    
    // Synchronized pointers (Gray-coded)
    output logic [PTR_WIDTH-1:0]    wptr_gray_o,   // Write pointer in read domain
    output logic [PTR_WIDTH-1:0]    rptr_gray_o    // Read pointer in write domain
);

    // Helper functions for Gray code conversion
    function automatic logic [PTR_WIDTH-1:0] bin_to_gray (input logic [PTR_WIDTH-1:0] bin);
        logic [PTR_WIDTH-1:0] gray;
        gray = bin ^ (bin >> 1);
        return gray;
    endfunction

    function automatic logic [PTR_WIDTH-1:0] gray_to_bin (input logic [PTR_WIDTH-1:0] gray);
        logic [PTR_WIDTH-1:0] bin;
        bin[PTR_WIDTH-1] = gray[PTR_WIDTH-1];
        for (int i = PTR_WIDTH-2; i >= 0; i--) begin
            bin[i] = bin[i+1] ^ gray[i];
        end
        return bin;
    endfunction

    // Gray-coded write pointer
    logic [PTR_WIDTH-1:0] wptr_gray;
    logic [PTR_WIDTH-1:0] wptr_gray_sync [SYNC_LEVELS-1:0];
    
    // Gray-coded read pointer
    logic [PTR_WIDTH-1:0] rptr_binary;
    logic [PTR_WIDTH-1:0] rptr_gray;
    logic [PTR_WIDTH-1:0] rptr_gray_sync [SYNC_LEVELS-1:0];
    
    // Convert binary write pointer to Gray code
    assign wptr_gray = bin_to_gray(wptr_i);
    
    // Write pointer synchronization chain (into read domain)
    always_ff @(posedge rclk_i or negedge rarst_ni) begin
        if (!rarst_ni) begin
            for (int i = 0; i < SYNC_LEVELS; i++) begin
                wptr_gray_sync[i] <= '0;
            end
        end else begin
            wptr_gray_sync[0] <= wptr_gray;
            for (int i = 1; i < SYNC_LEVELS; i++) begin
                wptr_gray_sync[i] <= wptr_gray_sync[i-1];
            end
        end
    end
    
    // Read pointer synchronization chain (into write domain)
    always_ff @(posedge wclk_i or negedge warst_ni) begin
        if (!warst_ni) begin
            for (int i = 0; i < SYNC_LEVELS; i++) begin
                rptr_gray_sync[i] <= '0;
            end
        end else begin
            rptr_gray_sync[0] <= rptr_gray;
            for (int i = 1; i < SYNC_LEVELS; i++) begin
                rptr_gray_sync[i] <= rptr_gray_sync[i-1];
            end
        end
    end
    
    // Output synchronized pointers
    assign wptr_gray_o = wptr_gray_sync[SYNC_LEVELS-1];
    assign rptr_gray_o = rptr_gray_sync[SYNC_LEVELS-1];

endmodule : cdc_gray_ptr
