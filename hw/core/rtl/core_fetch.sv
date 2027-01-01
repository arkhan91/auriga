// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

/***************************************************************************************
File name     : core_fetch.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Fetch stage: the program counter and the instruction register that
                feeds decode, with the instruction's address and branch prediction.
                - inst_addr_o is the PC; inst_req_o follows fetch_enable_i.
                - A word is accepted (fetch_accept_o) when inst_grnt_i and inst_valid_i
                  are high, fetch is enabled or a fetch is still pending, and there is
                  no stall, flush or redirect. The PC then moves to the predicted target
                  if the prediction is taken, else to PC + 4.
                - The PC and instruction register are updated by, highest priority
                  first:
                    debug_resume_i : continue at debug_resume_pc_i.
                    exception_i    : continue at pc_next_i (the core uses it for
                                     traps, interrupts, MRET and halting exceptions).
                    branch_i       : continue at branch_pc_i.
                    flush_i        : invalidate the instruction, keep the PC.
                    stall_i        : hold everything.
                  Redirects and flush therefore take effect even during a stall.
                - Without a stall, decode consumes the held instruction. If no new word
                  is accepted in that cycle, instruction_valid_o is cleared so the
                  instruction is not issued twice.
                program_cnt_o is the address of the next instruction to fetch.
                BOOT_ADDR is the PC after reset and must be word aligned.
***************************************************************************************/

import core_pkg::*;

module core_fetch #(
    parameter logic [31:0] BOOT_ADDR = 32'h0000_0000   // PC after reset (word aligned)
) (
    input  logic        clk_i,
    input  logic        arst_ni,
    input  logic        stall_i,
    input  logic        fetch_enable_i,
    input  logic        fetch_pending_i,
    input  logic        debug_resume_i,
    input  logic [31:0] debug_resume_pc_i,
    output logic        inst_req_o,
    input  logic        inst_grnt_i,
    output logic [31:0] inst_addr_o,
    input  logic [31:0] inst_data_i,
    input  logic        inst_valid_i,
    input  logic        flush_i,
    input  logic        exception_i,
    input  logic        branch_i,
    input  logic [31:0] pc_next_i,
    input  logic [31:0] branch_pc_i,
    input  core_pkg::prediction_t prediction_i,  // For the address being fetched
    output core_pkg::prediction_t prediction_o,  // The one that goes with instruction_o
    output logic [31:0] instruction_o,
    output logic        instruction_valid_o,
    output logic [31:0] instruction_pc_o,
    output logic [31:0] program_cnt_o,
    output logic        fetch_accept_o      // A fetched word enters the instruction register
);

    logic [31:0] pc_q;
    logic [31:0] instruction_q;
    logic [31:0] instruction_pc_q;
    logic        instruction_valid_q;
    prediction_t prediction_q;

    assign prediction_o = prediction_q;
    assign inst_req_o = fetch_enable_i;
    assign inst_addr_o = pc_q;
    assign instruction_o = instruction_q;
    assign instruction_valid_o = instruction_valid_q;
    assign instruction_pc_o = instruction_pc_q;
    assign program_cnt_o = pc_q;
    assign fetch_accept_o = !debug_resume_i && !exception_i && !branch_i && !flush_i &&
                            !stall_i && inst_grnt_i && inst_valid_i &&
                            (fetch_enable_i || fetch_pending_i);

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            pc_q <= BOOT_ADDR;
            instruction_q <= '0;
            instruction_pc_q <= BOOT_ADDR;
            instruction_valid_q <= 1'b0;
            prediction_q <= '0;
        end else if (debug_resume_i) begin
            pc_q <= debug_resume_pc_i;
            instruction_q <= '0;
            instruction_pc_q <= debug_resume_pc_i;
            instruction_valid_q <= 1'b0;
        end else if (exception_i) begin
            pc_q <= pc_next_i;
            instruction_q <= '0;
            instruction_valid_q <= 1'b0;
        end else if (branch_i) begin
            pc_q <= branch_pc_i;
            instruction_q <= '0;
            instruction_valid_q <= 1'b0;
        end else if (flush_i) begin
            instruction_q <= '0;
            instruction_valid_q <= 1'b0;
        end else if (!stall_i) begin
            // The decode stage consumes the held instruction in this cycle, so it
            // must be replaced by a new one or invalidated. Leaving it valid would
            // issue the same instruction again whenever no new word is accepted
            // (instruction-side wait states, or fetch disabled while draining).
            if (fetch_accept_o) begin
                instruction_q <= inst_data_i;
                instruction_pc_q <= pc_q;
                instruction_valid_q <= 1'b1;
                prediction_q <= prediction_i;
                pc_q <= prediction_i.taken ? prediction_i.target : pc_q + 32'd4;
            end else begin
                instruction_valid_q <= 1'b0;
            end
        end
    end

endmodule : core_fetch
