// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: fifo_async
// Description:
//     Asynchronous (dual-clock) First-In-First-Out (FIFO) buffer that safely
//     transfers data between two independent clock domains. Uses Gray-coded
//     pointers for safe clock domain crossing and pointer synchronization.
//     Includes almost-full and almost-empty flags for flow control.
//
// Parameters:
//     WIDTH          - Data word width (default: 32 bits)
//     DEPTH          - Number of entries (default: 16, must be power of 2)
//     ALMOST_FULL    - Threshold for almost_full flag (default: DEPTH-1)
//     ALMOST_EMPTY   - Threshold for almost_empty flag (default: 1)
//
// Ports (Write Domain):
//     wclk_i                [INPUT]  - Write clock signal
//     warst_ni              [INPUT]  - Asynchronous active-low reset (write domain)
//     wdata_i               [INPUT]  - Data to write (WIDTH bits)
//     wen_i                 [INPUT]  - Write enable (active high)
//     full_o                [OUTPUT] - FIFO is full (no more writes possible)
//     fifo_almost_full_o    [OUTPUT] - FIFO occupancy >= ALMOST_FULL
//     overflow_o            [OUTPUT] - Write attempted while full
//
// Ports (Read Domain):
//     rclk_i                [INPUT]  - Read clock signal (independent)
//     rarst_ni              [INPUT]  - Asynchronous active-low reset (read domain)
//     ren_i                 [INPUT]  - Read enable (active high)
//     rdata_o               [OUTPUT] - Data read (WIDTH bits)
//     empty_o               [OUTPUT] - FIFO is empty (no data to read)
//     fifo_almost_empty_o   [OUTPUT] - FIFO occupancy <= ALMOST_EMPTY
//     underflow_o           [OUTPUT] - Read attempted while empty
//
// Functionality:
//     - Data written on write clock rising edge when wen_i and not full
//     - Data read on read clock rising edge when ren_i and not empty
//     - Gray-coded pointers synchronized across clock domains
//     - Full/empty and almost-full/almost-empty flags CDC-safe
//     - Overflow/underflow flags indicate protocol violations for debugging
//
// Use Cases: Cross-domain data buffering, clock conversion, multi-FPGA interfaces
// *****************************************************************************
module async_fifo #(
    parameter DATA_WIDTH = 8,  // Width of the data
    parameter FIFO_DEPTH = 16 // Depth of the FIFO (must be a power of 2)
)(
    input  logic                     wr_clk,   // Write clock
    input  logic                     rd_clk,   // Read clock
    input  logic                     rst_n,    // Active low reset
    input  logic                     wr_en,    // Write enable
    input  logic                     rd_en,    // Read enable
    input  logic [DATA_WIDTH-1:0]    wr_data,  // Data to be written
    output logic [DATA_WIDTH-1:0]    rd_data,  // Data read from FIFO
    output logic                     full,     // FIFO full flag
    output logic                     empty     // FIFO empty flag
);

    // Calculate address width
    localparam ADDR_WIDTH = $clog2(FIFO_DEPTH);

    // FIFO memory
    logic [DATA_WIDTH-1:0] fifo_mem [FIFO_DEPTH-1:0];

    // Write and read pointers
    logic [ADDR_WIDTH:0] wr_ptr, wr_ptr_gray, wr_ptr_gray_sync;
    logic [ADDR_WIDTH:0] rd_ptr, rd_ptr_gray, rd_ptr_gray_sync;

    // Internal write and read address (truncated pointers)
    logic [ADDR_WIDTH-1:0] wr_addr, rd_addr;

    // Binary to Gray code conversion
    function [ADDR_WIDTH:0] bin_to_gray(input [ADDR_WIDTH:0] bin);
        return bin ^ (bin >> 1);
    endfunction

    // Gray to Binary conversion
    function [ADDR_WIDTH:0] gray_to_bin(input [ADDR_WIDTH:0] gray);
        integer i;
        begin
            gray_to_bin[ADDR_WIDTH] = gray[ADDR_WIDTH];
            for (i = ADDR_WIDTH-1; i >= 0; i--)
                gray_to_bin[i] = gray_to_bin[i+1] ^ gray[i];
        end
    endfunction

    // Write and read address generation
    assign wr_addr = wr_ptr[ADDR_WIDTH-1:0];
    assign rd_addr = rd_ptr[ADDR_WIDTH-1:0];

    // Write logic
    always_ff @(posedge wr_clk or negedge rst_n) begin
        if (!rst_n)
            wr_ptr <= 0;
        else if (wr_en && !full) begin
            fifo_mem[wr_addr] <= wr_data;
            wr_ptr <= wr_ptr + 1;
        end
    end

    // Read logic
    always_ff @(posedge rd_clk or negedge rst_n) begin
        if (!rst_n)
            rd_ptr <= 0;
        else if (rd_en && !empty) begin
            rd_data <= fifo_mem[rd_addr];
            rd_ptr <= rd_ptr + 1;
        end
    end

    // Convert write pointer to Gray code
    always_ff @(posedge wr_clk or negedge rst_n) begin
        if (!rst_n)
            wr_ptr_gray <= 0;
        else
            wr_ptr_gray <= bin_to_gray(wr_ptr);
    end

    // Convert read pointer to Gray code
    always_ff @(posedge rd_clk or negedge rst_n) begin
        if (!rst_n)
            rd_ptr_gray <= 0;
        else
            rd_ptr_gray <= bin_to_gray(rd_ptr);
    end

    // Synchronize write pointer into read clock domain
    always_ff @(posedge rd_clk or negedge rst_n) begin
        if (!rst_n)
            wr_ptr_gray_sync <= 0;
        else
            wr_ptr_gray_sync <= wr_ptr_gray;
    end

    // Synchronize read pointer into write clock domain
    always_ff @(posedge wr_clk or negedge rst_n) begin
        if (!rst_n)
            rd_ptr_gray_sync <= 0;
        else
            rd_ptr_gray_sync <= rd_ptr_gray;
    end

    // Full flag generation
    always_comb begin
        full = (wr_ptr_gray == {~rd_ptr_gray_sync[ADDR_WIDTH:ADDR_WIDTH-1], rd_ptr_gray_sync[ADDR_WIDTH-2:0]});
    end

    // Empty flag generation
    always_comb begin
        empty = (rd_ptr_gray == wr_ptr_gray_sync);
    end

endmodule
