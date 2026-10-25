/*
MIT License

Copyright (c) 2020 arkhan91

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

/***************************************************************************************
File name     : core_regfile.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Register file module for RISC-V processor core. 
                - Supports dual-port read and single-port write operations.
                - Handles 32 registers of 32-bit width.
                - Implements synchronous write and asynchronous reset.
***************************************************************************************/

import core_pkg::*;

module core_regfile #(
    parameter bit DEBUG_REGFILE = 1'b0 // Set to 1 to enable register write logging
)(
    input  logic        clk_i,           // Clock signal
    input  logic        arst_ni,         // Asynchronous reset (active low)
    input  logic        stall_i,         // stalling
    input  logic        rdes_we_i,       // Write enable signal
    input  logic [4:0]  rsrc0_addr_i,    // Address of source register 0
    input  logic [4:0]  rsrc1_addr_i,    // Address of source register 1
    input  logic [4:0]  rdes_addr_i,     // Address of destination register
    input  logic [31:0] rdes_data_i,     // Data to write to destination register
    output logic [31:0] rsrc0_data_o,    // Data read from source register 0
    output logic [31:0] rsrc1_data_o,    // Data read from source register 1
    input  logic        debug_we_i,
    input  logic [4:0]  debug_addr_i,
    input  logic [31:0] debug_data_i,
    output logic [31:0] debug_rdata_o
);

    // Parameters
    localparam int unsigned REG_ADDR_WIDTH = 5;   // Width of register addresses
    localparam int unsigned REG_DATA_WIDTH = 32;  // Width of register data
    localparam int unsigned NUM_REGISTERS  = 1 << REG_ADDR_WIDTH; // Total number of registers

    // Register file array
    logic [REG_DATA_WIDTH-1:0] regfile [NUM_REGISTERS-1:0];

    // Internal signals for address mapping
    logic [REG_ADDR_WIDTH-1:0] rs0_addr;
    logic [REG_ADDR_WIDTH-1:0] rs1_addr;
    logic [REG_ADDR_WIDTH-1:0] rd_addr;

    // Address assignments
    assign rs0_addr = rsrc0_addr_i;
    assign rs1_addr = rsrc1_addr_i;
    assign rd_addr  = rdes_addr_i;

    // Asynchronous reads keep the decode operands aligned with the current
    // instruction; writes remain synchronous.
    always_comb begin
        rsrc0_data_o = (rs0_addr == '0) ? '0 : regfile[rs0_addr];
        rsrc1_data_o = (rs1_addr == '0) ? '0 : regfile[rs1_addr];
        debug_rdata_o = (debug_addr_i == '0) ? '0 : regfile[debug_addr_i];
    end

    // Write logic: Registers are written on the positive clock edge
    // Reset logic: Registers are reset asynchronously when `arst_ni` is low
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            // Asynchronous reset: Initialize all registers to 0
            for (int i = 0; i < NUM_REGISTERS; i++) begin
                regfile[i] <= '0;
            end
        end else if (debug_we_i && debug_addr_i != '0) begin
            regfile[debug_addr_i] <= debug_data_i;
        end else if (rdes_we_i && rd_addr != 'd0 && !stall_i) begin
            // Write operation: Write to destination register (except x0, which is hardwired to 0 in RISC-V)
            regfile[rd_addr] <= rdes_data_i;

            if (DEBUG_REGFILE) begin
                $display("[REGFILE] cycle=%0t: x%0d <= 0x%08h", $time, rd_addr, rdes_data_i);
            end
        end
    end

endmodule : core_regfile
