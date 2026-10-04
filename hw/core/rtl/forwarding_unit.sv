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
File name     : forwarding_unit_enhanced.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Enhanced Forwarding Unit for RV32IMC Pipeline
                - Implements data forwarding from Execute/Memory/Writeback stages
                - Reduces pipeline stalls for data dependencies
                - Supports M-extension multiply/divide operand forwarding
                - Prioritizes closer stages (Execute > Memory > Writeback)
***************************************************************************************/

import core_pkg::*;

module forwarding_unit (
    input  logic [4:0]     rs1_decode,        // Source 1 in Decode
    input  logic [4:0]     rs2_decode,        // Source 2 in Decode
    input  logic [4:0]     rd_execute,        // Destination in Execute
    input  logic [4:0]     rd_memory,         // Destination in Memory
    input  logic [4:0]     rd_writeback,      // Destination in Writeback
    
    input  logic           reg_write_exe,     // Register write in Execute
    input  logic           reg_write_mem,     // Register write in Memory
    input  logic           reg_write_wb,      // Register write in Writeback
    
    input  logic [31:0]    result_execute,    // Result from Execute
    input  logic [31:0]    result_memory,     // Result from Memory
    input  logic [31:0]    result_writeback,  // Result from Writeback
    
    input  logic           mem_read_mem,      // Memory read pending in Memory stage
    input  logic           mul_div_pending,   // M-extension operation pending
    
    output logic [1:0]     forward_a,         // Forward control for operand A (00=no forward, 01=EX, 10=MEM, 11=WB)
    output logic [1:0]     forward_b,         // Forward control for operand B
    output logic [31:0]    operand_a_fwd,     // Forwarded operand A
    output logic [31:0]    operand_b_fwd      // Forwarded operand B
);

    // ========================
    // Forward Source Selection Logic
    // ========================
    
    // Forwarding for operand A (rs1)
    always_comb begin
        forward_a = 2'b00;  // Default: no forwarding
        operand_a_fwd = 32'b0;
        
        // Priority 1: Forward from Execute stage (most recent)
        if (reg_write_exe && (rs1_decode == rd_execute) && (rd_execute != 5'b0)) begin
            forward_a = 2'b01;
            operand_a_fwd = result_execute;
        end
        // Priority 2: Forward from Memory stage
        else if (reg_write_mem && (rs1_decode == rd_memory) && (rd_memory != 5'b0)) begin
            forward_a = 2'b10;
            operand_a_fwd = result_memory;
        end
        // Priority 3: Forward from Writeback stage (least recent)
        else if (reg_write_wb && (rs1_decode == rd_writeback) && (rd_writeback != 5'b0)) begin
            forward_a = 2'b11;
            operand_a_fwd = result_writeback;
        end
    end
    
    // Forwarding for operand B (rs2)
    always_comb begin
        forward_b = 2'b00;  // Default: no forwarding
        operand_b_fwd = 32'b0;
        
        // Priority 1: Forward from Execute stage
        if (reg_write_exe && (rs2_decode == rd_execute) && (rd_execute != 5'b0)) begin
            forward_b = 2'b01;
            operand_b_fwd = result_execute;
        end
        // Priority 2: Forward from Memory stage
        else if (reg_write_mem && (rs2_decode == rd_memory) && (rd_memory != 5'b0)) begin
            forward_b = 2'b10;
            operand_b_fwd = result_memory;
        end
        // Priority 3: Forward from Writeback stage
        else if (reg_write_wb && (rs2_decode == rd_writeback) && (rd_writeback != 5'b0)) begin
            forward_b = 2'b11;
            operand_b_fwd = result_writeback;
        end
    end

endmodule : forwarding_unit