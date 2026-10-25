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
File name     : core.sv
Project       : Auriga
Language      : SystemVerilog
Description   : RISC-V Core Module
                - Implements a 5-stage pipeline (Fetch, Decode, Execute, Memory, Writeback).
                - Supports forwarding and hazard detection.
                - Interfaces with instruction and data memory.
***************************************************************************************/

import core_pkg::*; // Import package containing core-specific types and constants.

module core #(
    parameter bit DEBUG_REGFILE = 1'b0
)(
    input  logic         clk_i,
    input  logic         arst_ni,
    input  logic         debug_halt_req_i,
    input  logic         debug_resume_i,
    input  logic [31:0]  debug_resume_pc_i,
    input  logic         debug_fetch_busy_i,
    output logic         debug_halted_o,
    output logic [31:0]  debug_pc_o,
    input  logic         debug_gpr_we_i,
    input  logic [4:0]   debug_gpr_addr_i,
    input  logic [31:0]  debug_gpr_wdata_i,
    output logic [31:0]  debug_gpr_rdata_o,
    
    // Instruction Memory Interface
    output logic         inst_req_o,
    input  logic         inst_grnt_i,
    output logic [31:0]  inst_addr_o,
    input  logic [31:0]  inst_data_i,
    input  logic         inst_valid_i,

    // Data Memory Interface
    output logic         data_mem_req_o,
    input  logic         data_mem_grnt_i,
    output logic [31:0]  data_mem_addr_o,
    input  logic [31:0]  data_mem_rdata_i,
    output logic [31:0]  data_mem_wdata_o,
    output logic [3:0]   data_mem_wstrb_o,
    output logic         data_mem_valid_o,
    output logic         data_mem_ren_o,
    output logic         data_mem_wen_o
);

    // Pipeline Registers and Control Signals
    logic [31:0] pc_fetch, pc_dec;
    logic [31:0] instruction_pc;
    logic [31:0] instruction;
    logic        instruction_valid;

    // Stall signals
    logic        stall_comb;
    logic        hazard_stall;
    logic        memory_stall;
    logic        branch_redirect;

    operands_t operands_dec,
               operands_dec_q,
               operands_fwd,
               operands_mem,
               operands_wb;

    // Forwarding Control Signals
    logic [1:0] forward_a, forward_b;

    // M-extension busy indicator
    logic mul_busy;
    typedef enum logic [1:0] {
        DEBUG_RUNNING,
        DEBUG_DRAINING,
        DEBUG_HALTED
    } debug_state_t;
    debug_state_t debug_state_q;
    logic pipeline_empty;

    // Pipeline Registers
    alu_result_t alu_result_exe;
    logic [31:0] alu_result_mem, alu_result_wb;
    logic [31:0] forward_data_a, forward_data_b;
    logic [31:0] store_data_exe;
    logic [31:0] rd_mem_data;

    // Writeback inference
    logic reg_write_exe;
    logic reg_write_mem;
    logic reg_write_wb;

    // simple control signals for forwarding/hazard detection
    assign reg_write_exe = core_ctrl_exe.reg_write_en &&
                           (core_ctrl_exe.operand_ctrl.rd_addr != 5'd0);
    assign reg_write_mem = core_ctrl_mem.reg_write_en &&
                           (core_ctrl_mem.operand_ctrl.rd_addr != 5'd0);
    assign reg_write_wb  = core_ctrl_wb.reg_write_en &&
                           (core_ctrl_wb.operand_ctrl.rd_addr != 5'd0);
    assign memory_stall = data_mem_req_o && !data_mem_grnt_i;
    assign branch_redirect = core_ctrl_exe.branch_ctrl.branch_sel &&
                             alu_result_exe.branch_taken;
    assign stall_comb = hazard_stall || memory_stall ||
                        (debug_state_q == DEBUG_HALTED);
    assign debug_halted_o = debug_state_q == DEBUG_HALTED;
    assign debug_pc_o = pc_fetch;
    assign pipeline_empty = !instruction_valid &&
                            !core_ctrl_dec.valid &&
                            !core_ctrl_exe.valid &&
                            !core_ctrl_mem.valid &&
                            !core_ctrl_wb.valid &&
                            !data_mem_req_o &&
                            !mul_busy &&
                            !debug_fetch_busy_i;

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni) begin
            debug_state_q <= DEBUG_RUNNING;
        end else begin
            case (debug_state_q)
                DEBUG_RUNNING: begin
                    if (debug_halt_req_i)
                        debug_state_q <= DEBUG_DRAINING;
                end
                DEBUG_DRAINING: begin
                    if (!debug_halt_req_i)
                        debug_state_q <= DEBUG_RUNNING;
                    else if (pipeline_empty)
                        debug_state_q <= DEBUG_HALTED;
                end
                DEBUG_HALTED: begin
                    if (debug_resume_i)
                        debug_state_q <= DEBUG_RUNNING;
                end
                default: debug_state_q <= DEBUG_RUNNING;
            endcase
        end
    end

    // CSR signals
    logic        csr_en;
    csr_op_t     csr_op;
    logic [11:0] csr_addr;
    logic [31:0] csr_wdata;
    logic [31:0] csr_rdata;
    logic        csr_valid;
    logic        exception;
    exc_cause_t  exc_cause;
    logic [31:0] exc_pc;
    logic [31:0] exc_tval;
    logic        mret;
    logic        sret;
    priv_level_t priv_level;
    logic [31:0] trap_vector;

    core_ctrl_t core_ctrl_dec,
                core_ctrl_exe,
                core_ctrl_mem,
                core_ctrl_wb;

    // Fetch Unit
    core_fetch u_core_fetch (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(stall_comb),
        .fetch_enable_i(debug_state_q == DEBUG_RUNNING),
        .fetch_pending_i(debug_fetch_busy_i),
        .debug_resume_i(debug_resume_i && debug_state_q == DEBUG_HALTED),
        .debug_resume_pc_i(debug_resume_pc_i),
        .inst_req_o(inst_req_o),
        .inst_grnt_i(inst_grnt_i),
        .inst_addr_o(inst_addr_o),
        .inst_data_i(inst_data_i),
        .inst_valid_i(inst_valid_i),
        .flush_i(branch_redirect),
        .exception_i(exception),
        .branch_i(branch_redirect),
        .pc_next_i(trap_vector),
        .branch_pc_i(alu_result_exe.branch_target),
        .instruction_o(instruction),
        .instruction_valid_o(instruction_valid),
        .instruction_pc_o(instruction_pc),
        .program_cnt_o(pc_fetch)
    );

    // Decode Unit - RV32IMC Enhanced Decoder
    core_decoder_rv32m u_core_decoder (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(stall_comb),
        .flush_i(branch_redirect),
        .instruction_valid_i(instruction_valid),
        .instruction_i(instruction),
        .program_cnt_i(instruction_pc),
        .operands_o(operands_dec),
        .program_cnt_o(pc_dec),
        .rd_addr_i(core_ctrl_wb.operand_ctrl.rd_addr),
        .rd_data_i(alu_result_wb),
        .core_ctrl_i(core_ctrl_wb),
        .debug_gpr_we_i(debug_gpr_we_i && debug_state_q == DEBUG_HALTED),
        .debug_gpr_addr_i(debug_gpr_addr_i),
        .debug_gpr_wdata_i(debug_gpr_wdata_i),
        .debug_gpr_rdata_o(debug_gpr_rdata_o),
        .core_ctrl_o(core_ctrl_dec),
        .mul_div_req_o(),
        .mul_div_op_o(),
        .mul_div_valid_o()
    );

    // Forwarding Unit
    forwarding_unit u_forwarding (
        .rs1_decode(core_ctrl_dec.addr.rs1_addr),
        .rs2_decode(core_ctrl_dec.addr.rs2_addr),
        .rd_execute(core_ctrl_exe.operand_ctrl.rd_addr),
        .rd_memory(core_ctrl_mem.operand_ctrl.rd_addr),
        .rd_writeback(core_ctrl_wb.operand_ctrl.rd_addr),
        .reg_write_exe(reg_write_exe),
        .reg_write_mem(reg_write_mem),
        .reg_write_wb(reg_write_wb),
        .result_execute(alu_result_exe.alu_out),
        .result_memory(alu_result_mem),
        .result_writeback(alu_result_wb),
        .mem_read_mem(core_ctrl_mem.mem_ctrl.load_sel),
        .mul_div_pending(mul_busy),
        .forward_a(forward_a),
        .forward_b(forward_b),
        .operand_a_fwd(forward_data_a),
        .operand_b_fwd(forward_data_b)
    );

    // Stall Logic
    hazard_detection_unit u_hazard_detection (
        .rs1_dec(core_ctrl_dec.addr.rs1_addr),
        .rs2_dec(core_ctrl_dec.addr.rs2_addr),
        .rd_exe(core_ctrl_exe.operand_ctrl.rd_addr),
        .rd_mem(core_ctrl_mem.operand_ctrl.rd_addr),
        .mem_read_exe(core_ctrl_exe.mem_ctrl.load_sel),
        .mem_read_mem(core_ctrl_mem.mem_ctrl.load_sel),
        .mul_div_busy(mul_busy),
        .stall(hazard_stall)
    );

    always_comb begin
        operands_fwd = operands_dec_q;
        if (forward_a != 2'b00 &&
            core_ctrl_dec.operand_ctrl.op_mux_sel_0 == REG_OPERAND)
            operands_fwd.op_a = forward_data_a;
        if (forward_b != 2'b00 &&
            core_ctrl_dec.operand_ctrl.op_mux_sel_1 == REG_OPERAND)
            operands_fwd.op_b = forward_data_b;
        if (forward_b != 2'b00 && core_ctrl_dec.addr.rs2_addr != 5'b0)
            operands_fwd.store_data = forward_data_b;
    end

    always_ff @(posedge clk_i or negedge arst_ni) begin
        if (!arst_ni)
            operands_dec_q <= '0;
        else if (branch_redirect)
            operands_dec_q <= '0;
        else if (!stall_comb)
            operands_dec_q <= operands_dec;
    end

    // Execute Unit with Forwarding
    core_execution u_core_execution (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(stall_comb),
        .flush_i(branch_redirect),
        .operands_i(operands_fwd),
        .core_ctrl_i(core_ctrl_dec),
        .program_cnt_i(pc_dec),
        .core_ctrl_o(core_ctrl_exe),
        .alu_result_o(alu_result_exe),
        .store_data_o(store_data_exe),
        .csr_en_o(csr_en),
        .csr_op_o(csr_op),
        .csr_addr_o(csr_addr),
        .csr_wdata_o(csr_wdata),
        .csr_rdata_i(csr_rdata),
        .csr_valid_i(csr_valid),
        .mul_busy_o(mul_busy),
        .exception_o(exception),
        .exc_cause_o(exc_cause),
        .exc_pc_o(exc_pc),
        .exc_tval_o(exc_tval),
        .mret_o(mret),
        .sret_o(sret)
    );

    // Memory Unit
    core_mem u_core_mem (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(stall_comb),
        .core_ctrl_i(core_ctrl_exe),
        .alu_result_i(alu_result_exe.alu_out),
        .operands_b_i(store_data_exe),
        .core_ctrl_o(core_ctrl_mem),
        .alu_result_o(alu_result_mem),
        .mem_rdata_o(rd_mem_data),
        .data_mem_req_o(data_mem_req_o),
        .data_mem_grnt_i(data_mem_grnt_i),
        .data_mem_addr_o(data_mem_addr_o),
        .data_mem_rdata_i(data_mem_rdata_i),
        .data_mem_wdata_o(data_mem_wdata_o),
        .data_mem_wstrb_o(data_mem_wstrb_o),
        .data_mem_valid_o(data_mem_valid_o),
        .data_mem_ren_o(data_mem_ren_o),
        .data_mem_wen_o(data_mem_wen_o)
    );

    // Writeback Unit
    core_writeback u_core_writeback (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .stall_i(stall_comb),
        .mem_read_data_i(rd_mem_data),
        .alu_result_i(alu_result_mem),
        .core_ctrl_i(core_ctrl_mem),
        .core_ctrl_o(core_ctrl_wb),
        .wb_result_o(alu_result_wb)
    );

    // CSR Unit
    csr_unit u_csr_unit (
        .clk_i(clk_i),
        .arst_ni(arst_ni),
        .csr_en_i(csr_en),
        .csr_op_i(csr_op),
        .csr_addr_i(csr_addr),
        .csr_wdata_i(csr_wdata),
        .csr_rdata_o(csr_rdata),
        .csr_valid_o(csr_valid),
        .exception_i(exception),
        .exc_cause_i(exc_cause),
        .exc_pc_i(exc_pc),
        .exc_tval_i(exc_tval),
        .mret_i(mret),
        .sret_i(sret),
        .priv_level_o(priv_level),
        .trap_vector_o(trap_vector),
        .ext_interrupt_i(1'b0),    // TODO: connect external interrupt
        .timer_interrupt_i(1'b0),  // TODO: connect timer interrupt
        .sw_interrupt_i(1'b0)      // TODO: connect software interrupt
    );

endmodule : core