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
File name     : core_fetch.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Core fetch module for the RISC-V processor.
                - Handles instruction fetching and program counter (PC) management.
                - Supports branch redirection and exception handling.
***************************************************************************************/

import core_pkg::*; // Import package containing core-specific types and constants.

module core_fetch (
    input  logic       clk_i,                    // Clock signal
    input  logic       arst_ni,                  // Asynchronous reset (active low)
    input  logic                  stall_i,           // stalling

    output logic       inst_req_o,               // Instruction request signal
    input  logic       inst_grnt_i,              // Instruction grant signal
    output logic [31:0]inst_addr_o,              // Instruction address output
    input  logic [31:0]inst_data_i,              // Instruction data input
    input  logic       inst_valid_i,             // Instruction valid signal

    input  logic       flush_i,                  // Flush signal
    input  logic       exception_i,              // Exception signal
    input  logic       branch_i,                 // Branch signal

    input  logic [31:0] pc_next_i,               // Next PC (used for exceptions or flushes)
    input  logic [31:0] branch_pc_i,             // Branch target PC

    output logic [31:0] instruction_o,           // Output instruction
    output logic        instruction_valid_o,     // Instruction valid output
    output logic [31:0] program_cnt_o            // Current program counter
);

    // Internal signals
    logic [31:0] program_counter_q;              // Current program counter (sequential)
    logic [31:0] program_counter_d;              // Next program counter (combinational)

    logic [31:0] instruction_d;                  // Next instruction data (combinational)
    logic [31:0] instruction_q;                  // Current instruction data (sequential)

    logic instr_req_d;                           // Next instruction request signal (combinational)
    logic instr_req_q;                           // Current instruction request signal (sequential)

    logic instr_valid_d;                         // Next instruction valid signal (combinational)
    logic instr_valid_q;                         // Current instruction valid signal (sequential)

    logic flush_from_bp;                         // Flush signal from branch predictor
    logic [31:0] predicted_pc;                   // PC predicted by branch predictor

    BranchPredictionUnit u_BranchPredictionUnit(
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .PC(pc_next_i),
        .exception_i(exception_i),
        .Branch(branch_i),
        .BranchTaken(branch_i),
        .BranchTarget(branch_pc_i),
        .PredictedPC(predicted_pc),
        .Flush_IF(flush_from_bp),
        .Flush_ID()        
    );

    // Program counter update logic
    function logic [31:0] update_pc(
        input logic [31:0] current_pc,
        input logic        branch,
        input logic        flush,
        input logic        exception,
        input logic [31:0] branch_target,
        input logic [31:0] next_pc,
        input logic [31:0] predicted_pc_i
    );
        if (branch) begin
            return branch_target;                // Update PC to branch target
        end else if (flush || exception || flush_from_bp) begin
            return next_pc;                      // Handle flush or exception
        end else begin
            return predicted_pc_i;               // Use branch prediction / sequential PC
        end
    endfunction

    // Instruction fetch logic
    always_comb begin
        // Update program counter
        program_counter_d = update_pc(program_counter_q, branch_i, flush_i, exception_i, branch_pc_i, pc_next_i, predicted_pc);

        // Instruction fetch request
        instr_req_d = 1'b1;                      // Always request instruction fetch

        // Update instruction and valid signals
        instr_valid_d = inst_valid_i;            // Propagate valid signal
        instruction_d = (inst_valid_i) ? inst_data_i : instruction_q; // Latch valid instruction data
    end

    // Sequential logic for PC, instruction, and fetch signals
    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            // Reset state
            program_counter_q <= '0;
            instruction_q     <= '0;
            instr_req_q       <= 1'b0;
            instr_valid_q     <= 1'b0;
        end else begin
            // Update state
            if (!stall_i) begin
                program_counter_q <= program_counter_d;
                instruction_q     <= instruction_d;
                instr_req_q       <= instr_req_d;
                instr_valid_q     <= instr_valid_d;
            end
        end
    end

    // Outputs
    assign inst_addr_o         = program_counter_q;   // Instruction address
    assign instruction_o       = instruction_q;       // Fetched instruction
    assign inst_req_o          = instr_req_q;         // Instruction request
    assign instruction_valid_o = instr_valid_q;       // Instruction valid
    assign program_cnt_o       = program_counter_q;   // Program counter output

    // Assertions for Formal Verification
    // Assertion 1: Ensure PC is updated correctly on branch
    property pc_update_branch;
        @(posedge clk_i) disable iff (!arst_ni)
        branch_i |=> (program_counter_q == branch_pc_i);
    endproperty
    assert property (pc_update_branch)
        else $error("PC not updated correctly on branch.");

    // Assertion 2: Ensure PC is updated correctly on flush or exception
    property pc_update_flush_exception;
        @(posedge clk_i) disable iff (!arst_ni)
        (flush_i || exception_i) |=> (program_counter_q == pc_next_i);
    endproperty
    assert property (pc_update_flush_exception)
        else $error("PC not updated correctly on flush or exception.");

    // Assertion 3: Ensure PC increments by 4 when no branch, flush, or exception
    property pc_increment_default;
        @(posedge clk_i) disable iff (!arst_ni || branch_i || flush_i || exception_i)
        (program_counter_q == $past(program_counter_q) + 32'd4);
    endproperty
    assert property (pc_increment_default)
        else $error("PC not incremented by 4 in default case.");

endmodule : core_fetch