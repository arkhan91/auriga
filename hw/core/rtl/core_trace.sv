// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91

/***************************************************************************************
File name     : core_trace.sv
Project       : Auriga
Language      : SystemVerilog
Description   : Retirement trace unit. Presents one `trace_t` record per instruction
                that leaves the pipeline, in program order, once per instruction.
                - An instruction that retires produces a record when it commits to
                  the register file (writeback stage), with its register write and
                  its data-memory access.
                - ECALL, EBREAK and illegal instructions produce a record with
                  `trap` set; an interrupt produces a record with `intr` set for the
                  instruction it preempts.
                The unit keeps its own copy of pc and encoding next to the pipeline
                registers, so it costs no flops when TRACE_EN is 0.
***************************************************************************************/

import core_pkg::*;

module core_trace #(
    parameter bit TRACE_EN = 1'b0
) (
    input  logic        clk_i,
    input  logic        arst_ni,
    input  logic        stall_i,              // Global pipeline freeze

    // Execute stage (instruction in R1)
    input  logic        ex_valid_i,           // An instruction leaves R1 this cycle (or traps)
    input  logic        ex_trap_i,
    input  logic        ex_intr_i,
    input  logic [4:0]  ex_cause_i,
    input  logic [31:0] ex_pc_i,
    input  logic [31:0] ex_insn_i,

    // Memory stage (instruction in R2): the data port as seen by the core
    input  logic        mem_req_i,
    input  mem_ctrl_t   mem_ctrl_i,
    input  logic [31:0] mem_addr_i,
    input  logic [3:0]  mem_wstrb_i,
    input  logic [31:0] mem_wdata_i,
    input  logic [31:0] mem_rdata_i,

    // Writeback stage (instruction in R4)
    input  core_ctrl_t  wb_ctrl_i,
    input  logic [31:0] wb_result_i,

    output trace_t      trace_o
);

    if (TRACE_EN) begin : gen_trace
        trace_t stage_exe_q, stage_mem_q, stage_wb_q;
        trace_t enter_exe;
        logic [3:0] read_mask;

        always_comb begin
            enter_exe = '0;
            if (ex_valid_i) begin
                enter_exe.valid = 1'b1;
                enter_exe.trap  = ex_trap_i;
                enter_exe.intr  = ex_intr_i;
                enter_exe.cause = ex_cause_i;
                enter_exe.pc    = ex_pc_i;
                enter_exe.insn  = ex_insn_i;
            end
        end

        // Byte lanes read by a load, from the width and the low address bits.
        always_comb begin
            unique case (mem_ctrl_i.mem_op)
                LB_SB, LBU: read_mask = 4'b0001 << mem_addr_i[1:0];
                LH_SH, LHU: read_mask = 4'b0011 << {mem_addr_i[1], 1'b0};
                default:    read_mask = 4'b1111;
            endcase
        end

        always_ff @(posedge clk_i or negedge arst_ni) begin
            if (!arst_ni) begin
                stage_exe_q <= '0;
                stage_mem_q <= '0;
                stage_wb_q  <= '0;
            end else if (!stall_i) begin
                stage_exe_q <= enter_exe;

                stage_mem_q <= stage_exe_q;
                if (stage_exe_q.valid && mem_req_i) begin
                    stage_mem_q.mem_addr  <= mem_addr_i;
                    stage_mem_q.mem_rmask <= mem_ctrl_i.load_sel  ? read_mask   : 4'b0;
                    stage_mem_q.mem_wmask <= mem_ctrl_i.store_sel ? mem_wstrb_i : 4'b0;
                    stage_mem_q.mem_rdata <= mem_ctrl_i.load_sel  ? mem_rdata_i : 32'b0;
                    stage_mem_q.mem_wdata <= mem_ctrl_i.store_sel ? mem_wdata_i : 32'b0;
                end

                stage_wb_q <= stage_mem_q;
            end
        end

        always_comb begin
            trace_o = stage_wb_q;
            trace_o.valid = stage_wb_q.valid && !stall_i;
            trace_o.rd_addr  = '0;
            trace_o.rd_wdata = '0;
            if (wb_ctrl_i.valid && wb_ctrl_i.reg_write_en &&
                wb_ctrl_i.operand_ctrl.rd_addr != 5'd0) begin
                trace_o.rd_addr  = wb_ctrl_i.operand_ctrl.rd_addr;
                trace_o.rd_wdata = wb_result_i;
            end
        end
    end else begin : gen_no_trace
        assign trace_o = '0;
    end

endmodule : core_trace
