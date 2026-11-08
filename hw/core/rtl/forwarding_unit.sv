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
    input  core_ctrl_t    decode_ctrl_i,
    input  core_ctrl_t    execute_ctrl_i,
    input  core_ctrl_t    memory_ctrl_i,
    input  core_ctrl_t    writeback_ctrl_i,
    input  operands_t     operands_i,
    input  logic [31:0]    result_execute_i,
    input  logic [31:0]    result_memory_i,
    input  logic [31:0]    result_writeback_i,
    output operands_t     operands_o
);

    logic        forward_a_valid;
    logic        forward_b_valid;
    logic [31:0] operand_a_fwd;
    logic [31:0] operand_b_fwd;

    always_comb begin
        forward_a_valid = 1'b0;
        operand_a_fwd = 32'b0;
        if (execute_ctrl_i.reg_write_en &&
            (decode_ctrl_i.addr.rs1_addr == execute_ctrl_i.operand_ctrl.rd_addr) &&
            (execute_ctrl_i.operand_ctrl.rd_addr != 5'b0)) begin
            forward_a_valid = 1'b1;
            operand_a_fwd = result_execute_i;
        end else if (memory_ctrl_i.reg_write_en &&
                     (decode_ctrl_i.addr.rs1_addr == memory_ctrl_i.operand_ctrl.rd_addr) &&
                     (memory_ctrl_i.operand_ctrl.rd_addr != 5'b0)) begin
            forward_a_valid = 1'b1;
            operand_a_fwd = result_memory_i;
        end else if (writeback_ctrl_i.reg_write_en &&
                     (decode_ctrl_i.addr.rs1_addr == writeback_ctrl_i.operand_ctrl.rd_addr) &&
                     (writeback_ctrl_i.operand_ctrl.rd_addr != 5'b0)) begin
            forward_a_valid = 1'b1;
            operand_a_fwd = result_writeback_i;
        end
    end

    always_comb begin
        forward_b_valid = 1'b0;
        operand_b_fwd = 32'b0;
        if (execute_ctrl_i.reg_write_en &&
            (decode_ctrl_i.addr.rs2_addr == execute_ctrl_i.operand_ctrl.rd_addr) &&
            (execute_ctrl_i.operand_ctrl.rd_addr != 5'b0)) begin
            forward_b_valid = 1'b1;
            operand_b_fwd = result_execute_i;
        end else if (memory_ctrl_i.reg_write_en &&
                     (decode_ctrl_i.addr.rs2_addr == memory_ctrl_i.operand_ctrl.rd_addr) &&
                     (memory_ctrl_i.operand_ctrl.rd_addr != 5'b0)) begin
            forward_b_valid = 1'b1;
            operand_b_fwd = result_memory_i;
        end else if (writeback_ctrl_i.reg_write_en &&
                     (decode_ctrl_i.addr.rs2_addr == writeback_ctrl_i.operand_ctrl.rd_addr) &&
                     (writeback_ctrl_i.operand_ctrl.rd_addr != 5'b0)) begin
            forward_b_valid = 1'b1;
            operand_b_fwd = result_writeback_i;
        end
    end

    always_comb begin
        operands_o = operands_i;
        if (forward_a_valid &&
            decode_ctrl_i.operand_ctrl.op_mux_sel_0 == REG_OPERAND)
            operands_o.op_a = operand_a_fwd;
        if (forward_b_valid &&
            decode_ctrl_i.operand_ctrl.op_mux_sel_1 == REG_OPERAND)
            operands_o.op_b = operand_b_fwd;
        if (forward_b_valid && decode_ctrl_i.addr.rs2_addr != 5'b0)
            operands_o.store_data = operand_b_fwd;
    end

endmodule : forwarding_unit
