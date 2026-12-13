// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
/***************************************************************************************
File name     : instruction_buffer.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Instruction buffer for dual-port memory
***************************************************************************************/

module instruction_buffer #(
    parameter int unsigned DATA_WIDTH         = 32,
    parameter int unsigned NUM_OPERANDS       = 2,
    parameter int unsigned ADDR_WIDTH         = 10
)(
    // Clock and reset
    input logic                                clk_i,
    input logic                                arst_ni,
    
    // Write port
    input logic                                we_i,
    input logic [ADDR_WIDTH-1:0]               waddr_i,
    input logic [DATA_WIDTH-1:0]               wdata_i,
    
    // Read port  
    input logic                                re_i,
    input logic [ADDR_WIDTH-1:0]               raddr_i,
    output logic [DATA_WIDTH-1:0]              rdata_o
);

localparam int unsigned DEPTH = (1 << ADDR_WIDTH);

// Dual-port RAM
logic [DATA_WIDTH-1:0] ram_q [DEPTH-1:0];

// Write port
always_ff @(posedge clk_i) begin
    if (we_i) begin
        ram_q[waddr_i] <= wdata_i;
    end
end

// Read port
assign rdata_o = ram_q[raddr_i];

endmodule : instruction_buffer 