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
File name     : core_writeback.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Core Writeback Module for RISC-V Processor
                - Determines the final result to be written back to the register file.
                - Supports forwarding from memory or ALU based on control signals.
                - Includes clocked registers for output data.
***************************************************************************************/

import core_pkg::*; // Import package containing core-specific types and constants.

module core_writeback #(
    parameter int unsigned DATA_WIDTH = 32,   // Width of data
    parameter int unsigned ADDR_WIDTH = 5     // Width of register address
)(
    input  logic                     clk_i,               // Clock input
    input  logic                     arst_ni,             // Asynchronous reset (active low)
    input  logic                     stall_i,             // stalling
    input  logic [DATA_WIDTH-1:0]    alu_result_i,         // ALU result from Execute stage
    input  logic [DATA_WIDTH-1:0]    mem_read_data_i,      // Memory read data from Memory stage
    input  core_ctrl_t               core_ctrl_i,          // Core control signals
    output core_ctrl_t               core_ctrl_o,          // Forwarded core control signals
    output logic [DATA_WIDTH-1:0]    wb_result_o           // Final writeback result
);

    // Internal registers for holding ALU result and memory read data
    logic [DATA_WIDTH-1:0] alu_result_q;
    logic [DATA_WIDTH-1:0] mem_read_data_q;
    core_ctrl_t core_ctrl_q;

    // Sequential Logic: Latch ALU result and memory read data
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            alu_result_q    <= '0; // Reset ALU result register
            mem_read_data_q <= '0; // Reset memory read data register
            core_ctrl_q     <= '0;
        end else begin
            if (!stall_i) begin
                alu_result_q    <= alu_result_i;    // Latch ALU result
                mem_read_data_q <= mem_read_data_i; // Latch memory read data
                core_ctrl_q     <= core_ctrl_i;
            end
        end
    end

    // Writeback Result Selection Logic
    function automatic logic [DATA_WIDTH-1:0] select_writeback_result(
        input logic [DATA_WIDTH-1:0] alu_result,
        input logic [DATA_WIDTH-1:0] mem_read_data,
        input logic                  mem_sel
    );
        return (mem_sel) ? mem_read_data : alu_result;
    endfunction

    // Select the final writeback result based on memory selection signal
    assign wb_result_o = select_writeback_result(
        alu_result_q,
        mem_read_data_q,
        core_ctrl_q.mem_ctrl.mem_sel
    );

    assign core_ctrl_o = core_ctrl_q;













    // Assertions for Formal Verification
    // Assertion 1: Ensure writeback result is valid when memory select is active
    property writeback_result_valid;
        @(posedge clk_i) disable iff (!arst_ni)
        core_ctrl_q.mem_ctrl.mem_sel |-> (wb_result_o === mem_read_data_q);
    endproperty
    assert property (writeback_result_valid)
        else $error("Writeback result is not valid when memory select is active.");

    // Assertion 2: Ensure writeback result is valid when memory select is inactive
    property writeback_result_valid_alu;
        @(posedge clk_i) disable iff (!arst_ni)
        !core_ctrl_q.mem_ctrl.mem_sel |-> (wb_result_o === alu_result_q);
    endproperty
    assert property (writeback_result_valid_alu)
        else $error("Writeback result is not valid when memory select is inactive.");

endmodule : core_writeback
