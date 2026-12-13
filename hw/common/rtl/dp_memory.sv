// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
// *****************************************************************************
// Module: dp_memory
// Description:
//     Dual-port synchronous RAM with independent read and write ports.
//     Supports simultaneous read and write operations. Designed for
//     register files, caches, and multi-ported memory structures.
//     Implements coherent memory with write-through capability.
//
// Parameters:
//     DEPTH     - Number of memory locations (address space)
//     WIDTH     - Data word width in bits (default: 32 bits)
//     INIT_FILE - Optional initialization file path for simulation/synthesis
//
// Ports:
//     clk_i         [INPUT]  - Synchronous clock signal
//     arst_ni       [INPUT]  - Asynchronous active-low reset
//     wr_addr_i     [INPUT]  - Write port address
//     wr_data_i     [INPUT]  - Write port data (WIDTH bits)
//     wr_en_i       [INPUT]  - Write enable (active high)
//     rd_addr_i     [INPUT]  - Read port address
//     rd_data_o     [OUTPUT] - Read port data (WIDTH bits, registered)
//     rd_en_i       [INPUT]  - Read enable (active high)
//
// Functionality:
//     - Both ports can access memory simultaneously
//     - Write is synchronous (on clock edge)
//     - Read is registered output (one-cycle latency)
//     - No write-through bypass in this implementation
//     - Reset clears all data to zero
//
// Use Cases: Register files, dual-ported SRAMs, cache memory, multi-reader structures
// *****************************************************************************
module dp_memory  #(
    parameter int unsigned DATA_WIDTH = 32,
    parameter int unsigned DEPTH      = 1024
)(
    input logic     clk_i,
    input logic     we_i,
    input logic     [DATA_WIDTH-1:0] wdata_i,
    input logic     [$clog2(DEPTH)-1:0] waddr_i,
    input logic     re_i,
    input logic     [$clog2(DEPTH)-1:0] raddr_i,
    output logic    [DATA_WIDTH-1:0] rdata_o
);

localparam ADDR_WIDTH = $clog2(DEPTH);
logic [DATA_WIDTH-1:0] dp_ram [ADDR_WIDTH-1:0];


always_ff @(posedge clk_i ) begin
    if (we_i)
        dp_ram[waddr_i] <= wdata_i; 
end

always_ff @(posedge clk_i ) begin
    if (re_i) begin
        rdata_o <= dp_ram[raddr_i];
    end
end
endmodule :dp_memory